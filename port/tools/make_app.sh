#!/bin/bash
# P105: CvS2.app for this Mac: the launcher (port/launcher, Tauri: disc, mods, play) with the locally built native
# game inside it (Contents/MacOS/cvs2-game, from `make -C port bootslice-native`), SDL3 copied into
# Contents/Frameworks, signed ad hoc. Output: <repo>/build/app/CvS2.app (gitignored).
# The game binary is the wasm32 module translated to C, built from the user's own disc: the bundle is for this
# machine only and is never published, uploaded or committed.
# Usage: port/tools/make_app.sh   env: GAME_BIN (default try/scratch/p151/wasm2c/boot_slice), APP_OUT (default build/app),
#   SDL3_LIB (the SDL3 dylib when GAME_BIN links it by @rpath, e.g. one built for an older macOS than Homebrew's),
#   RELEASE=1 (P219: a release build, from a game built without the disc (P216, P217) and checked by release_check.py:
#   no for-this-computer-only notice; macOS 12 or later needs a game and SDL3 built for it, MACOSX_DEPLOYMENT_TARGET=12.0)
set -euo pipefail
R="$(cd "$(dirname "$0")/../.." && pwd)"
GAME_BIN=${GAME_BIN:-$R/try/scratch/p151/wasm2c/boot_slice}
OUT=${APP_OUT:-$R/build/app}
L=$R/port/launcher
APP=$OUT/CvS2.app
say() { echo "make_app: $*"; }
[ "$(uname)" = Darwin ] || { say "macOS only"; exit 2; }
[ "${RELEASE:-0}" = 1 ] || cat <<'EOF'
========================================================================================================
 CvS2.app contains code derived from YOUR disc (the game translated from your SLUS-20246 image).
 It is for this computer only: never publish, upload, share or commit it. It is written to build/app/
 (gitignored).
========================================================================================================
EOF
[ -x "$GAME_BIN" ] || { say "no native game at $GAME_BIN: run make -C port bootslice-native first (about 8 min)"; exit 1; }
command -v cargo-tauri >/dev/null || [ -x "$HOME/.cargo/bin/cargo-tauri" ] || { say "needs tauri-cli: cargo install tauri-cli --locked --version '^2'"; exit 1; }
export PATH="$HOME/.cargo/bin:$PATH"
sdl=$(otool -L "$GAME_BIN" | awk '/libSDL3/ {print $1}')
[ -n "$sdl" ] || { say "$GAME_BIN is not linked with SDL3 (no window, sound or pads): rebuild with SDL3 installed"; exit 1; }
sdl_file=$sdl
case $sdl in @rpath/*) sdl_file=${SDL3_LIB:-}; [ -n "$sdl_file" ] || { say "$GAME_BIN links $sdl: set SDL3_LIB to that dylib"; exit 1; } ;; esac
[ -f "$sdl_file" ] || { say "SDL3 not found at $sdl_file (brew install sdl3)"; exit 1; }

# the launcher. icons/ is generated from docs/images/app-icon.png, not committed; the Mac icon is the art on Apple's
# grid (an 824 px rounded tile on a 1024 px canvas), as port/psp/builder/macicon draws it
art=$R/docs/images/app-icon.png
if [ ! -f "$L/icons/icon.icns" ] || [ "$art" -nt "$L/icons/icon.icns" ] || [ "$0" -nt "$L/icons/icon.icns" ]; then
  tmp=$(mktemp -d)
  { printf '<svg xmlns="http://www.w3.org/2000/svg" xmlns:xlink="http://www.w3.org/1999/xlink" viewBox="0 0 1024 1024">'
    printf '<clipPath id="c"><rect x="100" y="100" width="824" height="824" rx="185.4"/></clipPath>'
    printf '<image x="100" y="100" width="824" height="824" clip-path="url(#c)" xlink:href="data:image/png;base64,'
    base64 < "$art" | tr -d '\n'; printf '"/></svg>'; } > "$tmp/mac.svg"
  (cd "$L" && cargo tauri icon "$art" >/dev/null 2>&1 && cargo tauri icon "$tmp/mac.svg" -o "$tmp/mac" >/dev/null 2>&1) ||
    { say "cargo tauri icon failed on $art"; exit 1; }
  cp "$tmp/mac/icon.icns" "$tmp/mac/icon.png" "$tmp/mac/32x32.png" "$tmp/mac/128x128.png" "$tmp/mac/128x128@2x.png" "$L/icons/"
  rm -rf "$tmp"
fi
(cd "$L" && cargo tauri build --bundles app 2>&1 | grep -vE '^\s+(Compiling|Downloaded|Downloading)' | tail -5)
built=$R/build/launcher/release/bundle/macos/CvS2.app
[ -d "$built" ] || { say "launcher build did not produce $built"; exit 1; }

rm -rf "$APP"; mkdir -p "$OUT"
cp -R "$built" "$APP"
# the game and its SDL3, with the game pointed at the bundled copy
cp "$GAME_BIN" "$APP/Contents/MacOS/cvs2-game"
chmod u+w "$APP/Contents/MacOS/cvs2-game"
mkdir -p "$APP/Contents/Frameworks"
lib=$(basename "$sdl")
cp -L "$sdl_file" "$APP/Contents/Frameworks/$lib"
chmod u+w "$APP/Contents/Frameworks/$lib"
install_name_tool -id "@rpath/$lib" "$APP/Contents/Frameworks/$lib" 2>/dev/null
install_name_tool -change "$sdl" "@executable_path/../Frameworks/$lib" "$APP/Contents/MacOS/cvs2-game" 2>/dev/null
# no build machine's library folders in the game (an @rpath SDL3 build leaves one)
for rp in $(otool -l "$APP/Contents/MacOS/cvs2-game" | awk '/cmd LC_RPATH/ {f=1} f && /path / {print $2; f=0}'); do
    install_name_tool -delete_rpath "$rp" "$APP/Contents/MacOS/cvs2-game"
done
# SDL3 must need nothing else from Homebrew
if otool -L "$APP/Contents/Frameworks/$lib" | tail -n +2 | awk '{print $1}' | grep -vE '^(/System/|/usr/lib/|@rpath/libSDL3)' | grep -q .; then
    say "SDL3 links other non-system libraries:"; otool -L "$APP/Contents/Frameworks/$lib"; exit 1
fi
otool -L "$APP/Contents/MacOS/cvs2-game" | grep -q "@executable_path/../Frameworks/$lib" || { say "relinking cvs2-game to the bundled SDL3 failed"; exit 1; }
[ "${RELEASE:-0}" = 1 ] || cat > "$APP/Contents/Resources/NOT-FOR-DISTRIBUTION.txt" <<EOF
This app was built on this computer from its owner's own Capcom vs. SNK 2 disc (SLUS-20246).
Contents/MacOS/cvs2-game contains code derived from that disc. Do not publish, upload, share or commit it.
Built $(date '+%Y-%m-%d %H:%M') from $(git -C "$R" rev-parse --short HEAD 2>/dev/null || echo unknown).
EOF
codesign --force --sign - "$APP/Contents/Frameworks/$lib"
codesign --force --sign - "$APP/Contents/MacOS/cvs2-game"
codesign --force --sign - "$APP"
codesign --verify --deep --strict "$APP"
say "built $APP ($(du -sh "$APP" | cut -f1)); open it from Finder or: open \"$APP\""
