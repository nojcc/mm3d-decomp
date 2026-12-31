/** Round axis values from 0 to at least `max`, about four steps apart. */
export function niceTicks(max: number): number[] {
  const rough = Math.max(max, 1e-9) / 4;
  const power = 10 ** Math.floor(Math.log10(rough));
  const step = ([1, 2, 2.5, 5, 10].find((m) => m * power >= rough * (1 - 1e-9)) ?? 10) * power;
  const steps = Math.ceil(max / step - 1e-9) || 1;
  return Array.from({ length: steps + 1 }, (_, i) => i * step);
}
