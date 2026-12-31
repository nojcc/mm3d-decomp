import { useDeferredValue, useEffect, useMemo, useRef, useState } from "react";
import { Link, useNavigate } from "react-router";

import { explorerPath, FunctionFacts } from "../../components/function-facts.tsx";
import { Tooltip } from "../../components/tooltip.tsx";
import { Card, Field, Legend, PageHeading, Select, Waiting } from "../../components/ui.tsx";
import { loadGraph, useLoaded } from "../../data/client.ts";
import { KIND_LABELS, KINDS, STATUS_LABELS } from "../../data/domain.ts";
import type { GraphFunction } from "../../data/functions.ts";
import type { Column } from "../../lib/explore.ts";
import { exploreFrom, matchesTerm, searchTerm } from "../../lib/explore.ts";
import { formatAddress, formatNumber } from "../../lib/format.ts";
import { tokenColor } from "../../lib/palette.ts";
import { oneOf, useQuery } from "../../lib/query.ts";

export function meta() {
  return [{ title: "Call graph explorer | Majora's Mask 3D decompilation" }];
}

const LEVELS = ["2", "1", "3"] as const;
const LIMITS = ["30", "15", "60"] as const;
const SUGGESTIONS = 20;

function FunctionSearch({ functions }: { functions: GraphFunction[] }) {
  const navigate = useNavigate();
  const [text, setText] = useState("");
  const [active, setActive] = useState(0);
  const term = searchTerm(useDeferredValue(text));
  const found = useMemo(
    () =>
      term
        ? functions
            .filter((f) => matchesTerm(f, term))
            .sort((a, b) => b.callers.length - a.callers.length)
            .slice(0, SUGGESTIONS)
        : [],
    [functions, term],
  );
  const open = (f: GraphFunction | undefined) => {
    if (!f) return;
    setText("");
    void navigate(explorerPath(f), { preventScrollReset: true });
  };
  return (
    <div className="relative min-w-0 flex-1 basis-64">
      <Field label="Find a function">
        <input
          type="search"
          role="combobox"
          aria-expanded={found.length > 0}
          aria-controls="found"
          aria-activedescendant={found.length ? `found-${active}` : undefined}
          autoComplete="off"
          spellCheck={false}
          placeholder="Name or address, such as Math_SinU or 229298"
          className="w-full rounded-md border border-axis bg-raised px-2.5 py-1.5 text-sm text-ink outline-accent focus-visible:outline-2"
          value={text}
          onChange={(event) => {
            setText(event.target.value);
            setActive(0);
          }}
          onKeyDown={(event) => {
            if (event.key === "Enter") open(found[active]);
            else if (event.key === "Escape") setText("");
            else if (event.key === "ArrowDown") setActive(Math.min(active + 1, found.length - 1));
            else if (event.key === "ArrowUp") setActive(Math.max(active - 1, 0));
            else return;
            event.preventDefault();
          }}
        />
      </Field>
      {term && (
        <ul
          id="found"
          role="listbox"
          aria-label="Functions found"
          className="absolute inset-x-0 top-full z-10 mt-1 max-h-80 overflow-auto rounded-md border border-axis bg-raised shadow-lg"
        >
          {found.map((f, i) => (
            <li
              key={f.index}
              id={`found-${i}`}
              role="option"
              aria-selected={i === active}
              className={`flex cursor-pointer items-center gap-2 px-2.5 py-1.5 text-sm hover:bg-line ${
                i === active ? "bg-line" : ""
              }`}
              onClick={() => {
                open(f);
              }}
            >
              <Dot f={f} />
              <span className="min-w-0 flex-1 truncate">{f.name}</span>
              <span className="shrink-0 text-xs text-muted">
                {formatNumber(f.callers.length)} callers
              </span>
            </li>
          ))}
          {!found.length && <li className="px-2.5 py-1.5 text-sm text-muted">No match</li>}
        </ul>
      )}
    </div>
  );
}

function Dot({ f, size = 10 }: { f: GraphFunction; size?: number }) {
  return (
    <span
      className="shrink-0 rounded-full"
      style={{ width: size, height: size, background: tokenColor(f.kind) }}
    />
  );
}

