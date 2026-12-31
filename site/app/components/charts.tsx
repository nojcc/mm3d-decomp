/** Charts made of ordinary elements. They fit any width, so they are complete in the prerendered page. */
import type { PointerEvent, ReactNode } from "react";
import { useState } from "react";

import type { Token } from "../lib/palette.ts";
import { tokenColor } from "../lib/palette.ts";
import { niceTicks } from "../lib/scale.ts";
import { Tooltip } from "./tooltip.tsx";

const percent = (part: number, whole: number) => `${(100 * part) / whole}%`;

interface Hint {
  content: ReactNode;
  x: number;
  y: number;
}

/** A tooltip and the handlers that show it over an element. */
function useHint() {
  const [hint, setHint] = useState<Hint | null>(null);
  const show = (content: ReactNode) => (event: PointerEvent) => {
    setHint({ content, x: event.clientX, y: event.clientY });
  };
  const over = (content: ReactNode) => ({
    onPointerMove: show(content),
    onPointerDown: show(content),
    onPointerLeave: () => {
      setHint(null);
    },
  });
  const tooltip = hint && (
    <Tooltip x={hint.x} y={hint.y}>
      {hint.content}
    </Tooltip>
  );
  return { over, tooltip };
}

interface FrameProps {
  label: string;
  max: number;
  format: (value: number) => string;
  /** Labels under the chart, each at a share of its width from 0 to 1. */
  dates: { at: number; label: string }[];
  children: (top: number) => ReactNode;
}

/** The axes of a chart over time. */
function TimeFrame({ label, max, format, dates, children }: FrameProps) {
  const ticks = niceTicks(max);
  const top = ticks.at(-1) ?? 1;
  return (
    <figure aria-label={label} className="pt-2 text-xs text-muted tabular-nums">
      <div className="relative ml-14 h-56">
        {ticks.map((tick) => (
          <div
            key={tick}
            className={`absolute inset-x-0 border-t ${tick ? "border-line" : "border-axis"}`}
            style={{ bottom: percent(tick, top) }}
          >
            <span className="absolute right-full mr-2 -translate-y-1/2 whitespace-nowrap">
              {format(tick)}
            </span>
          </div>
        ))}
        {children(top)}
      </div>
      <div className="relative mt-1.5 ml-14 h-4">
        {dates.map(({ at, label: date }, i) => (
          <span
            key={date}
            className={`absolute whitespace-nowrap ${
              i === 0 ? "" : at > 0.95 ? "-translate-x-full" : "-translate-x-1/2"
            } ${i % 2 ? "max-sm:hidden" : ""}`}
            style={{ left: percent(at, 1) }}
          >
            {date}
          </span>
        ))}
      </div>
    </figure>
  );
}

/** About `count` items spread evenly over a list, the first and last among them. */
function spread<T>(items: T[], count: number): { item: T; index: number }[] {
  const steps = Math.min(count, items.length) - 1;
  const picked = Array.from({ length: steps + 1 }, (_, i) =>
    steps ? Math.round((i * (items.length - 1)) / steps) : 0,
  );
  return picked.flatMap((index) => {
    const item = items[index];
    return item === undefined ? [] : [{ item, index }];
  });
}

export interface TimePoint {
  time: number;
  value: number;
}

interface StepChartProps<T extends TimePoint> {
  label: string;
  points: T[];
  format: (value: number) => string;
  formatTime: (time: number) => string;
  describe: (point: T) => ReactNode;
}

