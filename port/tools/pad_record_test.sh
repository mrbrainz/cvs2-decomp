#!/bin/zsh
# P209: PORT_PAD_RECORD on the native executable (port/tools/wasm_host_pad.c). The P68 fight script
# (tests/pads/p68_fight.pad, cards from tests/cards, card save flow, 2,600 flips) goes in through the live input path
# (PORT_PAD_RECORD_TEST stands in for the devices) while PORT_PAD_RECORD writes it out; then:
#  1 the recording replays (PORT_BOOT_PAD) to a state-hash trace byte-equal to the recorded run's
#  2 both equal the plain scripted run of p68_fight.pad (live path and script path give the game the same input)
# WINDOWED=1 records in a window on the GPU (a window opens for the run), replays headless.
# Usage: port/tools/pad_record_test.sh   env: BIN (default try/scratch/p151/wasm2c/boot_slice), OUT (default
# try/scratch/p209/record), FLIPS (default 2600)
R="$(cd "$(dirname "$0")/../.." && pwd)"
BIN=${BIN:-$R/try/scratch/p151/wasm2c/boot_slice}; OUT=${OUT:-$R/try/scratch/p209/record}; FLIPS=${FLIPS:-2600}
PAD="$(cat "$R/port/tests/pads/p68_fight.pad")"
fail() { echo "pad_record_test: FAIL: $*"; exit 1; }
[ -d "$R/disc/PS2" ] || fail "no disc folder at $R/disc"
rm -rf "$OUT"; mkdir -p "$OUT"
run() {  # run <dir> [env...]
    local d="$OUT/$1"; shift
    mkdir -p "$d/save"; cp -R "$R/port/tests/cards/mc0" "$R/port/tests/cards/mc1" "$d/save/"
    ( cd "$d" && env -i PATH="$PATH" HOME="$HOME" PORT_SAVE_DIR=save PORT_DISC_DIR="$R/disc/PS2" PORT_SAVE_FLOW=card \
        PORT_NO_DIALOG=1 PORT_BOOT_PAST_TITLE=1 PORT_BOOT_FRAMES=$FLIPS PORT_BOOT_STATE_HASH=trace.csv "$@" "$BIN" \
        </dev/null > run.log 2>&1 ); grep -q "stopped at frame $FLIPS (frame limit); 0 holes" "$d/run.log" || fail "$1 did not run to $FLIPS ($d/run.log)"
}
if [ "${WINDOWED:-0}" = 1 ]; then run rec PORT_GPU=1 PORT_PAD_RECORD="$OUT/rec.pad" PORT_PAD_RECORD_TEST="$PAD"
else run rec PORT_HEADLESS=1 PORT_PAD_RECORD="$OUT/rec.pad" PORT_PAD_RECORD_TEST="$PAD"; fi
grep -q "^\[pad-host\] recorded flips 1-" "$OUT/rec/run.log" && [ -s "$OUT/rec.pad" ] || fail "no recording ($OUT/rec/run.log)"
run replay PORT_HEADLESS=1 PORT_BOOT_PAD="$(cat "$OUT/rec.pad")"
cmp -s "$OUT/rec/trace.csv" "$OUT/replay/trace.csv" || fail "case 1: the replay's trace differs from the recorded run's"
run script PORT_HEADLESS=1 PORT_BOOT_PAD="$PAD"
cmp -s "$OUT/rec/trace.csv" "$OUT/script/trace.csv" || fail "case 2: the recorded run's trace differs from the scripted run's"
echo "pad_record_test: OK ($(grep -c . "$OUT/rec/trace.csv") trace lines equal; $(tr ',' '\n' < "$OUT/rec.pad" | grep -c .) entries recorded$([ "${WINDOWED:-0}" = 1 ] && echo ', windowed'))"
