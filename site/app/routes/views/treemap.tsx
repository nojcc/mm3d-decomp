import { useCallback, useMemo } from "react";
import { useNavigate } from "react-router";

import { DataTable } from "../../components/data-table.tsx";
import { explorerPath, FunctionFacts } from "../../components/function-facts.tsx";
import type { Size } from "../../components/plot.tsx";
import { Plot } from "../../components/plot.tsx";
import { Card, Details, Legend, PageHeading, Select, Waiting } from "../../components/ui.tsx";
import { loadGraph, useLoaded } from "../../data/client.ts";
import { GROUP_LABELS, KIND_LABELS, KINDS, layerOf, LAYERS } from "../../data/domain.ts";
import type { GraphFunction } from "../../data/functions.ts";
import { formatBytes, formatNumber, formatPercent, share } from "../../lib/format.ts";
import type { Palette, Token } from "../../lib/palette.ts";
import { LAYER_TOKENS } from "../../lib/palette.ts";
import { oneOf, useQuery } from "../../lib/query.ts";
import { isUnmatched, tally } from "../../lib/summary.ts";
import type { Branch, TreemapNode } from "../../lib/treemap.ts";
import { isLeaf, layoutTreemap, leafAt } from "../../lib/treemap.ts";

export function meta() {
  return [{ title: "Where the remaining work is | Majora's Mask 3D decompilation" }];
}

type Rect = TreemapNode<GraphFunction>;

const SHAPE = "aspect-[3/4] sm:aspect-[5/3]";
const NESTS = ["group", "layer"] as const;
const COLOURS = ["layer", "status"] as const;

const groupName = (f: GraphFunction) => GROUP_LABELS[f.group];
const layerName = (f: GraphFunction) => `Height ${layerOf(f.height)}`;

function nest(
  functions: GraphFunction[],
  outer: (f: GraphFunction) => string,
  inner: (f: GraphFunction) => string,
): Branch<GraphFunction> {
  return {
    label: "",
    children: [...Map.groupBy(functions, outer)].map(([label, part]) => ({
      label,
      children: [...Map.groupBy(part, inner)].map(([label, items]) => ({
        label,
        children: items.map((item) => ({ size: item.size, item })),
      })),
    })),
  };
}

const HEADING = 18;
const heading = (depth: number, width: number, height: number) =>
  depth === 1 && width > 80 && height > 40 ? HEADING : 0;

/** As much of the text as fits. */
function clip(context: CanvasRenderingContext2D, text: string, width: number): string {
  if (context.measureText(text).width <= width) return text;
  let end = text.length;
  while (end > 0 && context.measureText(`${text.slice(0, end)}…`).width > width) end--;
  return `${text.slice(0, end)}…`;
}

const functionOf = (rect: Rect) => (isLeaf(rect.data) ? rect.data.item : null);

