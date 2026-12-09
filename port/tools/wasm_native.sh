#!/bin/bash
# P151: translate the wasm32 boot slice (tools/wasm_boot.sh) to C ahead of time and compile it with the native
# host (tools/wasm_host*.c). Usage: tools/wasm_native.sh MODULE.wasm OUT_DIR [wasm2c|w2c2]; makes
# OUT_DIR/boot_slice. wasm2c is wabt's (brew install wabt); w2c2 is a clone built in $W2C2.
set -euo pipefail
WASM=$1
OUT=$2
TOOL=${3:-wasm2c}
here=$(cd "$(dirname "$0")" && pwd)
W2C2=${W2C2:-$here/../../tools/compilers/w2c2}
CC=${NATIVE_CC:-clang}
# The translated code must keep the wasm float semantics (round to nearest, no fused multiply-add); the EE's
# behaviour is explicit in the module (P156).
CF=(${NATIVE_OPT:--O2} -g -ffp-contract=off -fno-strict-aliasing -w -I"$here")
mkdir -p "$OUT"
# P160: the build named in crash and freeze reports (-dirty when port/ differs from HEAD)
build=$(git -C "$here" rev-parse --short HEAD 2>/dev/null || echo unknown)
git -C "$here" diff --quiet HEAD -- .. 2>/dev/null || build=$build-dirty
CF+=(-DNH_BUILD="\"$build\"" -DNH_TRANSLATOR="\"$TOOL\"")
LIBS=(-lm)
EXE=
WIN=()
case $(uname -s) in
MINGW*|MSYS*|CYGWIN*)   # P103: Windows x86-64, Git Bash; clang with the MSVC libraries (clang-cl's target) and lld
    # WASM_RT_*: the host catches guest faults itself (wasm_host_wasm2c.c) and the depth limit fits the 64 MiB stack
    CF+=(-D_CRT_SECURE_NO_WARNINGS -D_CRT_NONSTDC_NO_WARNINGS -DWASM_RT_SKIP_SIGNAL_RECOVERY=1 -DWASM_RT_MAX_CALL_STACK_DEPTH=10000)
    case $("$CC" -dumpmachine 2>/dev/null) in
    *-windows-gnu|*-mingw32)   # llvm-mingw (NATIVE_CC=x86_64-w64-mingw32-clang), where there is no Visual Studio
        # the manifest goes in as a resource; windres comes with the compiler (x86_64-w64-mingw32-windres)
        WINDRES=${WINDRES:-${CC%clang}windres}
        printf '1 24 "%s"\n' "$(cygpath -m "$here/wasm_host.manifest")" > "$OUT/manifest.rc"
        "$WINDRES" "$OUT/manifest.rc" -O coff -o "$OUT/manifest.o"
        LIBS=(-Wl,--stack,67108864 "$OUT/manifest.o") ;;
    *)  CF+=(--target=x86_64-pc-windows-msvc)   # the compiler and libraries of clang-cl, with lld
        LIBS=(-fuse-ld=lld -Wl,-stack:67108864 -Wl,-manifest:embed "-Wl,-manifestinput:$(cygpath -m "$here/wasm_host.manifest")") ;;
    esac
    EXE=.exe
    WIN=("$here/wasm_host_win.c") ;;
Linux) CF+=(-pthread '-Wl,-rpath,$ORIGIN') ;;   # P146: an SDL3 beside the game comes first (make_package.sh)
*) CF+=(-pthread) ;;
esac
# P165: the module's renderer HAL imports (wasm_host_hal.c), served by the SDL3 GPU backend when SDL3 is installed
# (pkg-config sdl3; NATIVE_HAL=0 leaves it out: create then fails and the module draws on its CPU path).
HAL=("$here/wasm_host_hal.c" "$here/wasm_host_audio.c" "$here/../shims/host_hal_batch.c"   # P155: audio import
     "$here/wasm_host_player.c"                                                              # P160: settings, reports
     "$here/../shims/host_iso.c" "$here/../shims/host_disc_check.c"                          # P206: disc check
     "$here/wasm_host_pad.c" "$here/../shims/host_pad_sdl.c"                                 # P190: pad import
     "$here/../shims/host_padscript.c"                                                       # P209: pad recording
     "$here/wasm_host_texpack.c")                                                            # P198: texture packs
