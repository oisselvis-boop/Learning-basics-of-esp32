import type { Lang } from '@/i18n/ui';

type L = Record<Lang, string>;
type LL = Record<Lang, string[]>;

export interface ModuleInfo {
  slug: string;            // url segment, e.g. "m4"
  number: number;
  status: 'available' | 'soon';
  icon: string;            // short glyph used on cards
  title: L;
  description: L;
  objectives: LL;
  outline?: LL;            // for modules not yet published
  hasQuiz?: boolean;
}

export const modules: ModuleInfo[] = [
  {
    slug: 'm1', number: 1, status: 'soon', icon: 'Ω',
    title: { en: 'Electronics fundamentals for embedded systems', fr: "Électronique de base pour l'embarqué" },
    description: {
      en: '3.3 V logic levels, current limits, dividers, pull-ups, transistors as switches, grounding and decoupling.',
      fr: 'Niveaux logiques 3,3 V, limites de courant, ponts diviseurs, pull-up, transistors en commutation, masse et découplage.',
    },
    objectives: { en: [], fr: [] },
    outline: {
      en: ['Logic levels and safe interfacing', 'Ohm’s law applied to LEDs and loads', 'Pull-up / pull-down', 'Transistors and flyback diodes', 'Common ground, decoupling, power budget'],
      fr: ['Niveaux logiques et interfaçage sûr', 'La loi d’Ohm appliquée aux LED et aux charges', 'Pull-up / pull-down', 'Transistors et diodes de roue libre', 'Masse commune, découplage, bilan de puissance'],
    },
  },
  {
    slug: 'm2', number: 2, status: 'soon', icon: '⌁',
    title: { en: 'Inside the ESP32 and its toolchains', fr: "L'ESP32 de l'intérieur et ses chaînes d'outils" },
    description: {
      en: 'Cores, memories, peripherals, forbidden pins, the boot sequence and the Arduino / PlatformIO / ESP-IDF toolchains.',
      fr: 'Cœurs, mémoires, périphériques, broches interdites, séquence de démarrage et chaînes Arduino / PlatformIO / ESP-IDF.',
    },
    objectives: { en: [], fr: [] },
    outline: {
      en: ['Block diagram of the ESP32', 'Pins to avoid and strapping pins', 'From reset to setup()', 'Choosing a toolchain'],
      fr: ["Schéma bloc de l'ESP32", 'Broches à éviter et broches de démarrage', 'Du reset à setup()', "Choisir sa chaîne d'outils"],
    },
  },
  {
    slug: 'm3', number: 3, status: 'soon', icon: '⇵',
    title: { en: 'GPIO, registers and interrupts', fr: 'GPIO, registres et interruptions' },
    description: {
      en: 'From digitalWrite() to the registers underneath; polling versus interrupts; debouncing; ISR rules.',
      fr: 'De digitalWrite() aux registres sous-jacents ; scrutation contre interruptions ; anti-rebond ; règles des ISR.',
    },
    objectives: { en: [], fr: [] },
    outline: {
      en: ['Memory-mapped registers', 'Polling vs interrupts', 'Contact bounce', 'ISR rules: IRAM_ATTR, volatile'],
      fr: ['Registres mappés en mémoire', 'Scrutation contre interruptions', 'Rebonds des contacts', 'Règles des ISR : IRAM_ATTR, volatile'],
    },
  },
  {
    slug: 'm4', number: 4, status: 'available', icon: '∿', hasQuiz: true,
    title: { en: 'Sensor conditioning and sizing', fr: 'Conditionnement et dimensionnement des capteurs' },
    description: {
      en: 'Turn a physical quantity into a trustworthy number: the measurement chain, analog conditioning, the ESP32 ADC, a step-by-step sizing method, filtering and calibration — applied to the MQ-3 alcohol sensor and to other sensors.',
      fr: 'Transformer une grandeur physique en un nombre fiable : chaîne de mesure, conditionnement analogique, CAN de l’ESP32, méthode de dimensionnement pas à pas, filtrage et calibration — appliqués au capteur d’alcool MQ-3 et à d’autres capteurs.',
    },
    objectives: {
      en: [
        'Describe any measurement chain, from transducer to decision',
        'Extract the numbers that matter from a sensor datasheet',
        'Design dividers, buffers, gain stages and anti-aliasing filters with justified values',
        'Use the ESP32 ADC within its accurate range',
        'Apply a 9-step sizing method to the MQ-3, an NTC thermistor, a 4–20 mA transmitter and a Hall current sensor',
        'Filter, linearise and calibrate measurements in firmware',
      ],
      fr: [
        'Décrire n’importe quelle chaîne de mesure, du transducteur à la décision',
        'Extraire d’une fiche technique les chiffres qui comptent',
        'Concevoir ponts diviseurs, suiveurs, étages de gain et filtres anti-repliement avec des valeurs justifiées',
        'Utiliser le CAN de l’ESP32 dans sa plage précise',
        'Appliquer une méthode de dimensionnement en 9 étapes au MQ-3, à une CTN, à un transmetteur 4–20 mA et à un capteur de courant à effet Hall',
        'Filtrer, linéariser et calibrer les mesures dans le firmware',
      ],
    },
  },
  {
    slug: 'm5', number: 5, status: 'soon', icon: '⏻',
    title: { en: 'Actuators, PWM and power electronics', fr: 'Actionneurs, PWM et électronique de puissance' },
    description: {
      en: 'PWM with LEDC and MCPWM, H-bridges, active braking, flyback diodes, separate supplies and soft-start.',
      fr: 'PWM avec LEDC et MCPWM, ponts en H, freinage actif, diodes de roue libre, alimentations séparées et démarrage progressif.',
    },
    objectives: { en: [], fr: [] },
    outline: {
      en: ['Duty cycle, frequency, resolution', 'H-bridge truth table and braking', 'Driving relays, servos and MOSFETs', 'Power integrity'],
      fr: ['Rapport cyclique, fréquence, résolution', 'Table de vérité du pont en H et freinage', 'Commander relais, servos et MOSFET', 'Intégrité de l’alimentation'],
    },
  },
  {
    slug: 'm6', number: 6, status: 'soon', icon: '⟳',
    title: { en: 'Firmware without an OS: super-loop and state machines', fr: 'Firmware sans OS : super-boucle et machines à états' },
    description: {
      en: 'Non-blocking timing, finite state machines specified as transition tables, and the limits that lead to an RTOS.',
      fr: 'Temporisation non bloquante, machines à états finis spécifiées par table de transitions, et limites qui mènent au RTOS.',
    },
    objectives: { en: [], fr: [] },
    outline: {
      en: ['Why delay() hurts', 'millis() arithmetic and rollover', 'Transition tables', 'Structuring a super-loop'],
      fr: ['Pourquoi delay() pose problème', 'Arithmétique de millis() et débordement', 'Tables de transitions', 'Structurer une super-boucle'],
    },
  },
  {
    slug: 'm7', number: 7, status: 'available', icon: '⧗', hasQuiz: true,
    title: { en: 'FreeRTOS on the ESP32', fr: 'FreeRTOS sur l’ESP32' },
    description: {
      en: 'Real-time concepts, tasks and the scheduler, periodic timing, queues, semaphores, mutexes, notifications and event groups, interrupts, pitfalls and debugging — then the breathalyzer rebuilt as five cooperating tasks.',
      fr: 'Notions de temps réel, tâches et ordonnanceur, temporisation périodique, files, sémaphores, mutex, notifications et groupes d’événements, interruptions, pièges et débogage — puis l’éthylotest reconstruit en cinq tâches coopérantes.',
    },
    objectives: {
      en: [
        'Explain what “real-time” means and when an RTOS is worth it',
        'Create, prioritise and pin tasks on the dual-core ESP32',
        'Run periodic work with drift-free timing',
        'Choose the right primitive: queue, semaphore, mutex, notification or event group',
        'Hand work from an interrupt to a task safely',
        'Size stacks, avoid starvation, deadlock and priority inversion',
        'Design a multi-task architecture for a real product',
      ],
      fr: [
        'Expliquer ce que signifie « temps réel » et quand un RTOS se justifie',
        'Créer, prioriser et épingler des tâches sur l’ESP32 double cœur',
        'Exécuter un travail périodique sans dérive',
        'Choisir la bonne primitive : file, sémaphore, mutex, notification ou groupe d’événements',
        'Transmettre un travail d’une interruption à une tâche en toute sécurité',
        'Dimensionner les piles, éviter famine, interblocage et inversion de priorité',
        'Concevoir l’architecture multitâche d’un vrai produit',
      ],
    },
  },
  {
    slug: 'm8', number: 8, status: 'soon', icon: '⇄',
    title: { en: 'Communication: buses and wireless links', fr: 'Communication : bus et liaisons sans fil' },
    description: {
      en: 'UART, I²C, SPI, 1-Wire; Wi-Fi AP/STA, HTTP/REST, WebSocket, BLE GATT, MQTT, ESP-NOW.',
      fr: 'UART, I²C, SPI, 1-Wire ; Wi-Fi AP/STA, HTTP/REST, WebSocket, BLE GATT, MQTT, ESP-NOW.',
    },
    objectives: { en: [], fr: [] },
    outline: {
      en: ['On-board buses', 'Wireless options compared', 'Application protocols', 'Minimum security'],
      fr: ['Bus sur la carte', 'Comparatif des liaisons sans fil', 'Protocoles applicatifs', 'Sécurité minimale'],
    },
  },
  {
    slug: 'm9', number: 9, status: 'soon', icon: '✓',
    title: { en: 'Reliability, power and industrialisation', fr: 'Fiabilité, énergie et industrialisation' },
    description: {
      en: 'Fail-safe design, watchdogs, brown-out, NVS, logging, OTA, energy budgets, testing, PCB and standards.',
      fr: 'Conception sûre, chiens de garde, brown-out, NVS, journalisation, OTA, bilans d’énergie, tests, PCB et normes.',
    },
    objectives: { en: [], fr: [] },
    outline: {
      en: ['Safe states', 'Recovery mechanisms', 'Energy budget', 'From prototype to product'],
      fr: ['États sûrs', 'Mécanismes de récupération', "Bilan d'énergie", 'Du prototype au produit'],
    },
  },
  {
    slug: 'm10', number: 10, status: 'soon', icon: '⚙',
    title: { en: 'ESP-IDF and bigger projects', fr: 'ESP-IDF et projets plus ambitieux' },
    description: {
      en: 'Leaving the Arduino layer: app_main, drivers, menuconfig, components — and a roadmap of increasingly ambitious projects.',
      fr: 'Quitter la couche Arduino : app_main, pilotes, menuconfig, composants — et une feuille de route de projets de plus en plus ambitieux.',
    },
    objectives: { en: [], fr: [] },
    outline: {
      en: ['Arduino → ESP-IDF mapping', 'Project structure and build', 'Project roadmap: MQTT station, PID, energy meter, Modbus gateway'],
      fr: ['Correspondance Arduino → ESP-IDF', 'Structure de projet et compilation', 'Feuille de route : station MQTT, PID, compteur d’énergie, passerelle Modbus'],
    },
  },
];

export const learnPoints: LL = {
  en: [
    'Read a sensor datasheet and turn it into a circuit with justified component values',
    'Design the analog front-end of a measurement: scaling, buffering, filtering, protection',
    'Get reliable numbers out of the ESP32 ADC with filtering and calibration',
    'Structure firmware as cooperating FreeRTOS tasks with safe communication',
    'Avoid the classic embedded bugs: races, starvation, deadlock, stack overflow',
    'Carry a complete case study — a connected breathalyzer — from sensor to architecture',
  ],
  fr: [
    'Lire une fiche technique de capteur et en tirer un circuit aux valeurs justifiées',
    "Concevoir l'étage analogique d'une mesure : mise à l'échelle, suiveur, filtrage, protection",
    "Obtenir des valeurs fiables du CAN de l'ESP32 grâce au filtrage et à la calibration",
    'Structurer un firmware en tâches FreeRTOS coopérantes qui communiquent sans risque',
    "Éviter les bogues classiques de l'embarqué : courses, famine, interblocage, débordement de pile",
    'Mener une étude de cas complète — un éthylotest connecté — du capteur à l’architecture',
  ],
};

export function getModule(slug: string) {
  return modules.find((m) => m.slug === slug);
}