function columnTitle({ level }: Column): string {
  if (level === 0) return "Function";
  const what = level < 0 ? "Callers" : "Callees";
  const away = Math.abs(level);
  return away === 1 ? what : `${what}, ${away} levels away`;
}

const ROW = 26;
const COLUMN = 180;
const TOP = 28;
const dotSize = (f: GraphFunction) => Math.min(20, Math.max(6, Math.sqrt(f.size) / 1.6));

function Graph({ columns }: { columns: Column[] }) {
  const [hover, setHover] = useState<{ f: GraphFunction; x: number; y: number } | null>(null);
  const longest = Math.max(...columns.map((c) => c.functions.length + (c.hidden ? 1 : 0)));
  const height = TOP + Math.max(longest * ROW, 200);
  const share = 100 / columns.length;
  const places = new Map(
    columns.flatMap(({ functions, hidden }, column) => {
      const top = TOP + (height - TOP - (functions.length + (hidden ? 1 : 0)) * ROW) / 2;
      return functions.map((f, row) => [f, { column, y: top + row * ROW }] as const);
    }),
  );
  const lines = [...places].flatMap(([f, from]) =>
    f.callees.flatMap((callee) => {
      const to = places.get(callee);
      return to && to.column > from.column ? [{ f, callee, from, to }] : [];
    }),
  );
  return (
    <div className="overflow-x-auto">
      <div className="relative" style={{ height, minWidth: columns.length * COLUMN }}>
        <svg
          viewBox={`0 0 100 ${height}`}
          preserveAspectRatio="none"
          className="absolute inset-0 size-full"
          aria-hidden
        >
          {lines.map(({ f, callee, from, to }) => {
            const [x0, x1] = [from.column * share + 1, to.column * share + 0.6];
            const [y0, y1] = [from.y + ROW / 2, to.y + ROW / 2];
            const lit = hover?.f === f || hover?.f === callee;
            return (
              <path
                key={`${f.index}-${callee.index}`}
                d={`M${x0} ${y0}C${(x0 + x1) / 2} ${y0} ${(x0 + x1) / 2} ${y1} ${x1} ${y1}`}
                vectorEffect="non-scaling-stroke"
                className={`fill-none ${lit ? "stroke-ink stroke-[1.5]" : hover ? "stroke-line" : "stroke-axis"}`}
              />
            );
          })}
        </svg>
        {columns.map((column, i) => (
          <div
            key={column.level}
            className="absolute top-0 text-xs text-muted"
            style={{ left: `${i * share}%` }}
          >
            {columnTitle(column)}
            {column.hidden > 0 && (
              <span
                className="absolute left-0 whitespace-nowrap"
                style={{
                  top: height - (height - TOP - (column.functions.length + 1) * ROW) / 2 - ROW + 5,
                }}
              >
                and {formatNumber(column.hidden)} more
              </span>
            )}
          </div>
        ))}
        {[...places].map(([f, { column, y }]) => (
          <Link
            key={f.index}
            to={explorerPath(f)}
            preventScrollReset
            className={`absolute flex items-center gap-1.5 rounded-sm text-xs outline-accent focus-visible:outline-2 ${
              columns[column]?.level === 0 ? "font-semibold" : ""
            }`}
            style={{ left: `${column * share}%`, top: y, height: ROW, maxWidth: `${share - 1}%` }}
            onPointerMove={(event) => {
              if (event.pointerType === "mouse") {
                setHover({ f, x: event.clientX, y: event.clientY });
              }
            }}
            onPointerLeave={() => {
              setHover(null);
            }}
            onClick={() => {
              setHover(null);
            }}
          >
            <Dot f={f} size={dotSize(f)} />
            <span className="truncate rounded-xs bg-surface/80 px-0.5">{f.name}</span>
          </Link>
        ))}
      </div>
      {hover && (
        <Tooltip x={hover.x} y={hover.y}>
          <FunctionFacts f={hover.f} />
        </Tooltip>
      )}
    </div>
  );
}

