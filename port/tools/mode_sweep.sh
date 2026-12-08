#!/bin/bash
# P157: play each mode pad (port/tests/pads/modes/<mode>.pad) on the native slice with strict holes, same pad, cards and
# HP test aid as the reference, then compare the state-hash traces, the sound request logs and four pictures (port/tools/parity.py).
# TD-115: a run that does not reach its stop flip with 0 holes fails the sweep (exit 1), whatever PARITY_STRICT says.
# The pictures (flips stop/4, stop/2, 3*stop/4, stop-2; color_edit 1320 for stop/2) are native ones, recorded by parity_baseline.py record-native
# --pictures; the traces and sound are the recomp's. A missing reference picture fails the sweep.
# P200: the reference is the frozen baseline PARITY_BASE/modes/<mode> (default try/parity_baseline; record or
# re-record with port/tools/parity_baseline.py), with the allow list port/tools/parity_allow.txt.
# usage: port/tools/mode_sweep.sh [mode ...]   (default: every mode in the table below)
# env: OUT (default try/scratch/modes), BIN (native slice, default try/scratch/p151/wasm2c/boot_slice),
#      STRICT=0 to let holes through, PARITY_STRICT=1 to exit 1 on a difference the allow list does not accept,
#      DISC_IMAGE=<iso> to run the native slice from the disc image alone (P189, no PORT_DISC_DIR),
#      NATIVE_ONLY=1 to skip the parity check.
# Every run sets PORT_FIXED_CLOCK=1 (P194): the attract demo is timed by flMISCGetMicroSecond, the host's wall clock
# otherwise, so traces past a return to the title would differ from run to run.
# P163: attract, here_come and here_come_select have no baseline: name them, with NATIVE_ONLY=1.
# Table: mode stop_flip one_hp full_hp cards_from (- = none; cards_from = an earlier mode's saved cards).
R="$(cd "$(dirname "$0")/../.." && pwd)"
OUT=${OUT:-$R/try/scratch/modes}; BIN=${BIN:-$R/try/scratch/p151/wasm2c/boot_slice}
row() { case $1 in
  training) echo "4300 - - -";; color_edit) echo "2200 - - -";; option) echo "3700 - - -";;
  option_then_vs) echo "5500 - - -";; vs) echo "14400 p2 - -";; vs_replay_save) echo "6200 p2 - -";;
  replay) echo "3000 - - vs_replay_save";; arcade) echo "37000 p2 p1 -";; survival) echo "54600 p2 - -";;
  groove_edit) echo "39000 p2 p1 -";;
  attract) echo "12000 - - -";; here_come) echo "8000 - - -";; here_come_select) echo "6000 - - -";; *) echo "unknown mode $1" >&2; exit 2;; esac; }
ALL="training color_edit option option_then_vs vs vs_replay_save replay arcade survival groove_edit"
EXTRA="attract here_come here_come_select"   # no baseline (P163)
[ "$1" = --list ] && { echo $ALL; exit 0; }
[ "$1" = --list-extra ] && { echo $EXTRA; exit 0; }
NAT_DISC="PORT_DISC_DIR=$R/disc/PS2"; [ -n "$DISC_IMAGE" ] && NAT_DISC="PORT_DISC_IMAGE=$DISC_IMAGE"
BASE=${PARITY_BASE:-$R/try/parity_baseline}; ALLOW=$R/port/tools/parity_allow.txt; FAIL=0
STRICT_ENV=$([ "${STRICT-1}" = 1 ] && echo PORT_BOOT_STRICT=1 || echo PORT_BOOT_NONSTRICT=1)
mkdir -p "$OUT"; cd "$OUT" || exit 1
shots() { local half=$(($2 / 2)); [ $1 = color_edit ] && half=1320   # the editor; flip 1100 is a white fade
  echo "$(($2 / 4)) $half $(($2 * 3 / 4)) $(($2 - 2))"; }
for m in ${*:-$ALL}; do
  r=$(row $m) || exit 2; read stop one full from <<<"$r"
  [ "$one" = - ] && one=; [ "$full" = - ] && full=
  echo "== $m stop $stop one=$one full=$full cards=$from $(date +%T)"
  REF=$BASE/modes/$m
  if [ "${NATIVE_ONLY:-0}" != 1 ] && [ ! -s "$REF/trace.csv" ]; then
    echo "no reference trace $REF/trace.csv (port/tools/parity_baseline.py)"; exit 2; fi
  rm -rf nat_$m; mkdir -p nat_$m/save
  if [ "$from" = - ]; then cp -R "$R/port/tests/cards/mc0" "$R/port/tests/cards/mc1" nat_$m/save/
  else cp -R nat_$from/save/mc0 nat_$from/save/mc1 nat_$m/save/; fi
  ( cd nat_$m && env PORT_HEADLESS=1 PORT_FIXED_CLOCK=1 PORT_SAVE_DIR=save "$NAT_DISC" \
      PORT_BOOT_PAD="$(cat "$R/port/tests/pads/modes/$m.pad")" PORT_BOOT_PAST_TITLE=1 PORT_BOOT_FRAMES=$stop $STRICT_ENV \
      PORT_BOOT_STATE_HASH=trace.csv PORT_BOOT_TRACE=1 PORT_SOUND_LOG=1 PORT_SND_PCM_OUT=sound.pcm PORT_BOOT_ONE_HP=$one PORT_BOOT_FULL_HP=$full \
      PORT_BOOT_SHOTS=$(shots $m $stop | tr ' ' ,) "$BIN" </dev/null > run.log 2>&1; echo "native rc=$?" >> run.log )
  grep -a "stopped\|hole\|^\[refused\]\|native rc\|Abort\|out of" nat_$m/run.log | grep -v flLockTexture | tail -4
  grep -aq "stopped at frame $stop (frame limit); 0 holes" nat_$m/run.log || {
    echo "FAIL $m: the run did not reach flip $stop with 0 holes (nat_$m/run.log)"; FAIL=1; }
  if [ "${NATIVE_ONLY:-0}" != 1 ]; then
    CHECK=(--allow "$ALLOW" --entry modes/$m); [ "${PARITY_STRICT:-0}" = 1 ] && CHECK+=(--strict)
    python3 "$R/port/tools/parity.py" trace nat_$m/trace.csv "$REF/trace.csv" --window 0 "${CHECK[@]}" > nat_$m/parity.txt 2>&1 || FAIL=1
    tail -9 nat_$m/parity.txt
    SLOG="$REF/sound.log"; [ -s "$SLOG" ] || SLOG="$REF/probe.log"
    PCM=(); [ -s "$REF/sound.pcm" ] && [ -s nat_$m/sound.pcm ] && PCM=(--pcm nat_$m/sound.pcm "$REF/sound.pcm")
    python3 "$R/port/tools/parity.py" sound nat_$m/run.log "$SLOG" "${PCM[@]}" "${CHECK[@]}" > nat_$m/sound.txt 2>&1 || FAIL=1
    tail -7 nat_$m/sound.txt
    for f in $(shots $m $stop); do
      shot=nat_$m/$(printf "shot_%04d.ppm" $f)
      if [ ! -s "$REF/frame_$f.ppm" ]; then echo "FAIL $m: no reference picture $REF/frame_$f.ppm"; FAIL=1
      elif [ ! -s "$shot" ]; then echo "FAIL $m: no native shot of flip $f"; FAIL=1
      else python3 "$R/port/tools/parity.py" frame "$shot" "$REF/frame_$f.ppm" --name $f "${CHECK[@]}" || FAIL=1; fi
    done
  fi
done
echo "== all done $(date +%T)"
exit $FAIL
