/** Every number and date on the site is printed by one of these. */
const integer = new Intl.NumberFormat("en-US", { maximumFractionDigits: 0 });
const day = new Intl.DateTimeFormat("en-GB", { day: "numeric", month: "short", timeZone: "UTC" });

export function formatNumber(value: number): string {
  return integer.format(value);
}

/** 512 B, 4.1 kB, 5.27 MB; a kB is 1,000 bytes. */
export function formatBytes(bytes: number): string {
  if (bytes >= 1e6) return `${(bytes / 1e6).toFixed(2)} MB`;
  if (bytes >= 1e3) return `${(bytes / 1e3).toFixed(1)} kB`;
  return `${Math.round(bytes)} B`;
}

/** 0.07%, 1.3%, 12.5%, 100%: as the README's badges print it (pct in tools/site/build.py). */
export function formatPercent(percent: number): string {
  if (percent === 0) return "0%";
  if (percent < 0.01) return "under 0.01%";
  if (percent < 1) return `${percent.toFixed(2)}%`;
  if (percent >= 100) return "100%";
  if (percent > 99.9) return "over 99.9%";
  return `${Number.isInteger(percent) ? percent : percent.toFixed(1)}%`;
}

/** A part of a whole, as a percentage. */
export function share(part: number, whole: number): number {
  return whole ? (100 * part) / whole : 0;
}

/** 0x001A2B3C */
export function formatAddress(address: number): string {
  return `0x${address.toString(16).toUpperCase().padStart(8, "0")}`;
}

/** 29 Dec, from 2026-12-29 or a longer timestamp. */
export function formatDay(date: string): string {
  return day.format(new Date(`${date.slice(0, 10)}T00:00:00Z`));
}

/** 2026-12-29 08:19, in the timestamp's own time zone. */
export function formatMinute(date: string): string {
  return date.slice(0, 16).replace("T", " ");
}
