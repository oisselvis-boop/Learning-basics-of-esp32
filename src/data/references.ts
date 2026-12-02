import type { Lang } from '@/i18n/ui';

export type RefLevel = 'general' | 'intermediate' | 'specific';
export type RefType = 'article' | 'doc' | 'datasheet' | 'video' | 'book' | 'tutorial' | 'appnote' | 'code';

export interface Reference {
  id: string;
  title: string;
  url: string;
  publisher: string;
  type: RefType;
  level: RefLevel;
  modules: string[];
  note: Record<Lang, string>;
}

/**
 * Every link below was checked when the course was written (December 2026).
 * Ordered inside each module from general knowledge to project-specific material.
 */
export const references: Reference[] = [
  // ---------------- Module 4 — general ----------------
  {
    id: 'sparkfun-dividers', title: 'Voltage Dividers', url: 'https://learn.sparkfun.com/tutorials/voltage-dividers',
    publisher: 'SparkFun Learn', type: 'tutorial', level: 'general', modules: ['m4'],
    note: { en: 'The friendliest introduction to dividers, including how resistive sensors are read with them.', fr: 'L’introduction la plus accessible aux ponts diviseurs, y compris la lecture de capteurs résistifs.' },
  },
  {
    id: 'wiki-divider', title: 'Voltage divider', url: 'https://en.wikipedia.org/wiki/Voltage_divider',
    publisher: 'Wikipedia', type: 'article', level: 'general', modules: ['m4'],
    note: { en: 'Formulas, loading effect and applications.', fr: 'Formules, effet de charge et applications.' },
  },
  {
    id: 'aac-lowpass', title: 'What Is a Low Pass Filter? A Tutorial on the Basics of Passive RC Filters',
    url: 'https://www.allaboutcircuits.com/technical-articles/low-pass-filter-tutorial-basics-passive-rc-filter/',
    publisher: 'All About Circuits', type: 'article', level: 'general', modules: ['m4'],
    note: { en: 'Cut-off frequency, Bode plot and intuition for the RC low-pass filter.', fr: 'Fréquence de coupure, diagramme de Bode et intuition du filtre RC passe-bas.' },
  },
  {
    id: 'circuitlab-noninv', title: 'Op-Amp Non-Inverting Amplifier', url: 'https://www.circuitlab.com/textbook/op-amp-non-inverting-amplifier/',
    publisher: 'CircuitLab textbook', type: 'tutorial', level: 'general', modules: ['m4'],
    note: { en: 'Interactive simulations of the non-inverting gain stage.', fr: 'Simulations interactives de l’étage amplificateur non inverseur.' },
  },
  {
    id: 'yt-microchip-adc', title: 'ABCs of ADCs — What is an Analog to Digital Converter?', url: 'https://www.youtube.com/watch?v=FvAHQ4epN8Q',
    publisher: 'Microchip Technology (video)', type: 'video', level: 'general', modules: ['m4'],
    note: { en: 'Short video on what an ADC does and the main architectures.', fr: 'Courte vidéo sur le rôle d’un CAN et ses principales architectures.' },
  },
  {
    id: 'ti-sar-video', title: 'Choosing the Best ADC Architecture, Part 2 — The SAR ADC', url: 'https://www.ti.com/video/4724891443001',
    publisher: 'Texas Instruments (video)', type: 'video', level: 'general', modules: ['m4'],
    note: { en: 'How a successive-approximation ADC samples and converts — the architecture inside the ESP32.', fr: 'Fonctionnement d’un CAN à approximations successives — l’architecture de l’ESP32.' },
  },
  // ---------------- Module 4 — intermediate ----------------
  {
    id: 'adi-mt002', title: 'MT-002: What the Nyquist Criterion Means to Your Sampled Data System Design',
    url: 'https://wcm-cce.cldnet.analog.com/media/en/training-seminars/tutorials/mt-002.pdf',
    publisher: 'Analog Devices (Walt Kester)', type: 'appnote', level: 'intermediate', modules: ['m4'],
    note: { en: 'The classic tutorial on sampling, aliasing and anti-aliasing filters.', fr: 'Le tutoriel de référence sur l’échantillonnage, le repliement et les filtres anti-repliement.' },
  },
  {
    id: 'ti-cookbook', title: "Analog Engineer's Circuit Cookbooks (amplifiers & data converters)", url: 'https://www.ti.com/circuitcookbooks',
    publisher: 'Texas Instruments', type: 'book', level: 'intermediate', modules: ['m4'],
    note: { en: 'Free e-books: 60+ amplifier and 40+ data-converter sub-circuits with step-by-step design formulas.', fr: 'Livres gratuits : plus de 60 circuits amplificateurs et 40 circuits de conversion, avec formules de conception pas à pas.' },
  },
  {
    id: 'yt-applied-science-opamp', title: 'Tutorial: Op-amp circuit for force sensor signal conditioning', url: 'https://www.youtube.com/watch?v=VtxFtzWlTgg',
    publisher: 'Applied Science (video)', type: 'video', level: 'intermediate', modules: ['m4'],
    note: { en: 'A complete resistive-sensor front-end designed and explained on the bench.', fr: 'Un étage d’entrée complet pour capteur résistif, conçu et expliqué sur l’établi.' },
  },
  {
    id: 'wiki-steinhart', title: 'Steinhart–Hart equation', url: 'https://en.wikipedia.org/wiki/Steinhart%E2%80%93Hart_equation',
    publisher: 'Wikipedia', type: 'article', level: 'intermediate', modules: ['m4'],
    note: { en: 'The standard model for thermistor linearisation (worked example in lesson 4.5).', fr: 'Le modèle standard de linéarisation des thermistances (exemple en leçon 4.5).' },
  },
  {
    id: 'ti-420', title: 'Let the Loop Current Flow, but Only 4 mA to 20 mA', url: 'https://www.ti.com/lit/pdf/sszta14',
    publisher: 'Texas Instruments', type: 'article', level: 'intermediate', modules: ['m4'],
    note: { en: 'Why industry transmits sensor values as a 4–20 mA current, and how the receiver measures it.', fr: 'Pourquoi l’industrie transmet les mesures en courant 4–20 mA, et comment le récepteur le mesure.' },
  },
  {
    id: 'acs712', title: 'ACS712 datasheet — Hall-effect linear current sensor', url: 'https://www.allegromicro.com/-/media/files/datasheets/acs712-datasheet.ashx',
    publisher: 'Allegro MicroSystems', type: 'datasheet', level: 'intermediate', modules: ['m4'],
    note: { en: 'Ratiometric 5 V output current sensor used in many maker modules (marked “not for new design”).', fr: 'Capteur de courant à sortie ratiométrique 5 V, très répandu en modules (marqué « not for new design »).' },
  },
  // ---------------- Module 4 — ESP32 & project-specific ----------------
  {
    id: 'idf-adc-v44', title: 'ESP-IDF v4.4 — ADC (recommended input range per attenuation)',
    url: 'https://docs.espressif.com/projects/esp-idf/en/v4.4/esp32s2/api-reference/peripherals/adc.html',
    publisher: 'Espressif', type: 'doc', level: 'specific', modules: ['m4'],
    note: { en: 'Contains the table giving the ESP32 suggested range of 150–2450 mV at 11 dB attenuation.', fr: 'Contient le tableau donnant pour l’ESP32 la plage conseillée de 150 à 2450 mV à 11 dB.' },
  },
  {
    id: 'idf-adc-stable', title: 'ESP-IDF — Analog to Digital Converter (current docs)',
    url: 'https://docs.espressif.com/projects/esp-idf/en/stable/api-reference/peripherals/adc/index.html',
    publisher: 'Espressif', type: 'doc', level: 'specific', modules: ['m4'],
    note: { en: 'Current oneshot / continuous drivers and calibration schemes.', fr: 'Pilotes oneshot / continu actuels et schémas de calibration.' },
  },
  {
    id: 'esp-adc-blog', title: 'ADC performance of Espressif SoCs and calibration techniques', url: 'https://developer.espressif.com/blog/2025/08/adc-performance/',
    publisher: 'Espressif Developer Portal', type: 'article', level: 'specific', modules: ['m4'],
    note: { en: 'Measured error curves for ESP32, S2, S3… and how software calibration improves them.', fr: 'Courbes d’erreur mesurées pour ESP32, S2, S3… et apport de la calibration logicielle.' },
  },
  {
    id: 'esp-hdg', title: 'ESP32 Hardware Design Guidelines', url: 'https://docs.espressif.com/projects/esp-hardware-design-guidelines/en/latest/esp32/index.html',
    publisher: 'Espressif', type: 'doc', level: 'specific', modules: ['m4'],
    note: { en: 'Official schematic checklist, including the ADC section.', fr: 'Liste de contrôle officielle des schémas, dont la section ADC.' },
  },
  {
    id: 'rnt-adc', title: 'ESP32 ADC – Read Analog Values with Arduino IDE', url: 'https://randomnerdtutorials.com/esp32-adc-analog-read-arduino-ide/',
    publisher: 'Random Nerd Tutorials', type: 'tutorial', level: 'specific', modules: ['m4'],
    note: { en: 'Step-by-step first reading with a potentiometer on GPIO 34 (with video).', fr: 'Première lecture pas à pas avec un potentiomètre sur GPIO 34 (avec vidéo).' },
  },
  {
    id: 'dbe-adc', title: 'ESP32 ADC Tutorial: analogRead() and analogReadMilliVolts() (core 3.x)', url: 'https://deepbluembedded.com/esp32-adc-tutorial-read-analog-voltage-arduino/',
    publisher: 'DeepBlueEmbedded', type: 'tutorial', level: 'specific', modules: ['m4'],
    note: { en: 'Covers the Arduino-ESP32 3.x API changes and the usable input range.', fr: 'Couvre les changements d’API d’Arduino-ESP32 3.x et la plage d’entrée utilisable.' },
  },
  {
    id: 'rnt-idf-adc', title: 'ESP-IDF: ESP32 GPIO – Read Analog Input (oneshot mode)', url: 'https://randomnerdtutorials.com/esp-idf-esp32-gpio-analog-adc/',
    publisher: 'Random Nerd Tutorials', type: 'tutorial', level: 'specific', modules: ['m4'],
    note: { en: 'The same measurement written with the native ESP-IDF adc_oneshot driver.', fr: 'La même mesure écrite avec le pilote natif adc_oneshot d’ESP-IDF.' },
  },
  {
    id: 'mq3-hanwei', title: 'MQ-3 Gas Sensor — Technical Data (Hanwei)', url: 'https://cdn.sparkfun.com/assets/6/a/1/7/b/MQ-3.pdf',
    publisher: 'Hanwei Electronics (hosted by SparkFun)', type: 'datasheet', level: 'specific', modules: ['m4'],
    note: { en: 'Sensitivity curve Rs/R0, temperature/humidity dependence, R0 definition at 0.4 mg/L.', fr: 'Courbe de sensibilité Rs/R0, dépendance en température/humidité, définition de R0 à 0,4 mg/L.' },
  },
  {
    id: 'mq3-winsen', title: 'MQ-3 Alcohol Gas Sensor Manual v1.3 (Winsen)', url: 'https://www.mouser.com/datasheet/2/813/MQ_3_ver1_3___Manual-2490194.pdf',
    publisher: 'Zhengzhou Winsen (hosted by Mouser)', type: 'datasheet', level: 'specific', modules: ['m4'],
    note: { en: 'Alternative manufacturer manual with test circuit and conditions.', fr: 'Manuel d’un autre fabricant avec circuit et conditions de test.' },
  },
  {
    id: 'pololu-mq3', title: 'Alcohol Gas Sensor MQ-3 — product notes', url: 'https://www.pololu.com/product/1634',
    publisher: 'Pololu', type: 'doc', level: 'specific', modules: ['m4'],
    note: { en: 'Practical notes: < 150 mA heater current at 5 V, suggested 200 kΩ starting load resistor, a known datasheet pinout error.', fr: 'Notes pratiques : chauffage < 150 mA sous 5 V, résistance de charge de départ conseillée de 200 kΩ, une erreur connue de brochage dans la fiche.' },
  },

  // ---------------- Module 7 — general ----------------
  {
    id: 'wiki-rtos', title: 'Real-time operating system', url: 'https://en.wikipedia.org/wiki/Real-time_operating_system',
    publisher: 'Wikipedia', type: 'article', level: 'general', modules: ['m7'],
    note: { en: 'Definitions: hard vs soft real time, scheduling, inter-task communication.', fr: 'Définitions : temps réel strict ou souple, ordonnancement, communication entre tâches.' },
  },
  {
    id: 'dk-rtos-series', title: 'Introduction to RTOS — 12-part video series (ESP32 + Arduino)',
    url: 'https://www.youtube.com/watch?v=F321087yYy4&list=PLEBQazB0HUyQ4hAPU1cJED6t3DU0h34bz',
    publisher: 'DigiKey · Shawn Hymel (video)', type: 'video', level: 'general', modules: ['m7'],
    note: { en: 'The best free video course on FreeRTOS using exactly our hardware; each part ends with a challenge.', fr: 'La meilleure série vidéo gratuite sur FreeRTOS avec exactement notre matériel ; chaque partie se termine par un défi.' },
  },
  {
    id: 'dk-what-is-rtos', title: 'What is a Real-Time Operating System (RTOS)?',
    url: 'https://www.digikey.com/es/maker/projects/what-is-a-realtime-operating-system-rtos/28d8087f53844decafa5000d89608016',
    publisher: 'DigiKey Maker.io', type: 'article', level: 'general', modules: ['m7'],
    note: { en: 'Written companion to part 1: super-loop versus RTOS.', fr: 'Version écrite de la partie 1 : super-boucle contre RTOS.' },
  },
  // ---------------- Module 7 — intermediate ----------------
  {
    id: 'freertos-book', title: 'Mastering the FreeRTOS Real Time Kernel — A Hands-On Tutorial Guide (PDF)',
    url: 'https://en.freertos.org/Documentation/Mastering-the-FreeRTOS-Real-Time-Kernel.v1.0.pdf',
    publisher: 'FreeRTOS (Richard Barry & team)', type: 'book', level: 'intermediate', modules: ['m7'],
    note: { en: 'The official free book: tasks, queues, interrupts, mutexes, event groups, notifications.', fr: 'Le livre officiel gratuit : tâches, files, interruptions, mutex, groupes d’événements, notifications.' },
  },
  {
    id: 'freertos-book-gh', title: 'FreeRTOS Kernel Book — online table of contents', url: 'https://www.github.com/FreeRTOS/FreeRTOS-Kernel-Book/blob/main/toc.md',
    publisher: 'FreeRTOS on GitHub', type: 'book', level: 'intermediate', modules: ['m7'],
    note: { en: 'The same book, readable chapter by chapter in the browser.', fr: 'Le même livre, lisible chapitre par chapitre dans le navigateur.' },
  },
  {
    id: 'aws-intertask', title: 'FreeRTOS — Intertask coordination', url: 'https://docs.aws.amazon.com/freertos/latest/userguide/inter-task-coordination.html',
    publisher: 'AWS FreeRTOS User Guide', type: 'doc', level: 'intermediate', modules: ['m7'],
    note: { en: 'Concise reference of queues, semaphores, mutexes, notifications, stream and message buffers.', fr: 'Référence concise des files, sémaphores, mutex, notifications, stream et message buffers.' },
  },
  {
    id: 'wisc-queues', title: 'FreeRTOS Queue Implementation (ECE 353)', url: 'https://ece353.engr.wisc.edu/freertos/queues/',
    publisher: 'University of Wisconsin–Madison', type: 'tutorial', level: 'intermediate', modules: ['m7'],
    note: { en: 'University course notes on queue-by-copy and queues versus global variables.', fr: 'Notes de cours universitaires : copie dans la file et files contre variables globales.' },
  },
  {
    id: 'hymel-code', title: 'introduction-to-rtos — code for every part of the series', url: 'https://github.com/ShawnHymel/introduction-to-rtos',
    publisher: 'GitHub · Shawn Hymel', type: 'code', level: 'intermediate', modules: ['m7'],
    note: { en: 'Demos, challenges and solutions that run on an ESP32 with the Arduino IDE.', fr: 'Démos, défis et solutions qui tournent sur ESP32 avec l’IDE Arduino.' },
  },
  // ---------------- Module 7 — ESP32-specific ----------------
  {
    id: 'idf-smp', title: 'ESP-IDF FreeRTOS SMP changes (dual-core, xTaskCreatePinnedToCore, stack in bytes)',
    url: 'https://docs.espressif.com/projects/esp-idf/zh-cn/stable/api-guides/freertos-smp.html',
    publisher: 'Espressif', type: 'doc', level: 'specific', modules: ['m7'],
    note: { en: 'What changes on two cores; confirms that ESP-IDF stack sizes are given in bytes, not words.', fr: 'Ce qui change sur deux cœurs ; confirme que la pile est donnée en octets et non en mots.' },
  },
  {
    id: 'idf-freertos', title: 'ESP-IDF — FreeRTOS Overview', url: 'https://docs.espressif.com/projects/esp-idf/en/v5.3.6/esp32s2/api-reference/system/freertos.html',
    publisher: 'Espressif', type: 'doc', level: 'specific', modules: ['m7'],
    note: { en: 'How FreeRTOS is integrated in ESP-IDF: app_main, background tasks, menuconfig options.', fr: 'Intégration de FreeRTOS dans ESP-IDF : app_main, tâches de fond, options menuconfig.' },
  },
];

export function refsById(ids: string[]) {
  return ids.map((id) => {
    const r = references.find((x) => x.id === id);
    if (!r) throw new Error(`Unknown reference id: ${id}`);
    return r;
  });
}

export const levelOrder: RefLevel[] = ['general', 'intermediate', 'specific'];
