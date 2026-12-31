/** The large data files, fetched by the pages that need them and kept for the rest of the visit. */
import { useEffect, useState } from "react";

import callsUrl from "../../generated/calls.json?url";
import functionsUrl from "../../generated/functions.json?url";
import metricsUrl from "../../generated/metrics.json?url";
import { decodeFunctions, decodeGraph } from "./functions.ts";
import type { CallsData, FunctionsData, HistoryPoint, MetricsData } from "./schema.ts";

async function fetchJson(url: string): Promise<unknown> {
  const response = await fetch(url);
  if (!response.ok) throw new Error(`${url}: HTTP ${response.status}`);
  return response.json();
}

/** Loads once; a failed load is tried again the next time it is asked for. */
function once<T>(load: () => Promise<T>): () => Promise<T> {
  let pending: Promise<T> | undefined;
  return () =>
    (pending ??= load().catch((error: unknown) => {
      pending = undefined;
      throw error;
    }));
}

// The build has checked these files against the schemas the types come from.
export const loadFunctions = once(async () =>
  decodeFunctions((await fetchJson(functionsUrl)) as FunctionsData),
);

export const loadGraph = once(async () => {
  const [functions, metrics, calls] = await Promise.all([
    loadFunctions(),
    fetchJson(metricsUrl) as Promise<MetricsData>,
    fetchJson(callsUrl) as Promise<CallsData>,
  ]);
  return decodeGraph(functions, metrics, calls);
});

export const loadHistory = once(async () => {
  const progress = await fetchJson(`${import.meta.env.BASE_URL}data/progress.json`);
  return (progress as { history: HistoryPoint[] }).history;
});

export type Loaded<T> = { state: "loading" } | { state: "failed" } | { state: "ready"; data: T };

/** What `load` gives. */
export function useLoaded<T>(load: () => Promise<T>): Loaded<T> {
  const [loaded, setLoaded] = useState<Loaded<T>>({ state: "loading" });
  useEffect(() => {
    let current = true;
    load().then(
      (data) => {
        if (current) setLoaded({ state: "ready", data });
      },
      () => {
        if (current) setLoaded({ state: "failed" });
      },
    );
    return () => {
      current = false;
    };
  }, [load]);
  return loaded;
}
