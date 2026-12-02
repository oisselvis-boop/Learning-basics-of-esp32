/*
  ============================================================================
   ÉTHYLOTEST CONNECTÉ À UN SMARTPHONE
   avec système d'alarme et action sur une roue de véhicule
  ============================================================================
   Carte      : ESP32 DevKit V1 (core Arduino-ESP32 2.x ou 3.x)
   Capteur    : MQ-3 (alcool) – sortie analogique AO via pont diviseur
   Actionneur : moteur DC + roue, piloté par un driver L298N
   Alarme     : buzzer actif + LED rouge (+ alarme sonore/vibration sur le téléphone)
   Smartphone : l'ESP32 crée son propre réseau Wi-Fi et sert une application
                web (aucune installation, Android et iPhone) -> http://192.168.4.1

   Principe (interlock / anti-démarrage) :
     - Au repos, la roue est VERROUILLÉE (freinage actif du moteur).
     - Le conducteur souffle 5 s (bouton "Souffler" ou bouton de l'appli).
     - Taux < seuil  -> démarrage AUTORISÉ pendant 10 min.
     - Taux >= seuil -> ALARME (buzzer, LED, téléphone), roue bloquée,
                        nouvel essai impossible pendant 60 s.
     - Test pendant le roulage positif -> ARRÊT PROGRESSIF de la roue
       (on ne bloque jamais une roue brutalement en mouvement).

   Aucune bibliothèque externe : uniquement celles fournies avec le core ESP32.
   ⚠ Prototype pédagogique : ce n'est PAS un éthylomètre homologué.
  ============================================================================
*/

#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <Preferences.h>
#include <math.h>
#include "page_web.h"

// ----------------------------------------------------------------------------
//  BROCHAGE
// ----------------------------------------------------------------------------
const int PIN_MQ3        = 34;  // AO du MQ-3 via pont diviseur 47k/47k + 1 µF (ADC1)
const int PIN_BUZZER     = 23;  // buzzer actif (module, actif à l'état HAUT)
const int PIN_LED_VERTE  = 18;  // + résistance 220 Ω
const int PIN_LED_ROUGE  = 19;  // + résistance 220 Ω
const int PIN_BTN_TEST   = 4;   // bouton "Souffler"    -> GND (pull-up interne)
const int PIN_BTN_MOTEUR = 13;  // bouton "Démarrage"   -> GND (pull-up interne)
const int PIN_ENA        = 25;  // L298N ENA (PWM vitesse) – retirer le cavalier ENA
const int PIN_IN1        = 26;  // L298N IN1
const int PIN_IN2        = 27;  // L298N IN2

// ----------------------------------------------------------------------------
//  RÉGLAGES
// ----------------------------------------------------------------------------
const char*    AP_SSID               = "ETHYLO-CONNECT";
const char*    AP_PASS               = "ethylo2026";      // 8 caractères minimum
const char*    NOM_MDNS              = "ethylo";          // http://ethylo.local

const float    SEUIL_MG_L            = 0.25f;  // mg/L d'air expiré (≈ 0,5 g/L de sang) – à adapter
const float    FACTEUR_AIR_SANG      = 2.0f;   // g/L sang ≈ mg/L air × 2 (convention 2000:1)

const uint32_t DUREE_PRECHAUFFE_MS   = 60UL * 1000;       // chauffe capteur (démo)
const uint32_t DUREE_SOUFFLE_MS      = 5000;              // durée du souffle
const uint32_t DUREE_BLOCAGE_MS      = 60UL * 1000;       // verrouillage après test positif
const uint32_t DUREE_AUTORISATION_MS = 10UL * 60 * 1000;  // validité d'un test négatif

