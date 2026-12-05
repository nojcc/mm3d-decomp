#!/usr/bin/env bash
# ci_no_game_data.sh: fail a change that adds game data, the compiler, or any
# other binary or derived file. Adapted from God Hand's scripts/checks guard.
#
# The project's first rule is to never commit game data: code.bin, the exheader,
# RomFS files, cartridge or CIA images, or anything built from them (CONTRIBUTING).
# This guard enforces it on every PR and push, in two layers:
#
#   1. A denylist of game-data, toolchain and build-output paths.
#   2. A binary backstop: the repository is all text, so any added file git treats
#      as binary is rejected even if the denylist missed it (a renamed code.bin, a
#      stray .o).
#
# It checks paths and file types only. tools/checks/no_game_bytes.py checks file
# contents against the contributor's own code.bin, locally.
#
# Usage:
#   tools/checks/ci_no_game_data.sh [FILE ...]   check exactly these paths
#   tools/checks/ci_no_game_data.sh              check the files changed since
#                                                $DIFF_BASE (default origin/main)
#
# Exit codes:
#   0   the changed set was determined and holds no game data (an empty change
#       over a real range is a pass).
#   1   a disallowed file is in the change.
#   2   the changed set could not be determined: the verdict is void, not a pass
#       (the base does not resolve, the diff fails, or the range is empty by
#       construction because the merge base is HEAD).
#   77  not a git repository and no paths given.
set -uo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
cd "$ROOT" || exit 77

# Matched case-insensitively against each repository-relative path.
DENY_RE='\.(bin|cia|3ds|cci|cxi|cfa|app|romfs|exefs|bcsar|bcstm|zar|gar|lzs|o|obj|elf|axf|map|lst|exe|dll|zip|7z)$|^orig/|^build/|^tools_cache/|(^|/)code\.bin|(^|/)exheader'

declare -a FILES=()
EXPLICIT_PATHS=0
if [[ $# -gt 0 ]]; then
    FILES=("$@")
    EXPLICIT_PATHS=1
else
    if ! git rev-parse --git-dir >/dev/null 2>&1; then
        echo "ci_no_game_data: not a git repository and no paths given; skip."
        exit 77
    fi
    # An unset or empty DIFF_BASE both mean origin/main: a push event expands
    # github.event.pull_request.base.sha to the empty string.
    BASE="${DIFF_BASE:-origin/main}"
    if ! BASE_SHA=$(git rev-parse --verify -q "${BASE}^{commit}"); then
        echo "ci_no_game_data: base '$BASE' does not resolve to a commit, so the"
        echo "  changed set cannot be determined. Verdict void, not a pass."
        exit 2
    fi
    if ! HEAD_SHA=$(git rev-parse --verify -q "HEAD^{commit}"); then
        echo "ci_no_game_data: HEAD does not resolve to a commit. Verdict void."
        exit 2
    fi
    if ! MERGE_BASE=$(git merge-base "$BASE_SHA" "$HEAD_SHA" 2>/dev/null); then
        echo "ci_no_game_data: no merge base between '$BASE' and HEAD. Verdict void."
        exit 2
    fi
    if [[ "$MERGE_BASE" == "$HEAD_SHA" ]]; then
        echo "ci_no_game_data: the merge base of '$BASE' and HEAD is HEAD itself"
        echo "  (${HEAD_SHA:0:12}), so the diff is empty by construction and checks"
        echo "  nothing. On a push, pass the push's own base (github.event.before)."
        echo "  Verdict void, not a pass."
        exit 2
    fi
    if ! DIFF_OUT=$(git diff --name-only --diff-filter=ACMR "$BASE_SHA...$HEAD_SHA"); then
        echo "ci_no_game_data: 'git diff $BASE...HEAD' failed. Verdict void."
        exit 2
    fi
    if [[ -n "$DIFF_OUT" ]]; then
        while IFS= read -r line; do FILES+=("$line"); done <<<"$DIFF_OUT"
    fi
fi

if [[ ${#FILES[@]} -eq 0 ]]; then
    if [[ $EXPLICIT_PATHS -eq 1 ]]; then
        echo "ci_no_game_data: no paths given. Verdict void."
        exit 2
    fi
    echo "ci_no_game_data: range ${BASE_SHA:0:12}...${HEAD_SHA:0:12} changed no file (vacuous pass)."
    exit 0
fi

# git's own binary heuristic: --numstat prints "-<tab>-" for binary content.
is_binary() {
    local f="$1" stat
    [[ -f "$f" ]] || return 1
    stat=$(git diff --numstat --no-index /dev/null "$f" 2>/dev/null)
    [[ "$stat" == "-"$'\t'"-"* ]]
}

declare -a VIOLATIONS=()
for f in "${FILES[@]}"; do
    if printf '%s\n' "$f" | grep -iqE "$DENY_RE"; then
        VIOLATIONS+=("$f  (game data, toolchain or build output)")
        continue
    fi
    if is_binary "$f"; then
        VIOLATIONS+=("$f  (binary file; this repository is text only)")
    fi
done

if [[ ${#VIOLATIONS[@]} -gt 0 ]]; then
    echo "ci_no_game_data: ${#VIOLATIONS[@]} disallowed file(s) in this change:"
    for v in "${VIOLATIONS[@]}"; do
        echo "   - $v"
    done
    echo
    echo "Never commit code.bin, the exheader, RomFS files, cartridge images, the"
    echo "compiler, or anything built from them. Use your own dump, locally."
    exit 1
fi

echo "ci_no_game_data: ${#FILES[@]} changed file(s) checked; no game data."
exit 0