HALF=(-I"$here/../include" -I"$here/../shims")
HALL=()
if [ "${NATIVE_HAL:-1}" != 0 ] && [ -n "${SDL3_DIR:-}" ]; then   # P103: an unpacked SDL3-devel-*-VC (Windows)
    HAL+=("$here/../shims/host_gpu_sdl3.c" "$here/../shims/host_gpu_d3d11.c" "$here/../shims/host_fit.c")
    HALF+=(-DPORT_HAVE_SDL3_GPU -I"$SDL3_DIR/include")
    HALL=("$SDL3_DIR/lib/x64/SDL3.lib")
    cp "$SDL3_DIR/lib/x64/SDL3.dll" "$OUT/"
elif [ "${NATIVE_HAL:-1}" != 0 ] && pkg-config --exists sdl3 2>/dev/null; then
    HAL+=("$here/../shims/host_gpu_sdl3.c" "$here/../shims/host_fit.c")   # P205: host_fit presents in the window
    HALF+=(-DPORT_HAVE_SDL3_GPU $(pkg-config --cflags sdl3))
    HALL=($(pkg-config --libs sdl3))
fi
[ "$WASM" -ef "$OUT/boot_slice.wasm" ] || cp "$WASM" "$OUT/boot_slice.wasm"
case $TOOL in
wasm2c)
    command -v wasm2c >/dev/null || { echo "wasm_native: wasm2c not found (brew install wabt, or a release of github.com/WebAssembly/wabt on the PATH)"; exit 1; }
    prefix=$(cd "$(dirname "$(command -v wasm2c)")/.." && pwd)
    rt=$prefix/share/wabt/wasm2c
    [ -f "$rt/wasm-rt-impl.c" ] || rt=$(brew --prefix wabt)/share/wabt/wasm2c
    inc=$rt/../../../include
    wasm2c "$OUT/boot_slice.wasm" --module-name=boot -o "$OUT/boot.c"
    "$CC" "${CF[@]}" -I"$OUT" -I"$inc" -I"$rt" "$OUT/boot.c" "$rt/wasm-rt-impl.c" "$rt/wasm-rt-mem-impl.c" "$rt/wasm-rt-exceptions-impl.c" \
        "$here/wasm_host.c" "$here/wasm_host_wasm2c.c" ${WIN[@]+"${WIN[@]}"} "${HALF[@]}" "${HAL[@]}" ${HALL[@]+"${HALL[@]}"} "${LIBS[@]}" -o "$OUT/boot_slice$EXE" </dev/null
    ;;
w2c2)
    [ -x "$W2C2/w2c2/build/w2c2" ] || { echo "wasm_native: build w2c2 in $W2C2/w2c2 first"; exit 1; }
    "$W2C2/w2c2/build/w2c2" "$OUT/boot_slice.wasm" "$OUT/boot.c" >/dev/null 2>&1
    # w2c2 checks nothing by default (a bad indirect call or wild address segfaults or corrupts)
    "$CC" "${CF[@]}" -DW2C2_RUNTIME_CHECKS=${W2C2_CHECKS:-1} -I"$OUT" -I"$W2C2/w2c2" "$OUT/boot.c" "$here/wasm_host.c" "$here/wasm_host_w2c2.c" ${WIN[@]+"${WIN[@]}"} "${HALF[@]}" "${HAL[@]}" ${HALL[@]+"${HALL[@]}"} "${LIBS[@]}" \
        -o "$OUT/boot_slice$EXE" </dev/null
    ;;
*) echo "wasm_native: unknown translator $TOOL"; exit 2 ;;
esac
