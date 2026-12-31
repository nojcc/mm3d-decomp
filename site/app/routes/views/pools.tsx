import { useLoaderData } from "react-router";

import type { BarRow } from "../../components/charts.tsx";
import { Bars } from "../../components/charts.tsx";
import { DataTable } from "../../components/data-table.tsx";
import { Card, Legend, PageHeading } from "../../components/ui.tsx";
import { readEvidence, readGraph } from "../../data/generated.server.ts";
import { formatBytes, formatNumber, formatPercent, share } from "../../lib/format.ts";
import type { Pool, Tally } from "../../lib/summary.ts";
import { remainingWork } from "../../lib/summary.ts";

export const loader = () => remainingWork(readGraph(), readEvidence());

export const shouldRevalidate = () => false;

export function meta() {
  return [{ title: "Remaining work by kind | Majora's Mask 3D decompilation" }];
}

function describe(label: string, { bytes, functions }: Tally, left: Tally) {
  return (
    <>
      <strong className="font-semibold">{label}</strong>
      <div>
        {formatNumber(bytes)} bytes in {formatNumber(functions)} functions
      </div>
      <div className="text-muted">
        {formatPercent(share(bytes, left.bytes))} of what is not matched
      </div>
    </>
  );
}

const note = ({ bytes, functions }: Tally) => `${formatBytes(bytes)} · ${formatNumber(functions)}`;

export default function Pools() {
  const { left, pools, sizes } = useLoaderData<typeof loader>();
  const poolRow = (pool: Pool): BarRow => ({
    label: pool.label,
    note: note(pool),
    parts: [
      {
        token: "matched",
        value: pool.bytes - pool.large.bytes,
        describe: describe(pool.label, pool, left),
      },
      {
        token: "written",
        value: pool.large.bytes,
        describe: describe(`${pool.label}, 1 KB or more`, pool.large, left),
      },
    ],
  });
  const tableRows = pools.flatMap((pool) => [
    { key: pool.label, part: false, ...pool },
    ...pool.parts.map((part) => ({ key: `${pool.label}: ${part.label}`, part: true, ...part })),
  ]);
  return (
    <>
      <PageHeading title="Remaining work by kind">
        {formatNumber(left.bytes)} bytes of code in {formatNumber(left.functions)} functions are not
        matched. Each function is counted once, by what there is to work from. A counterpart is a
        function of the Nintendo 64 game or Ocarina of Time 3D whose code looks alike.
      </PageHeading>
      <Card title="Bytes of code by kind">
        <div className="mb-4">
          <Legend
            items={[
              { label: "Functions under 1 KB", token: "matched" },
              { label: "Functions of 1 KB or more", token: "written" },
            ]}
          />
        </div>
        <Bars label="Bytes of code by kind" rows={pools.map(poolRow)} />
      </Card>
      <Card title="No C and no counterpart, by size of function">
        <Bars
          label="No C and no counterpart, by size of function"
          rows={sizes.map(({ label, unaided }) => ({
            label,
            note: note(unaided),
            parts: [
              { token: "matched", value: unaided.bytes, describe: describe(label, unaided, left) },
            ],
          }))}
        />
      </Card>
      <Card title="Matched and left, by size of function">
        <DataTable
          label="Matched and left, by size of function"
          rows={sizes}
          rowKey={(s) => s.label}
          columns={[
            { heading: "Size", text: true, cell: (s) => s.label },
            { heading: "Functions matched", cell: (s) => formatNumber(s.matched.functions) },
            { heading: "Bytes matched", cell: (s) => formatNumber(s.matched.bytes) },
            { heading: "Functions left", cell: (s) => formatNumber(s.left.functions) },
            { heading: "Bytes left", cell: (s) => formatNumber(s.left.bytes) },
            {
              heading: "Matched by bytes",
              cell: (s) => formatPercent(share(s.matched.bytes, s.matched.bytes + s.left.bytes)),
            },
          ]}
        />
      </Card>
      <Card title="Table">
        <DataTable
          label="Every kind and its parts"
          rows={tableRows}
          rowKey={(row) => row.key}
          indented={(row) => row.part}
          columns={[
            { heading: "Kind", text: true, cell: (row) => row.label },
            { heading: "Bytes", cell: (row) => formatNumber(row.bytes) },
            { heading: "Share", cell: (row) => formatPercent(share(row.bytes, left.bytes)) },
            { heading: "Functions", cell: (row) => formatNumber(row.functions) },
          ]}
        />
      </Card>
    </>
  );
}
