#!/bin/sh
# Build and run the HAL replay (SDL3 GPU, Vulkan) on Linux (P23). Run inside the container from the repo root:
#   docker run --rm -v "$PWD":/src -w /src cvs2-p23-linux sh port/tools/hal_linux.sh <capture> <out.png> [args]
# Needs libsdl3-dev, mesa-vulkan-drivers (lavapipe when no GPU). Output goes to port/build/linux/.
set -e
O=port/build/linux; mkdir -p "$O"
cc -std=c11 -O2 -DPORT_HAVE_SDL3_GPU $(pkg-config --cflags sdl3) -Iport/include -Iport/shims \
   port/tools/hal_replay.c port/shims/host_gpu_sdl3.c port/shims/host_fit.c port/shims/host_hal_batch.c -o "$O/hal_replay" $(pkg-config --libs sdl3) -lm
ls -l "$O/hal_replay" | awk '{print "binary bytes", $5}'
cap="$1"; png="$2"; shift 2
"$O/hal_replay" "$cap" --backend sdl3 --png "$png" "$@"
