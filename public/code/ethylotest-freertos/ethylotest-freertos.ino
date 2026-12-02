/*
  ============================================================================
   CONNECTED BREATHALYZER — FreeRTOS version (Module 7 case study)
  ============================================================================
   Board   : ESP32 DevKit (Arduino-ESP32 core 2.x or 3.x)
   Same hardware and same web app as the super-loop version, rebuilt as
   five cooperating FreeRTOS tasks:

     task      prio core period      role
     motor       4    1   20 ms      ramp, progressive stop, active braking
     sensor      3    1  100 ms      16x oversampling, median-3, EMA
     decision    2    1   on event   state machine (single owner of the state)
     alarm       2    1   50 ms      LEDs + buzzer patterns
     web         1    0   continuous HTTP server + JSON API

   Communication
     qEvents      queue        every input (measures, buttons, web) -> decision
     egState      event group  state bits read by motor and alarm tasks
     mtxSnapshot  mutex        copy of the state read by the web task
     notification              decision -> alarm task: "beep for N ms"
     atomics                   motor speed / set-point (single writer each)

   Web app: connect to Wi-Fi ETHYLO-CONNECT (password ethylo2026),
   open http://192.168.4.1  (page_web.h is the same file as in the prototype)

   ⚠ Teaching prototype, not a certified breath analyser.
  ============================================================================
*/
#include <WiFi.h>
#include <WebServer.h>
#include <Preferences.h>
#include <atomic>
#include <math.h>
#include "page_web.h"

// ---------------------------------------------------------------- pins
const int PIN_MQ3 = 34, PIN_BUZZER = 23, PIN_LED_GREEN = 18, PIN_LED_RED = 19;
const int PIN_BTN_TEST = 4, PIN_BTN_MOTOR = 13, PIN_ENA = 25, PIN_IN1 = 26, PIN_IN2 = 27;

// ---------------------------------------------------------------- settings
const char*    AP_SSID = "ETHYLO-CONNECT";
const char*    AP_PASS = "ethylo2026";
const float    THRESHOLD_MG_L   = 0.25f;     // mg/L of breath (check your local legal limit)
const float    AIR_TO_BLOOD     = 2.0f;      // g/L blood ~ mg/L breath x 2
const float    DIVIDER          = 2.0f;      // 47k/47k (lesson 4.5)
const float    VCC_SENSOR       = 5.0f;
const float    RS_R0_CLEAN_AIR  = 60.0f;     // MQ-3 datasheet curve
const float    CURVE_A = 0.4091f, CURVE_B = -1.497f;
const uint32_t PREHEAT_MS = 60000, BLOW_MS = 5000, LOCKOUT_MS = 60000, AUTH_MS = 10UL * 60 * 1000;
const int      SPEED_DEFAULT = 180, ACCEL_STEP = 4, DECEL_STEP = 3;

// ---------------------------------------------------------------- types
enum State : uint8_t { PREHEAT, READY, MEASURING, AUTHORISED, ALARM };
static const char* stateName(State s) {              // names expected by page_web.h
  static const char* n[] = { "PRECHAUFFE", "PRET", "MESURE", "AUTORISE", "ALARME" };
  return n[s];
}

enum EventType : uint8_t { EV_MEASURE, EV_BTN_TEST, EV_BTN_MOTOR, EV_WEB_TEST, EV_WEB_MOTOR_ON,
                           EV_WEB_MOTOR_OFF, EV_WEB_CALIBRATE };
struct Event { EventType type; float value; };

struct Result { uint32_t t_s; float mgL; bool positive; };
struct Snapshot {
  State state; float mgL, peak, volts, last; uint32_t remaining_s, positives;
  bool motorReq, calibrated; Result histo[10]; int nHisto;
};

// ---------------------------------------------------------------- RTOS objects
QueueHandle_t      qEvents;
EventGroupHandle_t egState;
SemaphoreHandle_t  mtxSnapshot;
TaskHandle_t       hMotor, hSensor, hDecision, hAlarm, hWeb;

#define BIT_AUTHORISED (1 << 0)
#define BIT_ALARM      (1 << 1)
#define BIT_MOTOR_ON   (1 << 2)
#define BIT_MEASURING  (1 << 3)
#define BIT_PREHEAT    (1 << 4)
#define BIT_READY      (1 << 5)
#define STATE_BITS     (BIT_AUTHORISED | BIT_ALARM | BIT_MEASURING | BIT_PREHEAT | BIT_READY)

