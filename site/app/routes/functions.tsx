import { useWindowVirtualizer } from "@tanstack/react-virtual";
import { useLayoutEffect, useMemo, useRef, useState } from "react";
import { Link, useRouteLoaderData } from "react-router";

import { PageHeading, SearchInput, Select, Waiting } from "../components/ui.tsx";
import { loadFunctions, useLoaded } from "../data/client.ts";
import type { Status } from "../data/domain.ts";
import { STATUS_LABELS, STATUSES } from "../data/domain.ts";
import type { GameFunction } from "../data/functions.ts";
import { hex, stem } from "../data/functions.ts";
import { matchesTerm, searchTerm } from "../lib/explore.ts";
import { formatAddress, formatNumber } from "../lib/format.ts";
import { tokenColor } from "../lib/palette.ts";
import { oneOf, useQuery } from "../lib/query.ts";
import type { loader as rootLoader } from "../root.tsx";

export function meta() {
  return [{ title: "Functions | Majora's Mask 3D decompilation" }];
}

const SORTS = ["address", "size", "name"] as const;
type Sort = (typeof SORTS)[number];

const FILTERS = ["all", ...STATUSES] as const;
type Filter = "all" | Status;

const ORDER: Record<Sort, (a: GameFunction, b: GameFunction) => number> = {
  address: (a, b) => a.index - b.index,
  size: (a, b) => b.size - a.size || a.index - b.index,
  name: (a, b) => (a.name < b.name ? -1 : a.name > b.name ? 1 : 0),
};

interface Selection {
  term: string;
  status: Filter;
  sort: Sort;
  unit: string | null;
  from: number;
  to: number;
}

function select(functions: GameFunction[], s: Selection): GameFunction[] {
  const chosen = functions.filter(
    (f) =>
      (s.status === "all" || f.status === s.status) &&
      (s.unit === null || (f.source !== null && stem(f.source) === s.unit)) &&
      f.address + f.size > s.from &&
      f.address < s.to &&
      (!s.term || matchesTerm(f, s.term)),
  );
  return s.sort === "address" ? chosen : chosen.sort(ORDER[s.sort]);
}

function address(text: string | null, otherwise: number): number {
  const value = Number.parseInt(text ?? "", 16);
  return Number.isNaN(value) ? otherwise : value;
}

const COLUMNS =
  "grid grid-cols-[1fr_auto] gap-x-4 sm:grid-cols-[7rem_minmax(0,1fr)_5rem_14rem] items-center px-2";
const ROW_HEIGHT = 52;

function FunctionList({ functions, repo }: { functions: GameFunction[]; repo: string }) {
  const list = useRef<HTMLDivElement>(null);
  const [top, setTop] = useState(0);
  useLayoutEffect(() => {
    setTop(list.current?.offsetTop ?? 0);
  }, []);
  const rows = useWindowVirtualizer({
    count: functions.length,
    estimateSize: () => ROW_HEIGHT,
    overscan: 12,
    scrollMargin: top,
  });
  return (
    <div role="table" aria-label="Functions" aria-rowcount={functions.length + 1}>
      <div role="rowgroup">
        <div role="row" className={`${COLUMNS} py-2 text-sm text-muted`}>
          <span role="columnheader" className="max-sm:hidden">
            Address
          </span>
          <span role="columnheader">Name</span>
          <span role="columnheader" className="text-right">
            Bytes
          </span>
          <span role="columnheader" className="max-sm:hidden">
            Status
          </span>
        </div>
      </div>
      <div ref={list} role="rowgroup" className="relative" style={{ height: rows.getTotalSize() }}>
        {rows.getVirtualItems().map(({ index, start }) => {
          const f = functions[index];
          if (!f) return null;
          return (
            <div
              key={f.index}
              role="row"
              aria-rowindex={index + 2}
              className={`${COLUMNS} absolute inset-x-0 top-0 border-t border-line text-sm`}
              style={{ height: ROW_HEIGHT, transform: `translateY(${start - top}px)` }}
            >
              <span role="cell" className="font-mono text-xs text-muted max-sm:order-3">
                {formatAddress(f.address)}
              </span>
              <span role="cell" className="truncate font-mono text-xs" title={f.name}>
                <Link
                  to={`/views/explorer?f=${hex(f.address)}`}
                  className="text-link hover:underline"
                >
                  {f.name}
                </Link>
              </span>
              <span role="cell" className="text-right tabular-nums">
                {formatNumber(f.size)}
              </span>
              <span
                role="cell"
                className="flex min-w-0 items-center gap-1.5 text-xs text-muted max-sm:order-4"
              >
                <span
                  className="size-2 shrink-0 rounded-full"
                  style={{ background: tokenColor(f.status) }}
                />
                {f.source ? (
                  <a
                    href={`https://github.com/${repo}/blob/main/${f.source}`}
                    title={f.source}
                    className="truncate hover:underline"
                  >
                    {STATUS_LABELS[f.status]}
                  </a>
                ) : (
                  STATUS_LABELS[f.status]
                )}
              </span>
            </div>
          );
        })}
      </div>
    </div>
  );
}

export default function Functions() {
  const repo = useRouteLoaderData<typeof rootLoader>("root")?.repo ?? "";
  const loaded = useLoaded(loadFunctions);
  const [query, setQuery] = useQuery();
  const text = query.get("q") ?? "";
  const status = oneOf(query.get("status"), FILTERS);
  const sort = oneOf(query.get("sort"), SORTS);
  const unit = query.get("unit");
  const from = query.get("from");
  const to = query.get("to");

  const chosen = useMemo(
    () =>
      loaded.state === "ready"
        ? select(loaded.data, {
            term: searchTerm(text),
            status,
            sort,
            unit,
            from: address(from, 0),
            to: address(to, Infinity),
          })
        : [],
    [loaded, text, status, sort, unit, from, to],
  );

  return (
    <>
      <PageHeading title="Functions">
        Every function in the game&apos;s code. A name opens the function in the call graph; the
        status of one with C opens its source file.
      </PageHeading>
      <search className="mb-4 grid gap-3 sm:grid-cols-[1fr_auto_auto]">
        <SearchInput
          label="Search"
          placeholder="Name or address, such as Actor_Kill or 22a4c8"
          value={text}
          onSearch={(q) => {
            setQuery({ q });
          }}
        />
        <Select
          label="Status"
          value={status}
          options={FILTERS}
          labels={{ all: "All", ...STATUS_LABELS }}
          onChange={(value) => {
            setQuery({ status: value === "all" ? null : value });
          }}
        />
        <Select
          label="Sort"
          value={sort}
          options={SORTS}
          labels={{ address: "Address", size: "Size, largest first", name: "Name" }}
          onChange={(value) => {
            setQuery({ sort: value === "address" ? null : value });
          }}
        />
      </search>
      {(unit ?? from ?? to) !== null && (
        <p className="mb-2 text-sm text-muted">
          Only {unit ? `those in ${unit}` : `0x${from ?? "0"} to 0x${to ?? "the end"}`}.{" "}
          <button
            type="button"
            className="cursor-pointer text-link underline"
            onClick={() => {
              setQuery({ unit: null, from: null, to: null });
            }}
          >
            Show all
          </button>
        </p>
      )}
      {loaded.state === "ready" ? (
        <>
          <p className="text-sm text-muted" aria-live="polite">
            {formatNumber(chosen.length)} of {formatNumber(loaded.data.length)} functions
          </p>
          <FunctionList functions={chosen} repo={repo} />
        </>
      ) : (
        <Waiting failed={loaded.state === "failed"} className="h-96" />
      )}
    </>
  );
}
