#!/bin/sh
# Run a script from tools/ghidra/ headlessly against a read-only snapshot of
# ghidra/cvs2 (so it works while the GUI has the project open).
# Usage: tools/ghidra.sh Decomp.java pl22_win1 pl22_win2
set -e
ROOT=$(cd "$(dirname "$0")/.." && pwd)
WORK="${TMPDIR:-/tmp}/cvs2-ghidra"
mkdir -p "$WORK/proj" "$WORK/scripts"
rsync -a --delete --exclude '*.lock*' "$ROOT/ghidra/cvs2.gpr" "$ROOT/ghidra/cvs2.rep" "$WORK/proj/"
cp "$ROOT"/tools/ghidra/*.java "$WORK/scripts/"   # analyzeHeadless mishandles spaces in paths
SCRIPT=$1; shift
JAVA_HOME="${JAVA_HOME:-/opt/homebrew/opt/openjdk@21}" \
  "$(brew --prefix ghidra)/libexec/support/analyzeHeadless" "$WORK/proj" cvs2 \
  -process SLUS_202.46 -noanalysis -readOnly -scriptPath "$WORK/scripts" \
  -postScript "$SCRIPT" "$@" 2>&1 |
  grep -E '\.java> |^[^IW /]|^ {2}[^/ ]|^\s*$' | sed 's/^INFO  [A-Za-z]*\.java> //; s/ (GhidraScript) *$//'
