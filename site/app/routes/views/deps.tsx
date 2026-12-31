import { useCallback, useMemo, useState } from "react";

import { DataTable } from "../../components/data-table.tsx";
import type { Size } from "../../components/plot.tsx";
import { Plot } from "../../components/plot.tsx";
import { Card, Checkbox, Legend, PageHeading, Select, Waiting } from "../../components/ui.tsx";
import { loadGraph, useLoaded } from "../../data/client.ts";
import { GROUP_LABELS, GROUPS } from "../../data/domain.ts";
import type { GraphFunction } from "../../data/functions.ts";
import type { Arrangement, Dependencies, Link, MapNode, Placed } from "../../lib/dependencies.ts";
import { arrange, fileDependencies, groupDependencies } from "../../lib/dependencies.ts";
import { formatBytes, formatNumber, formatPercent, share } from "../../lib/format.ts";
import type { Palette } from "../../lib/palette.ts";
import { oneOf, useQuery } from "../../lib/query.ts";

export function meta() {
  return [{ title: "File dependency map | Majora's Mask 3D decompilation" }];
}

const SHAPE = "aspect-[4/5] sm:aspect-[4/3]";
const MODES = ["files", "groups"] as const;
const LIMITS = ["30", "1", "3", "10", "100"] as const;
const LABEL_SPACE = 24;

interface Drawing {
  placed: Map<MapNode, Placed>;
  clusters: { label: string; x: number; y: number; r: number }[];
  centre: { x: number; y: number };
}

/** The arrangement, scaled to fit. */
function fit({ placed, clusters, bounds }: Arrangement, { width, height }: Size): Drawing {
  const scale = Math.min(
    (width - 16) / (bounds.x1 - bounds.x0),
    (height - 2 * LABEL_SPACE) / (bounds.y1 - bounds.y0),
  );
  const place = <T extends { x: number; y: number; r: number }>(item: T): T => ({
    ...item,
    x: width / 2 + scale * (item.x - (bounds.x0 + bounds.x1) / 2),
    y: height / 2 + scale * (item.y - (bounds.y0 + bounds.y1) / 2),
    r: scale * item.r,
  });
  return {
    placed: new Map([...placed].map(([node, item]) => [node, place(item)])),
    clusters: clusters.map((c) => ({ ...place(c), label: GROUP_LABELS[c.group] })),
    centre: { x: width / 2, y: height / 2 },
  };
}

function fillCircle(context: CanvasRenderingContext2D, { x, y, r }: Placed, colour: string) {
  context.beginPath();
  context.arc(x, y, Math.max(r, 0.75), 0, 2 * Math.PI);
  context.fillStyle = colour;
  context.fill();
}

/** A line between two circles, bent toward the middle of the map. */
function join(context: CanvasRenderingContext2D, { centre }: Drawing, a: Placed, b: Placed) {
  const x = (a.x + b.x) / 2;
  const y = (a.y + b.y) / 2;
  context.beginPath();
  context.moveTo(a.x, a.y);
  context.quadraticCurveTo(x + (centre.x - x) * 0.4, y + (centre.y - y) * 0.4, b.x, b.y);
  context.stroke();
}

interface MapProps {
  dependencies: Dependencies;
  least: number;
  between: boolean;
  onHover: (node: MapNode) => void;
}

