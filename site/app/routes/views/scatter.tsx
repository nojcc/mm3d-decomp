import { useCallback, useMemo, useState } from "react";
import { Link, useNavigate } from "react-router";

import { DataTable } from "../../components/data-table.tsx";
import { explorerPath, FunctionFacts } from "../../components/function-facts.tsx";
import type { Size } from "../../components/plot.tsx";
import { Plot } from "../../components/plot.tsx";
import { Card, Checkbox, Details, PageHeading, Waiting } from "../../components/ui.tsx";
import { loadGraph, useLoaded } from "../../data/client.ts";
import type { Kind } from "../../data/domain.ts";
import { KIND_LABELS, KINDS, LARGE, MANY_CALLERS } from "../../data/domain.ts";
import type { GraphFunction } from "../../data/functions.ts";
import { formatAddress, formatNumber } from "../../lib/format.ts";
import type { Palette } from "../../lib/palette.ts";
import { tokenColor } from "../../lib/palette.ts";
import { isMuchCalled, tally } from "../../lib/summary.ts";

export function meta() {
  return [{ title: "Size and callers | Majora's Mask 3D decompilation" }];
}

const SHAPE = "aspect-[3/4] sm:aspect-[5/3]";
const PAD = { left: 44, right: 12, top: 10, bottom: 38 };
const SMALLEST = 4; // bytes: the least a function can be
const REACH = 8; // pixels from a point that still count as on it

interface Point {
  f: GraphFunction;
  x: number;
  y: number;
}

interface Scatter {
  points: Point[];
  x: (bytes: number) => number;
  y: (callers: number) => number;
}

/** A small shift, always the same for a function, so that equal values do not hide each other. */
const jitter = (seed: number) => ((Math.imul(seed, 2654435761) >>> 0) / 2 ** 32 - 0.5) * 5;

function scatterOf(functions: GraphFunction[], { width, height }: Size): Scatter {
  const largest = Math.log(Math.max(...functions.map((f) => f.size)) / SMALLEST);
  const most = Math.log1p(Math.max(...functions.map((f) => f.callers.length)));
  const x = (bytes: number) =>
    PAD.left +
    ((width - PAD.left - PAD.right) * Math.log(Math.max(bytes, SMALLEST) / SMALLEST)) / largest;
  const y = (callers: number) =>
    height - PAD.bottom - ((height - PAD.top - PAD.bottom) * Math.log1p(callers)) / most;
  return {
    points: functions.map((f) => ({
      f,
      x: x(f.size) + jitter(f.address),
      y: y(f.callers.length) + jitter(f.address ^ 0x55555555),
    })),
    x,
    y,
  };
}

function paintAxes(
  context: CanvasRenderingContext2D,
  { x, y }: Scatter,
  palette: Palette,
  { width, height }: Size,
) {
  context.fillStyle = palette.muted;
  context.strokeStyle = palette.line;
  context.lineWidth = 1;
  context.textBaseline = "middle";
  const line = (...[x0, y0, x1, y1]: [number, number, number, number]) => {
    context.beginPath();
    context.moveTo(x0, y0);
    context.lineTo(x1, y1);
    context.stroke();
  };
  context.textAlign = "center";
  for (const bytes of [4, 16, 64, 256, 1024, 4096, 16384]) {
    if (x(bytes) > width - PAD.right) break;
    line(x(bytes), PAD.top, x(bytes), height - PAD.bottom);
    const label = bytes < 1024 ? String(bytes) : `${bytes / 1024}K`;
    context.fillText(label, x(bytes), height - PAD.bottom + 12);
  }
  context.fillText("Bytes of code", (width + PAD.left) / 2, height - 8);
  context.textAlign = "right";
  for (const callers of [0, 1, 3, 10, 30, 100, 300, 1000]) {
    if (y(callers) < PAD.top) break;
    line(PAD.left, y(callers), width - PAD.right, y(callers));
    context.fillText(String(callers), PAD.left - 6, y(callers));
  }
  context.save();
  context.translate(8, (height - PAD.bottom + PAD.top) / 2);
  context.rotate(-Math.PI / 2);
  context.textAlign = "center";
  context.fillText("Callers", 0, 0);
  context.restore();
  context.setLineDash([4, 4]);
  context.strokeStyle = palette.muted;
  context.strokeRect(PAD.left, PAD.top, x(LARGE) - PAD.left, y(MANY_CALLERS) - PAD.top);
  context.setLineDash([]);
}

function circle(context: CanvasRenderingContext2D, { x, y }: Point, radius: number) {
  context.beginPath();
  context.arc(x, y, radius, 0, 2 * Math.PI);
}

