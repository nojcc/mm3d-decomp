/** A chart drawn on a canvas: sharp at any pixel density, with its hover marks on a layer of their own. */
import type { MouseEvent, PointerEvent, ReactNode } from "react";
import { useEffect, useLayoutEffect, useMemo, useRef, useState } from "react";

import type { Palette } from "../lib/palette.ts";
import { readPalette, useDark } from "../lib/palette.ts";
import { Tooltip } from "./tooltip.tsx";

export interface Size {
  width: number;
  height: number;
}

interface PlotProps<L, T> {
  /** What the chart shows, for screen readers. */
  label: string;
  /** Classes that give the chart its shape, such as an aspect ratio. */
  className: string;
  layout: (size: Size) => L;
  paint: (context: CanvasRenderingContext2D, layout: L, palette: Palette, size: Size) => void;
  paintHover: (
    context: CanvasRenderingContext2D,
    layout: L,
    item: T,
    palette: Palette,
    size: Size,
  ) => void;
  /** What is at a point of the chart. */
  pick: (layout: L, x: number, y: number) => T | null;
  tooltip: (item: T) => ReactNode;
  onHover?: (item: T) => void;
  onOpen?: (item: T) => void;
}

interface Hover<T> {
  item: T;
  x: number;
  y: number;
}

function prepare(canvas: HTMLCanvasElement, { width, height }: Size): CanvasRenderingContext2D {
  const context = canvas.getContext("2d");
  if (!context) throw new Error("no 2D canvas");
  const density = window.devicePixelRatio || 1;
  canvas.width = Math.round(width * density);
  canvas.height = Math.round(height * density);
  context.scale(density, density);
  context.font = `12px ${getComputedStyle(canvas).fontFamily}`;
  return context;
}

export function Plot<L, T>(props: PlotProps<L, T>) {
  const { label, className, layout, paint, paintHover, pick, tooltip, onHover, onOpen } = props;
  const box = useRef<HTMLDivElement>(null);
  const base = useRef<HTMLCanvasElement>(null);
  const over = useRef<HTMLCanvasElement>(null);
  const palette = useRef<Palette>(null);
  const pointer = useRef("");
  const [size, setSize] = useState<Size | null>(null);
  const [hover, setHover] = useState<Hover<T> | null>(null);
  const dark = useDark();

  useEffect(() => {
    const element = box.current;
    if (!element) return;
    const observer = new ResizeObserver(() => {
      const width = element.clientWidth;
      const height = element.clientHeight;
      setSize((known) =>
        known?.width === width && known.height === height ? known : { width, height },
      );
    });
    observer.observe(element);
    return () => {
      observer.disconnect();
    };
  }, []);

  const laidOut = useMemo(() => (size?.width ? layout(size) : null), [layout, size]);

  useEffect(() => {
    if (!base.current || !size || !laidOut) return;
    palette.current = readPalette(base.current);
    paint(prepare(base.current, size), laidOut, palette.current, size);
  }, [paint, laidOut, size, dark]);

  const hovered = hover?.item ?? null;
  useLayoutEffect(() => {
    if (!over.current || !size || !laidOut) return;
    const context = prepare(over.current, size);
    if (hovered !== null && palette.current) {
      paintHover(context, laidOut, hovered, palette.current, size);
    }
  }, [paintHover, laidOut, size, hovered, dark]);

  const find = (event: MouseEvent): Hover<T> | null => {
    if (!laidOut || !box.current) return null;
    const { left, top } = box.current.getBoundingClientRect();
    const item = pick(laidOut, event.clientX - left, event.clientY - top);
    return item === null ? null : { item, x: event.clientX, y: event.clientY };
  };

  const show = (found: Hover<T> | null) => {
    setHover(found);
    if (found && found.item !== hovered) onHover?.(found.item);
  };

  return (
    <div
      ref={box}
      role="img"
      aria-label={label}
      className={`relative w-full ${hovered !== null && onOpen ? "cursor-pointer" : ""} ${className}`}
      onPointerMove={(event: PointerEvent) => {
        if (event.pointerType === "mouse") show(find(event));
      }}
      onPointerLeave={(event: PointerEvent) => {
        if (event.pointerType === "mouse") setHover(null);
      }}
      onPointerDown={(event: PointerEvent) => {
        pointer.current = event.pointerType;
      }}
      onClick={(event) => {
        // A tap shows what hovering would; a second tap on the same thing opens it.
        const found = find(event);
        const open = pointer.current === "mouse" || found?.item === hovered;
        if (found && open) onOpen?.(found.item);
        else show(found);
      }}
    >
      <canvas ref={base} className="absolute inset-0 size-full" />
      <canvas ref={over} className="absolute inset-0 size-full" />
      {hover && (
        <Tooltip x={hover.x} y={hover.y}>
          {tooltip(hover.item)}
        </Tooltip>
      )}
    </div>
  );
}