/** The same columns one below the other, for narrow screens. */
function Lists({ columns }: { columns: Column[] }) {
  return columns
    .filter((column) => column.level !== 0)
    .sort((a, b) => Math.abs(a.level) - Math.abs(b.level) || a.level - b.level)
    .map((column) => (
      <section key={column.level} className="mt-4 first:mt-0">
        <h3 className="text-sm font-medium text-muted">
          {columnTitle(column)} ({formatNumber(column.functions.length + column.hidden)})
        </h3>
        <ul>
          {column.functions.map((f) => (
            <li key={f.index} className="border-t border-line">
              <Link to={explorerPath(f)} className="flex items-center gap-2 py-2.5 text-sm">
                <Dot f={f} />
                <span className="min-w-0 flex-1 truncate">{f.name}</span>
                <span className="text-xs text-muted">{formatNumber(f.size)} B</span>
              </Link>
            </li>
          ))}
        </ul>
        {column.hidden > 0 && (
          <p className="border-t border-line py-2 text-sm text-muted">
            and {formatNumber(column.hidden)} more
          </p>
        )}
      </section>
    ));
}

const linksEachWay = (f: GraphFunction) => Math.min(f.callers.length, f.callees.length);

function Explorer({ functions }: { functions: GraphFunction[] }) {
  const [query, setQuery] = useQuery();
  const levels = oneOf(query.get("levels"), LEVELS);
  const limit = oneOf(query.get("limit"), LIMITS);
  const address = Number.parseInt(query.get("f") ?? "", 16);
  const centre = useMemo(
    () =>
      functions.find((f) => f.address === address) ??
      // to start with, a function with much to show on both sides
      functions.reduce((a, b) => (linksEachWay(b) > linksEachWay(a) ? b : a)),
    [functions, address],
  );
  const columns = useMemo(
    () => exploreFrom(centre, Number(levels), Number(limit)),
    [centre, levels, limit],
  );
  const heading = useRef<HTMLHeadingElement>(null);
  const shown = useRef(centre);
  useEffect(() => {
    // tell a screen reader that the page now shows another function
    if (shown.current !== centre) heading.current?.focus({ preventScroll: true });
    shown.current = centre;
  }, [centre]);

  return (
    <>
      <div className="mb-4 flex flex-wrap items-end gap-3">
        <FunctionSearch functions={functions} />
        <Select
          label="Levels"
          value={levels}
          options={LEVELS}
          onChange={(value) => {
            setQuery({ levels: value });
          }}
        />
        <Select
          label="In a column"
          value={limit}
          options={LIMITS}
          onChange={(value) => {
            setQuery({ limit: value });
          }}
        />
      </div>
      <Card>
        <h2 ref={heading} tabIndex={-1} className="font-semibold wrap-anywhere outline-none">
          {centre.name}
        </h2>
        <p className="mt-1 mb-3 text-sm text-muted">
          {formatAddress(centre.address)} · {formatNumber(centre.size)} bytes ·{" "}
          {STATUS_LABELS[centre.status]} · called by {formatNumber(centre.callers.length)}, calls{" "}
          {formatNumber(centre.callees.length)} · height {centre.height} · {centre.file}
        </p>
        <div className="mb-4">
          <Legend items={KINDS.map((kind) => ({ label: KIND_LABELS[kind], token: kind }))} />
        </div>
        <div className="max-md:hidden">
          <Graph columns={columns} />
        </div>
        <div className="md:hidden">
          <Lists columns={columns} />
        </div>
      </Card>
    </>
  );
}

export default function ExplorerPage() {
  const graph = useLoaded(loadGraph);
  return (
    <>
      <PageHeading title="Call graph explorer">
        What calls a function is to its left and what it calls to its right, a few levels out. A
        larger dot is more code. Select any function to move to it.
      </PageHeading>
      {graph.state === "ready" ? (
        <Explorer functions={graph.data} />
      ) : (
        <Waiting failed={graph.state === "failed"} className="h-[40rem]" />
      )}
    </>
  );
}
