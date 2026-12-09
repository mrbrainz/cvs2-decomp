#!/bin/bash
# P130: the P65 cold-boot slice (every game TU since P161) built for wasm32 (ILP32, the guest's data model) and run on the host under node.
# WASM_SAN=-fsanitize=address (compile and link) finds the bad memory accesses wasm itself does not trap.
# Run from port/ by `make bootslice-wasm`. Matched C is ../src plus the live-argument rewrite only (no
# host-layout rewrite: plw.h's 4-byte pointer asserts hold). Guest code gets the EE's float behaviour
# (tools/ee_float_ir.py, include/ee_float.h; P156). Usage: tools/wasm_boot.sh OUT_DIR
# Reads no disc/, asm/, build/ or tools/compilers/ (P217): which data words are pointers comes from
# config/guest_pointers.txt, which is checked first where the matching build exists.
set -euo pipefail
OUT=$1
# python3, or python where python3 is no Python (Windows: the Microsoft Store stub); exported for xargs below
PY=python3; "$PY" -c '' 2>/dev/null || PY=python
export PY
"$PY" tools/guest_image.py check
mkdir -p "$OUT/game" "$OUT/shims"
LLVM=$(em-config LLVM_ROOT)
GF=(-std=gnu89 -w -Wno-error=int-conversion -Wno-return-mismatch
    -Wno-error=incompatible-function-pointer-types -Wno-error=implicit-function-declaration -Wno-error=incompatible-pointer-types
    -fno-builtin -fcommon -fwrapv -O1 -g -I../include -Iinclude -include include/host_compat.h ${WASM_SAN:-})
"$PY" tools/live_args.py "${WASM_SRC:-../src}" --all "$OUT/src" >/dev/null   # WASM_SRC: a snapshot of src/ (another session editing it)
"$PY" tools/wasm_fix.py "$OUT/src" ../config/symbol_addrs.txt
"$PY" tools/rule_hooks.py "$OUT/src" "$OUT/rule_hooks.c"   # P188: hookable functions for rule modules
fail=0
# P161: every game TU (tools/game_tus.py); boot_tus.txt is the 64-bit slice's list
rm -f "$OUT"/game/*.o
"$PY" tools/game_tus.py | tr -d '\r' > "$OUT/game_tus.txt"   # Windows Python writes CRLF
xargs -P "$(getconf _NPROCESSORS_ONLN)" -I TU sh -c 'o=$1; t=$2; shift 2; "$PY" tools/ee_float_ir.py -o "$o/game/$t.o" "$o/src/$t.c" -- "$@" </dev/null' \
    sh "$OUT" TU "${GF[@]}" < "$OUT/game_tus.txt" || fail=1
SF=(-std=gnu11 -Wno-deprecated-non-prototype -D_DEFAULT_SOURCE -O1 -g -Iinclude -Ishims -fno-builtin ${WASM_SAN:-})
for s in shims/*.c; do
    o="$OUT/shims/$(basename "$s" .c).o"
    case $s in
    # P156: these stand for guest FPU code
    shims/host_math.c) "$PY" tools/ee_float_ir.py --sqrtf -o "$o" "$s" -- "${SF[@]}" </dev/null || fail=1 ;;
    *) emcc "${SF[@]}" -c "$s" -o "$o" </dev/null || fail=1 ;;
    esac
done
[ $fail = 0 ] || { echo "wasm_boot: compile failed"; exit 1; }
rm -f "$OUT/libport_shims.a"
emar rcs "$OUT/libport_shims.a" "$OUT"/shims/*.o
emcc "${GF[@]}" -c tools/boot_slice.c -o "$OUT/boot_slice.o" </dev/null
emcc "${GF[@]}" -c tools/fd_harness.c -o "$OUT/fd_harness.o" </dev/null   # D63: frame-data harness
emcc "${GF[@]}" -c tools/pad_pipe.c -o "$OUT/pad_pipe.o" </dev/null   # P224: pads from a player program
"$PY" tools/ee_float_ir.py -o "$OUT/live_arg.o" game/live_arg.c -- "${GF[@]}" </dev/null
emcc "${GF[@]}" -c game/guest_main.c -o "$OUT/guest_main.o" </dev/null
emcc "${GF[@]}" -c game/ar_holes.c -o "$OUT/ar_holes.o" </dev/null   # P164: weak host body of an asm hole
emcc "${GF[@]}" -c game/net_holes.c -o "$OUT/net_holes.o" </dev/null # P172: offline network/profile init
"$PY" tools/ee_float_ir.py -o "$OUT/draw2d_holes.o" game/draw2d_holes.c -- "${GF[@]}" </dev/null   # P166: 2D draw holes
emcc "${GF[@]}" -c game/cs_holes.c -o "$OUT/cs_holes.o" </dev/null   # P157: pause-menu inline-asm bodies
emcc -w -c "$OUT/rule_hooks.c" -o "$OUT/rule_hooks.o" </dev/null   # P188: hook registry (tools/rule_hooks.py)
tools/wasm_libm.sh "$OUT/libm"
"$PY" tools/wasm_link.py --symbols ../config/symbol_addrs.txt --out "$OUT" --llvm "$LLVM" \
    --lib "$OUT/libport_shims.a" --cflags "${GF[*]}" --shim-cflags "${SF[*]}" "$OUT/boot_slice.o" "$OUT/fd_harness.o" "$OUT/pad_pipe.o" "$OUT/live_arg.o" "$OUT/guest_main.o" "$OUT/ar_holes.o" "$OUT/net_holes.o" "$OUT/draw2d_holes.o" "$OUT/cs_holes.o" "$OUT/rule_hooks.o" "$OUT"/game/*.o "$OUT"/libm/*.o
"$PY" tools/hole_report.py "${WASM_SRC:-../src}" ../config/symbol_addrs.txt ../config/cvs2.yaml "$OUT" "$LLVM"
