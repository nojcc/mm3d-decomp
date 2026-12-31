/**
 * Writes public/data/milestones.json: `npm run milestones`.
 *
 * The key is LINEAR_API_KEY, from the environment or the checkout's .env. Without one, or when
 * Linear does not answer, the copy on the published site is used, with the time it was fetched.
 * With neither there is no file, and the site leaves the milestones out. It never fails the build.
 */
import { mkdir, rm, writeFile } from "node:fs/promises";
import { dirname } from "node:path";
import { fileURLToPath } from "node:url";

import { LinearClient, parseLinearError } from "@linear/sdk";

import type { Milestones } from "../app/data/schema.ts";
import { milestonesSchema } from "../app/data/schema.ts";
import { fetchBoard, summarize } from "./linear.ts";

const OUT = fileURLToPath(new URL("../public/data/milestones.json", import.meta.url));
const PUBLISHED = "https://nojcc.github.io/mm3d-decomp/data/milestones.json";
const TIMEOUT_MS = 20_000;

const reason = (error: unknown) => (error instanceof Error ? error.message : String(error));

/** A failed request's own message repeats the whole request; the SDK's parsed one is a sentence. */
function linearReason(error: unknown): string {
  const answered = error instanceof Error && "response" in error;
  return reason(answered ? parseLinearError(error) : error);
}

async function fromLinear(): Promise<Milestones | null> {
  const apiKey = process.env["LINEAR_API_KEY"];
  if (!apiKey) {
    console.warn("milestones: no LINEAR_API_KEY");
    return null;
  }
  try {
    const client = new LinearClient({ apiKey, signal: AbortSignal.timeout(TIMEOUT_MS) });
    return summarize(await fetchBoard(client), new Date());
  } catch (error) {
    console.warn(`milestones: Linear did not answer: ${linearReason(error)}`);
    return null;
  }
}

async function fromPublishedSite(): Promise<Milestones | null> {
  try {
    const response = await fetch(PUBLISHED, { signal: AbortSignal.timeout(TIMEOUT_MS) });
    if (!response.ok) throw new Error(`HTTP ${response.status}`);
    return milestonesSchema.parse(await response.json());
  } catch (error) {
    console.warn(`milestones: no published copy: ${reason(error)}`);
    return null;
  }
}

const data = (await fromLinear()) ?? (await fromPublishedSite());
if (data) {
  await mkdir(dirname(OUT), { recursive: true });
  await writeFile(OUT, JSON.stringify(data));
  console.log(`milestones: ${data.milestones.length} written, fetched ${data.fetched}`);
} else {
  await rm(OUT, { force: true });
  console.log("milestones: none written");
}