function ScatterPlot({ functions }: { functions: GraphFunction[] }) {
  const navigate = useNavigate();
  const [hidden, setHidden] = useState<ReadonlySet<Kind>>(new Set());
  const [onlyMuchCalled, setOnlyMuchCalled] = useState(false);
  const muchCalled = useMemo(
    () => functions.filter(isMuchCalled).sort((a, b) => b.callers.length - a.callers.length),
    [functions],
  );
  const ringed = useMemo(() => new Set(muchCalled), [muchCalled]);
  const counts = useMemo(() => Map.groupBy(functions, (f) => f.kind), [functions]);
  const layout = useCallback((size: Size) => scatterOf(functions, size), [functions]);

  const paint = useCallback(
    (context: CanvasRenderingContext2D, scatter: Scatter, palette: Palette, size: Size) => {
      paintAxes(context, scatter, palette, size);
      context.globalAlpha = onlyMuchCalled ? 0.12 : 0.75;
      for (const kind of KINDS.toReversed()) {
        if (hidden.has(kind)) continue;
        context.fillStyle = palette[kind];
        for (const { f, x, y } of scatter.points) {
          if (f.kind === kind && !ringed.has(f)) context.fillRect(x - 1.5, y - 1.5, 3, 3);
        }
      }
      context.globalAlpha = 1;
      context.lineWidth = 1;
      context.strokeStyle = palette.ink;
      for (const point of scatter.points) {
        if (!ringed.has(point.f) || hidden.has(point.f.kind)) continue;
        circle(context, point, 2.5);
        context.fillStyle = palette[point.f.kind];
        context.fill();
        context.stroke();
      }
    },
    [hidden, onlyMuchCalled, ringed],
  );

  const paintHover = useCallback(
    (context: CanvasRenderingContext2D, _: Scatter, point: Point, palette: Palette) => {
      circle(context, point, 6);
      context.lineWidth = 2;
      context.strokeStyle = palette.ink;
      context.stroke();
    },
    [],
  );

  const pick = useCallback(
    (scatter: Scatter, x: number, y: number) => {
      let nearest: Point | null = null;
      let least = REACH ** 2;
      for (const point of scatter.points) {
        const distance = (point.x - x) ** 2 + (point.y - y) ** 2;
        if (distance < least && !hidden.has(point.f.kind)) {
          nearest = point;
          least = distance;
        }
      }
      return nearest;
    },
    [hidden],
  );

  const total = tally(muchCalled);
  return (
    <>
      <Card>
        <fieldset className="mb-4 flex flex-wrap gap-x-5 gap-y-2">
          <legend className="sr-only">Functions to show</legend>
          {KINDS.map((kind) => (
            <Checkbox
              key={kind}
              label={
                <span className="flex items-center gap-1.5">
                  <span className="size-2.5 rounded-sm" style={{ background: tokenColor(kind) }} />
                  {KIND_LABELS[kind]} ({formatNumber(counts.get(kind)?.length ?? 0)})
                </span>
              }
              checked={!hidden.has(kind)}
              onChange={(shown) => {
                const next = new Set(hidden);
                if (shown) next.delete(kind);
                else next.add(kind);
                setHidden(next);
              }}
            />
          ))}
          <Checkbox
            label="Fade all but the ringed functions"
            checked={onlyMuchCalled}
            onChange={setOnlyMuchCalled}
          />
        </fieldset>
        <Plot
          label="Every function by bytes of code and number of callers"
          className={SHAPE}
          layout={layout}
          paint={paint}
          paintHover={paintHover}
          pick={pick}
          tooltip={({ f }) => <FunctionFacts f={f} />}
          onOpen={({ f }) => {
            void navigate(explorerPath(f));
          }}
        />
      </Card>
      <Card>
        <Details
          summary={`The ringed functions: ${formatNumber(total.functions)}, ${formatNumber(total.bytes)} bytes`}
        >
          <DataTable
            label="The ringed functions"
            rows={muchCalled}
            rowKey={(f) => f.index}
            columns={[
              {
                heading: "Function",
                text: true,
                cell: (f) => (
                  <Link className="text-link hover:underline" to={explorerPath(f)}>
                    {f.name}
                  </Link>
                ),
              },
              { heading: "Address", cell: (f) => formatAddress(f.address) },
              { heading: "Bytes", cell: (f) => formatNumber(f.size) },
              { heading: "Callers", cell: (f) => formatNumber(f.callers.length) },
              { heading: "Height", cell: (f) => f.height },
              { heading: "File", text: true, cell: (f) => f.file },
            ]}
          />
        </Details>
      </Card>
    </>
  );
}

export default function ScatterPage() {
  const graph = useLoaded(loadGraph);
  return (
    <>
      <PageHeading title="Size and callers">
        Every function by its bytes of code and how many functions call it, both on log scales.
        Those under 1 KB with {MANY_CALLERS} or more callers and no C yet are ringed. Select one to
        open it in the explorer.
      </PageHeading>
      {graph.state === "ready" ? (
        <ScatterPlot functions={graph.data} />
      ) : (
        <Waiting failed={graph.state === "failed"} className={SHAPE} />
      )}
    </>
  );
}
