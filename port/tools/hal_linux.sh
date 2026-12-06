#!/bin/sh
# Build and run the HAL replay (SDL3 GPU, Vulkan) on Linux (P23). Run inside the container from the repo root:
#   docker run --rm -v "$PWD":/src -w /src cvs2-p23-linux sh port/tools/hal_linux.sh <capture> <out.png> [args]
# Needs libsdl3-dev, glslang-tools, mesa-vulkan-drivers (lavapipe when no GPU). Output goes to port/build/linux/.
set -e
O=port/build/linux; mkdir -p "$O"
cat > "$O/dump.c" <<'C'
#include <stdio.h>
#include <string.h>
#include "port_hal_shaders.h"
int main(int c, char **v) { fputs(!strcmp(v[1], "vs") ? port_hal_glsl_vs : port_hal_glsl_fs, stdout); return 0; }
C
cc -Iport/shims "$O/dump.c" -o "$O/dump"
"$O/dump" vs > "$O/hal.vert"; "$O/dump" fs > "$O/hal.frag"
glslangValidator -V -S vert --vn port_hal_vs_spv "$O/hal.vert" -o "$O/vs.h" > /dev/null
glslangValidator -V -S frag --vn port_hal_fs_spv "$O/hal.frag" -o "$O/fs.h" > /dev/null
cat "$O/vs.h" "$O/fs.h" > "$O/port_hal_spirv.h"
cc -std=c11 -O2 -DPORT_HAVE_SDL3_GPU -DPORT_HAL_HAVE_SPIRV $(pkg-config --cflags sdl3) -Iport/include -Iport/shims -I"$O" \
   port/tools/hal_replay.c port/shims/host_gpu_sdl3.c port/shims/host_fit.c port/shims/host_hal_batch.c -o "$O/hal_replay" $(pkg-config --libs sdl3) -lm
ls -l "$O/hal_replay" | awk '{print "binary bytes", $5}'
cap="$1"; png="$2"; shift 2
"$O/hal_replay" "$cap" --backend sdl3 --png "$png" "$@"