std::atomic<int> currentSpeed{0};      // written only by the motor task
std::atomic<int> setpoint{SPEED_DEFAULT};  // written only by the web task

Snapshot   snapshot;                   // protected by mtxSnapshot
WebServer  server(80);
Preferences nvs;

// ============================================================== helpers
static float median3(float a, float b, float c) { return max(min(a, b), min(max(a, b), c)); }

static float readMilliVolts() {        // 16x oversampling: noise / 4
  uint32_t s = 0;
  for (int i = 0; i < 16; i++) s += analogReadMilliVolts(PIN_MQ3);
  return s / 16.0f;
}

static float rsFromVolts(float v) {    // Rs in units of RL (RL cancels in Rs/R0)
  v = constrain(v, 0.02f, VCC_SENSOR - 0.02f);
  return (VCC_SENSOR - v) / v;
}

// ============================================================== ISR: buttons
// Deferred-interrupt pattern: the ISR only posts an event; the decision task does the work.
static volatile uint32_t lastEdgeTest = 0, lastEdgeMotor = 0;

void IRAM_ATTR isrButtonTest() {
  uint32_t now = millis();
  if (now - lastEdgeTest < 200) return;           // debounce
  lastEdgeTest = now;
  Event ev = { EV_BTN_TEST, 0 };
  BaseType_t woken = pdFALSE;
  xQueueSendFromISR(qEvents, &ev, &woken);
  portYIELD_FROM_ISR(woken);
}

void IRAM_ATTR isrButtonMotor() {
  uint32_t now = millis();
  if (now - lastEdgeMotor < 200) return;
  lastEdgeMotor = now;
  Event ev = { EV_BTN_MOTOR, 0 };
  BaseType_t woken = pdFALSE;
  xQueueSendFromISR(qEvents, &ev, &woken);
  portYIELD_FROM_ISR(woken);
}

// ============================================================== task: sensor (prio 3)
void taskSensor(void*) {
  TickType_t lastWake = xTaskGetTickCount();
  float h0 = 0, h1 = 0, h2 = 0, ema = readMilliVolts();
  for (;;) {
    h2 = h1; h1 = h0; h0 = readMilliVolts();
    ema = 0.3f * median3(h0, h1, h2) + 0.7f * ema;
    Event ev = { EV_MEASURE, ema };
    xQueueSend(qEvents, &ev, 0);                  // never block: a lost sample is harmless
    vTaskDelayUntil(&lastWake, pdMS_TO_TICKS(100)); // drift-free 10 Hz
  }
}

// ============================================================== task: decision (prio 2)
// Single owner of the state machine. Everything else only reads bits or a snapshot.
static State    state = PREHEAT;
static TickType_t stateStart = 0;
static float    r0 = -1, mgL = 0, peak = 0, volts = 0, lastResult = -1;
static bool     motorReq = false;
static uint32_t positives = 0;
static Result   histo[10]; static int nHisto = 0;
static float    rsRing[50]; static int rsCount = 0, rsIdx = 0;   // last 5 s of Rs, for calibration

static uint32_t elapsedMs() { return (xTaskGetTickCount() - stateStart) * portTICK_PERIOD_MS; }

static void beep(uint32_t ms) { xTaskNotify(hAlarm, ms, eSetValueWithOverwrite); }

static void publishBits() {
  EventBits_t b = 0;
  switch (state) {
    case PREHEAT:    b = BIT_PREHEAT; break;
    case READY:      b = BIT_READY; break;
    case MEASURING:  b = BIT_MEASURING; break;
    case AUTHORISED: b = BIT_AUTHORISED; break;
    case ALARM:      b = BIT_ALARM; break;
  }
  if (motorReq) b |= BIT_MOTOR_ON;
  xEventGroupClearBits(egState, STATE_BITS | BIT_MOTOR_ON);
  xEventGroupSetBits(egState, b);
}

static void setState(State s) {
  state = s;
  stateStart = xTaskGetTickCount();
  if (s == ALARM) motorReq = false;               // the motor task ramps down, then brakes
  publishBits();
  Serial.printf("[STATE] -> %s\n", stateName(s));
}

static void calibrate() {
  if (rsCount == 0) return;
  float sum = 0;
  for (int i = 0; i < rsCount; i++) sum += rsRing[i];
  r0 = (sum / rsCount) / RS_R0_CLEAN_AIR;
  nvs.putFloat("r0", r0);
  Serial.printf("[CAL] R0 = %.4f (RL units)\n", r0);
}

