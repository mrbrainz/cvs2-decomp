#!/bin/bash
# P157: play each mode pad (port/recomp/modes/<mode>.pad) on the native slice with strict holes, same pad, cards and
# HP test aid as the reference, then compare the state-hash traces and the sound request logs (port/tools/parity.py).
# P200: the reference is the frozen baseline PARITY_BASE/modes/<mode> (default try/parity_baseline; record or
# re-record with port/tools/parity_baseline.py), with the allow list port/tools/parity_allow.txt.
# usage: port/tools/mode_sweep.sh [mode ...]   (default: every mode in the table below)
# env: OUT (default try/scratch/modes), BIN (native slice, default try/scratch/p151/wasm2c/boot_slice),
#      STRICT=0 to let holes through, PARITY_STRICT=1 to exit 1 on a difference the allow list does not accept,
#      DISC_IMAGE=<iso> to run the native slice from the disc image alone (P189, no PORT_DISC_DIR),
#      NATIVE_ONLY=1 to skip the parity check,
#      LIVE_RECOMP=1 to run the recomp probe beside it instead of reading the baseline (until P202; REUSE=1 keeps
#      an existing recomp trace).
# Table: mode stop_flip one_hp full_hp cards_from (- = none; cards_from = an earlier mode's saved cards).
R="$(cd "$(dirname "$0")/../.." && pwd)"
OUT=${OUT:-$R/try/scratch/modes}; BIN=${BIN:-$R/try/scratch/p151/wasm2c/boot_slice}
row() { case $1 in
  training) echo "4300 - - -";; color_edit) echo "2200 - - -";; option) echo "3700 - - -";;
  option_then_vs) echo "5500 - - -";; vs) echo "14400 p2 - -";; vs_replay_save) echo "6200 p2 - -";;
  replay) echo "3000 - - vs_replay_save";; arcade) echo "37000 p2 p1 -";; survival) echo "54600 p2 - -";;
  groove_edit) echo "39000 p2 p1 -";; *) echo "unknown mode $1" >&2; exit 2;; esac; }
ALL="training color_edit option option_then_vs vs vs_replay_save replay arcade survival groove_edit"
[ "$1" = --list ] && { echo $ALL; exit 0; }
NAT_DISC="PORT_DISC_DIR=$R/disc/PS2"; [ -n "$DISC_IMAGE" ] && NAT_DISC="PORT_DISC_IMAGE=$DISC_IMAGE"
BASE=${PARITY_BASE:-$R/try/parity_baseline}; ALLOW=$R/port/tools/parity_allow.txt; FAIL=0
[ "${NATIVE_ONLY:-0}" = 1 ] && REUSE=1
[ "${LIVE_RECOMP:-0}" = 1 ] || REUSE=1
STRICT_ENV=$([ "${STRICT-1}" = 1 ] && echo PORT_BOOT_STRICT=1 || echo PORT_BOOT_NONSTRICT=1)
mkdir -p "$OUT"; cd "$OUT" || exit 1
for m in ${*:-$ALL}; do
  r=$(row $m) || exit 2; read stop one full from <<<"$r"
  [ "$one" = - ] && one=; [ "$full" = - ] && full=
  echo "== $m stop $stop one=$one full=$full cards=$from $(date +%T)"
  REC=1; [ "${REUSE:-0}" = 1 ] && { [ -s rec_$m/trace.csv ] || [ "${NATIVE_ONLY:-0}" = 1 ] || [ "${LIVE_RECOMP:-0}" != 1 ]; } && REC=0
  REF=rec_$m; [ "${LIVE_RECOMP:-0}" = 1 ] || REF=$BASE/modes/$m
  if [ "${NATIVE_ONLY:-0}" != 1 ] && [ ! -s "$REF/trace.csv" ]; then
    echo "no reference trace $REF/trace.csv (port/tools/parity_baseline.py record-recomp modes/$m)"; exit 2; fi
  rm -rf nat_$m; mkdir -p nat_$m/save; [ $REC = 1 ] && { rm -rf rec_$m; mkdir -p rec_$m; }
  if [ "$from" = - ]; then cp -R "$R/port/recomp/mc0" "$R/port/recomp/mc1" nat_$m/save/
    [ $REC = 1 ] && cp -R "$R/port/recomp/mc0" "$R/port/recomp/mc1" rec_$m/
  else cp -R nat_$from/save/mc0 nat_$from/save/mc1 nat_$m/save/; [ $REC = 1 ] && cp -R rec_$from/mc0 rec_$from/mc1 rec_$m/; fi
  [ $REC = 1 ] && ( cd rec_$m && env PORT_HEADLESS=1 CVS2_PACE=0 CVS2_PROBE_PAD="@$R/port/recomp/modes/$m.pad" \
      CVS2_PROBE_STATE_HASH=trace.csv CVS2_PROBE_STOP_FLIP=$stop CVS2_PROBE_SECONDS=$((stop / 20 + 120)) \
      CVS2_PROBE_PNG=last.png CVS2_TEST_ONE_HP=$one CVS2_TEST_FULL_HP=$full PORT_SAVE_DIR=. \
      "$R/port/build/recomp-O1/probe" "$R/disc/SLUS_202.46" "$R/disc" </dev/null > probe.log 2>&1
      echo "recomp rc=$?" >> probe.log ) &
  ( cd nat_$m && env PORT_HEADLESS=1 PORT_SAVE_DIR=save "$NAT_DISC" \
      PORT_BOOT_PAD="$(cat "$R/port/recomp/modes/$m.pad")" PORT_BOOT_PAST_TITLE=1 PORT_BOOT_FRAMES=$stop $STRICT_ENV \
      PORT_BOOT_STATE_HASH=trace.csv PORT_BOOT_TRACE=1 PORT_SOUND_LOG=1 PORT_SND_PCM_OUT=sound.pcm PORT_BOOT_ONE_HP=$one PORT_BOOT_FULL_HP=$full \
      PORT_BOOT_SHOTS=$((stop - 2)) "$BIN" </dev/null > run.log 2>&1; echo "native rc=$?" >> run.log )
  wait
  grep -a "stopped\|hole\|native rc\|Abort\|out of" nat_$m/run.log | grep -v flLockTexture | tail -4
  [ $REC = 1 ] && grep -a "recomp rc\|Unimplemented\|STALL" rec_$m/probe.log | tail -2
  if [ "${NATIVE_ONLY:-0}" != 1 ]; then
    CHECK=(--allow "$ALLOW" --entry modes/$m); [ "${PARITY_STRICT:-0}" = 1 ] && CHECK+=(--strict)
    python3 "$R/port/tools/parity.py" trace nat_$m/trace.csv "$REF/trace.csv" --window 0 "${CHECK[@]}" > nat_$m/parity.txt 2>&1 || FAIL=1
    tail -9 nat_$m/parity.txt
    SLOG="$REF/sound.log"; [ -s "$SLOG" ] || SLOG="$REF/probe.log"
    PCM=(); [ -s "$REF/sound.pcm" ] && [ -s nat_$m/sound.pcm ] && PCM=(--pcm nat_$m/sound.pcm "$REF/sound.pcm")
    python3 "$R/port/tools/parity.py" sound nat_$m/run.log "$SLOG" "${PCM[@]}" "${CHECK[@]}" > nat_$m/sound.txt 2>&1 || FAIL=1
    tail -7 nat_$m/sound.txt
  fi
done
echo "== all done $(date +%T)"
exit $FAIL
