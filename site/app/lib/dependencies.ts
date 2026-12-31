/** Calls between files or groups, and where the dependency map draws each one. */
import { packEnclose, packSiblings } from "d3-hierarchy";

import type { Group } from "../data/domain.ts";
import { GROUP_LABELS, GROUPS } from "../data/domain.ts";
import type { GraphFunction } from "../data/functions.ts";

export interface Link {
  node: MapNode;
  calls: number;
}

/** A file, or a whole group. */
export interface MapNode {
  label: string;
  group: Group;
  bytes: number;
  matched: number;
  functions: number;
  /** Largest first; calls inside the node are left out. */
  callees: Link[];
  callers: Link[];
}

export interface Edge {
  from: MapNode;
  to: MapNode;
  calls: number;
}

export interface Dependencies {
  nodes: MapNode[];
  edges: Edge[];
}

function collect(functions: GraphFunction[], label: (f: GraphFunction) => string): Dependencies {
  const nodes = new Map<string, MapNode>();
  const nodeOf = (f: GraphFunction): MapNode => {
    const key = label(f);
    let node = nodes.get(key);
    if (!node) {
      node = {
        label: key,
        group: f.group,
        bytes: 0,
        matched: 0,
        functions: 0,
        callees: [],
        callers: [],
      };
      nodes.set(key, node);
    }
    return node;
  };
  const calls = new Map<MapNode, Map<MapNode, number>>();
  for (const f of functions) {
    const from = nodeOf(f);
    from.bytes += f.size;
    from.functions += 1;
    if (f.status === "matched") from.matched += f.size;
    let row = calls.get(from);
    if (!row) calls.set(from, (row = new Map<MapNode, number>()));
    for (const callee of f.callees) {
      const to = nodeOf(callee);
      if (to !== from) row.set(to, (row.get(to) ?? 0) + 1);
    }
  }
  const edges: Edge[] = [];
  for (const [from, row] of calls) {
    for (const [to, count] of row) {
      edges.push({ from, to, calls: count });
      from.callees.push({ node: to, calls: count });
      to.callers.push({ node: from, calls: count });
    }
  }
  for (const { callees, callers } of nodes.values()) {
    callees.sort((a, b) => b.calls - a.calls);
    callers.sort((a, b) => b.calls - a.calls);
  }
  return { nodes: [...nodes.values()], edges };
}

export const fileDependencies = (functions: GraphFunction[]) => collect(functions, (f) => f.file);

export const groupDependencies = (functions: GraphFunction[]) =>
  collect(functions, (f) => GROUP_LABELS[f.group]);

export interface Placed {
  node: MapNode;
  x: number;
  y: number;
  r: number;
}

export interface Cluster {
  group: Group;
  x: number;
  y: number;
  r: number;
}

export interface Arrangement {
  placed: Map<MapNode, Placed>;
  clusters: Cluster[];
  bounds: { x0: number; y0: number; x1: number; y1: number };
}

/** Packs each group's nodes together and sets the groups on a ring. A map of any size scales this. */
export function arrange(nodes: MapNode[]): Arrangement {
  const packs = GROUPS.flatMap((group) => {
    const circles = nodes
      .filter((node) => node.group === group)
      .sort((a, b) => b.bytes - a.bytes)
      .map((node) => ({ node, x: 0, y: 0, r: 3 + Math.sqrt(node.bytes) / 20 }));
    if (!circles.length) return [];
    packSiblings(circles);
    return [{ group, circles, around: packEnclose(circles) }];
  });
  const largest = Math.max(...packs.map((p) => p.around.r));
  const gap = largest * 0.18;
  const ring = packs.reduce((sum, p) => sum + 2 * p.around.r + gap, 0) / (2 * Math.PI);
  const placed = new Map<MapNode, Placed>();
  const clusters: Cluster[] = [];
  let angle = -Math.PI / 2;
  for (const { group, circles, around } of packs) {
    const half = (around.r + gap / 2) / ring;
    angle += half;
    const x = ring * Math.cos(angle);
    const y = ring * Math.sin(angle);
    angle += half;
    clusters.push({ group, x, y, r: around.r });
    for (const c of circles) {
      placed.set(c.node, { node: c.node, x: x + c.x - around.x, y: y + c.y - around.y, r: c.r });
    }
  }
  return {
    placed,
    clusters,
    bounds: {
      x0: Math.min(...clusters.map((c) => c.x - c.r)),
      y0: Math.min(...clusters.map((c) => c.y - c.r)),
      x1: Math.max(...clusters.map((c) => c.x + c.r)),
      y1: Math.max(...clusters.map((c) => c.y + c.r)),
    },
  };
}
