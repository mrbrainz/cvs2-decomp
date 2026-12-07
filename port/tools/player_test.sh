#!/bin/zsh
# P160: the native executable's player settings and reports, headless (wasm_host_player.c). HOME is a scratch folder,
# so the per-user folder is inside it. Cases:
#  1 --play --disc ISO: game.ini gets disc=, the saves go to the per-user folder (system.sav, P191)
#  2 --play alone: the disc comes from game.ini
#  3 --save DIR: game.ini gets save=, the saves go to DIR, game.ini stays in the per-user folder
#  4 --disc that does not exist: exit 2 with a message, game.ini unchanged
#  5 PORT_FORCE_FAIL=trap@120: exit 134, a trap report naming build and frame 120
#  6 PORT_FORCE_FAIL=freeze@120, PORT_STALL_SECONDS=2: exit 3, a freeze report naming build and frame 120
#  7 P205 window keys: game.ini values and --window/--aspect/--vsync/--hidpi reach the PORT_* variables (seen in a trap
#    report), the options are written back keeping the other lines, a bad game.ini value is ignored with a message,
#    and an environment variable wins over its option
#    P100 input keys: --input split reaches PORT_INPUT and game.ini; p1_*/p2_* lines are applied on both launches and
#    stay in game.ini, a bad one is ignored with a message; gamecontrollerdb.txt next to game.ini is found
#  8 --scale with a bad value: exit 2 with a message
#  9-13 P206 disc check: the image is logged as the Redump one (case 1) and the disc folder as retail (when ./disc is
#    there); a zero-filled file, a copy of the image with one byte of SLUS_202.46 changed, and one whose AFS02 record
#    is renamed exit 2 with the reason (copies are APFS clones in OUT, removed at the end)
# 14-15 P208 reports that replay (tools/report_replay.py): training.pad as live
#    input to trap@1400 (14) and, with the sticks moved too, freeze@1300 (15). The report holds pad.txt (and
#    sticks.txt), saves/ byte-equal to the start saves, last_frame.png (640x448, not one colour) and game.log.tail; two
#    replays give the same kind and frame, record the same input and end on the same picture. The sessions
#    draw on the CPU and the replays on the GPU (when there is one), so both ways to the last frame are covered
# 16 P216 the data block comes from the disc at start-up: a zero-filled image or one with a changed data byte, named
#    by PORT_DISC_IMAGE (no player check), stops the game itself with exit 2 and the reason
# Cases 1-3 end at the frame limit (boot_slice exits 1 there). Usage: port/tools/player_test.sh   env: BIN (default try/scratch/p151/wasm2c/boot_slice), OUT (default
# try/scratch/p160/player), DISC_IMAGE (default <repo>/Capcom vs SNK 2 PS2.iso)
R="$(cd "$(dirname "$0")/../.." && pwd)"
BIN=${BIN:-$R/try/scratch/p151/wasm2c/boot_slice}; OUT=${OUT:-$R/try/scratch/p160/player}
ISO=${DISC_IMAGE:-$R/Capcom vs SNK 2 PS2.iso}
fail() { echo "player_test: FAIL: $*"; exit 1; }
[ -f "$ISO" ] || fail "no disc image at $ISO"
rm -rf "$OUT"; mkdir -p "$OUT/home" "$OUT/run"
if [ "$(uname)" = Darwin ]; then U="$OUT/home/Library/Application Support/cvs2"; else U="$OUT/home/.local/share/cvs2"; fi
run() {  # run <log> <frames> [env...] -- [args...]
    local log=$1 frames=$2; shift 2
    local envs=(); while [ $# -gt 0 ] && [ "$1" != -- ]; do envs+=("$1"); shift; done; shift
    ( cd "$OUT/run" && env -i PATH="$PATH" HOME="$OUT/home" PORT_HEADLESS=1 PORT_GPU=0 PORT_NO_DIALOG=1 \
        PORT_BOOT_FRAMES=$frames $envs "$BIN" "$@" </dev/null > "$OUT/$log" 2>&1 ); echo $?
}
rc=$(run r1.log 150 -- --play --disc "$ISO")
[ "$rc" = 1 ] && grep -q "stopped at frame 150 (frame limit)" "$OUT/r1.log" || fail "case 1 exit $rc ($OUT/r1.log)"
grep -qx "disc=$ISO" "$U/game.ini" || fail "case 1: game.ini has no disc=$ISO"
[ -s "$U/system.sav" ] || fail "case 1: no system.sav in the per-user folder"
rc=$(run r2.log 150 -- --play)
[ "$rc" = 1 ] && grep -q "stopped at frame 150 (frame limit)" "$OUT/r2.log" || fail "case 2 exit $rc"
grep -q "^\[host\] player: .* disc $ISO" "$OUT/r2.log" || fail "case 2: the disc did not come from game.ini"
rc=$(run r3.log 150 -- --save "$OUT/saves")
[ "$rc" = 1 ] && grep -q "stopped at frame 150 (frame limit)" "$OUT/r3.log" || fail "case 3 exit $rc"
grep -qx "save=$OUT/saves" "$U/game.ini" || fail "case 3: game.ini has no save="
[ -s "$OUT/saves/system.sav" ] || fail "case 3: no system.sav in the --save folder"
[ -f "$OUT/saves/game.ini" ] && fail "case 3: game.ini moved to the save folder"
cp "$U/game.ini" "$OUT/ini.before"
rc=$(run r4.log 150 -- --disc "$OUT/missing.iso")
[ "$rc" = 2 ] || fail "case 4 exit $rc"
grep -q "No disc found at $OUT/missing.iso" "$OUT/r4.log" || fail "case 4: no message"
cmp -s "$U/game.ini" "$OUT/ini.before" || fail "case 4: the missing disc was saved in game.ini"
rc=$(run r5.log 400 PORT_FORCE_FAIL=trap@120 -- --play)
[ "$rc" = 134 ] || fail "case 5 exit $rc"
rep=$(ls -d "$OUT/saves/reports/"*-trap 2>/dev/null | head -1)
[ -n "$rep" ] || fail "case 5: no trap report"
grep -qx "frame: 120" "$rep/report.txt" && grep -q "^build: [0-9a-f]" "$rep/report.txt" || fail "case 5: report lacks frame or build"
[ -f "$rep/game.ini" ] || fail "case 5: no game.ini copy"
rc=$(run r6.log 400 PORT_FORCE_FAIL=freeze@120 PORT_STALL_SECONDS=2 -- --play)
[ "$rc" = 3 ] || fail "case 6 exit $rc"
rep=$(ls -d "$OUT/saves/reports/"*-freeze 2>/dev/null | head -1)
[ -n "$rep" ] || fail "case 6: no freeze report"
grep -qx "frame: 120" "$rep/report.txt" && grep -q "^build: [0-9a-f]" "$rep/report.txt" || fail "case 6: report lacks frame or build"
V="$OUT/vid"; mkdir -p "$V"
printf '# kept comment\ndisc=%s\nfoo=bar\nfullscreen=on\nfilter=bogus\ninput=keyboard\np1_pad_lp=y | paddle1\np2_key_up=Keypad 8\np1_pad_hp=bogus\np2_gamepad=DualSense\n' "$ISO" > "$V/game.ini"
: > "$V/gamecontrollerdb.txt"
rc=$(run r7.log 400 PORT_SAVE_DIR="$V" PORT_FORCE_FAIL=trap@60 PORT_HIDPI=0 -- --window 1280x720 --aspect stretch --vsync off --hidpi on --input split)
[ "$rc" = 134 ] || fail "case 7 exit $rc ($OUT/r7.log)"
rep=$(ls -d "$V/reports/"*-trap 2>/dev/null | head -1)
[ -n "$rep" ] || fail "case 7: no trap report"
for kv in PORT_WINDOW_SIZE=1280x720 PORT_FULLSCREEN=1 PORT_ASPECT=stretch PORT_VSYNC=0 PORT_HIDPI=0 PORT_INPUT=split "PORT_GAMEPAD_DB=$V/gamecontrollerdb.txt"; do
    grep -qx "  $kv" "$rep/report.txt" || fail "case 7: report lacks $kv"
done
[ -s "$V/system.sav" ] && [ -d "$rep/saves" ] && [ ! -e "$rep/saves/system.sav" ] || fail "case 7: saves/ is not the (empty) folder at start"   # P208
grep -q "PORT_FILTER" "$rep/report.txt" && fail "case 7: the bad filter value reached PORT_FILTER"
grep -q "game.ini filter=bogus ignored" "$OUT/r7.log" || fail "case 7: no message for filter=bogus"
rc=$(run r7b.log 60 PORT_SAVE_DIR="$V" -- --play)   # relaunch: the same input settings
[ "$rc" = 1 ] || fail "case 7 relaunch exit $rc"
for f in r7 r7b; do
    grep -qx "\[host\] 3 input settings from game.ini" "$OUT/$f.log" || fail "case 7: $f.log lacks the 3 input settings"
    grep -q 'game.ini p1_pad_hp=bogus ignored ("bogus" is not a gamepad input)' "$OUT/$f.log" || fail "case 7: no message for p1_pad_hp ($f.log)"
done
for l in "input=split" "p1_pad_lp=y | paddle1" "p2_key_up=Keypad 8" "p1_pad_hp=bogus" "p2_gamepad=DualSense" "# kept comment" "foo=bar" "fullscreen=on" "filter=bogus" "window=1280x720" "aspect=stretch" "vsync=off" "hidpi=on"; do
    grep -qx -- "$l" "$V/game.ini" || fail "case 7: game.ini lacks $l"
done
rc=$(run r8.log 150 PORT_SAVE_DIR="$V" -- --scale huge)
[ "$rc" = 2 ] && grep -q -- "--scale huge: expected fit or integer" "$OUT/r8.log" || fail "case 8 exit $rc"
grep -q "^\[host\] disc: SLUS-20246 retail image (Redump)" "$OUT/r1.log" || fail "case 9: the image was not logged as the Redump one"
if [ -d "$R/disc/PS2" ]; then
    rc=$(run r10.log 60 PORT_SAVE_DIR="$OUT/fold" -- --disc "$R/disc")
    [ "$rc" = 1 ] && grep -q "^\[host\] disc: SLUS-20246 disc folder (retail executable)" "$OUT/r10.log" || fail "case 10 exit $rc ($OUT/r10.log)"
fi
head -c 1048576 /dev/zero > "$OUT/zero.iso"
rc=$(run r11.log 60 PORT_SAVE_DIR="$OUT/bad" -- --disc "$OUT/zero.iso")
[ "$rc" = 2 ] && grep -q "zero.iso is not a disc image" "$OUT/r11.log" || fail "case 11 exit $rc"
cp -c "$ISO" "$OUT/elf.iso" 2>/dev/null || cp "$ISO" "$OUT/elf.iso"
cp -c "$ISO" "$OUT/afs.iso" 2>/dev/null || cp "$ISO" "$OUT/afs.iso"
python3 - "$OUT/elf.iso" "$OUT/afs.iso" <<'PY' || fail "cannot patch the image copies"
import struct, sys
def records(f, lba, size):
    for s in range((size + 2047) // 2048):
        f.seek((lba + s) * 2048); sec = f.read(2048); at = 0
        while at < 2048 and sec[at]:
            n = sec[at]; yield (lba + s) * 2048 + at, sec[at:at + n]; at += n
with open(sys.argv[1], "r+b") as f:   # flip a code byte and a byte of the data block (P216) of SLUS_202.46
    f.seek(16 * 2048 + 156); root = f.read(34)
    for off, r in records(f, struct.unpack_from("<I", root, 2)[0], struct.unpack_from("<I", root, 10)[0]):
        if r[33:33 + r[32]].startswith(b"SLUS_202.46"):
            for at in (0x1000, 0x80 + 0x37C780 - 0x100000):
                f.seek(struct.unpack_from("<I", r, 2)[0] * 2048 + at); b = f.read(1)
                f.seek(-1, 1); f.write(bytes([b[0] ^ 0xFF]))
with open(sys.argv[2], "r+b") as f:   # rename PS2/AFS02.AFS
    f.seek(16 * 2048 + 156); root = f.read(34)
    for off, r in records(f, struct.unpack_from("<I", root, 2)[0], struct.unpack_from("<I", root, 10)[0]):
        if r[33:33 + r[32]] == b"PS2":
            for o, q in records(f, struct.unpack_from("<I", r, 2)[0], struct.unpack_from("<I", r, 10)[0]):
                if q[33:33 + q[32]].startswith(b"AFS02.AFS"):
                    f.seek(o + 33 + 2); f.write(b"X")
PY
rc=$(run r12.log 60 PORT_SAVE_DIR="$OUT/bad" -- --disc "$OUT/elf.iso")
[ "$rc" = 2 ] && grep -q "its SLUS_202.46 is not the retail SLUS-20246 executable" "$OUT/r12.log" || fail "case 12 exit $rc"
rc=$(run r13.log 60 PORT_SAVE_DIR="$OUT/bad" -- --disc "$OUT/afs.iso")
[ "$rc" = 2 ] && grep -q "has no PS2/AFS02.AFS" "$OUT/r13.log" || fail "case 13 exit $rc"
[ -f "$OUT/bad/game.ini" ] && grep -q "^disc=" "$OUT/bad/game.ini" && fail "cases 11-13: a refused disc was saved in game.ini"
rc=$(run r16.log 60 PORT_SAVE_DIR="$OUT/bad" PORT_DISC_IMAGE="$OUT/zero.iso" --)
[ "$rc" = 2 ] && grep -q "zero.iso: cannot read its SLUS_202.46" "$OUT/r16.log" || fail "case 16 (unreadable image) exit $rc"
rc=$(run r16b.log 60 PORT_SAVE_DIR="$OUT/bad" PORT_DISC_IMAGE="$OUT/elf.iso" --)
[ "$rc" = 2 ] && grep -q "its SLUS_202.46 is not the retail SLUS-20246 executable" "$OUT/r16b.log" || fail "case 16 (changed data block) exit $rc"
rm -f "$OUT/zero.iso" "$OUT/elf.iso" "$OUT/afs.iso"
PAD="$(tr -d '\n' < "$R/port/tests/pads/modes/training.pad")"; S="$OUT/p208"; PY=${PYTHON:-python3}
png() {  # png <file>: 640x448 and more than one colour; prints the pixels' hash
    $PY - "$1" <<'PY'
import hashlib, struct, sys, zlib
d = open(sys.argv[1], "rb").read(); at = 8; z = b""
assert d[:8] == b"\x89PNG\r\n\x1a\n"
while at < len(d):
    n, t = struct.unpack(">I4s", d[at:at + 8]); body = d[at + 8:at + 8 + n]; at += 12 + n
    if t == b"IHDR": w, h = struct.unpack(">II", body[:8])
    if t == b"IDAT": z += body
raw = zlib.decompress(z); st = w * 4; prev = bytearray(st); px = bytearray()
for y in range(h):
    f = raw[y * (st + 1)]; row = bytearray(raw[y * (st + 1) + 1:(y + 1) * (st + 1)])
    for i in range(st):
        a = row[i - 4] if i > 3 else 0; b = prev[i]; c = prev[i - 4] if i > 3 else 0
        p = a + b - c; pa, pb, pc = abs(p - a), abs(p - b), abs(p - c)
        row[i] = (row[i] + (0, a, b, (a + b) // 2, a if pa <= pb and pa <= pc else b if pb <= pc else c)[f]) & 255
    px += row; prev = row
assert (w, h) == (640, 448), (w, h)
assert len({bytes(px[i:i + 4]) for i in range(0, len(px), 4)}) > 16, "blank frame"
print(hashlib.sha256(px).hexdigest())
PY
}
# session <dir> <exit> <env...>: a player session on a copy of case 1's saves; the report's folder in $rep
session() {
    local d="$S/$1" want=$2; shift 2
    mkdir -p "$d"; cp "$U/system.sav" "$d/"; echo start > "$d/replay3.sav"; cp "$d/"*.sav "$S/start/"
    rc=$(run "p208-${d:t}.log" 4000 PORT_SAVE_DIR="$d" PORT_STALL_SECONDS=2 "$@" -- --play --disc "$ISO")
    [ "$rc" = "$want" ] || fail "${d:t}: exit $rc ($OUT/p208-${d:t}.log)"
    rep=$(ls -d "$d/reports/"*-* 2>/dev/null | head -1); [ -n "$rep" ] || fail "${d:t}: no report"
    for f in system.sav replay3.sav; do cmp -s "$S/start/$f" "$rep/saves/$f" || fail "${d:t}: saves/$f is not the start save"; done
    grep -q "^\[host\] player:" "$rep/game.log.tail" || fail "${d:t}: no game.log.tail"
    [ -f "$rep/pad.txt" ] || fail "${d:t}: no pad.txt"
    png "$rep/last_frame.png" > "$S/${d:t}.hash" || fail "${d:t}: last_frame.png"
}
replay() {  # replay <name>: $rep twice, the same failure from the same input
    $PY "$R/port/tools/report_replay.py" "$rep" --bin "$BIN" --out "$S/$1-replay" --stall 2 --runs 2 || fail "$1: the replay differs"
    for n in 1 2; do
        local again=$(ls -d "$S/$1-replay/run$n/save/reports/"*-* | head -1)
        cmp -s "$rep/pad.txt" "$again/pad.txt" || fail "$1: replay $n recorded other buttons"
        [ ! -f "$rep/sticks.txt" ] || cmp -s "$rep/sticks.txt" "$again/sticks.txt" || fail "$1: replay $n recorded other sticks"
        [ "$(png "$again/last_frame.png")" = "$(cat "$S/$1.hash")" ] || fail "$1: replay $n ended on another frame"
    done
}
mkdir -p "$S/start" "$S/in"
session trap 134 PORT_NO_PACE=1 PORT_PAD_RECORD_TEST="$PAD" PORT_FORCE_FAIL=trap@1400
grep -q "^596:8:2,622:8:1,700:40:2:0," "$rep/pad.txt" || fail "case 14: pad.txt is not the session's input"
[ -f "$rep/sticks.txt" ] && fail "case 14: sticks.txt without stick input"
replay trap
printf '%s\n' "$PAD" > "$S/in/pad.txt"
printf '640:0:20:8080ff80\n1200:0:40:80800080\n1210:1:7:10f08181\n' > "$S/in/sticks.txt"
session freeze 3 PORT_NO_PACE=1 PORT_PAD_REPLAY="$S/in/pad.txt" PORT_FORCE_FAIL=freeze@1300
grep -qx "1200:0:10:80800080" "$rep/sticks.txt" && grep -qx "1210:1:7:10f08181" "$rep/sticks.txt" || fail "case 15: sticks.txt is not the session's input"
replay freeze
echo "player_test: OK (game.ini disc/save, per-user folder, missing disc, trap and freeze reports, window and input keys, disc check, reports replay twice: $(grep '^build' "$rep/report.txt"))"