// Capteur MQ-3 (fiche technique) : R0 = Rs à 0,4 mg/L ; en air propre Rs/R0 ≈ 60
const float    RS_R0_AIR_PROPRE      = 60.0f;
const float    COURBE_A              = 0.4091f;  // mg/L = A × (Rs/R0)^B
const float    COURBE_B              = -1.497f;
const float    VCC_CAPTEUR           = 5.0f;     // alimentation du MQ-3
const float    FACTEUR_PONT          = 2.0f;     // (R1+R2)/R2 : pont 47k/47k (ou 10k/10k si RL ~ 1k) — voir leçon 4.5

const int      VITESSE_DEFAUT        = 180;      // PWM 0..255
const int      PAS_ACCEL             = 4;        // rampe d'accélération (toutes les 20 ms)
const int      PAS_DECEL             = 3;        // rampe d'arrêt progressif

// ----------------------------------------------------------------------------
//  ÉTATS DU SYSTÈME
// ----------------------------------------------------------------------------
enum Etat { PRECHAUFFE, PRET, MESURE, AUTORISE, ALARME };

const char* nomEtat(Etat e) {
  switch (e) {
    case PRECHAUFFE: return "PRECHAUFFE";
    case PRET:       return "PRET";
    case MESURE:     return "MESURE";
    case AUTORISE:   return "AUTORISE";
    case ALARME:     return "ALARME";
  }
  return "?";
}

struct Resultat { uint32_t instant_s; float mgL; bool positif; };
const int TAILLE_HISTO = 10;
Resultat historique[TAILLE_HISTO];
int nbHisto = 0;

WebServer   serveur(80);
Preferences memoire;

Etat     etat            = PRECHAUFFE;
uint32_t debutEtat       = 0;
float    r0              = -1;     // résistance de référence (unités de RL)
float    mgL             = 0;      // mesure filtrée en continu
float    tensionCapteur  = 0;
float    picMgL          = 0;      // maximum pendant le souffle
float    dernierResultat = -1;
bool     dernierPositif  = false;
bool     moteurDemande   = false;
int      vitesseConsigne = VITESSE_DEFAUT;
int      vitesseActuelle = 0;
uint32_t finBip          = 0;
uint32_t nbTestsPositifs = 0;

// ----------------------------------------------------------------------------
//  CAPTEUR MQ-3
// ----------------------------------------------------------------------------
float lireTension() {                       // tension réelle sur AO (V)
  uint32_t somme = 0;
  for (int i = 0; i < 16; i++) somme += analogReadMilliVolts(PIN_MQ3);
  return (somme / 16.0f) / 1000.0f * FACTEUR_PONT;
}

// Rs exprimée en "unités de RL" : la valeur de RL s'annule dans le rapport Rs/R0
float calculerRs(float v) {
  if (v < 0.02f) v = 0.02f;
  if (v > VCC_CAPTEUR - 0.02f) v = VCC_CAPTEUR - 0.02f;
  return (VCC_CAPTEUR - v) / v;
}

float versMgL(float rs) {
  if (r0 <= 0) return 0;
  float c = COURBE_A * powf(rs / r0, COURBE_B);
  if (c < 0) c = 0;
  if (c > 4.0f) c = 4.0f;                    // plage utile du MQ-3 : ~0,05 à 4 mg/L
  return c;
}

void calibrer() {                            // à faire en AIR PROPRE, capteur chaud
  float somme = 0;
  for (int i = 0; i < 50; i++) { somme += calculerRs(lireTension()); delay(20); }
  r0 = (somme / 50.0f) / RS_R0_AIR_PROPRE;
  memoire.putFloat("r0", r0);
  Serial.printf("[CALIBRATION] R0 = %.4f (unites de RL)\n", r0);
}

void lireCapteur() {                         // toutes les 100 ms, filtre passe-bas
  tensionCapteur = lireTension();
  float instant = versMgL(calculerRs(tensionCapteur));
  mgL = 0.7f * mgL + 0.3f * instant;
}

// ----------------------------------------------------------------------------
//  ROUE (MOTEUR DC + L298N)
// ----------------------------------------------------------------------------
bool demarrageAutorise() { return etat == AUTORISE || (etat == MESURE && vitesseActuelle > 0); }