static void startTest() {
  if (state != READY && state != AUTHORISED) { beep(80); return; }
  peak = 0; beep(150); setState(MEASURING);
}

static void finishTest() {
  lastResult = peak;
  bool positive = peak >= THRESHOLD_MG_L;
  for (int i = 9; i > 0; i--) histo[i] = histo[i - 1];
  histo[0] = { (uint32_t)(millis() / 1000), peak, positive };
  if (nHisto < 10) nHisto++;
  Serial.printf("[TEST] peak %.3f mg/L -> %s\n", peak, positive ? "POSITIVE" : "negative");
  if (positive) { positives++; setState(ALARM); }
  else          { beep(400); setState(AUTHORISED); }
}

static void handle(const Event& ev) {
  switch (ev.type) {
    case EV_MEASURE: {
      volts = ev.value * DIVIDER / 1000.0f;
      float rs = rsFromVolts(volts);
      rsRing[rsIdx] = rs; rsIdx = (rsIdx + 1) % 50; if (rsCount < 50) rsCount++;
      mgL = (r0 > 0) ? constrain(CURVE_A * powf(rs / r0, CURVE_B), 0.0f, 4.0f) : 0;
      if (state == MEASURING && mgL > peak) peak = mgL;
      break;
    }
    case EV_BTN_TEST: case EV_WEB_TEST: startTest(); break;
    case EV_BTN_MOTOR:
      if (!motorReq && state != AUTHORISED) { beep(80); break; }
      motorReq = !motorReq; publishBits(); break;
    case EV_WEB_MOTOR_ON:  if (state == AUTHORISED) { motorReq = true; publishBits(); } break;
    case EV_WEB_MOTOR_OFF: motorReq = false; publishBits(); break;
    case EV_WEB_CALIBRATE: if (state == READY) calibrate(); break;
  }
}

static void checkTimers() {
  uint32_t e = elapsedMs();
  switch (state) {
    case PREHEAT:    if (e >= PREHEAT_MS) { if (r0 <= 0) calibrate(); beep(200); setState(READY); } break;
    case MEASURING:  if (e >= BLOW_MS) finishTest(); break;
    case AUTHORISED: if (e >= AUTH_MS && currentSpeed.load() == 0 && !motorReq) setState(READY); break;
    case ALARM:      if (e >= LOCKOUT_MS) setState(READY); break;
    case READY:      break;
  }
}

static uint32_t remainingS() {
  uint32_t d = 0, e = elapsedMs();
  switch (state) {
    case PREHEAT: d = PREHEAT_MS; break; case MEASURING: d = BLOW_MS; break;
    case AUTHORISED: d = AUTH_MS; break; case ALARM: d = LOCKOUT_MS; break; default: return 0;
  }
  return e >= d ? 0 : (d - e + 999) / 1000;
}

static void publishSnapshot() {
  if (xSemaphoreTake(mtxSnapshot, pdMS_TO_TICKS(10)) != pdTRUE) return;   // never wait long
  snapshot.state = state; snapshot.mgL = mgL; snapshot.peak = peak; snapshot.volts = volts;
  snapshot.last = lastResult; snapshot.remaining_s = remainingS(); snapshot.positives = positives;
  snapshot.motorReq = motorReq; snapshot.calibrated = r0 > 0;
  memcpy(snapshot.histo, histo, sizeof(histo)); snapshot.nHisto = nHisto;
  xSemaphoreGive(mtxSnapshot);
}

void taskDecision(void*) {
  setState(PREHEAT);
  Event ev;
  for (;;) {
    if (xQueueReceive(qEvents, &ev, pdMS_TO_TICKS(50)) == pdTRUE) handle(ev);
    checkTimers();
    publishSnapshot();
  }
}

// ============================================================== task: motor (prio 4)
void taskMotor(void*) {
  TickType_t lastWake = xTaskGetTickCount();
  int speed = 0;
  for (;;) {
    EventBits_t b = xEventGroupGetBits(egState);
    bool allowed = (b & BIT_AUTHORISED) || ((b & BIT_MEASURING) && speed > 0);
    int target = (allowed && (b & BIT_MOTOR_ON)) ? setpoint.load() : 0;
    if (speed < target)      speed = min(target, speed + ACCEL_STEP);
    else if (speed > target) speed = max(target, speed - DECEL_STEP);   // progressive stop

    if (speed > 0)      { digitalWrite(PIN_IN1, HIGH); digitalWrite(PIN_IN2, LOW);  analogWrite(PIN_ENA, speed); }
    else if (!allowed)  { digitalWrite(PIN_IN1, HIGH); digitalWrite(PIN_IN2, HIGH); analogWrite(PIN_ENA, 255); } // active brake
    else                { digitalWrite(PIN_IN1, LOW);  digitalWrite(PIN_IN2, LOW);  analogWrite(PIN_ENA, 0); }   // free wheel
    currentSpeed.store(speed);
    vTaskDelayUntil(&lastWake, pdMS_TO_TICKS(20));
  }
}

