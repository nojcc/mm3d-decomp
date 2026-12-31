import { useState } from "react";
import { useLoaderData } from "react-router";

import type { BarRow } from "../../components/charts.tsx";
import { Bars } from "../../components/charts.tsx";
import { DataTable } from "../../components/data-table.tsx";
import { Card, Checkbox, Details, Legend, PageHeading } from "../../components/ui.tsx";
import type { Kind } from "../../data/domain.ts";
import { KIND_LABELS, KINDS, STATUSES } from "../../data/domain.ts";
import { readGraph } from "../../data/generated.server.ts";
import { formatBytes, formatNumber, formatPercent, share } from "../../lib/format.ts";
import type { HeightRow, Tally } from "../../lib/summary.ts";
import { pyramid } from "../../lib/summary.ts";

export const loader = () => pyramid(readGraph());

export const shouldRevalidate = () => false;

export function meta() {
  return [{ title: "The pyramid | Majora's Mask 3D decompilation" }];
}

const MEASURES: { key: keyof Tally; title: string }[] = [
  { key: "bytes", title: "Bytes of code" },
  { key: "functions", title: "Functions" },
];

export default function Pyramid() {
  const all = useLoaderData<typeof loader>();
  const [library, setLibrary] = useState(false);
  const kinds: readonly Kind[] = library ? KINDS : STATUSES;
  const total = (row: HeightRow, key: keyof Tally) =>
    kinds.reduce((sum, kind) => sum + row.kinds[kind][key], 0);
  const rows = all.filter((row) => total(row, "functions")).reverse();

  const bar = (row: HeightRow, key: keyof Tally): BarRow => ({
    label: String(row.height),
    note: `${formatPercent(share(row.kinds.matched[key], total(row, key)))} matched`,
    parts: kinds.map((kind) => ({
      token: kind,
      value: row.kinds[kind][key],
      describe: (
        <>
          <strong className="font-semibold">
            Height {row.height}: {KIND_LABELS[kind]}
          </strong>
          <div>
            {formatNumber(row.kinds[kind].functions)} functions,{" "}
            {formatBytes(row.kinds[kind].bytes)}
          </div>
        </>
      ),
    })),
  });

  return (
    <>
      <PageHeading title="The pyramid">
        Every function by its height in the call graph. A function at height 0 calls nothing; each
        level up calls something one level below.
      </PageHeading>
      <div className="mb-4 flex flex-wrap items-center gap-x-6 gap-y-2">
        <Checkbox label="Include the runtime and SDK" checked={library} onChange={setLibrary} />
        <Legend items={kinds.map((kind) => ({ label: KIND_LABELS[kind], token: kind }))} />
      </div>
      <div className="grid gap-x-4 lg:grid-cols-2">
        {MEASURES.map(({ key, title }) => (
          <Card key={key} title={title}>
            <Bars short label={`${title} by height`} rows={rows.map((row) => bar(row, key))} />
          </Card>
        ))}
      </div>
      <Card>
        <Details summary="Table">
          <DataTable
            label="Bytes and functions by height"
            rows={rows.toReversed()}
            rowKey={(row) => row.height}
            columns={[
              { heading: "Height", text: true, cell: (row) => row.height },
              { heading: "Functions", cell: (row) => formatNumber(total(row, "functions")) },
              { heading: "Bytes", cell: (row) => formatNumber(total(row, "bytes")) },
              ...kinds.map((kind) => ({
                heading: `${KIND_LABELS[kind]} (bytes)`,
                cell: (row: HeightRow) => formatNumber(row.kinds[kind].bytes),
              })),
            ]}
          />
        </Details>
      </Card>
    </>
  );
}
