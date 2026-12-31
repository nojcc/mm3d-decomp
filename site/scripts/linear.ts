/**
 * How far each milestone of the project's Linear board is, as counts only.
 *
 * The SDK's own calls return whole tickets and fetch each ticket's status separately, so this sends
 * one query through its client. For a ticket it asks only for the type of its status and its
 * milestone: nothing that identifies a ticket or a person is ever fetched.
 */
import type { LinearClient, PageInfo, ProjectMilestone, WorkflowState } from "@linear/sdk";

import type { Milestones, TicketCounts } from "../app/data/schema.ts";
import { milestonesSchema } from "../app/data/schema.ts";

const PROJECT = "60700a9e-e20c-46df-be0d-c4ea379050fd"; // MM3D Decompilation

const QUERY = /* GraphQL */ `
  query Milestones($project: String!, $after: String) {
    project(id: $project) {
      projectMilestones(first: 100) {
        nodes {
          id
          name
          status
          progress
          sortOrder
        }
      }
      issues(first: 250, after: $after) {
        nodes {
          state {
            type
          }
          projectMilestone {
            id
          }
        }
        pageInfo {
          hasNextPage
          endCursor
        }
      }
    }
  }
`;

type BoardMilestone = Pick<ProjectMilestone, "id" | "name" | "status" | "progress" | "sortOrder">;

interface BoardTicket {
  state: Pick<WorkflowState, "type">;
  projectMilestone: Pick<ProjectMilestone, "id"> | null;
}

export interface Board {
  milestones: BoardMilestone[];
  tickets: BoardTicket[];
}

interface Answer {
  project: {
    projectMilestones: { nodes: BoardMilestone[] };
    issues: {
      nodes: BoardTicket[];
      pageInfo: Pick<PageInfo, "hasNextPage" | "endCursor">;
    };
  };
}

type Client = Pick<LinearClient, "client">;

async function fetchPage({ client }: Client, after: string | null): Promise<Answer["project"]> {
  const variables = { project: PROJECT, after };
  return (await client.request<Answer, typeof variables>(QUERY, variables)).project;
}

export async function fetchBoard(linear: Client): Promise<Board> {
  let page = await fetchPage(linear, null);
  const milestones = page.projectMilestones.nodes;
  const tickets = page.issues.nodes;
  while (page.issues.pageInfo.hasNextPage) {
    page = await fetchPage(linear, page.issues.pageInfo.endCursor ?? null);
    tickets.push(...page.issues.nodes);
  }
  return { milestones, tickets };
}

function countTickets(tickets: BoardTicket[]): TicketCounts {
  const counts: TicketCounts = { backlog: 0, unstarted: 0, started: 0, completed: 0 };
  for (const { state } of tickets) {
    switch (state.type) {
      case "backlog":
      case "unstarted":
      case "started":
      case "completed":
        counts[state.type] += 1;
        break;
      case "triage":
      case "canceled":
      case "duplicate":
        break; // Linear's own progress leaves these out too
      default:
        throw new Error(`unknown kind of status: ${state.type}`);
    }
  }
  return counts;
}

/** What the site shows: ticket counts, and the milestones in the board's order. */
export function summarize({ milestones, tickets }: Board, fetched: Date): Milestones {
  return milestonesSchema.parse({
    fetched: fetched.toISOString(),
    totals: countTickets(tickets),
    milestones: milestones
      .toSorted((a, b) => a.sortOrder - b.sortOrder)
      .map(({ id, name, status, progress }) => {
        const counts = countTickets(tickets.filter((t) => t.projectMilestone?.id === id));
        return {
          name,
          status,
          progress,
          completed: counts.completed,
          total: counts.backlog + counts.unstarted + counts.started + counts.completed,
        };
      }),
  });
}
