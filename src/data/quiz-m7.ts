import type { QuizQuestion } from './quizzes';

export const m7Quiz: QuizQuestion[] = [
  {
    q: { en: 'What does a real-time operating system primarily guarantee?', fr: 'Que garantit avant tout un système d’exploitation temps réel ?' },
    options: { en: ['A faster CPU', 'A predictable worst-case response for the most urgent work', 'Lower power consumption', 'Automatic protection against all race conditions'], fr: ['Un processeur plus rapide', 'Une réponse au pire cas prévisible pour le travail le plus urgent', 'Une consommation plus faible', 'Une protection automatique contre toutes les conditions de course'] },
    answer: 1,
    explain: { en: 'Real-time means predictable, not fast: the highest-priority ready task gets the CPU within a bounded delay.', fr: 'Temps réel signifie prévisible, pas rapide : la tâche prête la plus prioritaire obtient le processeur dans un délai borné.' },
  },
  {
    q: { en: 'A task waiting on an empty queue is in which state, and how much CPU does it use?', fr: 'Une tâche qui attend sur une file vide est dans quel état, et combien de processeur consomme-t-elle ?' },
    options: { en: ['Ready — a small amount', 'Running — 100 %', 'Blocked — none', 'Suspended — a small amount'], fr: ['Prête — un peu', 'En cours — 100 %', 'Bloquée — rien', 'Suspendue — un peu'] },
    answer: 2,
    explain: { en: 'Blocked tasks consume no CPU time; the kernel wakes them when data arrives or the timeout expires.', fr: 'Une tâche bloquée ne consomme aucun temps processeur ; le noyau la réveille à l’arrivée des données ou à l’expiration du délai.' },
  },
  {
    q: { en: 'On the ESP32, xTaskCreatePinnedToCore(f, "t", 2048, NULL, 3, &h, 1) gives the task a stack of…', fr: 'Sur l’ESP32, xTaskCreatePinnedToCore(f, "t", 2048, NULL, 3, &h, 1) donne à la tâche une pile de…' },
    options: { en: ['2048 words (8 KB)', '2048 bytes', '2048 KB', '2048 ticks'], fr: ['2048 mots (8 Ko)', '2048 octets', '2048 Ko', '2048 ticks'] },
    answer: 1,
    explain: { en: 'ESP-IDF FreeRTOS specifies stack depth in bytes, unlike vanilla FreeRTOS which uses words.', fr: 'Le FreeRTOS d’ESP-IDF exprime la pile en octets, contrairement à FreeRTOS standard qui utilise des mots.' },
  },
  {
    q: { en: 'A sampling task must run exactly every 100 ms. Which call do you use?', fr: 'Une tâche d’échantillonnage doit s’exécuter exactement toutes les 100 ms. Quel appel utilisez-vous ?' },
    options: { en: ['delay(100)', 'vTaskDelay(pdMS_TO_TICKS(100))', 'vTaskDelayUntil(&lastWake, pdMS_TO_TICKS(100))', 'A busy loop on millis()'], fr: ['delay(100)', 'vTaskDelay(pdMS_TO_TICKS(100))', 'vTaskDelayUntil(&lastWake, pdMS_TO_TICKS(100))', 'Une boucle active sur millis()'] },
    answer: 2,
    explain: { en: 'vTaskDelayUntil wakes the task at fixed multiples of the period, so the work duration does not make the period drift.', fr: 'vTaskDelayUntil réveille la tâche à des multiples fixes de la période : la durée du travail ne fait pas dériver la période.' },
  },
  {
    q: { en: 'Two tasks increment the same global counter. Declaring it volatile…', fr: 'Deux tâches incrémentent le même compteur global. Le déclarer volatile…' },
    options: { en: ['fixes the problem', 'does not make the read-modify-write atomic; increments can still be lost', 'makes it thread-safe on one core only', 'turns it into a queue'], fr: ['règle le problème', 'ne rend pas la lecture-modification-écriture atomique ; des incréments peuvent encore être perdus', 'le rend sûr sur un seul cœur', 'le transforme en file'] },
    answer: 1,
    explain: { en: 'volatile only prevents caching by the compiler. Use a mutex, a critical section, an atomic type or a queue.', fr: 'volatile empêche seulement la mise en cache par le compilateur. Utilisez un mutex, une section critique, un type atomique ou une file.' },
  },
  {
    q: { en: 'Why protect a shared resource with a mutex rather than a binary semaphore?', fr: 'Pourquoi protéger une ressource partagée avec un mutex plutôt qu’un sémaphore binaire ?' },
    options: { en: ['A mutex is faster to create', 'A mutex can be used inside an ISR', 'A mutex has an owner and applies priority inheritance, bounding priority inversion', 'A binary semaphore cannot block'], fr: ['Un mutex est plus rapide à créer', 'Un mutex peut être utilisé dans une ISR', 'Un mutex a un propriétaire et applique l’héritage de priorité, ce qui borne l’inversion de priorité', 'Un sémaphore binaire ne peut pas bloquer'] },
    answer: 2,
    explain: { en: 'While a low-priority holder blocks a high-priority task, it inherits that priority so a medium task cannot preempt it.', fr: 'Pendant qu’une tâche basse détenant le mutex bloque une tâche haute, elle hérite de sa priorité : une tâche moyenne ne peut plus la préempter.' },
  },
  {
    q: { en: 'Inside an ISR you must wake a task. Which is correct?', fr: 'Dans une ISR, vous devez réveiller une tâche. Quelle est la bonne façon ?' },
    options: { en: ['xSemaphoreGive(sem); vTaskDelay(1);', 'vTaskNotifyGiveFromISR(h, &woken); portYIELD_FROM_ISR(woken);', 'Serial.println("go"); then return', 'xQueueSend(q, &ev, portMAX_DELAY);'], fr: ['xSemaphoreGive(sem); vTaskDelay(1);', 'vTaskNotifyGiveFromISR(h, &woken); portYIELD_FROM_ISR(woken);', 'Serial.println("go"); puis retour', 'xQueueSend(q, &ev, portMAX_DELAY);'] },
    answer: 1,
    explain: { en: 'Only FromISR functions are allowed, nothing may block, and portYIELD_FROM_ISR switches immediately to a more urgent woken task.', fr: 'Seules les fonctions FromISR sont autorisées, rien ne doit bloquer, et portYIELD_FROM_ISR bascule immédiatement vers une tâche réveillée plus urgente.' },
  },
  {
    q: { en: 'Several tasks need to know whether the system is AUTHORISED and the motor requested. The best primitive is…', fr: 'Plusieurs tâches doivent savoir si le système est AUTORISÉ et si le moteur est demandé. La meilleure primitive est…' },
    options: { en: ['A queue per task', 'An event group with one bit per condition', 'A counting semaphore', 'A global bool written by everyone'], fr: ['Une file par tâche', 'Un groupe d’événements avec un bit par condition', 'Un sémaphore à compteur', 'Un booléen global écrit par tout le monde'] },
    answer: 1,
    explain: { en: 'Event groups broadcast state bits that many tasks can read or wait on (any/all), without consuming them.', fr: 'Les groupes d’événements diffusent des bits d’état que plusieurs tâches peuvent lire ou attendre (l’un / tous), sans les consommer.' },
  },
  {
    q: { en: 'Task A holds mutex 1 and waits for mutex 2; task B holds 2 and waits for 1. This is…', fr: 'La tâche A tient le mutex 1 et attend le 2 ; la tâche B tient le 2 et attend le 1. C’est…' },
    options: { en: ['Starvation', 'Priority inversion', 'A deadlock — prevented by a fixed lock order and timeouts', 'A stack overflow'], fr: ['Une famine', 'Une inversion de priorité', 'Un interblocage — évité par un ordre fixe des verrous et des délais', 'Un débordement de pile'] },
    answer: 2,
    explain: { en: 'Circular wait on locks is a deadlock. Take locks in the same order everywhere, use timeouts, or use a gatekeeper task.', fr: 'Une attente circulaire sur des verrous est un interblocage. Prenez les verrous dans le même ordre partout, utilisez des délais, ou une tâche gardienne.' },
  },
  {
    q: { en: 'In the case study, why does the web task run at the lowest priority on core 0?', fr: 'Dans l’étude de cas, pourquoi la tâche web tourne-t-elle à la plus basse priorité sur le cœur 0 ?' },
    options: { en: ['Because HTTP is not allowed on core 1', 'It is best-effort work: a slow client must never delay the safety-critical motor task, which runs on core 1', 'Because the web task needs the largest stack', 'Because it is created last'], fr: ['Parce que HTTP est interdit sur le cœur 1', 'C’est du travail « au mieux » : un client lent ne doit jamais retarder la tâche moteur critique, qui tourne sur le cœur 1', 'Parce que la tâche web a la plus grosse pile', 'Parce qu’elle est créée en dernier'] },
    answer: 1,
    explain: { en: 'Priorities follow urgency and safety; placing the web server next to the Wi-Fi stack on core 0 also isolates it from the control tasks.', fr: 'Les priorités suivent l’urgence et la sécurité ; placer le serveur web à côté de la pile Wi-Fi sur le cœur 0 l’isole aussi des tâches de commande.' },
  },
];
