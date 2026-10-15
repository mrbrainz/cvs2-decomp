#!/bin/bash
# decomp-permuter compile hook: compile.sh in.c -o out.o  (MWCC 2.4 via mwccgap + wibo, -O3,p).
# wibo hangs on compile errors and on a tty stdin: stdin=/dev/null, hard timeout, and the whole
# process group is killed on timeout so no wibo is left behind.
[ -n "$PERMUTE_ROOT" ] || PERMUTE_ROOT="$(dirname "$(git -C "$(dirname "$0")" rev-parse --path-format=absolute --git-common-dir)")"
ROOT="$PERMUTE_ROOT"
IN="$(cd "$(dirname "$1")" && pwd)/$(basename "$1")"; OUT="$3"
case "$OUT" in /*) ;; *) OUT="$PWD/$OUT";; esac
cd "$ROOT" || exit 1
MWCIncludes=. exec timeout -s KILL "${PERMUTE_CC_TIMEOUT:-20}" \
  .venv/bin/python tools/mwccgap/mwccgap.py "$IN" "$OUT" \
  --mwcc-path tools/compilers/mwcps2-2.4-001213/mwccps2.exe --use-wibo --wibo-path tools/bin/wibo-macos \
  --as-march r5900 --as-mabi o64 --macro-inc-path include/gap_prelude.inc -c -O3,p -Iinclude \
  </dev/null >/dev/null 2>&1
