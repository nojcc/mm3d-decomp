import type { ReactNode } from "react";
import { lazy } from "react";
import { useLoaderData } from "react-router";

import { StepChart } from "../components/charts.tsx";
import { DataTable } from "../components/data-table.tsx";
import { Card, Details, Waiting, WhenNear } from "../components/ui.tsx";
import { loadHistory, useLoaded } from "../data/client.ts";
import { readMilestones, readSite } from "../data/generated.server.ts";
import type { Milestone, Milestones } from "../data/schema.ts";
import { formatDay, formatMinute, formatNumber, formatPercent, share } from "../lib/format.ts";

const CodeMaps = lazy(async () => ({
  default: (await import("../components/code-maps.tsx")).CodeMaps,
}));

export function loader() {
  const { repo, headline, history } = readSite();
  return {
    repo,
    headline,
    milestones: readMilestones(),
    points: history.flatMap(({ date, matched_code, total_code, matched_functions }) =>
      date
        ? [
            {
              date,
              time: Date.parse(date),
              value: share(matched_code, total_code),
              bytes: matched_code,
              functions: matched_functions,
            },
          ]
        : [],
    ),
  };
}

export const shouldRevalidate = () => false;

export function meta() {
  return [
    { title: "Majora's Mask 3D decompilation" },
    {
      name: "description",
      content:
        "Progress of the Majora's Mask 3D decompilation: the game's code rebuilt in C that compiles to the original bytes.",
    },
  ];
}

function Figure({ label, value, note }: { label: string; value: number; note: ReactNode }) {
  return (
    <div className="rounded-lg border border-line p-4">
      <dt className="text-sm text-muted">{label}</dt>
      <dd className="mt-1 text-2xl font-semibold tabular-nums">{formatNumber(value)}</dd>
      <dd className="text-sm text-muted">{note}</dd>
    </div>
  );
}

const MILESTONE_STATUS: Record<Milestone["status"], string> = {
  done: "Done",
  next: "Next",
  overdue: "Overdue",
  unstarted: "Not reached",
};

function MilestoneList({ data }: { data: Milestones }) {
  const { totals, milestones, fetched } = data;
  return (
    <Card
      title="Milestones"
      note={`${formatNumber(totals.completed)} tickets done, ${formatNumber(totals.started)} in progress, ${formatNumber(totals.unstarted + totals.backlog)} still to start. From the project's Linear board on ${formatMinute(fetched)} UTC.`}
    >
      <ul className="grid gap-x-8 gap-y-4 md:grid-cols-2">
        {milestones.map(({ name, status, progress, completed, total }) => (
          <li key={name}>
            <div className="flex items-baseline justify-between gap-3 text-sm">
              <span className="font-medium">{name}</span>
              <span className="shrink-0 text-muted tabular-nums">
                {MILESTONE_STATUS[status]} · {completed} of {total}
              </span>
            </div>
            <div
              role="progressbar"
              aria-label={name}
              aria-valuenow={Math.round(progress)}
              className="mt-1.5 h-1.5 overflow-hidden rounded-full bg-line"
            >
              <div className="h-full rounded-full bg-accent" style={{ width: `${progress}%` }} />
            </div>
          </li>
        ))}
      </ul>
    </Card>
  );
}

function HistoryTable({ repo }: { repo: string }) {
  const history = useLoaded(loadHistory);
  if (history.state !== "ready") {
    return <Waiting failed={history.state === "failed"} className="h-40" />;
  }
  return (
    <DataTable
      label="Every update of the progress report"
      rows={history.data.toReversed()}
      rowKey={(p) => p.commit ?? "uncommitted"}
      columns={[
        { heading: "Date", text: true, cell: (p) => (p.date ? formatMinute(p.date) : "Now") },
        { heading: "Code", cell: (p) => formatPercent(p.matched_code_percent) },
        { heading: "Functions", cell: (p) => formatNumber(p.matched_functions) },
        {
          heading: "Change",
          text: true,
          cell: (p) =>
            p.commit ? (
              <a
                className="text-link hover:underline"
                href={`https://github.com/${repo}/commit/${p.commit}`}
              >
                {p.subject}
              </a>
            ) : (
              p.subject
            ),
        },
      ]}
    />
  );
}

export default function Home() {
  const { repo, headline, milestones, points } = useLoaderData<typeof loader>();
  return (
    <>
      <header className="py-8 sm:py-10">
        <p className="text-sm text-muted">
          The Legend of Zelda: Majora&apos;s Mask 3D · Nintendo 3DS
        </p>
        <h1 className="mt-2 text-3xl font-semibold text-balance sm:text-4xl">
          Rebuilding Majora&apos;s Mask 3D&apos;s code in C
        </h1>
        <p className="mt-3 max-w-3xl text-muted sm:text-lg">
          The game shipped as machine code only. This project writes C that, put through the same
          compiler Grezzo used, produces the very same bytes as the original game. Each function
          that does is matched: its code can now be read, understood and changed.
        </p>
      </header>

      <Card title="Progress">
        <p className="text-5xl font-semibold tabular-nums sm:text-6xl">
          {formatPercent(headline.matched_code_percent)}
        </p>
        <p className="mt-1 text-muted">of the game&apos;s code is matched</p>
        <dl className="mt-5 grid gap-3 sm:grid-cols-3">
          <Figure
            label="Bytes of code matched"
            value={headline.matched_code}
            note={`of ${formatNumber(headline.total_code)}`}
          />
          <Figure
            label="Functions matched"
            value={headline.matched_functions}
            note={`of ${formatNumber(headline.total_functions)}`}
          />
          <Figure
            label="Source files"
            value={headline.source_files}
            note={
              <>
                in <code>src/</code>
              </>
            }
          />
        </dl>
        {headline.apart.length > 0 && (
          <p className="mt-4 text-sm text-muted">
            Counted apart, not in these figures:{" "}
            {headline.apart
              .map(({ name, total_code }) => `${name} (${formatNumber(total_code)} bytes)`)
              .join(", ")}
            .
          </p>
        )}
      </Card>

      {milestones && <MilestoneList data={milestones} />}

      <Card
        title="Code matched over time"
        note="Share of the game's code matched, at each update of the progress report."
      >
        <StepChart
          label="Share of the game's code matched over time"
          points={points}
          format={formatPercent}
          formatTime={(time) => formatDay(new Date(time).toISOString())}
          describe={(p) => (
            <>
              <strong className="font-semibold">{formatPercent(p.value)}</strong>
              <div>
                {formatNumber(p.bytes)} bytes, {formatNumber(p.functions)} functions
              </div>
              <div className="text-muted">{formatMinute(p.date)}</div>
            </>
          )}
        />
        <Details summary="Table">
          <HistoryTable repo={repo} />
        </Details>
      </Card>

      <Card
        title="Map of the code"
        note="Each rectangle is a source file, sized by its bytes of code, or a function with no C yet, kept with the file the evidence points to. Select one to list its functions."
      >
        <WhenNear instead={<Waiting failed={false} className="aspect-[4/5] sm:aspect-[2/1]" />}>
          <CodeMaps />
        </WhenNear>
      </Card>
    </>
  );
}
