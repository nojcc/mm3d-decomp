/** The landing page's maps of the code: by file, and by address. */
import { useCallback, useMemo } from "react";
import { useNavigate } from "react-router";

import { loadFunctions, useLoaded } from "../data/client.ts";
import type { GameFunction } from "../data/functions.ts";
import { hex } from "../data/functions.ts";
import type { AddressSquare, MapItem } from "../lib/code-map.ts";
import { addressSquares, mapFilter, mapItems, SQUARE } from "../lib/code-map.ts";
import { formatAddress, formatBytes, formatNumber, formatPercent, share } from "../lib/format.ts";
import type { Palette, Token } from "../lib/palette.ts";
import { useQuery } from "../lib/query.ts";
import type { TreemapNode } from "../lib/treemap.ts";
import { folderTree, isLeaf, layoutTreemap, leafAt } from "../lib/treemap.ts";
import type { Size } from "./plot.tsx";
import { Plot } from "./plot.tsx";
import { Legend, SearchInput, Waiting } from "./ui.tsx";

type Rect = TreemapNode<MapItem>;

const TREEMAP_SHAPE = "aspect-[4/5] sm:aspect-[2/1]";
const SQUARES_SHAPE = "aspect-[32/41] sm:aspect-[64/21]";

function itemOf(rect: Rect): MapItem | null {
  return isLeaf(rect.data) ? rect.data.item : null;
}

const mix = (palette: Palette, to: Token, percent: number) =>
  `color-mix(in srgb, ${palette[to]} ${percent}%, ${palette.library})`;

function Treemap({ functions }: { functions: GameFunction[] }) {
  const navigate = useNavigate();
  const [query, setQuery] = useQuery();
  const text = query.get("filter") ?? "";
  const root = useMemo(() => folderTree(mapItems(functions)), [functions]);
  const layout = useCallback(
    ({ width, height }: Size) => layoutTreemap(root, width, height),
    [root],
  );
  const filter = useMemo(() => mapFilter(text), [text]);

  const paint = useCallback(
    (context: CanvasRenderingContext2D, layout: Rect, palette: Palette) => {
      for (const rect of layout.leaves()) {
        const item = itemOf(rect);
        if (!item) continue;
        const width = rect.x1 - rect.x0;
        const height = rect.y1 - rect.y0;
        const matched = Math.floor(share(item.matched, item.size));
        context.globalAlpha = filter && !filter(item) ? 0.12 : 1;
        context.fillStyle =
          matched === 100
            ? palette.matched
            : matched
              ? mix(palette, "matched", matched)
              : palette.library;
        // a gap between rectangles, but never the whole of a small one
        const gap = Math.min(0.75, width / 4, height / 4);
        context.fillRect(rect.x0, rect.y0, width - gap, height - gap);
      }
      context.globalAlpha = 1;
      context.strokeStyle = palette.surface;
      context.lineWidth = 1.5;
      layout.each((node) => {
        if (node.children) {
          context.strokeRect(node.x0, node.y0, node.x1 - node.x0, node.y1 - node.y0);
        }
      });
    },
    [filter],
  );

  const paintHover = useCallback(
    (context: CanvasRenderingContext2D, _: Rect, rect: Rect, palette: Palette) => {
      context.strokeStyle = palette.ink;
      context.lineWidth = 2;
      context.strokeRect(rect.x0, rect.y0, rect.x1 - rect.x0, rect.y1 - rect.y0);
    },
    [],
  );

  const pick = useCallback(
    (layout: Rect, x: number, y: number) => {
      const rect = leafAt(layout, x, y);
      const item = rect && itemOf(rect);
      return item && (!filter || filter(item)) ? rect : null;
    },
    [filter],
  );

  return (
    <>
      <div className="mb-3">
        <SearchInput
          label="Filter"
          placeholder="camera <70% >10kb"
          value={text}
          onSearch={(filter) => {
            setQuery({ filter });
          }}
        />
      </div>
      <Plot
        label="Treemap of the game's code, a rectangle for each file and each function in none yet"
        className={TREEMAP_SHAPE}
        layout={layout}
        paint={paint}
        paintHover={paintHover}
        pick={pick}
        tooltip={(rect) => {
          const item = itemOf(rect);
          return (
            item && (
              <>
                <strong className="font-semibold">{item.path}</strong>
                <div className="text-muted">
                  {formatBytes(item.size)}, {formatPercent(share(item.matched, item.size))} matched
                </div>
              </>
            )
          );
        }}
        onOpen={(rect) => {
          const item = itemOf(rect);
          if (item) void navigate(`/functions?${item.query}`);
        }}
      />
    </>
  );
}

