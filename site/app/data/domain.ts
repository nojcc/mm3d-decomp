/** The site's fixed vocabulary, defined once: the lists, their labels, and the lines drawn between sizes. */

/** What the build and the source show of a function. tools/site/function_table.py holds the same list. */
export const STATUSES = ["matched", "written", "unwritten"] as const;
export type Status = (typeof STATUSES)[number];

/** Where a function lives. tools/site/function_table.py holds the same list. */
export const GROUPS = [
  "engine",
  "actors",
  "effects",
  "grezzo",
  "unsorted",
  "unattributed",
  "runtime",
  "sdk",
] as const;
export type Group = (typeof GROUPS)[number];

/** How the code views colour a function: by status, with library code kept apart. */
export const KINDS = [...STATUSES, "library"] as const;
export type Kind = (typeof KINDS)[number];

export const STATUS_LABELS: Record<Status, string> = {
  matched: "Matched",
  written: "C written, not matching yet",
  unwritten: "No C yet",
};

export const KIND_LABELS: Record<Kind, string> = { ...STATUS_LABELS, library: "Runtime and SDK" };

export const GROUP_LABELS: Record<Group, string> = {
  engine: "Engine files",
  actors: "Actors",
  effects: "Effects",
  grezzo: "Grezzo classes",
  unsorted: "Unsorted",
  unattributed: "Game, no file yet",
  runtime: "Runtime",
  sdk: "SDK",
};

export function isLibrary(group: Group): boolean {
  return group === "runtime" || group === "sdk";
}

export function kindOf(status: Status, group: Group): Kind {
  return isLibrary(group) ? "library" : status;
}

/** Bands of call-graph height, lowest first. */
export const LAYERS = ["0", "1", "2–3", "4–7", "8+"] as const;
export type Layer = (typeof LAYERS)[number];

export function layerOf(height: number): Layer {
  if (height === 0) return "0";
  if (height === 1) return "1";
  if (height <= 3) return "2–3";
  return height <= 7 ? "4–7" : "8+";
}

/** Bytes of code from which a function counts as large. */
export const LARGE = 1024;

/** Callers from which a function counts as called from many places. */
export const MANY_CALLERS = 10;