// ============================================================== task: alarm (prio 2)
void taskAlarm(void*) {
  TickType_t lastWake = xTaskGetTickCount();
  uint32_t beepUntil = 0;
  for (;;) {
    uint32_t ms;
    if (xTaskNotifyWait(0, 0xFFFFFFFF, &ms, 0) == pdTRUE) beepUntil = millis() + ms;   // "beep N ms" request
    EventBits_t b = xEventGroupGetBits(egState);
    uint32_t t = millis();
    bool green = false, red = false, buzz = false;
    if      (b & BIT_PREHEAT)    { green = (t / 500) % 2; red = !green; }
    else if (b & BIT_READY)      { red = true; }
    else if (b & BIT_MEASURING)  { green = (t / 150) % 2; buzz = (t % 1000) < 40; }
    else if (b & BIT_AUTHORISED) { green = true; }
    else if (b & BIT_ALARM)      { red = (t / 125) % 2; buzz = (t / 200) % 2; }
    if ((int32_t)(beepUntil - t) > 0) buzz = true;
    digitalWrite(PIN_LED_GREEN, green); digitalWrite(PIN_LED_RED, red); digitalWrite(PIN_BUZZER, buzz);
    vTaskDelayUntil(&lastWake, pdMS_TO_TICKS(50));
  }
}

// ============================================================== task: web (prio 1, core 0)
static void sendJson() {
  Snapshot s;
  if (xSemaphoreTake(mtxSnapshot, pdMS_TO_TICKS(50)) != pdTRUE) { server.send(503, "text/plain", "busy"); return; }
  s = snapshot;                                    // copy, then release the mutex quickly
  xSemaphoreGive(mtxSnapshot);

  int speed = currentSpeed.load();
  bool locked = speed == 0 && !(s.state == AUTHORISED);
  String j; j.reserve(700);
  j += "{\"etat\":\"";  j += stateName(s.state);
  j += "\",\"mgL\":";   j += String(s.mgL, 3);
  j += ",\"gL\":";      j += String(s.mgL * AIR_TO_BLOOD, 2);
  j += ",\"seuil\":";   j += String(THRESHOLD_MG_L, 3);
  j += ",\"pic\":";     j += String(s.peak, 3);
  j += ",\"tension\":"; j += String(s.volts, 2);
  j += ",\"reste\":";   j += s.remaining_s;
  j += ",\"moteur\":";  j += s.motorReq ? "true" : "false";
  j += ",\"vitesse\":"; j += speed;
  j += ",\"consigne\":"; j += setpoint.load();
  j += ",\"verrou\":";  j += locked ? "true" : "false";
  j += ",\"calibre\":"; j += s.calibrated ? "true" : "false";
  j += ",\"dernier\":"; j += String(s.last, 3);
  j += ",\"positifs\":"; j += s.positives;
  j += ",\"uptime\":";  j += millis() / 1000;
  j += ",\"histo\":[";
  for (int i = 0; i < s.nHisto; i++) {
    if (i) j += ",";
    j += "{\"t\":"; j += s.histo[i].t_s; j += ",\"v\":"; j += String(s.histo[i].mgL, 3);
    j += ",\"p\":"; j += s.histo[i].positive ? "true" : "false"; j += "}";
  }
  j += "]}";
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json", j);
}

static void reply(bool ok, const char* msg) {
  server.send(ok ? 200 : 409, "application/json", String("{\"ok\":") + (ok ? "true" : "false") + ",\"message\":\"" + msg + "\"}");
}

static bool post(EventType t, float v = 0) {
  Event ev = { t, v };
  return xQueueSend(qEvents, &ev, pdMS_TO_TICKS(20)) == pdTRUE;
}

static State currentState() {
  State s = PREHEAT;
  if (xSemaphoreTake(mtxSnapshot, pdMS_TO_TICKS(20)) == pdTRUE) { s = snapshot.state; xSemaphoreGive(mtxSnapshot); }
  return s;
}

