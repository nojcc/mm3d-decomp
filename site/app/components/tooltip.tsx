import type { ReactNode } from "react";
import { useLayoutEffect, useRef } from "react";

const GAP = 14;
const EDGE = 8;

/** A box beside a point of the window, moved as needed to stay inside it. */
export function Tooltip({ x, y, children }: { x: number; y: number; children: ReactNode }) {
  const box = useRef<HTMLDivElement>(null);
  useLayoutEffect(() => {
    const element = box.current;
    if (!element) return;
    const { offsetWidth: width, offsetHeight: height } = element;
    const right = document.documentElement.clientWidth - EDGE;
    const left = Math.max(EDGE, Math.min(x + GAP, right - width));
    const below = y + GAP + height <= window.innerHeight - EDGE;
    const top = below ? y + GAP : Math.max(EDGE, y - GAP - height);
    element.style.transform = `translate(${left}px, ${top}px)`;
  });
  return (
    <div
      ref={box}
      role="tooltip"
      className="pointer-events-none fixed top-0 left-0 z-20 w-max max-w-[min(24rem,calc(100vw-1rem))] rounded-md border border-axis bg-raised px-2.5 py-1.5 text-sm wrap-anywhere text-ink shadow-lg"
    >
      {children}
    </div>
  );
}
