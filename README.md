# ESP32 & Embedded Systems Academy

A bilingual (English / French) online course, in the style of Coursera, that teaches embedded systems on the ESP32 the way engineers work: from the general principle, to a concrete product (a connected breathalyzer with an alarm and a wheel interlock), to other projects.

**Published modules**

| Module | Content |
| --- | --- |
| 4 — Sensor conditioning and sizing | measurement chain, sensor families and datasheets, analog conditioning toolbox, the ESP32 ADC, a 9-step sizing method with 4 worked examples (NTC, 4–20 mA, ACS712, MQ-3), filtering and calibration, bench lab |
| 7 — FreeRTOS on the ESP32 | real-time concepts, tasks and scheduler, timing, queues / semaphores / mutexes / notifications / event groups, interrupts, pitfalls and debugging, full case study (5-task breathalyzer firmware) |

Modules 1–3, 5–6 and 8–10 are listed in the syllabus with their planned topics.

**Features**: lesson pages with objectives, formulas (KaTeX), bilingual SVG diagrams, interactive calculators (divider/loading, RC filter), embedded videos (click-to-load, privacy-friendly), Wikimedia Commons figures with credits, a reference library ordered from general to project-specific, progress tracking and graded quizzes (stored in the browser, no account needed), downloadable firmware.

## Run locally

```bash
npm install
npm run dev        # http://localhost:4321
npm run build      # static site in dist/
npm run preview
```

Requires Node.js 22 or later.

## Deploy on GitHub Pages

1. Push this repository to GitHub (branch `main`).
2. In the repository: **Settings → Pages → Build and deployment → Source: GitHub Actions**.
3. The workflow `.github/workflows/deploy.yml` builds and publishes the site on every push to `main`. The site URL and base path are computed automatically (`https://<user>.github.io/<repo>/`).

## Project structure

```
src/
  content/lessons/{en,fr}/{m4,m7}/*.mdx   lesson content (one file per lesson and language)
  data/course.ts                           syllabus: 10 modules, titles, objectives (EN/FR)
  data/references.ts                       every external reference, with level and notes
  data/quiz-m4.ts, quiz-m7.ts              graded quizzes (EN/FR)
  components/                              Figure, Video, Callout, Refs, Quiz, calculators
  components/diagrams/                     bilingual SVG diagrams
  pages/                                   routes: /en/…, /fr/…
public/code/                               downloadable firmware (super-loop and FreeRTOS versions)
```

## Add a lesson

Create `src/content/lessons/en/m4/08-my-lesson.mdx` and its French twin `src/content/lessons/fr/m4/08-my-lesson.mdx` with the same front-matter fields (`title`, `module`, `order`, `duration`, `summary`, `objectives`, optional `kind: lab | case-study`). To publish a new module, set its `status` to `available` in `src/data/course.ts`.

## Credits

Third-party figures are hotlinked from Wikimedia Commons with author and licence credited on each figure. Videos are embedded from their original publishers (DigiKey / Shawn Hymel, Microchip, Applied Science). Datasheets and documentation are linked to their publishers. The breathalyzer is a teaching prototype, not a certified breath analyser.
