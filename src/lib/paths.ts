import { getCollection, type CollectionEntry } from 'astro:content';
import type { Lang } from '@/i18n/ui';

/** Join a site-relative path with the configured base (works on GitHub Pages sub-paths). */
export function url(path = ''): string {
  const base = import.meta.env.BASE_URL.replace(/\/+$/, '');
  const clean = path.replace(/^\/+/, '');
  const joined = `${base}/${clean}`;
  return joined.endsWith('/') || joined.includes('#') || /\.[a-z0-9]+$/i.test(joined) ? joined : `${joined}/`;
}

export type Lesson = CollectionEntry<'lessons'>;

/** id looks like "en/m4/01-measurement-chain" */
export function parseLessonId(id: string) {
  const [lang, module, slug] = id.split('/');
  return { lang: lang as Lang, module, slug };
}

export async function getLessons(lang: Lang, module?: string): Promise<Lesson[]> {
  const all = await getCollection('lessons', (e) => {
    const p = parseLessonId(e.id);
    return p.lang === lang && (!module || p.module === module);
  });
  return all.sort((a, b) => (a.data.module === b.data.module ? a.data.order - b.data.order : a.data.module.localeCompare(b.data.module)));
}

/** Language-independent id used for progress tracking, e.g. "m4/01-measurement-chain". */
export function progressId(entry: Lesson) {
  const p = parseLessonId(entry.id);
  return `${p.module}/${p.slug}`;
}

export function lessonUrl(lang: Lang, entry: Lesson) {
  const p = parseLessonId(entry.id);
  return url(`${lang}/modules/${p.module}/${p.slug}/`);
}