void gererMoteur() {                         // toutes les 20 ms
  int cible = (moteurDemande && demarrageAutorise()) ? vitesseConsigne : 0;
  if (vitesseActuelle < cible)      vitesseActuelle = min(cible, vitesseActuelle + PAS_ACCEL);
  else if (vitesseActuelle > cible) vitesseActuelle = max(cible, vitesseActuelle - PAS_DECEL);

  if (vitesseActuelle > 0) {                 // marche avant
    digitalWrite(PIN_IN1, HIGH);
    digitalWrite(PIN_IN2, LOW);
    analogWrite(PIN_ENA, vitesseActuelle);
  } else if (!demarrageAutorise()) {         // ROUE VERROUILLÉE : freinage actif
    digitalWrite(PIN_IN1, HIGH);             // IN1 = IN2 + ENA haut -> bornes du moteur
    digitalWrite(PIN_IN2, HIGH);             // court-circuitées : la roue résiste
    analogWrite(PIN_ENA, 255);
  } else {                                   // autorisé mais à l'arrêt : roue libre
    digitalWrite(PIN_IN1, LOW);
    digitalWrite(PIN_IN2, LOW);
    analogWrite(PIN_ENA, 0);
  }
}

bool roueVerrouillee() { return vitesseActuelle == 0 && !demarrageAutorise(); }

// ----------------------------------------------------------------------------
//  SIGNALISATION (LED + BUZZER), non bloquante
// ----------------------------------------------------------------------------
void bip(uint32_t ms) { finBip = millis() + ms; }

void gererSignaux() {
  uint32_t t = millis();
  bool verte = false, rouge = false, buzz = false;
  switch (etat) {
    case PRECHAUFFE: verte = (t / 500) % 2;  rouge = !verte;              break;
    case PRET:       rouge = true;                                         break;
    case MESURE:     verte = (t / 150) % 2;  buzz = (t % 1000) < 40;       break;
    case AUTORISE:   verte = true;                                         break;
    case ALARME:     rouge = (t / 125) % 2;  buzz = (t / 200) % 2;         break;
  }
  if ((int32_t)(finBip - t) > 0) buzz = true;
  digitalWrite(PIN_LED_VERTE, verte);
  digitalWrite(PIN_LED_ROUGE, rouge);
  digitalWrite(PIN_BUZZER,    buzz);
}

// ----------------------------------------------------------------------------
//  BOUTONS (anti-rebond)
// ----------------------------------------------------------------------------
struct Bouton { int pin; bool dernier; uint32_t t; };
Bouton btnTest   = { PIN_BTN_TEST,   HIGH, 0 };
Bouton btnMoteur = { PIN_BTN_MOTEUR, HIGH, 0 };

bool appui(Bouton& b) {
  bool lu = digitalRead(b.pin);
  if (lu != b.dernier && millis() - b.t > 40) {
    b.t = millis();
    b.dernier = lu;
    return lu == LOW;                        // front descendant = appui
  }
  return false;
}

// ----------------------------------------------------------------------------
//  LOGIQUE DE TEST
// ----------------------------------------------------------------------------
void changerEtat(Etat e) {
  etat = e;
  debutEtat = millis();
  Serial.printf("[ETAT] -> %s\n", nomEtat(e));
}

bool lancerTest() {
  if (etat != PRET && etat != AUTORISE) return false;
  picMgL = 0;
  bip(150);
  changerEtat(MESURE);
  return true;
}

