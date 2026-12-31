/** The data files, read and checked while the site is built. Never part of what the browser loads. */
import { existsSync, readFileSync } from "node:fs";
import { join } from "node:path";

import type { z } from "zod";

import { decodeFunctions, decodeGraph } from "./functions.ts";
import {
  callsSchema,
  evidenceSchema,
  functionsSchema,
  metricsSchema,
  milestonesSchema,
  siteSchema,
} from "./schema.ts";

function read<S extends z.ZodType>(schema: S, ...path: string[]): z.output<S> {
  return schema.parse(JSON.parse(readFileSync(join(process.cwd(), ...path), "utf8")));
}

function once<T>(load: () => T): () => T {
  let value: { loaded: T } | undefined;
  return () => (value ??= { loaded: load() }).loaded;
}

export const readSite = once(() => read(siteSchema, "generated", "site.json"));

export const readEvidence = once(() => read(evidenceSchema, "generated", "evidence.json"));

export const readGraph = once(() =>
  decodeGraph(
    decodeFunctions(read(functionsSchema, "generated", "functions.json")),
    read(metricsSchema, "generated", "metrics.json"),
    read(callsSchema, "generated", "calls.json"),
  ),
);

/** null when Linear could not be read and nothing was published before. */
export const readMilestones = once(() => {
  const path = ["public", "data", "milestones.json"];
  return existsSync(join(process.cwd(), ...path)) ? read(milestonesSchema, ...path) : null;
});
