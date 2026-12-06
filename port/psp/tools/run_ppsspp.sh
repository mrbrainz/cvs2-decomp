#!/bin/zsh
# Launch an EBOOT.PBP in PPSSPP and wait for a log marker.
# Usage: run_ppsspp.sh <game_name> <eboot_path> <env_file> <log_name> <out_log> <done_regex> [timeout_s]
set -euo pipefail
if (( $# < 6 )); then
  echo "usage: $0 <game_name> <eboot_path> <env_file> <log_name> <out_log> <done_regex> [timeout_s]" >&2
  exit 2
fi
NAME=$1
EBOOT=$2
ENVFILE=$3
LOGNAME=$4
OUTLOG=$5
DONE_RE=$6
LIM=${7:-120}

G="$HOME/.config/ppsspp/PSP/GAME/$NAME"
mkdir -p "$G" "$(dirname "$OUTLOG")"
cp "$EBOOT" "$G/EBOOT.PBP"
if [[ -n "$ENVFILE" && -f "$ENVFILE" ]]; then
  cp "$ENVFILE" "$G/env.txt"
else
  rm -f "$G/env.txt"
fi
: > "$G/$LOGNAME"

/Applications/PPSSPPSDL.app/Contents/MacOS/PPSSPPSDL "$G/EBOOT.PBP" >/dev/null 2>&1 &
pid=$!
t=0
while (( t < LIM )); do
  sleep 1
  t=$((t + 1))
  if grep -qE "$DONE_RE" "$G/$LOGNAME" 2>/dev/null; then
    break
  fi
  kill -0 "$pid" 2>/dev/null || break
done
sleep 1
kill "$pid" 2>/dev/null || true
wait "$pid" 2>/dev/null || true
cp "$G/$LOGNAME" "$OUTLOG"
echo "ended after ${t}s"
cat "$OUTLOG"
