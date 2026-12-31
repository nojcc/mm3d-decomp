/** The figures the pages work out from the tables must be those of the build's own report. */
import { expect, test } from "vitest";

import { isLibrary } from "../app/data/domain.ts";
import { readEvidence, readGraph, readSite } from "../app/data/generated.server.ts";
import { days, pyramid, remainingWork, tally } from "../app/lib/summary.ts";

const { headline, history } = readSite();
const graph = readGraph();
const game = graph.filter((f) => !isLibrary(f.group));

test("the functions add up to the headline", () => {
  const matched = tally(game.filter((f) => f.status === "matched"));
  expect(matched).toEqual({
    functions: headline.matched_functions,
    bytes: headline.matched_code,
  });
  expect(tally(game)).toEqual({
    functions: headline.total_functions,
    bytes: headline.total_code,
  });
});

test("every view counts every function once", () => {
  const all = tally(graph);
  const inPyramid = pyramid(graph).flatMap((row) => Object.values(row.kinds));
  expect(inPyramid.reduce((sum, t) => sum + t.functions, 0)).toBe(all.functions);
  expect(inPyramid.reduce((sum, t) => sum + t.bytes, 0)).toBe(all.bytes);
  const { left, pools } = remainingWork(graph, readEvidence());
  expect(pools.reduce((sum, pool) => sum + pool.bytes, 0)).toBe(left.bytes);
  expect(left.bytes).toBe(all.bytes - tally(graph.filter((f) => f.status === "matched")).bytes);
});

test("the history ends at the headline", () => {
  expect(history.at(-1)?.matched_code).toBe(headline.matched_code);
  expect(days(history).reduce((sum, day) => sum + day.added.bytes, 0)).toBe(
    history.findLast((point) => point.date)?.matched_code,
  );
});
