#!/bin/bash
# P105: CvS2.app for this Mac: the launcher (port/launcher, Tauri: disc, mods, play) with the locally built native
# game inside it (Contents/MacOS/cvs2-game, from `make -C port bootslice-native`), SDL3 copied into
# Contents/Frameworks, signed ad hoc. Output: <repo>/build/app/CvS2.app (gitignored).
# The game binary is the wasm32 module translated to C, built from the user's own disc: the bundle is for this
# machine only and is never published, uploaded or committed.
# Usage: port/tools/make_app.sh   env: GAME_BIN (default try/scratch/p151/wasm2c/boot_slice), APP_OUT (default build/app)
set -euo pipefail
R="$(cd "$(dirname "$0")/../.." && pwd)"
GAME_BIN=${GAME_BIN:-$R/try/scratch/p151/wasm2c/boot_slice}
OUT=${APP_OUT:-$R/build/app}
L=$R/port/launcher
APP=$OUT/CvS2.app
say() { echo "make_app: $*"; }
[ "$(uname)" = Darwin ] || { say "macOS only"; exit 2; }
cat <<'EOF'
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
[ -f "$sdl" ] || { say "SDL3 not found at $sdl (brew install sdl3)"; exit 1; }

# the launcher (icons are generated from icon.svg, not committed)
[ -f "$L/icons/icon.icns" ] || (cd "$L" && cargo tauri icon icon.svg >/dev/null)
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
cp -L "$sdl" "$APP/Contents/Frameworks/$lib"
chmod u+w "$APP/Contents/Frameworks/$lib"
install_name_tool -id "@rpath/$lib" "$APP/Contents/Frameworks/$lib" 2>/dev/null
install_name_tool -change "$sdl" "@executable_path/../Frameworks/$lib" "$APP/Contents/MacOS/cvs2-game" 2>/dev/null
# SDL3 must need nothing else from Homebrew
if otool -L "$APP/Contents/Frameworks/$lib" | tail -n +2 | awk '{print $1}' | grep -vE '^(/System/|/usr/lib/|@rpath/libSDL3)' | grep -q .; then
    say "SDL3 links other non-system libraries:"; otool -L "$APP/Contents/Frameworks/$lib"; exit 1
fi
otool -L "$APP/Contents/MacOS/cvs2-game" | grep -q "@executable_path/../Frameworks/$lib" || { say "relinking cvs2-game to the bundled SDL3 failed"; exit 1; }
cat > "$APP/Contents/Resources/NOT-FOR-DISTRIBUTION.txt" <<EOF
This app was built on this computer from its owner's own Capcom vs. SNK 2 disc (SLUS-20246).
Contents/MacOS/cvs2-game contains code derived from that disc. Do not publish, upload, share or commit it.
Built $(date '+%Y-%m-%d %H:%M') from $(git -C "$R" rev-parse --short HEAD 2>/dev/null || echo unknown).
EOF
codesign --force --sign - "$APP/Contents/Frameworks/$lib"
codesign --force --sign - "$APP/Contents/MacOS/cvs2-game"
codesign --force --sign - "$APP"
codesign --verify --deep --strict "$APP"
say "built $APP ($(du -sh "$APP" | cut -f1)); open it from Finder or: open \"$APP\""