function DependencyMap({ dependencies, least, between, onHover }: MapProps) {
  const arrangement = useMemo(() => arrange(dependencies.nodes), [dependencies]);
  const layout = useCallback((size: Size) => fit(arrangement, size), [arrangement]);
  const most = useMemo(
    () => dependencies.edges.reduce((max, edge) => Math.max(max, edge.calls), 1),
    [dependencies],
  );

  const paint = useCallback(
    (context: CanvasRenderingContext2D, drawing: Drawing, palette: Palette) => {
      const { placed, clusters, centre } = drawing;
      context.strokeStyle = palette.muted;
      for (const { from, to, calls } of dependencies.edges) {
        if (calls < least || (between && from.group === to.group)) continue;
        const a = placed.get(from);
        const b = placed.get(to);
        if (!a || !b) continue;
        const weight = Math.log1p(calls) / Math.log1p(most);
        context.globalAlpha = 0.08 + 0.35 * weight;
        context.lineWidth = 0.4 + 3 * weight;
        join(context, drawing, a, b);
      }
      context.globalAlpha = 1;
      for (const item of placed.values()) fillCircle(context, item, palette[item.node.group]);
      context.fillStyle = palette.ink;
      context.textAlign = "center";
      context.textBaseline = "middle";
      // the largest groups are named first; a name that would cover another is left to the legend
      const named: { x: number; y: number; half: number }[] = [];
      for (const { label, x, y, r } of clusters.toSorted((a, b) => b.r - a.r)) {
        const half = context.measureText(label).width / 2;
        const name = {
          x: Math.min(Math.max(x, half + 2), 2 * centre.x - half - 2),
          y: y < centre.y ? y - r - 10 : y + r + 11,
          half,
        };
        const covers = named.some(
          (n) => Math.abs(n.y - name.y) < 14 && Math.abs(n.x - name.x) < n.half + half + 4,
        );
        if (covers) continue;
        named.push(name);
        context.fillText(label, name.x, name.y);
      }
    },
    [dependencies, least, between, most],
  );

  const paintHover = useCallback(
    (context: CanvasRenderingContext2D, drawing: Drawing, node: MapNode, palette: Palette) => {
      const at = drawing.placed.get(node);
      if (!at) return;
      const { width, height } = context.canvas;
      context.fillStyle = palette.surface;
      context.globalAlpha = 0.75;
      context.fillRect(0, 0, width, height);
      const draw = (links: Link[], colour: string) => {
        context.strokeStyle = colour;
        for (const { node: other, calls } of links) {
          const b = drawing.placed.get(other);
          if (!b) continue;
          context.globalAlpha = 0.7;
          context.lineWidth = 0.5 + (3 * Math.log1p(calls)) / Math.log1p(most);
          join(context, drawing, at, b);
          context.globalAlpha = 1;
          fillCircle(context, b, palette[other.group]);
        }
      };
      draw(node.callers, palette.written);
      draw(node.callees, palette.matched);
      fillCircle(context, { ...at, r: at.r + 2 }, palette.ink);
      fillCircle(context, at, palette[node.group]);
    },
    [most],
  );

  const pick = useCallback(({ placed }: Drawing, x: number, y: number) => {
    let nearest: MapNode | null = null;
    let least = 5;
    for (const item of placed.values()) {
      const distance = Math.hypot(item.x - x, item.y - y) - item.r;
      if (distance < least) {
        nearest = item.node;
        least = distance;
      }
    }
    return nearest;
  }, []);

  return (
    <Plot
      label="Files or groups as circles, with lines for the calls between them"
      className={SHAPE}
      layout={layout}
      paint={paint}
      paintHover={paintHover}
      pick={pick}
      onHover={onHover}
      tooltip={(node) => (
        <>
          <strong className="font-semibold">{node.label}</strong>
          <div className="text-muted">
            {formatNumber(node.functions)} functions, {formatBytes(node.bytes)},{" "}
            {formatPercent(share(node.matched, node.bytes))} matched
          </div>
        </>
      )}
    />
  );
}

const LONGEST = 10;

function LinkList({ title, colour, links }: { title: string; colour: string; links: Link[] }) {
  return (
    <section>
      <h3 className="mt-4 flex items-center gap-2 text-sm text-muted">
        <span className={`h-0.5 w-4 ${colour}`} />
        {title} ({formatNumber(links.length)})
      </h3>
      <ol className="mt-1 text-sm">
        {links.slice(0, LONGEST).map(({ node, calls }) => (
          <li key={node.label} className="flex justify-between gap-3 border-t border-line py-1">
            <span className="min-w-0 wrap-anywhere">{node.label}</span>
            <span className="tabular-nums">{formatNumber(calls)}</span>
          </li>
        ))}
      </ol>
    </section>
  );
}