void terminerTest() {
  dernierResultat = picMgL;
  dernierPositif  = picMgL >= SEUIL_MG_L;

  // historique circulaire (le plus récent en premier)
  for (int i = TAILLE_HISTO - 1; i > 0; i--) historique[i] = historique[i - 1];
  historique[0] = { millis() / 1000, picMgL, dernierPositif };
  if (nbHisto < TAILLE_HISTO) nbHisto++;

  Serial.printf("[TEST] pic = %.3f mg/L -> %s\n", picMgL, dernierPositif ? "POSITIF" : "negatif");
  if (dernierPositif) {
    nbTestsPositifs++;
    moteurDemande = false;                   // la rampe assure l'arrêt progressif
    changerEtat(ALARME);
  } else {
    bip(400);
    changerEtat(AUTORISE);
  }
}

bool basculerMoteur(bool marche) {
  if (marche && etat != AUTORISE) { bip(80); return false; }   // refus : pas de test valide
  moteurDemande = marche;
  return true;
}

void machineEtats() {
  uint32_t ecoule = millis() - debutEtat;
  switch (etat) {
    case PRECHAUFFE:
      if (ecoule >= DUREE_PRECHAUFFE_MS) {
        if (r0 <= 0) calibrer();             // 1re mise en service : calibration auto
        bip(200);
        changerEtat(PRET);
      }
      break;
    case MESURE:
      if (mgL > picMgL) picMgL = mgL;
      if (ecoule >= DUREE_SOUFFLE_MS) terminerTest();
      break;
    case AUTORISE:                           // expiration : seulement roue arrêtée
      if (ecoule >= DUREE_AUTORISATION_MS && vitesseActuelle == 0) {
        moteurDemande = false;
        changerEtat(PRET);
      }
      break;
    case ALARME:
      if (ecoule >= DUREE_BLOCAGE_MS) changerEtat(PRET);
      break;
    case PRET:
      break;
  }
}

uint32_t secondesRestantes() {
  uint32_t ecoule = millis() - debutEtat, duree = 0;
  switch (etat) {
    case PRECHAUFFE: duree = DUREE_PRECHAUFFE_MS;   break;
    case MESURE:     duree = DUREE_SOUFFLE_MS;      break;
    case AUTORISE:   duree = DUREE_AUTORISATION_MS; break;
    case ALARME:     duree = DUREE_BLOCAGE_MS;      break;
    default:         return 0;
  }
  return ecoule >= duree ? 0 : (duree - ecoule + 999) / 1000;
}

// ----------------------------------------------------------------------------
//  SERVEUR WEB (API JSON pour l'application smartphone)
// ----------------------------------------------------------------------------
void envoyerEtat() {
  String j;
  j.reserve(700);
  j += "{\"etat\":\"";        j += nomEtat(etat);
  j += "\",\"mgL\":";         j += String(mgL, 3);
  j += ",\"gL\":";            j += String(mgL * FACTEUR_AIR_SANG, 2);
  j += ",\"seuil\":";         j += String(SEUIL_MG_L, 3);
  j += ",\"pic\":";           j += String(picMgL, 3);
  j += ",\"tension\":";       j += String(tensionCapteur, 2);
  j += ",\"reste\":";         j += secondesRestantes();
  j += ",\"moteur\":";        j += moteurDemande ? "true" : "false";
  j += ",\"vitesse\":";       j += vitesseActuelle;
  j += ",\"consigne\":";      j += vitesseConsigne;
  j += ",\"verrou\":";        j += roueVerrouillee() ? "true" : "false";
  j += ",\"calibre\":";       j += r0 > 0 ? "true" : "false";
  j += ",\"dernier\":";       j += String(dernierResultat, 3);
  j += ",\"positifs\":";      j += nbTestsPositifs;
  j += ",\"uptime\":";        j += millis() / 1000;
  j += ",\"histo\":[";
  for (int i = 0; i < nbHisto; i++) {
    if (i) j += ",";
    j += "{\"t\":";  j += historique[i].instant_s;
    j += ",\"v\":";  j += String(historique[i].mgL, 3);
    j += ",\"p\":";  j += historique[i].positif ? "true" : "false";
    j += "}";
  }
  j += "]}";
  serveur.sendHeader("Cache-Control", "no-store");
  serveur.send(200, "application/json", j);
}