function RemainingWork({ functions }: { functions: GraphFunction[] }) {
  const navigate = useNavigate();
  const [query, setQuery] = useQuery();
  const nestBy = oneOf(query.get("nest"), NESTS);
  const colourBy = oneOf(query.get("colour"), COLOURS);
  const left = useMemo(() => functions.filter(isUnmatched), [functions]);
  const total = useMemo(() => tally(left), [left]);
  const root = useMemo(
    () =>
      nestBy === "group" ? nest(left, groupName, layerName) : nest(left, layerName, groupName),
    [left, nestBy],
  );
  const layout = useCallback(
    ({ width, height }: Size) => layoutTreemap(root, width, height, { heading }),
    [root],
  );

  const paint = useCallback(
    (context: CanvasRenderingContext2D, layout: Rect, palette: Palette) => {
      for (const rect of layout.leaves()) {
        const f = functionOf(rect);
        if (!f) continue;
        const width = rect.x1 - rect.x0;
        const height = rect.y1 - rect.y0;
        const token: Token = colourBy === "layer" ? LAYER_TOKENS[layerOf(f.height)] : f.kind;
        const gap = Math.min(0.5, width / 4, height / 4);
        context.fillStyle = palette[token];
        context.fillRect(rect.x0, rect.y0, width - gap, height - gap);
      }
      context.textBaseline = "middle";
      for (const box of layout.descendants()) {
        if (box.depth === 0 || isLeaf(box.data)) continue;
        const width = box.x1 - box.x0;
        const height = box.y1 - box.y0;
        context.strokeStyle = palette.surface;
        context.lineWidth = box.depth === 1 ? 3 : 1.5;
        context.strokeRect(box.x0, box.y0, width, height);
        const text = `${box.data.label} · ${formatBytes(box.value ?? 0)}`;
        if (box.depth === 1 && heading(1, width, height)) {
          context.fillStyle = palette.ink;
          context.fillText(clip(context, text, width - 10), box.x0 + 5, box.y0 + HEADING / 2 + 1);
        } else if (box.depth === 2 && width > 90 && height > 30) {
          const label = clip(context, text, width - 14);
          context.fillStyle = palette.surface;
          context.fillRect(
            box.x0 + 3,
            box.y0 + 3,
            context.measureText(label).width + 8,
            HEADING - 2,
          );
          context.fillStyle = palette.ink;
          context.fillText(label, box.x0 + 7, box.y0 + 3 + HEADING / 2 - 1);
        }
      }
    },
    [colourBy],
  );

  const paintHover = useCallback(
    (context: CanvasRenderingContext2D, _: Rect, rect: Rect, palette: Palette) => {
      context.strokeStyle = palette.ink;
      context.lineWidth = 2;
      context.strokeRect(rect.x0, rect.y0, rect.x1 - rect.x0, rect.y1 - rect.y0);
    },
    [],
  );

  const pick = useCallback((layout: Rect, x: number, y: number) => {
    const rect = leafAt(layout, x, y);
    return rect && functionOf(rect) ? rect : null;
  }, []);

  const rows = [...Map.groupBy(left, nestBy === "group" ? groupName : layerName)]
    .map(([label, part]) => ({ key: label, label, part: false, items: part, ...tally(part) }))
    .sort((a, b) => b.bytes - a.bytes)
    .flatMap((row) => [
      row,
      ...[...Map.groupBy(row.items, nestBy === "group" ? layerName : groupName)]
        .map(([label, items]) => ({
          key: `${row.label}: ${label}`,
          label,
          part: true,
          items,
          ...tally(items),
        }))
        .sort((a, b) => b.bytes - a.bytes),
    ]);

  return (
    <>
      <Card>
        <div className="mb-3 flex flex-wrap items-end gap-3">
          <Select
            label="Nest by"
            value={nestBy}
            options={NESTS}
            labels={{ group: "Group, then height", layer: "Height, then group" }}
            onChange={(value) => {
              setQuery({ nest: value });
            }}
          />
          <Select
            label="Colour by"
            value={colourBy}
            options={COLOURS}
            labels={{ layer: "Height", status: "Status" }}
            onChange={(value) => {
              setQuery({ colour: value });
            }}
          />
          <p className="py-1.5 text-sm text-muted">
            {formatNumber(total.functions)} functions, {formatNumber(total.bytes)} bytes of code
          </p>
        </div>
        <div className="mb-3">
          <Legend
            items={
              colourBy === "layer"
                ? LAYERS.map((layer) => ({ label: `Height ${layer}`, token: LAYER_TOKENS[layer] }))
                : KINDS.filter((kind) => kind !== "matched").map((kind) => ({
                    label: KIND_LABELS[kind],
                    token: kind,
                  }))
            }
          />
        </div>
        <Plot
          label="Treemap of every function not matched yet, sized by bytes of code"
          className={SHAPE}
          layout={layout}
          paint={paint}
          paintHover={paintHover}
          pick={pick}
          tooltip={(rect) => {
            const f = functionOf(rect);
            return f && <FunctionFacts f={f} />;
          }}
          onOpen={(rect) => {
            const f = functionOf(rect);
            if (f) void navigate(explorerPath(f));
          }}
        />
      </Card>
      <Card>
        <Details summary="Table">
          <DataTable
            label="What is not matched, by group and height"
            rows={rows}
            rowKey={(row) => row.key}
            indented={(row) => row.part}
            columns={[
              { heading: "Part", text: true, cell: (row) => row.label },
              { heading: "Functions", cell: (row) => formatNumber(row.functions) },
              { heading: "Bytes", cell: (row) => formatNumber(row.bytes) },
              { heading: "Share", cell: (row) => formatPercent(share(row.bytes, total.bytes)) },
            ]}
          />
        </Details>
      </Card>
    </>
  );
}

export default function TreemapPage() {
  const graph = useLoaded(loadGraph);
  return (
    <>
      <PageHeading title="Where the remaining work is">
        Every function not matched yet, sized by its bytes of code and grouped by where it lives and
        its height in the call graph. Select one to open it in the explorer.
      </PageHeading>
      {graph.state === "ready" ? (
        <RemainingWork functions={graph.data} />
      ) : (
        <Waiting failed={graph.state === "failed"} className={SHAPE} />
      )}
    </>
  );
}
