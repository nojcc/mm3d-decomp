/** The theme's colours for drawing on a canvas, which cannot use CSS variables itself. */
import { useSyncExternalStore } from "react";

import type { Layer } from "../data/domain.ts";

const TOKENS = [
  "page",
  "surface",
  "ink",
  "muted",
  "line",
  "axis",
  "matched",
  "written",
  "unwritten",
  "library",
  "engine",
  "actors",
  "effects",
  "grezzo",
  "unsorted",
  "unattributed",
  "runtime",
  "sdk",
  "scale-0",
  "scale-1",
  "scale-2",
  "scale-3",
  "scale-4",
] as const;

export type Token = (typeof TOKENS)[number];
export type Palette = Record<Token, string>;

/** The colour of each band of call-graph height. */
export const LAYER_TOKENS: Record<Layer, Token> = {
  "0": "scale-0",
  "1": "scale-1",
  "2–3": "scale-2",
  "4–7": "scale-3",
  "8+": "scale-4",
};

export const tokenColor = (token: Token) => `var(--color-${token})`;

/** The colours as they are now, light or dark. */
export function readPalette(element: HTMLElement): Palette {
  const probe = document.createElement("span");
  element.after(probe);
  const colors = TOKENS.map((token) => {
    probe.style.color = tokenColor(token);
    return [token, getComputedStyle(probe).color] as const;
  });
  probe.remove();
  return Object.fromEntries(colors) as Palette;
}

const query = "(prefers-color-scheme: dark)";

function subscribe(changed: () => void): () => void {
  const media = matchMedia(query);
  media.addEventListener("change", changed);
  return () => {
    media.removeEventListener("change", changed);
  };
}

/** Changes when the reader switches between light and dark, so a canvas knows to draw again. */
export function useDark(): boolean {
  return useSyncExternalStore(
    subscribe,
    () => matchMedia(query).matches,
    () => false,
  );
}
