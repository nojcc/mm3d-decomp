/** The small pieces every page is made of. */
import type { ComponentProps, ReactNode } from "react";
import { Suspense, useEffect, useRef, useState } from "react";

import type { Token } from "../lib/palette.ts";
import { tokenColor } from "../lib/palette.ts";

export function PageHeading({ title, children }: { title: string; children: ReactNode }) {
  return (
    <header className="py-6">
      <h1 className="text-2xl font-semibold text-balance sm:text-3xl">{title}</h1>
      <p className="mt-2 max-w-3xl text-muted">{children}</p>
    </header>
  );
}

interface CardProps {
  title?: string;
  note?: ReactNode;
  className?: string;
  children: ReactNode;
}

export function Card({ title, note, className = "", children }: CardProps) {
  return (
    <section
      className={`mb-4 min-w-0 rounded-xl border border-line bg-surface p-4 sm:p-6 ${className}`}
    >
      {title && <h2 className="text-lg font-semibold">{title}</h2>}
      {note && <p className="mt-1 text-sm text-muted">{note}</p>}
      {(title ?? note) ? <div className="mt-4">{children}</div> : children}
    </section>
  );
}

export function Legend({ items }: { items: { label: ReactNode; token?: Token }[] }) {
  return (
    <ul className="flex flex-wrap gap-x-4 gap-y-1 text-sm text-muted">
      {items.map(({ label, token }, i) => (
        <li key={i} className="flex items-center gap-1.5">
          {token && (
            <span
              className="size-2.5 shrink-0 rounded-sm"
              style={{ background: tokenColor(token) }}
            />
          )}
          {label}
        </li>
      ))}
    </ul>
  );
}

const CONTROL =
  "rounded-md border border-axis bg-raised px-2.5 py-1.5 text-sm text-ink outline-accent focus-visible:outline-2";

export function Field({ label, children }: { label: string; children: ReactNode }) {
  return (
    <label className="flex min-w-0 flex-col gap-1 text-sm text-muted">
      {label}
      {children}
    </label>
  );
}

interface SelectProps<T extends string> {
  label: string;
  value: T;
  options: readonly T[];
  labels?: Partial<Record<T, string>>;
  onChange: (value: T) => void;
}

export function Select<T extends string>(props: SelectProps<T>) {
  const { label, value, options, labels, onChange } = props;
  return (
    <Field label={label}>
      <select
        className={CONTROL}
        value={value}
        onChange={(event) => {
          const picked = options.find((option) => option === event.target.value);
          if (picked !== undefined) onChange(picked);
        }}
      >
        {options.map((option) => (
          <option key={option} value={option}>
            {labels?.[option] ?? option}
          </option>
        ))}
      </select>
    </Field>
  );
}

interface CheckboxProps {
  label: ReactNode;
  checked: boolean;
  onChange: (checked: boolean) => void;
}

export function Checkbox({ label, checked, onChange }: CheckboxProps) {
  return (
    <label className="flex items-center gap-2 text-sm text-muted">
      <input
        type="checkbox"
        className="size-4 accent-accent"
        checked={checked}
        onChange={(event) => {
          onChange(event.target.checked);
        }}
      />
      {label}
    </label>
  );
}

export function Button({ className = "", ...props }: ComponentProps<"button">) {
  return (
    <button
      type="button"
      className={`${CONTROL} cursor-pointer hover:border-muted disabled:cursor-default disabled:opacity-50 ${className}`}
      {...props}
    />
  );
}

type SearchProps = Omit<ComponentProps<"input">, "value" | "onChange"> & {
  label: string;
  value: string;
  /** Called shortly after the typing stops. */
  onSearch: (text: string) => void;
};

const TYPING_MS = 200;

export function SearchInput({ label, value, onSearch, ...props }: SearchProps) {
  // what is being typed; null when the box shows the value it was given
  const [draft, setDraft] = useState<string | null>(null);
  const timer = useRef<number>(undefined);
  useEffect(
    () => () => {
      window.clearTimeout(timer.current);
    },
    [],
  );
  return (
    <Field label={label}>
      <input
        type="search"
        autoComplete="off"
        spellCheck={false}
        {...props}
        className={`${CONTROL} w-full`}
        value={draft ?? value}
        onChange={(event) => {
          const text = event.target.value;
          setDraft(text);
          window.clearTimeout(timer.current);
          timer.current = window.setTimeout(() => {
            onSearch(text);
          }, TYPING_MS);
        }}
        onBlur={(event) => {
          setDraft(null);
          props.onBlur?.(event);
        }}
      />
    </Field>
  );
}

export function Details({ summary, children }: { summary: ReactNode; children: ReactNode }) {
  const [opened, setOpened] = useState(false);
  return (
    <details
      className="not-first:mt-4"
      onToggle={(event) => {
        if (event.currentTarget.open) setOpened(true);
      }}
    >
      <summary className="cursor-pointer text-sm text-muted">{summary}</summary>
      <div className="mt-2">{opened && children}</div>
    </details>
  );
}

/** What stands where a chart or list will be until its data has come. */
export function Waiting({ failed, className = "" }: { failed: boolean; className?: string }) {
  return (
    <div
      role="status"
      className={`grid w-full place-items-center rounded-md bg-page text-sm text-muted ${className}`}
    >
      {failed ? "The data could not be loaded. Reload the page to try again." : "Loading…"}
    </div>
  );
}

/** Its children once the reader comes near it; until then, what stands in for them. */
export function WhenNear({ instead, children }: { instead: ReactNode; children: ReactNode }) {
  const box = useRef<HTMLDivElement>(null);
  const [near, setNear] = useState(false);
  useEffect(() => {
    if (!box.current) return;
    const observer = new IntersectionObserver(
      ([entry]) => {
        if (entry?.isIntersecting) setNear(true);
      },
      { rootMargin: "300px" },
    );
    observer.observe(box.current);
    return () => {
      observer.disconnect();
    };
  }, []);
  return <div ref={box}>{near ? <Suspense fallback={instead}>{children}</Suspense> : instead}</div>;
}
