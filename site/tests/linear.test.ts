import { LinearClient, ProjectMilestoneStatus } from "@linear/sdk";
import { afterEach, expect, test, vi } from "vitest";

import type { Board } from "../scripts/linear.ts";
import { fetchBoard, summarize } from "../scripts/linear.ts";

const FETCHED = new Date("2026-01-02T03:04:05Z");

const first = {
  id: "a",
  name: "First",
  status: ProjectMilestoneStatus.Next,
  progress: 62.5,
  sortOrder: 1,
};
const second = {
  id: "b",
  name: "Second",
  status: ProjectMilestoneStatus.Unstarted,
  progress: 0,
  sortOrder: 2,
};

function ticket(type: string, milestone?: string): Board["tickets"][number] {
  return { state: { type }, projectMilestone: milestone ? { id: milestone } : null };
}

afterEach(() => {
  vi.unstubAllGlobals();
});

test("counts tickets by status and by milestone, in the board's order", () => {
  const tickets = [
    ticket("completed", "a"),
    ticket("started", "a"),
    ticket("canceled", "a"),
    ticket("triage", "a"),
    ticket("backlog"),
    ticket("duplicate"),
  ];
  expect(summarize({ milestones: [second, first], tickets }, FETCHED)).toEqual({
    fetched: "2026-01-02T03:04:05.000Z",
    totals: { backlog: 1, unstarted: 0, started: 1, completed: 1 },
    milestones: [
      { name: "First", status: "next", progress: 62.5, completed: 1, total: 2 },
      { name: "Second", status: "unstarted", progress: 0, completed: 0, total: 0 },
    ],
  });
});

test("an unknown kind of status is an error, not a wrong count", () => {
  expect(() => summarize({ milestones: [], tickets: [ticket("paused")] }, FETCHED)).toThrow(
    "paused",
  );
});

test("reads every page and asks for nothing that identifies a ticket or a person", async () => {
  const pages = [
    { nodes: [ticket("completed", "a")], pageInfo: { hasNextPage: true, endCursor: "next" } },
    { nodes: [ticket("backlog")], pageInfo: { hasNextPage: false, endCursor: "end" } },
  ];
  const sent: { query: string; variables: Record<string, unknown> }[] = [];
  vi.stubGlobal("fetch", (_url: string, init: RequestInit) => {
    sent.push(JSON.parse(init.body as string) as (typeof sent)[number]);
    const issues = pages[sent.length - 1];
    return Promise.resolve(
      Response.json({ data: { project: { projectMilestones: { nodes: [first] }, issues } } }),
    );
  });

  const board = await fetchBoard(new LinearClient({ apiKey: "test" }));

  expect(board.tickets).toHaveLength(2);
  expect(sent.map((request) => request.variables["after"])).toEqual([null, "next"]);
  const tickets = /issues\([^)]*\) \{([\s\S]*)pageInfo/.exec(sent[0]?.query ?? "")?.[1];
  expect(tickets?.match(/\w+/g)).toEqual(["nodes", "state", "type", "projectMilestone", "id"]);
});