/** A line that rises at each point and stays level between them. */
export function StepChart<T extends TimePoint>(props: StepChartProps<T>) {
  const { label, points, format, formatTime, describe } = props;
  const { over, tooltip } = useHint();
  const [near, setNear] = useState<T | null>(null);
  const first = points[0];
  const last = points.at(-1);
  if (!first || !last) return <p className="text-sm text-muted">No history yet.</p>;
  const span = Math.max(last.time - first.time, 1);
  const x = (time: number) => (time - first.time) / span;

  return (
    <>
      <TimeFrame
        label={label}
        max={Math.max(...points.map((p) => p.value))}
        format={format}
        dates={Array.from({ length: 5 }, (_, i) => ({
          at: i / 4,
          label: formatTime(first.time + (span * i) / 4),
        }))}
      >
        {(top) => {
          const y = (value: number) => 1 - value / top;
          const line = points
            .slice(1)
            .reduce(
              (path, p) => `${path}H${x(p.time).toFixed(4)}V${y(p.value).toFixed(4)}`,
              `M0 ${y(first.value).toFixed(4)}`,
            );
          return (
            <div
              className="absolute inset-0"
              onPointerMove={(event) => {
                const box = event.currentTarget.getBoundingClientRect();
                const at = (event.clientX - box.left) / box.width;
                const distance = (p: T) => Math.abs(x(p.time) - at);
                const nearest = points.reduce((a, b) => (distance(b) <= distance(a) ? b : a));
                setNear(nearest);
                over(describe(nearest)).onPointerMove(event);
              }}
              onPointerLeave={() => {
                setNear(null);
                over(null).onPointerLeave();
              }}
            >
              <svg viewBox="0 0 1 1" preserveAspectRatio="none" className="size-full">
                <path d={`${line}V1H0Z`} className="fill-accent/10" />
                <path
                  d={line}
                  className="fill-none stroke-accent stroke-2"
                  vectorEffect="non-scaling-stroke"
                />
              </svg>
              {near && (
                <div
                  className="absolute inset-y-0 border-l border-muted"
                  style={{ left: percent(x(near.time), 1) }}
                >
                  <span
                    className="absolute size-2 -translate-x-1/2 -translate-y-1/2 rounded-full bg-accent"
                    style={{ top: percent(y(near.value), 1) }}
                  />
                </div>
              )}
            </div>
          );
        }}
      </TimeFrame>
      {tooltip}
    </>
  );
}

interface DayBarsProps<T> {
  label: string;
  days: T[];
  value: (day: T) => number;
  name: (day: T) => string;
  format: (value: number) => string;
  describe: (day: T) => ReactNode;
}

/** A bar for each day. */
export function DayBars<T>({ label, days, value, name, format, describe }: DayBarsProps<T>) {
  const { over, tooltip } = useHint();
  return (
    <>
      <TimeFrame
        label={label}
        max={Math.max(1, ...days.map(value))}
        format={format}
        dates={spread(days, 7).map(({ item, index }) => ({
          at: (index + 0.5) / days.length,
          label: name(item),
        }))}
      >
        {(top) => (
          <div className="absolute inset-0 flex">
            {days.map((day) => (
              <div
                key={name(day)}
                className="flex h-full min-w-0 flex-1 items-end justify-center hover:bg-line/50"
                {...over(describe(day))}
              >
                <div
                  className="w-4/5 rounded-t-xs bg-accent"
                  style={{ height: percent(Math.max(0, value(day)), top) }}
                />
              </div>
            ))}
          </div>
        )}
      </TimeFrame>
      {tooltip}
    </>
  );
}

export interface BarRow {
  label: string;
  /** Set after the bar. */
  note: string;
  parts: { token: Token; value: number; describe: ReactNode }[];
}

interface BarsProps {
  label: string;
  rows: BarRow[];
  /** A narrow column for labels of a few characters. */
  short?: boolean;
}

/** Bars side by side in rows, each made of parts. */
export function Bars({ label, rows, short = false }: BarsProps) {
  const { over, tooltip } = useHint();
  const total = (row: BarRow) => row.parts.reduce((sum, part) => sum + part.value, 0);
  const max = Math.max(1, ...rows.map(total));
  return (
    <>
      <ul
        aria-label={label}
        className={`grid items-center gap-x-2 text-sm tabular-nums ${
          short
            ? "grid-cols-[1.5rem_1fr_auto] gap-y-1"
            : "grid-cols-[1fr_auto] gap-y-1 sm:grid-cols-[minmax(0,20rem)_1fr_auto] sm:gap-y-2"
        }`}
      >
        {rows.map((row) => (
          <li key={row.label} className="contents">
            <span className={short ? "text-right text-muted" : "max-sm:col-span-2 max-sm:mt-2"}>
              {row.label}
            </span>
            <span className="flex h-4 min-w-0">
              {row.parts.map(
                (part) =>
                  part.value > 0 && (
                    <span
                      key={part.token}
                      className="min-w-px border-r border-surface"
                      style={{
                        width: percent(part.value, max),
                        background: tokenColor(part.token),
                      }}
                      {...over(part.describe)}
                    />
                  ),
              )}
            </span>
            <span className="text-xs text-muted">{row.note}</span>
          </li>
        ))}
      </ul>
      {tooltip}
    </>
  );
}
