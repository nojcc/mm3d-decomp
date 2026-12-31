/** A page's choices, kept in its address so that a view can be reloaded and shared. */
import { useCallback, useSyncExternalStore } from "react";
import { useSearchParams } from "react-router";

const never = () => () => undefined;

/** False in the prerendered page and while the browser takes it over, then true. */
export function useHydrated(): boolean {
  return useSyncExternalStore(
    never,
    () => true,
    () => false,
  );
}

const NO_PARAMS = new URLSearchParams();

export type Changes = Record<string, string | null>;

/**
 * The address's parameters and a function that changes some of them; null or "" takes one out. The
 * prerendered page knows no parameters, so there are none until the browser has taken it over.
 */
export function useQuery(): [URLSearchParams, (changes: Changes, keep?: "keep") => void] {
  const [params, setParams] = useSearchParams();
  const hydrated = useHydrated();
  const change = useCallback(
    (changes: Changes, keep?: "keep") => {
      setParams(
        () => {
          // the router's own copy is the one last drawn, without a change made since
          const next = new URLSearchParams(window.location.search);
          for (const [name, value] of Object.entries(changes)) {
            if (value) next.set(name, value);
            else next.delete(name);
          }
          return next;
        },
        { replace: keep !== "keep", preventScrollReset: true },
      );
    },
    [setParams],
  );
  return [hydrated ? params : NO_PARAMS, change];
}

/** `value` if it is one of `options`, else the first of them. */
export function oneOf<T extends string>(value: string | null, options: readonly [T, ...T[]]): T {
  return options.find((option) => option === value) ?? options[0];
}
