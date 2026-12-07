#!/bin/zsh
# P191: desktop saves round trip on the native slice (headless, PORT_SAVE_FLOW=desktop, PORT_SAVE_LOG=1).
#  1 fresh: no save file, so boot writes one with the defaults; port/tests/pads/modes/option.pad changes options, opens
#    RESET SAVE DATA and answers NO, then leaves Options: the autosave writes the changed options.
#  2 reload: a plain boot from that folder loads the changed options.
#  3 reset: option.pad up to RESET SAVE DATA, then YES: the options return to the defaults of run 1 and are saved.
#  4 after: a plain boot from that folder loads the defaults.
# No card screen or message is involved anywhere (PORT_SAVE_FLOW=desktop). Usage: port/tools/save_roundtrip.sh
# env: BIN (default try/scratch/p151/wasm2c/boot_slice), OUT (default try/scratch/p191/roundtrip),
#      DISC_IMAGE (default <repo>/Capcom vs SNK 2 PS2.iso)
R="$(cd "$(dirname "$0")/../.." && pwd)"
BIN=${BIN:-$R/try/scratch/p151/wasm2c/boot_slice}; OUT=${OUT:-$R/try/scratch/p191/roundtrip}
ISO=${DISC_IMAGE:-$R/Capcom vs SNK 2 PS2.iso}
# option.pad steps through the PS2 list; here VIDEO (P199) comes before RESET SAVE DATA, so one more DOWN
PAD=$(sed 's/2344:40:2:0,/2344:40:2:0,2374:40:2:0,/' "$R/port/tests/pads/modes/option.pad")
# option.pad enters RESET SAVE DATA with the press at flip 2404; from there: LEFT (YES), then OK
RESET_PAD="${PAD%%,2504:*},2470:80:2:0,2530:4000:2:0"
fail() { echo "save_roundtrip: FAIL: $*"; exit 1; }
run() {  # run <dir> <from-dir|-> <frames> [pad]
    rm -rf "$OUT/$1"; mkdir -p "$OUT/$1/save"
    [ "$2" != - ] && cp "$OUT/$2/save/"* "$OUT/$1/save/"
    ( cd "$OUT/$1" && env PORT_HEADLESS=1 PORT_SAVE_DIR=save PORT_SAVE_FLOW=desktop PORT_SAVE_LOG=1 \
        PORT_DISC_IMAGE="$ISO" PORT_BOOT_PAST_TITLE=1 PORT_BOOT_FRAMES=$3 ${4:+PORT_BOOT_PAD=$4} "$BIN" \
        </dev/null 2>&1 | grep -a '^\[save\]' > save.log )
}
opts() { grep -a "^\[save\] $2 kind 0 -> 0 " "$OUT/$1/save.log" | sed -n "${3:-1}p" | awk '{print $NF}'; }
mkdir -p "$OUT"
run fresh - 3700 "$PAD"
DEF=$(opts fresh save 1); CHANGED=$(opts fresh save '$')
[ -n "$DEF" ] || fail "fresh boot wrote no save"
[ "$DEF" != "$CHANGED" ] || fail "leaving Options did not autosave changed options"
grep -aq "^\[save\] reset" "$OUT/fresh/save.log" && fail "answering NO reset the save"
run reload fresh 400
[ "$(opts reload load)" = "$CHANGED" ] || fail "the next boot did not load the changed options"
run reset fresh 2800 "$RESET_PAD"
[ "$(opts reset load)" = "$CHANGED" ] || fail "reset run did not start from the changed options"
grep -aq "^\[save\] reset" "$OUT/reset/save.log" || fail "RESET SAVE DATA (YES) did not reset"
[ "$(opts reset save '$')" = "$DEF" ] || fail "after the reset the saved options are not the defaults"
run after reset 400
[ "$(opts after load)" = "$DEF" ] || fail "the boot after the reset did not load the defaults"
echo "save_roundtrip: OK (autosave, reload, reset, reload; files: $(ls "$OUT/after/save" | tr '\n' ' '))"
