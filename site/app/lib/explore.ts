/** The explorer's columns: a function, what calls it to the left, what it calls to the right. */
import type { GraphFunction } from "../data/functions.ts";
import { hex } from "../data/functions.ts";

export interface Column {
  /** Below 0 for callers, 0 for the function itself, above 0 for callees. */
  level: number;
  functions: GraphFunction[];
  /** How many more there are than the column shows. */
  hidden: number;
}

export function exploreFrom(centre: GraphFunction, levels: number, limit: number): Column[] {
  const seen = new Set([centre]);
  const outward = (next: (f: GraphFunction) => GraphFunction[], sign: 1 | -1) => {
    const columns: Column[] = [];
    let previous = [centre];
    for (let level = 1; level <= levels; level++) {
      const found = [...new Set(previous.flatMap(next))]
        .filter((f) => !seen.has(f))
        .sort((a, b) => b.callers.length - a.callers.length || b.size - a.size);
      previous = found.slice(0, limit);
      previous.forEach((f) => seen.add(f));
      columns.push({
        level: sign * level,
        functions: previous,
        hidden: found.length - previous.length,
      });
    }
    return columns;
  };
  const callers = outward((f) => f.callers, -1);
  const callees = outward((f) => f.callees, 1);
  return [...callers.reverse(), { level: 0, functions: [centre], hidden: 0 }, ...callees];
}

/** The text a search is compared with, once lowered and with any 0x left out. */
export function searchTerm(text: string): string {
  return text.trim().toLowerCase().replace(/^0x/, "");
}

export function matchesTerm(f: { name: string; address: number }, term: string): boolean {
  return f.name.toLowerCase().includes(term) || hex(f.address).includes(term);
}
