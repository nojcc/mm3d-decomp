#!/bin/sh
# Analyse one version's code.bin with Ghidra and export its function list.
#   tools/ghidra/analyze.sh v11        # scratch/v11/{code.bin,exheader.bin} -> build/decomp/v11_functions.csv
# Needs Ghidra 12 (analyzeHeadless on PATH, or GHIDRA_HOME) and a JDK 21+ (JAVA_HOME).
# Runs of different versions must not start at the same moment the first time:
# Ghidra creates its shared cache folder on first use.
set -eu
V=${1:?usage: analyze.sh <v10|v11>}
REPO=$(cd "$(dirname "$0")/../.." && pwd)
cd "$REPO"
if [ -n "${GHIDRA_HOME:-}" ]; then
    AH="$GHIDRA_HOME/support/analyzeHeadless"
elif command -v analyzeHeadless >/dev/null 2>&1; then
    AH=analyzeHeadless
elif command -v brew >/dev/null 2>&1 && [ -x "$(brew --prefix ghidra)/libexec/support/analyzeHeadless" ]; then
    AH="$(brew --prefix ghidra)/libexec/support/analyzeHeadless"
    : "${JAVA_HOME:=$(brew --prefix openjdk@25)/libexec/openjdk.jdk/Contents/Home}"
    export JAVA_HOME
else
    echo "analyzeHeadless not found; set GHIDRA_HOME" >&2; exit 1
fi
mkdir -p "build/ghidra-$V" build/decomp
OUT="$REPO/build/decomp/${V}_functions.csv"
# 1. import, lay out the segments, auto-analyse
"$AH" "build/ghidra-$V" "mm3d_$V" -import "scratch/$V/code.bin" -overwrite \
    -processor ARM:LE:32:v6 -loader BinaryLoader -loader-baseAddr 0x100000 \
    -scriptPath tools/ghidra -preScript SetupCtrMemory.java "scratch/$V/exheader.bin" \
    > "build/ghidra-$V.log" 2>&1
# 2. find what auto-analysis missed, then export
"$AH" "build/ghidra-$V" "mm3d_$V" -process code.bin -noanalysis -scriptPath tools/ghidra \
    -postScript DiscoverFunctions.java -postScript ExportFunctions.java "$OUT" \
    > "build/ghidra-$V-discover.log" 2>&1
grep -E 'round|created|wrote' "build/ghidra-$V-discover.log" | sed 's/^INFO  //; s/ (GhidraScript).*//'
