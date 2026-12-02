import { defineCollection } from 'astro:content';
import { glob } from 'astro/loaders';
import { z } from 'astro/zod';

const lessons = defineCollection({
  loader: glob({ pattern: '**/*.mdx', base: './src/content/lessons' }),
  schema: z.object({
    title: z.string(),
    module: z.string(),          // "m4", "m7"
    order: z.number(),
    duration: z.number(),        // minutes
    summary: z.string(),
    objectives: z.array(z.string()).default([]),
    kind: z.enum(['lesson', 'lab', 'case-study']).default('lesson'),
  }),
});

export const collections = { lessons };
