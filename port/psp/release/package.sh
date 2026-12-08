#!/bin/sh
# Release packages from a checked base EBOOT (CVS2_RELEASE build).
#   port/psp/release/package.sh VERSION BASE_EBOOT OUTDIR
# Writes OUTDIR/cvs2-psp-VERSION-{windows.zip,macos.zip,linux-x64.tar.gz,linux-arm64.tar.gz,pypack.zip}
# and OUTDIR/SHA256SUMS. Needs go, and macOS for the rest: sips, iconutil,
# lipo, codesign, ditto. App icons come from docs/images/app-icon.png.
# SND0_DIR: the XMB music encoder (port/psp/snd0) as {macos,windows-x64,linux-x64,
# linux-arm64}/ build outputs (bin/'s files). A package without one builds
# EBOOTs with no XMB music; REQUIRE_SND0=1 makes that an error.
set -eu
[ $# -eq 3 ] || { echo "usage: $0 VERSION BASE_EBOOT OUTDIR" >&2; exit 2; }
VER=$1; BASE=$2; OUT=$3
ROOT=$(cd "$(dirname "$0")/../../.." && pwd)
REL=$ROOT/port/psp/release
NAME=cvs2-psp-$VER
python3 "$ROOT/port/psp/tools/check_release_eboot.py" "$BASE"
mkdir -p "$OUT"; OUT=$(cd "$OUT" && pwd)
W=$(mktemp -d); SYSO=$ROOT/port/psp/builder/rsrc_windows_amd64.syso
trap 'rm -rf "$W" "$SYSO"' EXIT

# app icons: docs/images/app-icon.png, sized for macOS .icns and Windows .syso
I=$W/icon; mkdir -p "$I/AppIcon.iconset"
sips -s format png -z 1024 1024 "$ROOT/docs/images/app-icon.png" --out "$I/1024.png" >/dev/null
for s in 16 32 48 64 128 256 512; do
  sips -s format png -z $s $s "$I/1024.png" --out "$I/$s.png" >/dev/null; done
# macOS: the art as Apple's rounded tile with a shadow (Windows and Linux keep the square)
(cd "$ROOT/port/psp/builder" && go run ./macicon "$I/1024.png" "$I/mac-1024.png")
for s in 16 32 64 128 256 512; do sips -z $s $s "$I/mac-1024.png" --out "$I/mac-$s.png" >/dev/null; done
for s in 16 32 128 256 512; do
  cp "$I/mac-$s.png" "$I/AppIcon.iconset/icon_${s}x$s.png"
  cp "$I/mac-$((s * 2)).png" "$I/AppIcon.iconset/icon_${s}x$s@2x.png"; done
iconutil -c icns -o "$I/AppIcon.icns" "$I/AppIcon.iconset"

# LICENSE.txt: the PSP code licence, then third-party notices for code in the EBOOT and tools
{ cat "$ROOT/LICENSE"; echo; echo "CvS2 PSP: third-party notices"; echo
  if [ -d "$ROOT/LICENSES" ]; then
    for f in "$ROOT"/LICENSES/README.md "$ROOT"/LICENSES/*.txt; do
      [ -f "$f" ] && { echo "==== $(basename "$f") ===="; cat "$f"; echo; }; done
  fi
  echo "==== PSPSDK, newlib (pspdev) and Go runtime ===="
  echo "Linked parts of PSPSDK and newlib (pspdev) and the Go standard library"
  echo "are BSD-style licensed; see https://github.com/pspdev and https://go.dev/LICENSE."
  echo; echo "==== atracdenc (cvs2-snd0, makes the XMB music) ===="
  echo "cvs2-snd0 is atracdenc (https://github.com/dcherednik/atracdenc, commit"
  echo "cb170709f836) with this project's port/psp/snd0 and port/psp/host/psp_adx_stream.c."
  echo "LGPL-2.1:"
  for f in "${SND0_DIR:-/nonexistent}"/*/atracdenc-LICENSE.txt; do
    if [ -f "$f" ]; then echo; cat "$f"; break; fi; done
} > "$W/LICENSE.txt"

gob() { (cd "$ROOT/port/psp/builder" && CGO_ENABLED=0 GOOS=$1 GOARCH=$2 go build -trimpath -ldflags "-s -w" -o "$3" .); }
# snd0 PLATFORM DIR: put that platform's encoder next to the base EBOOT
snd0() {
  for f in "${SND0_DIR:-/nonexistent}/$1"/cvs2-snd0*; do
    if [ -f "$f" ]; then cp "$f" "$2/"; chmod +x "$2/$(basename "$f")"; return; fi; done
  [ -z "${REQUIRE_SND0:-}" ] || { echo "no cvs2-snd0 for $1 in SND0_DIR" >&2; exit 1; }
  echo "warning: no cvs2-snd0 for $1: no XMB music from that package" >&2
}
dist() { d=$W/$1/$NAME; mkdir -p "$d"; cp "$REL/README.txt" "$W/LICENSE.txt" "$d/"; echo "$d"; }
# README.txt's "Opening the builder" section for one package (the builders are not signed)
how() { printf '\nOpening the builder\n-------------------\n\n' >> "$1/README.txt"; cat >> "$1/README.txt"; }

d=$(dist win); mkdir "$d/base"; cp "$BASE" "$d/base/EBOOT.PBP"; snd0 windows-x64 "$d/base"
(cd "$ROOT/port/psp/builder" && go run ./winres "$SYSO" "$I/256.png" "$I/64.png" "$I/48.png" "$I/32.png" "$I/16.png")
gob windows amd64 "$d/CvS2 EBOOT Builder.exe"
rm -f "$SYSO"
how "$d" <<'TXT'
Unzip first. Drag the disc image onto "CvS2 EBOOT Builder.exe". The builder is not
signed, so the first time Windows may show "Windows protected your PC"
(SmartScreen): click More info, then Run anyway.

Command line: "CvS2 EBOOT Builder.exe" "C:\path\to\game.iso"
TXT
(cd "$W/win" && rm -f "$OUT/$NAME-windows.zip" && zip -qr -X "$OUT/$NAME-windows.zip" "$NAME")

for a in x64:amd64 arm64:arm64; do
  d=$(dist "linux-${a%%:*}"); mkdir "$d/base"; cp "$BASE" "$d/base/EBOOT.PBP"; snd0 "linux-${a%%:*}" "$d/base"
  gob linux "${a#*:}" "$d/cvs2-eboot-builder"
  cp "$I/512.png" "$d/cvs2-eboot-builder.png"
  cp "$REL/install-launcher.sh" "$d/"
  how "$d" <<'TXT'
Double-click cvs2-eboot-builder (or drop the disc image on it); it opens in a
terminal window, and the file picker needs zenity. If it will not start, make
it executable: chmod +x cvs2-eboot-builder

To add it to your applications menu, with its icon: ./install-launcher.sh

Command line: ./cvs2-eboot-builder ~/path/to/game.iso
TXT
  tar -C "$W/linux-${a%%:*}" -czf "$OUT/$NAME-linux-${a%%:*}.tar.gz" "$NAME"
done

d=$(dist mac); app="$d/CvS2 EBOOT Builder.app"
mkdir -p "$app/Contents/MacOS" "$app/Contents/Resources"
gob darwin arm64 "$W/b-arm64"; gob darwin amd64 "$W/b-amd64"
lipo -create -output "$app/Contents/MacOS/cvs2-eboot-builder" "$W/b-arm64" "$W/b-amd64"
cp "$BASE" "$app/Contents/Resources/EBOOT.PBP"; snd0 macos "$app/Contents/Resources"
cp "$I/AppIcon.icns" "$app/Contents/Resources/"
cat > "$app/Contents/Info.plist" <<PLIST
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0"><dict>
<key>CFBundleName</key><string>CvS2 EBOOT Builder</string>
<key>CFBundleIdentifier</key><string>io.github.cvs2-psp.builder</string>
<key>CFBundleIconFile</key><string>AppIcon</string>
<key>CFBundleExecutable</key><string>cvs2-eboot-builder</string>
<key>CFBundlePackageType</key><string>APPL</string>
<key>CFBundleShortVersionString</key><string>$VER</string>
<key>LSMinimumSystemVersion</key><string>11.0</string>
</dict></plist>
PLIST
codesign --force --deep -s - "$app"   # ad-hoc: arm64 refuses unsigned code
how "$d" <<'TXT'
Unzip first, then open "CvS2 EBOOT Builder.app" and choose the disc image. The app
is not signed by an Apple developer, so the first time macOS may say it
cannot be opened: right-click the app, choose Open, then Open again. On
macOS 15 and later, open it once, then click Open Anyway in System Settings >
Privacy & Security.

Command line:
  "CvS2 EBOOT Builder.app/Contents/MacOS/cvs2-eboot-builder" ~/path/to/game.iso
TXT
(cd "$W/mac" && rm -f "$OUT/$NAME-macos.zip" && ditto -c -k --keepParent "$NAME" "$OUT/$NAME-macos.zip")

d=$(dist py); mkdir -p "$d/base" "$d/port/psp/pack" "$d/port/psp/tools" "$d/tools"
cp "$BASE" "$d/base/EBOOT.PBP"
cp "$ROOT/port/psp/pack/psp_pack.py" "$d/port/psp/pack/"
cp "$ROOT/port/psp/tools/xmb_art.py" "$d/port/psp/tools/"
cp "$ROOT/tools/melt.py" "$ROOT/tools/tex.py" "$d/tools/"
mkdir -p "$d/port/psp/snd0" "$d/port/psp/host"
cp "$ROOT"/port/psp/snd0/CMakeLists.txt "$ROOT"/port/psp/snd0/*.cpp "$d/port/psp/snd0/"
cp "$ROOT/port/psp/host/psp_adx_stream.c" "$ROOT/port/psp/host/psp_adx_stream.h" "$d/port/psp/host/"
how "$d" <<'TXT'
This package has no builder: use Python 3 (any OS), in this folder:

  python3 port/psp/tools/xmb_art.py game.iso art
  mkdir CVS2
  python3 port/psp/pack/psp_pack.py --icon0 art/ICON0.PNG --pic1 art/PIC1.PNG game.iso base/EBOOT.PBP CVS2/EBOOT.PBP

For the title/menu music in the PSP menu (optional; needs CMake, git
and a C++ compiler), first build the encoder, then add its path to the last
command above, before game.iso:

  cmake -S port/psp/snd0 -B snd0 -DCMAKE_BUILD_TYPE=Release
  cmake --build snd0 --config Release
  ... psp_pack.py --snd0-tool snd0/bin/cvs2-snd0 ...

Then continue from step 3.
TXT
(cd "$W/py" && rm -f "$OUT/$NAME-pypack.zip" && zip -qr -X "$OUT/$NAME-pypack.zip" "$NAME")

(cd "$OUT" && shasum -a 256 "$NAME"-* > SHA256SUMS && cat SHA256SUMS)
