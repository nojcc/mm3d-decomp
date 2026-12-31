import { describe, expect, test } from "vitest";

import { decodeFunctions, decodeGraph } from "../app/data/functions.ts";
import { addressSquares, mapFilter, mapItems, SQUARE } from "../app/lib/code-map.ts";
import { exploreFrom, matchesTerm, searchTerm } from "../app/lib/explore.ts";
import { formatPercent, share } from "../app/lib/format.ts";
import { niceTicks } from "../app/lib/scale.ts";
import { days, pyramid, remainingWork } from "../app/lib/summary.ts";
import { folderTree, layoutTreemap, leafAt } from "../app/lib/treemap.ts";

/** Four functions: main calls draw and an unnamed one, draw calls the library's memcpy. */
const functions = decodeFunctions({
  text: [0x100000, 0x200000],
  statuses: [],
  groups: [],
  files: [
    ["game/main", 0],
    ["runtime", 6],
    ["100000-17ffff", 5],
  ],
  sources: ["src/game/main.cpp"],
  address: [0x100000, 0x20, 0x1000, 0x10],
  name: ["main", "draw", null, "memcpy"],
  size: [0x20, 0x10, 0x10, 0x8],
  status: [0, 1, 2, 2],
  file: [0, 0, 2, 1],
  source: [0, 0, -1, -1],
  thumb: [3],
});
const graph = decodeGraph(
  functions,
  { callers: [0, 1, 1, 1], height: [2, 1, 0, 0] },
  { count: [2, 1, 0, 0], callee: [1, 1, 3] },
);
const names = (list: { name: string }[]) => list.map((f) => f.name);

describe("decoding", () => {
  test("columns become functions", () => {
    expect(functions.map((f) => f.address)).toEqual([0x100000, 0x100020, 0x101020, 0x101030]);
    expect(names(functions)).toEqual(["main", "draw", "FUN_00101020", "memcpy"]);
    expect(functions.map((f) => f.kind)).toEqual(["matched", "written", "unwritten", "library"]);
    expect(functions.map((f) => f.source)).toEqual([
      "src/game/main.cpp",
      "src/game/main.cpp",
      null,
      null,
    ]);
    expect(functions.map((f) => f.thumb)).toEqual([false, false, false, true]);
  });

  test("calls link both ways", () => {
    expect(graph.map((f) => names(f.callees))).toEqual([
      ["draw", "FUN_00101020"],
      ["memcpy"],
      [],
      [],
    ]);
    expect(graph.map((f) => names(f.callers))).toEqual([[], ["main"], ["main"], ["draw"]]);
  });
});

test("the explorer shows each function once, a column for each level", () => {
  const [main] = graph;
  if (!main) throw new Error("no functions");
  const columns = exploreFrom(main, 2, 1);
  expect(columns.map((c) => c.level)).toEqual([-2, -1, 0, 1, 2]);
  expect(columns.map((c) => names(c.functions))).toEqual([[], [], ["main"], ["draw"], ["memcpy"]]);
  expect(columns.map((c) => c.hidden)).toEqual([0, 0, 0, 1, 0]);
});

test("a search takes a name or an address", () => {
  const [, draw] = functions;
  if (!draw) throw new Error("no functions");
  expect(matchesTerm(draw, searchTerm(" DRAW "))).toBe(true);
  expect(matchesTerm(draw, searchTerm("0x100020"))).toBe(true);
  expect(matchesTerm(draw, searchTerm("main"))).toBe(false);
});

describe("the landing page's map", () => {
  const items = mapItems(functions);

  test("a file's functions are one item, a function in no file its own", () => {
    expect(items.map(({ path, size, matched }) => [path, size, matched])).toEqual([
      ["game/main", 0x30, 0x20],
      ["100000-17ffff/FUN_00101020", 0x10, 0],
      ["runtime/memcpy", 0x8, 0],
    ]);
  });

  test("a filter combines words and comparisons", () => {
    const paths = (text: string) =>
      items.filter(mapFilter(text) ?? (() => true)).map((i) => i.path);
    expect(paths("")).toHaveLength(3);
    expect(paths("main")).toEqual(["game/main"]);
    expect(paths("<50% >10b")).toEqual(["100000-17ffff/FUN_00101020"]);
    expect(paths("main <50%")).toEqual([]);
  });

  test("squares hold the code at their addresses", () => {
    const squares = addressSquares(functions);
    expect(squares.map((s) => [s.address, s.code, s.matched])).toEqual([
      [0x100000, 0x30, 0x20],
      [0x100000 + SQUARE, 0x18, 0],
    ]);
  });

  test("a point finds the rectangle under it", () => {
    const root = layoutTreemap(folderTree(items), 100, 100);
    for (const leaf of root.leaves()) {
      expect(leafAt(root, (leaf.x0 + leaf.x1) / 2, (leaf.y0 + leaf.y1) / 2)).toBe(leaf);
    }
    expect(leafAt(root, 101, 50)).toBeNull();
  });
});

describe("summaries", () => {
  test("a day without a change is still a day", () => {
    const point = (date: string, matched_code: number) => ({
      commit: null,
      subject: "",
      date,
      matched_code,
      matched_functions: 1,
      total_code: 100,
      total_functions: 1,
      matched_code_percent: matched_code,
      source_files: 1,
      apart: [],
    });
    const history = [
      point("2026-12-30T10:00:00+00:00", 10),
      point("2026-12-30T12:00:00+00:00", 20),
      point("2027-01-01T00:00:00+00:00", 25),
    ];
    expect(days(history).map((d) => [d.date, d.added.bytes, d.after.bytes])).toEqual([
      ["2026-12-30", 20, 20],
      ["2026-12-31", 0, 20],
      ["2027-01-01", 5, 25],
    ]);
  });

  test("the pyramid counts every function at its height", () => {
    const rows = pyramid(graph);
    expect(rows.map((r) => r.height)).toEqual([0, 1, 2]);
    expect(rows[0]?.kinds.unwritten).toEqual({ functions: 1, bytes: 0x10 });
    expect(rows[0]?.kinds.library).toEqual({ functions: 1, bytes: 0x8 });
  });

  test("each function left is in one pool", () => {
    const work = remainingWork(graph, { counterpart: [2], gaps: [["int-vfp", [2]]] });
    expect(work.left).toEqual({ functions: 3, bytes: 0x28 });
    expect(work.pools.map((p) => p.functions)).toEqual([1, 1, 0, 0, 1]);
  });
});

test("axis steps are round and reach the largest value", () => {
  expect(niceTicks(16.6)).toEqual([0, 5, 10, 15, 20]);
  expect(niceTicks(873_712)).toEqual([0, 250_000, 500_000, 750_000, 1_000_000]);
});

test("a percentage never rounds to none or to all of it", () => {
  expect(formatPercent(share(0, 10))).toBe("0%");
  expect(formatPercent(share(1, 1_000_000))).toBe("under 0.01%");
  expect(formatPercent(share(999_999, 1_000_000))).toBe("over 99.9%");
  expect(formatPercent(share(10, 10))).toBe("100%");
});
