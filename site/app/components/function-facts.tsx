import type { GraphFunction } from "../data/functions.ts";
import { hex } from "../data/functions.ts";
import { STATUS_LABELS } from "../data/domain.ts";
import { formatAddress, formatNumber } from "../lib/format.ts";

/** What the code views say of a function when it is pointed at. */
export function FunctionFacts({ f }: { f: GraphFunction }) {
  return (
    <>
      <strong className="font-semibold">{f.name}</strong>
      <div>
        {formatAddress(f.address)} · {formatNumber(f.size)} bytes · height {f.height}
      </div>
      <div className="text-muted">
        Called by {formatNumber(f.callers.length)}, calls {formatNumber(f.callees.length)}
      </div>
      <div className="text-muted">
        {STATUS_LABELS[f.status]} · {f.file}
      </div>
    </>
  );
}

/** Where the explorer shows a function. */
export const explorerPath = (f: GraphFunction) => `/views/explorer?f=${hex(f.address)}`;
