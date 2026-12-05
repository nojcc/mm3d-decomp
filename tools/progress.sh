#!/bin/sh
# Regenerate progress/report.json with objdiff-cli and print the headline.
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
    mkdir -p progress
    if command -v objdiff-cli >/dev/null 2>&1; then
        objdiff-cli report generate -p . -o progress/report.json -f json-pretty
    else
        "$ROOT/tools/docker-build.sh" objdiff-cli report generate -p . -o progress/report.json -f json-pretty
    fi
fi
python3 - <<'PY'
import json
m = json.load(open("progress/report.json"))["measures"]
code = int(m.get("total_code", 0))
done = int(m.get("matched_code", 0))
print("code: %d of %d bytes matched (%.4f%%), %d of %d functions"
      % (done, code, 100.0 * done / code if code else 0, m.get("matched_functions", 0), m.get("total_functions", 0)))
PY