function NodeDetails({ node }: { node: MapNode | null }) {
  if (!node) {
    return (
      <p className="text-sm text-muted">
        Point at a circle, or tap it, to see what it depends on most.
      </p>
    );
  }
  return (
    <>
      <h2 className="font-semibold wrap-anywhere">{node.label}</h2>
      <p className="text-sm text-muted">
        {formatNumber(node.functions)} functions, {formatBytes(node.bytes)}
      </p>
      <LinkList title="Calls into" colour="bg-matched" links={node.callees} />
      <LinkList title="Called from" colour="bg-written" links={node.callers} />
    </>
  );
}

function GroupTable({ functions }: { functions: GraphFunction[] }) {
  const rows = useMemo(() => {
    const byGroup = Map.groupBy(functions, (f) => f.group);
    return GROUPS.map((group) => ({
      group,
      into: Map.groupBy(
        (byGroup.get(group) ?? []).flatMap((f) => f.callees),
        (f) => f.group,
      ),
    }));
  }, [functions]);
  return (
    <DataTable
      label="Calls from each group into each group"
      rows={rows}
      rowKey={(row) => row.group}
      columns={[
        { heading: "From", text: true, cell: (row) => GROUP_LABELS[row.group] },
        ...GROUPS.map((group) => ({
          heading: GROUP_LABELS[group],
          cell: (row: (typeof rows)[number]) => formatNumber(row.into.get(group)?.length ?? 0),
        })),
      ]}
    />
  );
}

function DependencyView({ functions }: { functions: GraphFunction[] }) {
  const [query, setQuery] = useQuery();
  const mode = oneOf(query.get("show"), MODES);
  const least = oneOf(query.get("least"), LIMITS);
  const [between, setBetween] = useState(true);
  const [node, setNode] = useState<MapNode | null>(null);
  const dependencies = useMemo(
    () => (mode === "files" ? fileDependencies(functions) : groupDependencies(functions)),
    [functions, mode],
  );
  return (
    <>
      <Card>
        <div className="mb-3 flex flex-wrap items-end gap-3">
          <Select
            label="Show"
            value={mode}
            options={MODES}
            labels={{ files: "Files", groups: "Groups" }}
            onChange={(show) => {
              setNode(null);
              setQuery({ show });
            }}
          />
          <Select
            label="Least calls for a line"
            value={least}
            options={LIMITS}
            onChange={(value) => {
              setQuery({ least: value });
            }}
          />
          <div className="py-1.5">
            <Checkbox label="Only lines between groups" checked={between} onChange={setBetween} />
          </div>
        </div>
        <Legend items={GROUPS.map((group) => ({ label: GROUP_LABELS[group], token: group }))} />
        <div className="mt-4 grid gap-6 lg:grid-cols-[minmax(0,1fr)_18rem]">
          <DependencyMap
            dependencies={dependencies}
            least={Number(least)}
            between={between}
            onHover={setNode}
          />
          <NodeDetails node={node} />
        </div>
      </Card>
      <Card
        title="Calls between groups"
        note="From each group in the rows into each group in the columns. A function that calls another several times counts once."
      >
        <GroupTable functions={functions} />
      </Card>
    </>
  );
}

export default function DependenciesPage() {
  const graph = useLoaded(loadGraph);
  return (
    <>
      <PageHeading title="File dependency map">
        Each circle is a source file, sized by its bytes of code; an actor&apos;s folder counts as
        one file. Lines are calls between them, thicker for more calls. Code in no known file is
        grouped by 512 KB of addresses.
      </PageHeading>
      {graph.state === "ready" ? (
        <DependencyView functions={graph.data} />
      ) : (
        <Waiting failed={graph.state === "failed"} className={SHAPE} />
      )}
    </>
  );
}
