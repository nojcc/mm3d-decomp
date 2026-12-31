import { Link, useLoaderData } from "react-router";

import { PageHeading } from "../../components/ui.tsx";
import { MANY_CALLERS } from "../../data/domain.ts";
import { readEvidence, readGraph, readSite } from "../../data/generated.server.ts";
import { formatBytes, formatDay, formatNumber, formatPercent, share } from "../../lib/format.ts";
import { days, isMuchCalled, isUnmatched, remainingWork, tally } from "../../lib/summary.ts";

/** Each view, with what stands out in the current data. */
export function loader() {
  const graph = readGraph();
  const uncalled = graph.filter((f) => !f.callers.length).length;
  const game = tally(graph.filter((f) => f.kind !== "library"));
  const leaves = tally(graph.filter((f) => f.kind !== "library" && f.height === 0));
  const acrossActors = graph
    .filter((f) => f.group === "actors")
    .flatMap((f) => f.callees.filter((c) => c.group === "actors" && c.file !== f.file)).length;
  const muchCalled = tally(graph.filter(isMuchCalled));
  const left = tally(graph.filter(isUnmatched));
  const homeless = tally(graph.filter((f) => isUnmatched(f) && f.group === "unattributed"));
  const best = days(readSite().history).reduce((a, b) => (b.added.bytes > a.added.bytes ? b : a));
  const written = remainingWork(graph, readEvidence()).pools[0];
  return [
    {
      to: "explorer",
      title: "Call graph explorer",
      what: "Search for a function and see what calls it and what it calls, up to three levels each way.",
      now: `${formatNumber(uncalled)} of ${formatNumber(graph.length)} functions have no direct caller. The game reaches them through tables, which the call graph can't show.`,
    },
    {
      to: "pyramid",
      title: "The pyramid",
      what: "Every function by the longest chain of calls below it, split by status.",
      now: `Functions that call nothing hold ${formatBytes(leaves.bytes)}, ${formatPercent(share(leaves.bytes, game.bytes))} of the game's code.`,
    },
    {
      to: "deps",
      title: "File dependency map",
      what: "Source files packed into their groups, with lines for the calls between them.",
      now: `${formatNumber(acrossActors)} calls go from one actor's files into another's.`,
    },
    {
      to: "scatter",
      title: "Size and callers",
      what: "Every function by its bytes of code and how many functions call it.",
      now: `${formatNumber(muchCalled.functions)} functions under 1 KB are called by ${MANY_CALLERS} or more others and have no C yet: ${formatNumber(muchCalled.bytes)} bytes.`,
    },
    {
      to: "treemap",
      title: "Where the remaining work is",
      what: "Every function not matched yet, sized by its code and grouped by where it lives.",
      now: `${formatBytes(left.bytes)} is not matched, and ${formatPercent(share(homeless.bytes, left.bytes))} of it is in no known file.`,
    },
    {
      to: "progress",
      title: "Progress over time",
      what: "Bytes and functions matched, in all and day by day.",
      now: `The most matched in a day is ${formatNumber(best.added.bytes)} bytes, on ${formatDay(best.date)}.`,
    },
    {
      to: "pools",
      title: "Remaining work by kind",
      what: "Every function not matched yet, by what there is to work from.",
      now: written
        ? `${formatNumber(written.functions)} functions have C that does not match yet: ${formatBytes(written.bytes)}.`
        : "",
    },
  ];
}

export const shouldRevalidate = () => false;

export function meta() {
  return [{ title: "Code views | Majora's Mask 3D decompilation" }];
}

export default function Views() {
  const views = useLoaderData<typeof loader>();
  return (
    <>
      <PageHeading title="Code views">
        The game&apos;s code, drawn from the calls in its machine code and the project&apos;s
        generated tables. Names, addresses and sizes only.
      </PageHeading>
      <ul className="grid gap-4 md:grid-cols-2">
        {views.map(({ to, title, what, now }) => (
          <li key={to}>
            <Link
              to={`/views/${to}`}
              className="block h-full rounded-xl border border-line bg-surface p-5 outline-accent hover:border-axis focus-visible:outline-2"
            >
              <h2 className="font-semibold text-link">{title}</h2>
              <p className="mt-1">{what}</p>
              <p className="mt-2 text-sm text-muted">{now}</p>
            </Link>
          </li>
        ))}
      </ul>
    </>
  );
}