const SQUARE_TOKENS = ["scale-0", "scale-1", "scale-2", "scale-3", "scale-4"] as const;

/** 0 for a square with nothing matched, then 1 to 4 by quarters. */
function level({ code, matched }: AddressSquare): number {
  return matched ? Math.min(4, Math.max(1, Math.ceil((4 * matched) / code))) : 0;
}

function gridOf({ width, height }: Size) {
  const columns = width > height ? 64 : 32;
  return { columns, step: width / columns };
}

type Grid = ReturnType<typeof gridOf>;

function squareAt({ columns, step }: Grid, { index }: AddressSquare) {
  const gap = step / 6;
  return [
    (index % columns) * step,
    Math.floor(index / columns) * step,
    step - gap,
    step - gap,
  ] as const;
}

function AddressMap({ functions }: { functions: GameFunction[] }) {
  const navigate = useNavigate();
  const squares = useMemo(() => addressSquares(functions), [functions]);
  const paint = useCallback(
    (context: CanvasRenderingContext2D, grid: Grid, palette: Palette) => {
      for (const square of squares) {
        context.fillStyle = palette[SQUARE_TOKENS[level(square)] ?? "scale-0"];
        context.fillRect(...squareAt(grid, square));
      }
    },
    [squares],
  );
  const paintHover = useCallback(
    (context: CanvasRenderingContext2D, grid: Grid, square: AddressSquare, palette: Palette) => {
      context.strokeStyle = palette.ink;
      context.lineWidth = 1.5;
      context.strokeRect(...squareAt(grid, square));
    },
    [],
  );
  const pick = useCallback(
    ({ columns, step }: Grid, x: number, y: number) =>
      x < 0 || x >= columns * step
        ? null
        : (squares[Math.floor(y / step) * columns + Math.floor(x / step)] ?? null),
    [squares],
  );
  return (
    <Plot
      label={`Map of the game's code by address, ${squares.length} squares of 4 KB`}
      className={SQUARES_SHAPE}
      layout={gridOf}
      paint={paint}
      paintHover={paintHover}
      pick={pick}
      tooltip={({ address, code, matched }) => (
        <>
          <strong className="font-semibold">{formatPercent(share(matched, code))} matched</strong>
          <div>
            {formatAddress(address)} to {formatAddress(address + SQUARE)}
          </div>
          <div className="text-muted">
            {formatNumber(matched)} of {formatNumber(code)} bytes of code
          </div>
        </>
      )}
      onOpen={({ address }) => {
        void navigate(`/functions?from=${hex(address)}&to=${hex(address + SQUARE)}`);
      }}
    />
  );
}

/** Both maps. */
export function CodeMaps() {
  const loaded = useLoaded(loadFunctions);
  const failed = loaded.state === "failed";

  return (
    <>
      {loaded.state === "ready" ? (
        <Treemap functions={loaded.data} />
      ) : (
        <Waiting failed={failed} className={TREEMAP_SHAPE} />
      )}
      <div className="mt-3">
        <Legend
          items={[
            { label: "Matched", token: "matched" },
            { label: "Not matched yet", token: "library" },
            { label: "Partly matched files are in between" },
          ]}
        />
      </div>
      <h3 className="mt-8 font-semibold">By address</h3>
      <p className="mt-1 mb-4 text-sm text-muted">
        The same code in the order it has in the game. Each square is 4 KB.
      </p>
      {loaded.state === "ready" ? (
        <AddressMap functions={loaded.data} />
      ) : (
        <Waiting failed={failed} className={SQUARES_SHAPE} />
      )}
      <div className="mt-3">
        <Legend
          items={["Nothing matched", "Up to 25%", "Up to 50%", "Up to 75%", "Over 75%"].map(
            (label, i) => ({ label, token: SQUARE_TOKENS[i] ?? "scale-0" }),
          )}
        />
      </div>
    </>
  );
}
