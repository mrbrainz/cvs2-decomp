#!/bin/bash
# P146: SDL3 for the Linux package, built from the release source. It loads X11, Wayland, sound and udev libraries only
# when they are there; Debian's own libSDL3 links them all, so it cannot be shipped (make_package.sh refuses it).
# Usage: port/tools/sdl3_linux.sh WORK_DIR    then build the game with PKG_CONFIG_PATH=WORK_DIR/sdl3/lib/pkgconfig
# Needs curl, cmake, ninja, gcc and these headers (Debian names; CMake stops when X11 or Wayland is missing):
#   libasound2-dev libpulse-dev libpipewire-0.3-dev libudev-dev libdbus-1-dev libx11-dev libxext-dev libxcursor-dev
#   libxi-dev libxfixes-dev libxrandr-dev libxss-dev libxtst-dev libxkbcommon-dev libwayland-dev wayland-protocols
#   libdecor-0-dev libdrm-dev libgbm-dev libegl-dev
set -euo pipefail
V=3.4.20   # as the Windows build (port-ci.yml)
SHA=f3bb06f55bed9557227a700af2ea62e49497ebdf58037732a731a5fb3ef8581f
mkdir -p "$1"
W=$(cd "$1" && pwd)
[ -f "$W/SDL3-$V.tar.gz" ] || curl -fsSL -o "$W/SDL3-$V.tar.gz" "https://github.com/libsdl-org/SDL/releases/download/release-$V/SDL3-$V.tar.gz"
echo "$SHA  $W/SDL3-$V.tar.gz" | sha256sum -c
tar -C "$W" -xzf "$W/SDL3-$V.tar.gz"
cmake -S "$W/SDL3-$V" -B "$W/build" -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="$W/sdl3" \
    -DCMAKE_INSTALL_LIBDIR=lib -DSDL_DEPS_SHARED=ON -DSDL_X11=ON -DSDL_WAYLAND=ON -DSDL_STATIC=OFF -DSDL_TEST_LIBRARY=OFF >"$W/cmake.log"
cmake --build "$W/build" >"$W/build.log"
cmake --install "$W/build" >/dev/null
ls -l "$W"/sdl3/lib/libSDL3.so.0
