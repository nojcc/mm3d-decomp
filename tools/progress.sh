#!/bin/sh
# Regenerate progress/report.json with objdiff-cli and print its figures: all of .text, then
# each category (game, runtime, sdk: tools/progress_categories.py).
#
#   tools/progress.sh            # build, write targets and objdiff.json, report
#   tools/progress.sh --no-regen # print the headline of the committed report
#
# Runs in the mm3d-build image (objdiff-cli is there). The report is committed;
# CI checks it against the source tree (tools/checks/report_lint.py,
# tools/checks/text_coverage.py) and uploads it for decomp.fun.
set -eu
ROOT=$(cd "$(dirname "$0")/.." && pwd)
cd "$ROOT"
if [ "${1:-}" != "--no-regen" ]; then
    python3 compile.py --setup
    python3 tools/callgraph.py >/dev/null  # config/us/call_graph.csv, which the project site reads
    python3 tools/unmatched.py             # config/us/unmatched.csv, which the project site reads
    mkdir -p progress
    if command -v objdiff-cli >/dev/null 2>&1; then
        objdiff-cli report generate -p . -o progress/report.json -f json-pretty
    else
        "$ROOT/tools/docker-build.sh" objdiff-cli report generate -p . -o progress/report.json -f json-pretty
    fi
fi
python3 - <<'PY'
import json
r = json.load(open("progress/report.json"))
rows = [("all", r["measures"])] + [(c["id"], c["measures"]) for c in r.get("categories", [])]
for name, m in rows:
    code = int(m.get("total_code", 0))
    done = int(m.get("matched_code", 0))
    print("%-8s %d of %d bytes matched (%.4f%%), %d of %d functions"
          % (name + ":", done, code, 100.0 * done / code if code else 0,
             m.get("matched_functions", 0), m.get("total_functions", 0)))
PY
