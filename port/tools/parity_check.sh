#!/bin/bash
# P200: one native run directory against its frozen baseline entry (port/tools/parity_baseline.py): state trace,
# RAM dumps, frames and sound, each through port/tools/parity.py with the allow list port/tools/parity_allow.txt.
# usage: port/tools/parity_check.sh ENTRY RUN_DIR WASM [MAP]
#   ENTRY  title | p68 | modes/<mode>;  RUN_DIR holds the native trace.csv, ram_<f>.ram, ram_shadows.txt,
#   shot_NNNN.ppm, run.log (PORT_SOUND_LOG lines) and sound.pcm;  WASM the module (function table indices);
#   MAP build/SLUS_202.46.map (list only game-TU data).
# env: PARITY_BASE (default try/parity_baseline), PARITY_REF (a directory to use instead of BASE/ENTRY, e.g. another
#      native run), PARITY_STRICT=1 (exit 1 on any difference the allow list does not accept).
R="$(cd "$(dirname "$0")/../.." && pwd)"
ENTRY=$1 RUN=$2 WASM=$3 MAP=$4
[ -n "$WASM" ] || { sed -n 2,9p "$0"; exit 2; }
REF=${PARITY_REF:-${PARITY_BASE:-$R/try/parity_baseline}/$ENTRY}
[ -s "$REF/trace.csv" ] || { echo "parity_check: no baseline $REF (port/tools/parity_baseline.py)"; exit 2; }
P() { python3 "$R/port/tools/parity.py" "$@"; }
CHECK=(--allow "$R/port/tools/parity_allow.txt" --entry "$ENTRY"); [ "${PARITY_STRICT:-0}" = 1 ] && CHECK+=(--strict)
FAIL=0
echo "== $ENTRY: $RUN against $REF"
P trace "$RUN/trace.csv" "$REF/trace.csv" "${CHECK[@]}" || FAIL=1
for ref in "$REF"/ram_*.ram; do
  [ -e "$ref" ] || continue
  f=${ref##*/ram_}; f=${f%.ram}
  [ -s "$RUN/ram_$f.ram" ] || { echo "ram_$f.ram: no native dump (PORT_BOOT_RAMDUMP_FRAMES)"; FAIL=1; continue; }
  P ram "$RUN/ram_$f.ram" "$ref" --wasm "$WASM" --shadows "$RUN/ram_shadows.txt" ${MAP:+--map "$MAP"} "${CHECK[@]}" || FAIL=1
done
for ref in "$REF"/frame_*.png "$REF"/frame_*.ppm; do
  [ -e "$ref" ] || continue
  f=${ref##*/frame_}; f=${f%.*}
  # P154: a recomp PNG of flip f shows what native draws in flip f-3 (display list, buffer swap and field latch come
  # later there), as two woven fields; a baseline recorded from the native build (PPM) is the shot of flip f itself.
  n=$f; WOVEN=(); case $ref in *.png) n=$((f - 3)); WOVEN=(--woven);; esac
  shot=$(printf "%s/shot_%04d.ppm" "$RUN" "$n")
  [ -s "$shot" ] || { echo "frame $f: no native shot of flip $n (PORT_BOOT_SHOTS)"; FAIL=1; continue; }
  P frame "$shot" "$ref" --name "$f" ${WOVEN[@]+"${WOVEN[@]}"} "${CHECK[@]}" || FAIL=1
done
SLOG="$REF/sound.log"; [ -s "$SLOG" ] || SLOG="$REF/probe.log"
if [ -s "$SLOG" ] && [ -s "$RUN/run.log" ]; then
  PCM=(); [ -s "$REF/sound.pcm" ] && [ -s "$RUN/sound.pcm" ] && PCM=(--pcm "$RUN/sound.pcm" "$REF/sound.pcm")
  P sound "$RUN/run.log" "$SLOG" "${PCM[@]}" "${CHECK[@]}" || FAIL=1
fi
exit $FAIL
