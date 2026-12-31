/** What the landing page's two maps draw: files and functions by folder, and squares of addresses. */
import type { GameFunction } from "../data/functions.ts";
import { at, hex, stem } from "../data/functions.ts";
import { share } from "./format.ts";

/** A source file, or a function in none yet. */
export interface MapItem {
  path: string;
  size: number;
  matched: number;
  /** The functions page's query that lists it. */
  query: string;
}

export function mapItems(functions: GameFunction[]): MapItem[] {
  const files = new Map<string, MapItem>();
  const items: MapItem[] = [];
  for (const { address, name, size, status, source, file } of functions) {
    if (source === null) {
      const query = new URLSearchParams({ q: hex(address) }).toString();
      items.push({ path: `${file}/${name}`, size, matched: 0, query });
      continue;
    }
    let item = files.get(source);
    if (!item) {
      const unit = stem(source);
      const query = new URLSearchParams({ unit }).toString();
      item = { path: unit.replace(/^src\//, ""), size: 0, matched: 0, query };
      files.set(source, item);
      items.push(item);
    }
    item.size += size;
    if (status === "matched") item.matched += size;
  }
  return items;
}

const UNITS: Record<string, number> = { b: 1, kb: 1e3, mb: 1e6 };
const COMPARISON = /^(>=|<=|!=|==?|>|<)(\d+(?:\.\d+)?)(%|b|kb|mb)$/;

function compare(operator: string, value: number, limit: number): boolean {
  switch (operator) {
    case ">":
      return value > limit;
    case "<":
      return value < limit;
    case ">=":
      return value >= limit;
    case "<=":
      return value <= limit;
    case "!=":
      return value !== limit;
    default:
      return value === limit;
  }
}

/**
 * The test a filter such as "camera <70% >10kb" asks for, where every word must hold: a comparison
 * of the share matched or the size, or else part of the path. null for an empty filter.
 */
export function mapFilter(text: string): ((item: MapItem) => boolean) | null {
  const tests = text
    .toLowerCase()
    .split(/\s+/)
    .filter(Boolean)
    .map((word) => {
      const [, operator, number, unit] = COMPARISON.exec(word) ?? [];
      if (operator === undefined || unit === undefined) {
        return (item: MapItem) => item.path.toLowerCase().includes(word);
      }
      const limit = Number(number) * (UNITS[unit] ?? 1);
      return (item: MapItem) =>
        compare(operator, unit === "%" ? share(item.matched, item.size) : item.size, limit);
    });
  return tests.length ? (item) => tests.every((test) => test(item)) : null;
}

export const SQUARE = 4096;

/** SQUARE bytes of addresses. */
export interface AddressSquare {
  index: number;
  address: number;
  /** Bytes of functions' code in it. */
  code: number;
  matched: number;
}

export function addressSquares(functions: GameFunction[]): AddressSquare[] {
  const first = functions[0];
  const last = functions.at(-1);
  if (!first || !last) return [];
  const start = first.address - (first.address % SQUARE);
  const squares = Array.from(
    { length: Math.ceil((last.address + last.size - start) / SQUARE) },
    (_, index): AddressSquare => ({
      index,
      address: start + index * SQUARE,
      code: 0,
      matched: 0,
    }),
  );
  for (const { address, size, status } of functions) {
    // a function can run across squares
    for (let from = address, end = address + size; from < end;) {
      const square = at(squares, Math.floor((from - start) / SQUARE));
      const to = Math.min(end, square.address + SQUARE);
      square.code += to - from;
      if (status === "matched") square.matched += to - from;
      from = to;
    }
  }
  return squares;
}
