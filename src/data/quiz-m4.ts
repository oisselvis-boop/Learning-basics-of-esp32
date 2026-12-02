import type { QuizQuestion } from './quizzes';

export const m4Quiz: QuizQuestion[] = [
  {
    q: { en: 'A signal is clipped at 3.3 V before reaching the ADC. What can firmware filtering do about it?', fr: 'Un signal est écrêté à 3,3 V avant d’atteindre le CAN. Que peut y faire un filtrage logiciel ?' },
    options: {
      en: ['Restore it with a median filter', 'Restore it with a higher ADC resolution', 'Nothing: information lost before the ADC cannot be recovered', 'Restore it with an EMA filter of small α'],
      fr: ['Le restaurer avec un filtre médian', 'Le restaurer avec une résolution de CAN plus élevée', 'Rien : l’information perdue avant le CAN est irrécupérable', 'Le restaurer avec un filtre EMA à petit α'],
    },
    answer: 2,
    explain: { en: 'The golden rule of the measurement chain: an error introduced at one link cannot be repaired downstream. Fix the conditioning instead.', fr: 'Règle d’or de la chaîne de mesure : une erreur introduite à un maillon ne se répare pas en aval. Il faut corriger le conditionnement.' },
  },
  {
    q: { en: 'A 12-bit ADC shows a value with four decimals. What does this tell you about accuracy?', fr: 'Un CAN 12 bits affiche une valeur à quatre décimales. Qu’est-ce que cela dit de l’exactitude ?' },
    options: {
      en: ['Accuracy is about 1/4096 of full scale', 'Nothing: that is resolution; accuracy is limited by the sensor, drift and calibration', 'Accuracy equals the quantisation error', 'Accuracy is 4 decimal places'],
      fr: ['L’exactitude vaut environ 1/4096 de la pleine échelle', 'Rien : c’est la résolution ; l’exactitude dépend du capteur, des dérives et de la calibration', 'L’exactitude égale l’erreur de quantification', 'L’exactitude est de 4 décimales'],
    },
    answer: 1,
    explain: { en: 'Resolution is the smallest displayed step. Accuracy is closeness to the true value, dominated here by the MQ-3, temperature and humidity.', fr: 'La résolution est le plus petit pas affiché. L’exactitude est la proximité avec la vraie valeur, dominée ici par le MQ-3, la température et l’humidité.' },
  },
  {
    q: { en: 'Why must every MQ-3 be calibrated individually?', fr: 'Pourquoi chaque MQ-3 doit-il être calibré individuellement ?' },
    options: {
      en: ['Because its heater resistance is 31 Ω ± 3 Ω', 'Because Rs at 0.4 mg/L ranges from 2 to 20 kΩ between parts', 'Because the ESP32 ADC is non-linear', 'Because RL is unknown'],
      fr: ['Parce que sa résistance de chauffe vaut 31 Ω ± 3 Ω', 'Parce que Rs à 0,4 mg/L varie de 2 à 20 kΩ d’une pièce à l’autre', 'Parce que le CAN de l’ESP32 est non linéaire', 'Parce que RL est inconnue'],
    },
    answer: 1,
    explain: { en: 'The datasheet gives a 10× spread of Rs at the reference concentration. Calibrating R0 per sensor removes it.', fr: 'La fiche donne une dispersion d’un facteur 10 de Rs à la concentration de référence. Calibrer R0 pour chaque capteur la supprime.' },
  },
  {
    q: { en: 'With 11 dB attenuation, which input range does ESP-IDF recommend for accurate ESP32 readings?', fr: 'Avec une atténuation de 11 dB, quelle plage d’entrée ESP-IDF conseille-t-il pour des lectures précises sur ESP32 ?' },
    options: { en: ['0 – 3300 mV', '100 – 950 mV', '150 – 2450 mV', '500 – 3100 mV'], fr: ['0 – 3300 mV', '100 – 950 mV', '150 – 2450 mV', '500 – 3100 mV'] },
    answer: 2,
    explain: { en: 'ESP-IDF lists 150–2450 mV at 11 dB for the ESP32. Above, the response becomes non-linear and then saturates.', fr: 'ESP-IDF indique 150–2450 mV à 11 dB pour l’ESP32. Au-delà, la réponse devient non linéaire puis sature.' },
  },
  {
    q: { en: 'Your project uses a Wi-Fi access point. Where must the analog sensor be connected?', fr: 'Votre projet utilise un point d’accès Wi-Fi. Où brancher le capteur analogique ?' },
    options: { en: ['Any ADC2 pin such as GPIO 4', 'An ADC1 pin such as GPIO 34', 'GPIO 6 to 11', 'Any strapping pin'], fr: ['N’importe quelle broche ADC2, comme GPIO 4', 'Une broche ADC1, comme GPIO 34', 'Les GPIO 6 à 11', 'N’importe quelle broche de démarrage'] },
    answer: 1,
    explain: { en: 'ADC2 is used by the Wi-Fi driver and cannot be read while Wi-Fi runs. GPIO 32–39 are on ADC1.', fr: 'L’ADC2 est utilisé par le pilote Wi-Fi et ne peut pas être lu pendant que le Wi-Fi fonctionne. Les GPIO 32–39 sont sur ADC1.' },
  },
  {
    q: { en: 'A sensor has an output resistance of 10 kΩ. Which divider respects the 10× loading rule?', fr: 'Un capteur a une résistance de sortie de 10 kΩ. Quel pont respecte la règle de charge des 10× ?' },
    options: { en: ['1 kΩ + 1 kΩ', '10 kΩ + 10 kΩ', '47 kΩ + 47 kΩ', '2.2 kΩ + 4.7 kΩ'], fr: ['1 kΩ + 1 kΩ', '10 kΩ + 10 kΩ', '47 kΩ + 47 kΩ', '2,2 kΩ + 4,7 kΩ'] },
    answer: 2,
    explain: { en: '47 k + 47 k = 94 kΩ ≥ 10 × 10 kΩ. The others load the sensor heavily and shift its curve.', fr: '47 k + 47 k = 94 kΩ ≥ 10 × 10 kΩ. Les autres chargent fortement le capteur et déplacent sa courbe.' },
  },
  {
    q: { en: 'You sample a slow sensor at 10 Hz. Where should the RC anti-aliasing cut-off frequency be?', fr: 'Vous échantillonnez un capteur lent à 10 Hz. Où placer la coupure du filtre RC anti-repliement ?' },
    options: { en: ['Above 10 kHz, to keep fast edges', 'Exactly at 10 Hz', 'Above the signal bandwidth but below 5 Hz (fs/2)', 'It does not matter if you average in firmware'], fr: ['Au-dessus de 10 kHz, pour garder les fronts rapides', 'Exactement à 10 Hz', 'Au-dessus de la bande du signal mais sous 5 Hz (fs/2)', 'Peu importe si l’on moyenne dans le firmware'] },
    answer: 2,
    explain: { en: 'Noise above fs/2 aliases into the band and cannot be removed afterwards. The filter must pass the signal and stop noise above the Nyquist frequency.', fr: 'Le bruit au-delà de fs/2 se replie dans la bande et ne peut plus être retiré. Le filtre doit laisser passer le signal et couper le bruit au-delà de Nyquist.' },
  },
  {
    q: { en: 'For an NTC thermistor in a divider measuring 20–80 °C, which fixed resistor gives the best linearity around the middle?', fr: 'Pour une CTN dans un pont mesurant 20–80 °C, quelle résistance fixe donne la meilleure linéarité au milieu ?' },
    options: { en: ['The NTC resistance at 25 °C (R25)', 'The NTC resistance at the middle temperature (≈ 50 °C)', 'The largest standard value available', '1 kΩ, to reduce self-heating'], fr: ['La résistance de la CTN à 25 °C (R25)', 'La résistance de la CTN à la température du milieu (≈ 50 °C)', 'La plus grande valeur normalisée disponible', '1 kΩ, pour réduire l’auto-échauffement'] },
    answer: 1,
    explain: { en: 'Matching RF to R(T_mid) puts the steepest, most linear part of the curve at the centre of the range (3.6 kΩ in the example).', fr: 'Choisir RF = R(T_milieu) place la partie la plus raide et la plus linéaire de la courbe au centre de l’étendue (3,6 kΩ dans l’exemple).' },
  },
  {
    q: { en: 'A 4–20 mA loop uses a 120 Ω shunt. What voltage indicates a broken wire?', fr: 'Une boucle 4–20 mA utilise un shunt de 120 Ω. Quelle tension indique un fil coupé ?' },
    options: { en: ['About 0 V (well below the 0.48 V of 4 mA)', '0.48 V', '1.44 V', '2.40 V'], fr: ['Environ 0 V (bien sous les 0,48 V de 4 mA)', '0,48 V', '1,44 V', '2,40 V'] },
    answer: 0,
    explain: { en: 'A live zero (4 mA → 0.48 V) makes a broken loop (0 mA → ~0 V) clearly distinguishable from a zero measurement.', fr: 'Le zéro décalé (4 mA → 0,48 V) rend une boucle coupée (0 mA → ~0 V) nettement distincte d’une mesure nulle.' },
  },
  {
    q: { en: 'The MQ-3 curve is a straight line on log–log axes. Which model does that imply?', fr: 'La courbe du MQ-3 est une droite sur des axes log–log. Quel modèle cela implique-t-il ?' },
    options: { en: ['C = A + B·(Rs/R0)', 'C = A·(Rs/R0)^B', 'C = A·exp(B·Rs/R0)', 'C = A / (Rs/R0) + B'], fr: ['C = A + B·(Rs/R0)', 'C = A·(Rs/R0)^B', 'C = A·exp(B·Rs/R0)', 'C = A / (Rs/R0) + B'] },
    answer: 1,
    explain: { en: 'log C = log A + B·log(Rs/R0) is a power law. A and B are found by linear regression on the logarithms.', fr: 'log C = log A + B·log(Rs/R0) est une loi puissance. A et B s’obtiennent par régression linéaire sur les logarithmes.' },
  },
];
