#!/bin/sh
# Use the repository's git hooks (.githooks/): formatting and lint before each commit,
# every check (tools/check.py) before each push. Run once per clone.
set -eu
ROOT=$(cd "$(dirname "$0")/.." && pwd)
git -C "$ROOT" config core.hooksPath .githooks
chmod +x "$ROOT/.githooks/"*
echo "git hooks installed: pre-commit (format, lint) and pre-push (every check)"
