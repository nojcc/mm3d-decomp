/**
 * The shape of the site's data, defined once. The build checks the data against these schemas; the
 * pages import only the types inferred from them.
 */
import { ProjectMilestoneStatus } from "@linear/sdk";
import { z } from "zod";

import { GROUPS, STATUSES } from "./domain.ts";

const count = z.int().nonnegative();
const counts = z.array(count);

/** A list the exporter writes that must be the one in domain.ts, in the same order. */
const sameAs = (list: readonly string[]) =>
  z.array(z.string()).refine((written) => written.join() === list.join(), {
    error: `expected ${list.join(", ")}`,
  });

const headlineFields = {
  matched_code: count,
  total_code: count,
  matched_code_percent: z.number().min(0).max(100),
  matched_functions: count,
  total_functions: count,
  source_files: count,
  /** Code outside the headline: ARM's runtime library and Nintendo's SDK. */
  apart: z.array(z.strictObject({ name: z.string(), total_code: count })),
};

export const headlineSchema = z.strictObject(headlineFields);
export type Headline = z.infer<typeof headlineSchema>;

/** The headline at one commit; commit and date are null for a report not committed yet. */
export const historyPointSchema = z.strictObject({
  ...headlineFields,
  commit: z.string().nullable(),
  date: z.iso.datetime({ offset: true }).nullable(),
  subject: z.string(),
});
export type HistoryPoint = z.infer<typeof historyPointSchema>;

/** generated/site.json */
export const siteSchema = z.strictObject({
  repo: z.string(),
  commit: z.string().nullable(),
  headline: headlineSchema,
  history: z.array(historyPointSchema),
});
export type SiteData = z.infer<typeof siteSchema>;

/** generated/functions.json: one entry per function in every column, in address order. */
export const functionsSchema = z.strictObject({
  text: z.tuple([count, count]),
  statuses: sameAs(STATUSES),
  groups: sameAs(GROUPS),
  /** [name, index into groups] */
  files: z.array(z.tuple([z.string(), count])),
  sources: z.array(z.string()),
  /** Each address less the one before it. */
  address: counts,
  /** null for a function known only by its address. */
  name: z.array(z.string().nullable()),
  size: counts,
  status: counts,
  file: counts,
  /** Index into sources, or -1. */
  source: z.array(z.int().min(-1)),
  /** The functions in Thumb code. */
  thumb: counts,
});
export type FunctionsData = z.infer<typeof functionsSchema>;

/** generated/metrics.json: columns beside those of functions.json. */
export const metricsSchema = z.strictObject({ callers: counts, height: counts });
export type MetricsData = z.infer<typeof metricsSchema>;

/** generated/calls.json: how many functions each one calls, then those, each less the one before it. */
export const callsSchema = z.strictObject({ count: counts, callee: counts });
export type CallsData = z.infer<typeof callsSchema>;

/** generated/evidence.json: what is known of functions with no C, read only by the build. */
export const evidenceSchema = z.strictObject({
  counterpart: counts,
  gaps: z.array(z.tuple([z.string(), counts])),
});
export type EvidenceData = z.infer<typeof evidenceSchema>;

/** Tickets by the kind of status they have. Triage, canceled and duplicate tickets are in none of them. */
export const ticketCountsSchema = z.strictObject({
  backlog: count,
  unstarted: count,
  started: count,
  completed: count,
});
export type TicketCounts = z.infer<typeof ticketCountsSchema>;

export const milestoneSchema = z.strictObject({
  name: z.string(),
  status: z.enum(ProjectMilestoneStatus),
  /** Linear's own percentage. It counts estimates and part of started work, so it is not completed / total. */
  progress: z.number().min(0).max(100),
  completed: count,
  total: count,
});
export type Milestone = z.infer<typeof milestoneSchema>;

/** public/data/milestones.json */
export const milestonesSchema = z.strictObject({
  fetched: z.iso.datetime(),
  totals: ticketCountsSchema,
  milestones: z.array(milestoneSchema),
});
export type Milestones = z.infer<typeof milestonesSchema>;
