#!/bin/zsh
# P199: Options VIDEO round trip on the native slice (headless, desktop flow, player settings, SDL3 GPU).
#  1 set:    RENDER SCALE to 4X by pad, EXIT by cancel: game.ini holds render_scale=4, its other lines stay.
#  2 crisp:  the next start draws at 4x from game.ini; PICTURE to NORMAL, then 4K CRISP (FIT, NEAREST, BILINEAR) is saved.
#  3 normal: the next start draws at 5x (FIT on 2160 lines); NORMAL is saved and its picture equals run 4's.
#  4 plain:  the same presses less the change, from a game.ini without the settings; an enabled render plugin is refused.
#  5 pack1:  with a texture pack on (P198, texpack_fixture.py, from disc/) the 1x picture is still run 4's; a second pack is not used.
#  6 pack2, nopack2: at 2X the pack changes the picture.
#  7 wide, narrow: WIDESCREEN (P145) draws 854 columns at once, is saved and holds at the next start; off returns to run 4's picture.
# Usage: port/tools/video_roundtrip.sh  env: BIN (default try/scratch/p151/wasm2c/boot_slice), OUT (default
# try/scratch/p199/roundtrip), DISC_IMAGE (default <repo>/Capcom vs SNK 2 PS2.iso)
R="$(cd "$(dirname "$0")/../.." && pwd)"
BIN=${BIN:-$R/try/scratch/p151/wasm2c/boot_slice}; OUT=${OUT:-$R/try/scratch/p199/roundtrip}
ISO=${DISC_IMAGE:-$R/Capcom vs SNK 2 PS2.iso}
fail() { echo "video_roundtrip: FAIL: $*"; exit 1; }
# title -> Options -> four DOWN -> VIDEO
IN="596:8:2,622:8:1,684:40:2:0,714:40:2:0,744:20:2:0,794:4000:1:0,1000:40:6:0,1040:40:6:0,1080:40:6:0,1120:40:6:0,1200:4000:2:0"
run() {  # run <name> <presses in VIDEO, from flip 1340>
    ( cd "$OUT" && rm -f hal_1600.ppm && env PORT_HEADLESS=1 PORT_GPU=1 PORT_SAVE_DIR=save PORT_SAVE_FLOW=desktop PORT_DISPLAY_LINES=2160 \
        PORT_DISC_IMAGE="$ISO" PORT_BOOT_PAST_TITLE=1 PORT_BOOT_FRAMES=1800 PORT_HAL_SHOTS=1600 \
        PORT_BOOT_PAD="$IN${2:+,$2},1650:2000:2:0" "$BIN" --play </dev/null > $1.log 2>&1; mv hal_1600.ppm $1.ppm )
    [ -s "$OUT/$1.ppm" ] || fail "$1: no frame (see $OUT/$1.log)"
}
has() { grep -aq -- "$2" "$OUT/$1" || fail "$1: no '$2'"; }
size() { [ "$(sed -n 2p "$OUT/$1.ppm" | head -c 20)" = "$2" ] || fail "$1: target is not $2"; }
rm -rf "$OUT"; mkdir -p "$OUT/save"
printf '# mine\nrender_scale=auto\nhidpi=on\n' > "$OUT/save/game.ini"
run set "1340:40:6:0,1380:20:6:0,1420:20:6:0,1460:20:6:0"
has set.log 'render scale 1x (game.ini), textures sprite=native,poly=native (default)'
size set "2560 1792"
has save/game.ini '^render_scale=4$'; has save/game.ini '^# mine$'; has save/game.ini '^hidpi=on$'
run crisp "1380:20:6:0,1420:20:6:0"
has crisp.log 'render scale 4x (game.ini), textures sprite=native,poly=native (game.ini)'
has save/game.ini '^render_scale=fit$'; has save/game.ini '^texture_filter=sprite=nearest,poly=bilinear$'
run normal "1380:20:6:0"
has normal.log 'render scale 5x fit (game.ini), textures sprite=nearest,poly=bilinear (game.ini)'
has save/game.ini '^render_scale=1$'; has save/game.ini '^texture_filter=sprite=native,poly=native$'
size normal "640 448"
rm "$OUT/save/game.ini"; mkdir -p "$OUT/save/plugins/up4k"
echo '{"format":1,"enabled":["up4k"]}' > "$OUT/save/plugins.json"
echo '{"format":1,"game":"SLUS-20246","id":"up4k","name":"4K","version":"1.0","kind":"render","render":{"render_scale":"fit"}}' > "$OUT/save/plugins/up4k/plugin.json"
run plain ""
has plain.log 'render scale 1x (default)'
has plain.log "plugins: up4k refused: render plugins are retired: set VIDEO in the game's Options"
cmp "$OUT/normal.ppm" "$OUT/plain.ppm" || fail "NORMAL does not return to the vanilla picture"
python3 "$R/port/tools/texpack_fixture.py" "$OUT/save/plugins/pack" && cp -R "$OUT/save/plugins/pack" "$OUT/save/plugins/pack-b" || fail "no texture pack fixture"
sed -i.bak 's/"id": "pack"/"id": "pack-b"/' "$OUT/save/plugins/pack-b/plugin.json"
echo '{"format":1,"enabled":["pack-b","pack"]}' > "$OUT/save/plugins.json"
export CVS2_TEXPACK_SYNC=1
run pack1 ""
has pack1.log 'plugins: pack 1.0 (texture pack): 1 images at 2x, 1 tiles'
has pack1.log 'plugins: pack-b not used: texture pack pack is already active'
cmp "$OUT/pack1.ppm" "$OUT/plain.ppm" || fail "a texture pack changes the 1x picture"
export PORT_RENDER_SCALE=2
run pack2 ""
rm "$OUT/save/plugins.json"
run nopack2 ""
size pack2 "1280 896"; size nopack2 "1280 896"
cmp -s "$OUT/pack2.ppm" "$OUT/nopack2.ppm" && fail "the texture pack is not drawn at 2x"
unset PORT_RENDER_SCALE; rm -f "$OUT/save/game.ini"
DOWN4="1340:40:4:0,1360:40:4:0,1380:40:4:0,1400:40:4:0"
run wide "$DOWN4,1440:20:6:0"
size wide "854 448"; has save/game.ini '^widescreen=on$'
run narrow "$DOWN4,1440:20:6:0"
has narrow.log '\[video\] widescreen on'; has save/game.ini '^widescreen=off$'
run narrow2 ""
size narrow2 "640 448"
cmp "$OUT/narrow2.ppm" "$OUT/plain.ppm" || fail "WIDESCREEN off does not return to the vanilla picture"
echo "video_roundtrip: OK (4X, 4K CRISP, NORMAL, WIDESCREEN; live, saved and at the next start; render plugin refused; texture pack at 2X, not at 1X)"