void taskWeb(void*) {
  server.on("/", HTTP_GET, []() { server.send_P(200, "text/html", PAGE_WEB); });
  server.on("/api/etat", HTTP_GET, sendJson);
  server.on("/api/test", HTTP_POST, []() {
    State s = currentState();
    bool ok = (s == READY || s == AUTHORISED) && post(EV_WEB_TEST);
    reply(ok, ok ? "Blow for 5 seconds" : "Test not available right now");
  });
  server.on("/api/moteur", HTTP_POST, []() {
    bool on = server.arg("on") == "1";
    if (on && currentState() != AUTHORISED) { reply(false, "Start refused: a negative test is required"); return; }
    post(on ? EV_WEB_MOTOR_ON : EV_WEB_MOTOR_OFF);
    reply(true, on ? "Motor start requested" : "Progressive stop");
  });
  server.on("/api/vitesse", HTTP_POST, []() {
    setpoint.store(constrain((int)server.arg("v").toInt(), 90, 255));
    reply(true, "Speed set");
  });
  server.on("/api/calibrer", HTTP_POST, []() {
    bool ok = currentState() == READY && post(EV_WEB_CALIBRATE);
    reply(ok, ok ? "Calibration requested" : "Calibrate only in READY state, in clean air");
  });
  server.onNotFound([]() { server.send(404, "text/plain", "Not found"); });
  server.begin();

  uint32_t lastReport = 0;
  for (;;) {
    server.handleClient();
    if (millis() - lastReport > 10000) {           // stack usage report (bytes left, never used)
      lastReport = millis();
      Serial.printf("[STACK] motor %u  sensor %u  decision %u  alarm %u  web %u  | heap %u\n",
        uxTaskGetStackHighWaterMark(hMotor), uxTaskGetStackHighWaterMark(hSensor),
        uxTaskGetStackHighWaterMark(hDecision), uxTaskGetStackHighWaterMark(hAlarm),
        uxTaskGetStackHighWaterMark(NULL), ESP.getFreeHeap());
    }
    vTaskDelay(pdMS_TO_TICKS(2));                   // let lower-priority work (idle) run
  }
}

// ============================================================== setup / loop
void setup() {
  Serial.begin(115200);
  pinMode(PIN_BUZZER, OUTPUT); pinMode(PIN_LED_GREEN, OUTPUT); pinMode(PIN_LED_RED, OUTPUT);
  pinMode(PIN_IN1, OUTPUT); pinMode(PIN_IN2, OUTPUT); pinMode(PIN_ENA, OUTPUT);
  digitalWrite(PIN_IN1, HIGH); digitalWrite(PIN_IN2, HIGH); analogWrite(PIN_ENA, 255);  // wheel locked from power-up
  pinMode(PIN_BTN_TEST, INPUT_PULLUP); pinMode(PIN_BTN_MOTOR, INPUT_PULLUP);
  analogSetPinAttenuation(PIN_MQ3, ADC_11db);

  nvs.begin("ethylo", false);
  r0 = nvs.getFloat("r0", -1);

  qEvents     = xQueueCreate(20, sizeof(Event));
  egState     = xEventGroupCreate();
  mtxSnapshot = xSemaphoreCreateMutex();
  memset(&snapshot, 0, sizeof(snapshot));

  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASS);
  Serial.printf("Wi-Fi %s -> http://%s\n", AP_SSID, WiFi.softAPIP().toString().c_str());

  // Stack sizes are in BYTES on ESP-IDF FreeRTOS. Check the [STACK] report and keep >= 20 % margin.
  xTaskCreatePinnedToCore(taskAlarm,    "alarm",    2048, NULL, 2, &hAlarm,    1);  // created first: others notify it
  xTaskCreatePinnedToCore(taskMotor,    "motor",    2048, NULL, 4, &hMotor,    1);
  xTaskCreatePinnedToCore(taskDecision, "decision", 4096, NULL, 2, &hDecision, 1);
  xTaskCreatePinnedToCore(taskSensor,   "sensor",   3072, NULL, 3, &hSensor,   1);
  xTaskCreatePinnedToCore(taskWeb,      "web",      8192, NULL, 1, &hWeb,      0);

  attachInterrupt(digitalPinToInterrupt(PIN_BTN_TEST),  isrButtonTest,  FALLING);
  attachInterrupt(digitalPinToInterrupt(PIN_BTN_MOTOR), isrButtonMotor, FALLING);
}

void loop() { vTaskDelete(NULL); }   // everything runs in tasks; free the loop task's memory
