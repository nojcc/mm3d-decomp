/** The data's columns as linked objects, which the pages and the build both work with. */
import type { Group, Kind, Status } from "./domain.ts";
import { GROUPS, kindOf, STATUSES } from "./domain.ts";
import type { CallsData, FunctionsData, MetricsData } from "./schema.ts";

export interface GameFunction {
  /** Its place in address order. */
  index: number;
  address: number;
  name: string;
  /** Bytes of code. */
  size: number;
  status: Status;
  group: Group;
  kind: Kind;
  /** The file it is in, or belongs in by its evidence. */
  file: string;
  /** The source file with its C. */
  source: string | null;
  thumb: boolean;
}

export interface GraphFunction extends GameFunction {
  /** The longest chain of calls below it. */
  height: number;
  callers: GraphFunction[];
  callees: GraphFunction[];
}

/** An element that must be there: the build has checked that the columns agree. */
export function at<T>(column: ArrayLike<T>, index: number): T {
  const value = column[index];
  if (value === undefined) throw new RangeError(`no element ${index}`);
  return value;
}

/** An address as the project's tables write it: 8 hexadecimal digits. */
export function hex(address: number): string {
  return address.toString(16).padStart(8, "0");
}

/** A source file's path without its extension. */
export const stem = (source: string) => source.replace(/\.[^./]+$/, "");

export function decodeFunctions(data: FunctionsData): GameFunction[] {
  const thumb = new Set(data.thumb);
  let address = 0;
  return data.size.map((size, index) => {
    address += at(data.address, index);
    const [file, groupIndex] = at(data.files, at(data.file, index));
    const group = at(GROUPS, groupIndex);
    const status = at(STATUSES, at(data.status, index));
    const source = at(data.source, index);
    return {
      index,
      address,
      name: at(data.name, index) ?? `FUN_${hex(address)}`,
      size,
      status,
      group,
      kind: kindOf(status, group),
      file,
      source: source < 0 ? null : at(data.sources, source),
      thumb: thumb.has(index),
    };
  });
}

export function decodeGraph(
  functions: GameFunction[],
  metrics: MetricsData,
  calls: CallsData,
): GraphFunction[] {
  const graph = functions.map((f): GraphFunction => ({
    ...f,
    height: at(metrics.height, f.index),
    callers: [],
    callees: [],
  }));
  let next = 0;
  for (const caller of graph) {
    let callee = 0;
    for (const end = next + at(calls.count, caller.index); next < end; next++) {
      callee += at(calls.callee, next);
      const target = at(graph, callee);
      caller.callees.push(target);
      target.callers.push(caller);
    }
  }
  return graph;
}