void repondre(bool ok, const char* msg) {
  String j = String("{\"ok\":") + (ok ? "true" : "false") + ",\"message\":\"" + msg + "\"}";
  serveur.send(ok ? 200 : 409, "application/json", j);
}

void configurerServeur() {
  serveur.on("/", HTTP_GET, []() { serveur.send_P(200, "text/html", PAGE_WEB); });
  serveur.on("/api/etat", HTTP_GET, envoyerEtat);

  serveur.on("/api/test", HTTP_POST, []() {
    bool ok = lancerTest();
    repondre(ok, ok ? "Soufflez pendant 5 secondes" : "Test indisponible pour le moment");
  });

  serveur.on("/api/moteur", HTTP_POST, []() {
    bool marche = serveur.arg("on") == "1";
    bool ok = basculerMoteur(marche);
    repondre(ok, ok ? (marche ? "Moteur demarre" : "Arret progressif")
                    : "Demarrage refuse : test d'alcoolemie requis");
  });

  serveur.on("/api/vitesse", HTTP_POST, []() {
    vitesseConsigne = constrain((int)serveur.arg("v").toInt(), 90, 255);
    repondre(true, "Vitesse reglee");
  });

  serveur.on("/api/calibrer", HTTP_POST, []() {
    if (etat != PRET) { repondre(false, "Calibrer uniquement a l'etat PRET, en air propre"); return; }
    calibrer();
    repondre(true, "Calibration effectuee");
  });

  serveur.onNotFound([]() { serveur.send(404, "text/plain", "Introuvable"); });
  serveur.begin();
}

// ----------------------------------------------------------------------------
//  SETUP / LOOP
// ----------------------------------------------------------------------------
void setup() {
  Serial.begin(115200);
  pinMode(PIN_BUZZER, OUTPUT);
  pinMode(PIN_LED_VERTE, OUTPUT);
  pinMode(PIN_LED_ROUGE, OUTPUT);
  pinMode(PIN_IN1, OUTPUT);
  pinMode(PIN_IN2, OUTPUT);
  pinMode(PIN_ENA, OUTPUT);
  pinMode(PIN_BTN_TEST, INPUT_PULLUP);
  pinMode(PIN_BTN_MOTEUR, INPUT_PULLUP);
  gererMoteur();                             // roue verrouillée dès la mise sous tension

  memoire.begin("ethylo", false);
  r0 = memoire.getFloat("r0", -1);

  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASS);
  if (MDNS.begin(NOM_MDNS)) MDNS.addService("http", "tcp", 80);
  configurerServeur();

  Serial.println();
  Serial.println("=== Ethylotest connecte ===");
  Serial.printf("Wi-Fi : %s / %s  ->  http://%s\n", AP_SSID, AP_PASS, WiFi.softAPIP().toString().c_str());
  Serial.printf("R0 enregistre : %.4f\n", r0);
  changerEtat(PRECHAUFFE);
}

void loop() {
  static uint32_t tCapteur = 0, tMoteur = 0, tLog = 0;
  uint32_t t = millis();

  serveur.handleClient();

  if (t - tCapteur >= 100) { tCapteur = t; lireCapteur(); machineEtats(); }
  if (t - tMoteur  >= 20)  { tMoteur  = t; gererMoteur(); }

  if (appui(btnTest)) {
    if (!lancerTest()) bip(80);
  }
  if (appui(btnMoteur)) basculerMoteur(!moteurDemande);

  gererSignaux();

  if (t - tLog >= 1000) {
    tLog = t;
    Serial.printf("V=%.2f V  Rs/R0=%.2f  %.3f mg/L  etat=%s  pwm=%d\n",
                  tensionCapteur, r0 > 0 ? calculerRs(tensionCapteur) / r0 : 0.0f,
                  mgL, nomEtat(etat), vitesseActuelle);
  }
}
