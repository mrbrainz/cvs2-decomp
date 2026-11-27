#!/bin/bash
# P156: build tools/fpu_test.c with the float code of the wasm32 build and run the cases under node and, through
# the translator, natively; both must pass and print the same. Run from port/ by `make fputest`.
# Usage: tools/wasm_fpu_test.sh OUT_DIR CASES [wasm2c|w2c2]
set -euo pipefail
OUT=$1
CASES=$(cd "$(dirname "$2")" && pwd)/$(basename "$2")
TOOL=${3:-wasm2c}
mkdir -p "$OUT/node"
tools/wasm_libm.sh "$OUT/libm"
F=(-std=gnu11 -O1 -g -Iinclude -Ishims -fno-builtin)
python3 tools/ee_float_ir.py -o "$OUT/fpu_test.o" tools/fpu_test.c -- "${F[@]}" </dev/null
# the link needs the shim's other names (flMATRIX, the scissor state call): only the scalar functions run
python3 tools/ee_float_ir.py --sqrtf -o "$OUT/host_math.o" shims/host_math.c -- "${F[@]}" -w </dev/null
emcc "$OUT/fpu_test.o" "$OUT/host_math.o" "$OUT"/libm/*.o -o "$OUT/node/boot_slice.js" -sERROR_ON_UNDEFINED_SYMBOLS=0 \
    -sENVIRONMENT=node -sALLOW_MEMORY_GROWTH=1 -sSTACK_OVERFLOW_CHECK=2 -sNODERAWFS=1 -sEXIT_RUNTIME=1 \
    --pre-js tools/wasm_env.js -sEXPORTED_RUNTIME_METHODS=ENV </dev/null
rc=0
node "$OUT/node/boot_slice.js" "$CASES" > "$OUT/node.log" || rc=$?
tools/wasm_native.sh "$OUT/node/boot_slice.wasm" "$OUT/$TOOL" "$TOOL"
nrc=0
"$OUT/$TOOL/boot_slice" "$CASES" > "$OUT/native.log" || nrc=$?
cat "$OUT/native.log"
cmp "$OUT/node.log" "$OUT/native.log" || { echo "fputest: node and native differ"; exit 1; }
[ $rc = 0 ] && [ $nrc = 0 ]
