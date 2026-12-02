import type { Lang } from '@/i18n/ui';
import { m4Quiz } from './quiz-m4';
import { m7Quiz } from './quiz-m7';

export interface QuizQuestion {
  q: Record<Lang, string>;
  options: Record<Lang, string[]>;
  answer: number;
  explain: Record<Lang, string>;
  code?: string;
}

export const quizzes: Record<string, QuizQuestion[]> = { m4: m4Quiz, m7: m7Quiz };
