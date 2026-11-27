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
# The translated code must keep the wasm float semantics under any host rounding mode (PORT_FP_RZ): no
# constant folding or moving across fesetround, no fused multiply-add.
CF=(${NATIVE_OPT:--O2} -g -frounding-math -ffp-contract=off -fno-strict-aliasing -w -I"$here")
mkdir -p "$OUT"
cp "$WASM" "$OUT/boot_slice.wasm"
case $TOOL in
wasm2c)
    command -v wasm2c >/dev/null || { echo "wasm_native: wasm2c not found (brew install wabt)"; exit 1; }
    prefix=$(cd "$(dirname "$(command -v wasm2c)")/.." && pwd)
    rt=$prefix/share/wabt/wasm2c
    [ -f "$rt/wasm-rt-impl.c" ] || rt=$(brew --prefix wabt)/share/wabt/wasm2c
    inc=$rt/../../../include
    wasm2c "$OUT/boot_slice.wasm" --module-name=boot -o "$OUT/boot.c"
    "$CC" "${CF[@]}" -I"$OUT" -I"$inc" -I"$rt" "$OUT/boot.c" "$rt/wasm-rt-impl.c" "$rt/wasm-rt-mem-impl.c" "$rt/wasm-rt-exceptions-impl.c" \
        "$here/wasm_host.c" "$here/wasm_host_wasm2c.c" -lm -o "$OUT/boot_slice" </dev/null
    ;;
w2c2)
    [ -x "$W2C2/w2c2/build/w2c2" ] || { echo "wasm_native: build w2c2 in $W2C2/w2c2 first"; exit 1; }
    "$W2C2/w2c2/build/w2c2" "$OUT/boot_slice.wasm" "$OUT/boot.c" >/dev/null 2>&1
    # w2c2 checks nothing by default (a bad indirect call or wild address segfaults or corrupts)
    "$CC" "${CF[@]}" -DW2C2_RUNTIME_CHECKS=${W2C2_CHECKS:-1} -I"$OUT" -I"$W2C2/w2c2" "$OUT/boot.c" "$here/wasm_host.c" "$here/wasm_host_w2c2.c" -lm \
        -o "$OUT/boot_slice" </dev/null
    ;;
*) echo "wasm_native: unknown translator $TOOL"; exit 2 ;;
esac
