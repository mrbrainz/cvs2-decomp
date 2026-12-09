#!/bin/bash
# P146: the launcher (port/launcher, Tauri) and the native game in one folder for Linux or Windows (Git Bash), for the
# machine it runs on: CvS2 (the launcher), and game/ with cvs2-game and SDL3. macOS has make_app.sh.
# Output: <repo>/build/app/CvS2-<linux|windows>-<arch>/ and the same as .tar.gz or .zip (gitignored); a rebuild
# overwrites the files in place. The game holds no disc data block (P216); release_check.py --no-disc runs on the
# folder. Publishing is the user's step (P219).
# Usage: port/tools/make_package.sh   env: GAME_BIN (a boot_slice built by wasm_native.sh), APP_OUT (default build/app)
set -euo pipefail
R="$(cd "$(dirname "$0")/../.." && pwd)"
L=$R/port/launcher
say() { echo "make_package: $*"; }
case $(uname -s) in
Linux) os=linux; arch=$(uname -m); exe=; py=python3 ;;
MINGW*|MSYS*|CYGWIN*) os=windows; arch=x86_64; exe=.exe; py=python ;;
*) say "Linux and Windows only (macOS: make_app.sh)"; exit 2 ;;
esac
GAME_BIN=${GAME_BIN:-$R/try/scratch/p151/wasm2c/boot_slice$exe}
OUT=${APP_OUT:-$R/build/app}
name=CvS2-$os-$arch
D=$OUT/$name
[ -x "$GAME_BIN" ] || { say "no native game at $GAME_BIN: build it with port/tools/wasm_native.sh"; exit 1; }

# the real icon needs tauri-cli (in port/launcher: cargo tauri icon ../../docs/images/app-icon.png); else a flat one
[ -f "$L/icons/icon.icns" ] || say "icons/ not generated: the launcher gets a plain placeholder icon"
(cd "$L" && cargo build --release --locked --features custom-protocol)

G=$D/game
mkdir -p "$G"
rm -f "$D/cvs2-launcher$exe" "$D/cvs2-game$exe" "$D/SDL3.dll" "$D/libSDL3.so.0"   # the layout before game/
cp "$R/build/launcher/release/cvs2-launcher$exe" "$D/CvS2$exe"
cp "$GAME_BIN" "$G/cvs2-game$exe"
if [ $os = linux ]; then
    strip --strip-debug "$G/cvs2-game"
    sdl=$(ldd "$GAME_BIN" | awk '/libSDL3/ {print $3}')
    [ -f "$sdl" ] || { say "$GAME_BIN is not linked with SDL3 (no window, sound or pads)"; exit 1; }
    cp -L "$sdl" "$G/libSDL3.so.0"
    # SDL3 loads its drivers itself: it must link only the C library
    if ldd "$sdl" | awk '{print $1}' | grep -vE '^(linux-vdso|libc\.|libm\.|/lib)' | grep .; then
        say "SDL3 links the libraries above: use the one port/tools/sdl3_linux.sh builds"; exit 1
    fi
    env -u LD_LIBRARY_PATH ldd "$G/cvs2-game" | grep -F "$G/libSDL3.so.0" >/dev/null || { say "cvs2-game does not use the SDL3 beside it"; exit 1; }
    start='Start CvS2. It needs WebKitGTK 4.1 (Debian and Ubuntu: libwebkit2gtk-4.1-0).'
else
    cp "$(dirname "$GAME_BIN")/SDL3.dll" "$G/"
    rm -f "$D/WebView2Loader.dll"
    od=$(command -v llvm-objdump || command -v objdump || true)
    if [ -z "$od" ]; then
        say "no llvm-objdump: WebView2Loader.dll and the game's debug info not checked"
    else
        # a launcher built with Rust's gnullvm toolchain (llvm-mingw, no Visual Studio) loads WebView2Loader.dll;
        # the MSVC build links it in
        if "$od" -p "$D/CvS2.exe" | grep -qi 'DLL Name: WebView2Loader.dll'; then
            cp "$R/build/launcher/release/WebView2Loader.dll" "$D/"
        fi
        # a game built by llvm-mingw keeps its -g DWARF in the exe (about 90 MB); clang-cl's goes to a .pdb
        if "$od" -h "$G/cvs2-game.exe" | grep -q '\.debug_info'; then
            "$(command -v llvm-strip || command -v strip)" --strip-debug "$G/cvs2-game.exe"
        fi
    fi
    start='Start CvS2.exe. It needs the WebView2 runtime, which is part of Windows 11.'
fi
cat > "$D/README.txt" <<EOF
Capcom vs. SNK 2, native port. $start
Keep the files of this folder together. The game reads its data from your own SLUS-20246 disc image: choose it in the
launcher. Settings and saves go to your user folder (the launcher shows it).
Built from $(git -C "$R" rev-parse --short HEAD 2>/dev/null || echo unknown).
EOF
$py "$R/port/tools/release_check.py" --no-disc "$D"
if [ $os = linux ]; then
    tar -C "$OUT" -czf "$D.tar.gz" "$name"
else
    (cd "$OUT" && $py -c "import shutil; shutil.make_archive('$name', 'zip', '.', '$name')")
fi
say "built $D ($(du -sh "$D" | cut -f1))"
