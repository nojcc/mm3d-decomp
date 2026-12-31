import { useLoaderData } from "react-router";

import { DayBars, StepChart } from "../../components/charts.tsx";
import { DataTable } from "../../components/data-table.tsx";
import { Card, PageHeading } from "../../components/ui.tsx";
import { readSite } from "../../data/generated.server.ts";
import {
  formatBytes,
  formatDay,
  formatMinute,
  formatNumber,
  formatPercent,
  share,
} from "../../lib/format.ts";
import type { Day, Tally } from "../../lib/summary.ts";
import { days } from "../../lib/summary.ts";

export function loader() {
  const { headline, history } = readSite();
  return {
    total: headline.total_code,
    days: days(history),
    points: history.flatMap(({ date, matched_code: bytes, matched_functions: functions }) =>
      date ? [{ date, bytes, functions }] : [],
    ),
  };
}

export const shouldRevalidate = () => false;

export function meta() {
  return [{ title: "Progress over time | Majora's Mask 3D decompilation" }];
}

const MEASURES: { key: keyof Tally; what: string; format: (value: number) => string }[] = [
  { key: "bytes", what: "Bytes of code matched", format: formatBytes },
  { key: "functions", what: "Functions matched", format: formatNumber },
];

export default function Progress() {
  const { total, days, points } = useLoaderData<typeof loader>();
  const describeDay = (d: Day) => (
    <>
      <strong className="font-semibold">{formatDay(d.date)}</strong>
      <div>
        {formatNumber(d.added.bytes)} bytes, {formatNumber(d.added.functions)} functions
      </div>
      <div className="text-muted">{formatNumber(d.after.bytes)} bytes in all</div>
    </>
  );
  return (
    <>
      <PageHeading title="Progress over time">
        The game&apos;s code matched, from the progress report at each commit that changed it. The
        compiler&apos;s runtime library and Nintendo&apos;s SDK are left out.
      </PageHeading>
      <div className="grid gap-x-4 lg:grid-cols-2">
        {MEASURES.map(({ key, what, format }) => (
          <Card key={key} title={what}>
            <StepChart
              label={`${what}, in all`}
              points={points.map((p) => ({ ...p, time: Date.parse(p.date), value: p[key] }))}
              format={format}
              formatTime={(time) => formatDay(new Date(time).toISOString())}
              describe={(p) => (
                <>
                  <strong className="font-semibold">{formatMinute(p.date)}</strong>
                  <div>
                    {formatNumber(p.bytes)} bytes ({formatPercent(share(p.bytes, total))})
                  </div>
                  <div>{formatNumber(p.functions)} functions</div>
                </>
              )}
            />
          </Card>
        ))}
        {MEASURES.map(({ key, what, format }) => (
          <Card key={key} title={`${what} each day`}>
            <DayBars
              label={`${what} each day`}
              days={days}
              value={(d) => d.added[key]}
              name={(d) => formatDay(d.date)}
              format={format}
              describe={describeDay}
            />
          </Card>
        ))}
      </div>
      <Card title="Every day with a change">
        <DataTable
          label="Every day with a change, latest first"
          rows={days.filter((d) => d.added.bytes || d.added.functions).reverse()}
          rowKey={(d) => d.date}
          columns={[
            { heading: "Day", text: true, cell: (d) => d.date },
            { heading: "Bytes", cell: (d) => formatNumber(d.added.bytes) },
            { heading: "Functions", cell: (d) => formatNumber(d.added.functions) },
            { heading: "Bytes in all", cell: (d) => formatNumber(d.after.bytes) },
            { heading: "Functions in all", cell: (d) => formatNumber(d.after.functions) },
            { heading: "Of the code", cell: (d) => formatPercent(share(d.after.bytes, total)) },
          ]}
        />
      </Card>
    </>
  );
}
