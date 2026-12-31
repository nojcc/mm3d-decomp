/**
 * The shape of the site's data, defined once. The build checks the data against these schemas; the
 * pages import only the types inferred from them.
 */
import { ProjectMilestoneStatus } from "@linear/sdk";
import { z } from "zod";

const count = z.int().nonnegative();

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

export const milestonesSchema = z.strictObject({
  fetched: z.iso.datetime(),
  totals: ticketCountsSchema,
  milestones: z.array(milestoneSchema),
});
export type Milestones = z.infer<typeof milestonesSchema>;
