#!/bin/bash
# P156: the game's single-precision libm (newlib 1.9.0, submodule third_party/newlib) as wasm32 objects with the
# EE's float behaviour (cvt.w.s conversions, as the retail library built by GCC). Linked in front of the host
# libm, so tanf, atanf, sinf, cosf, powf, sqrtf give the game's results. Run from port/. Usage:
# tools/wasm_libm.sh OUT_DIR
set -euo pipefail
OUT=$1
PY=${PY:-python3}; "$PY" -c '' 2>/dev/null || PY=python   # Windows: python3 is the Microsoft Store stub
N=third_party/newlib/newlib
[ -f $N/libm/math/sf_tan.c ] || { echo "wasm_libm: run: git submodule update --init port/third_party/newlib"; exit 1; }
rm -rf "$OUT" && mkdir -p "$OUT"
# _XOPEN_MODE: __fdlib_version is 1 in the retail ELF (0x3C0EB8)
F=(-std=gnu89 -w -O1 -g -fno-builtin -fno-strict-aliasing -fwrapv -D__IEEE_LITTLE_ENDIAN -D_XOPEN_MODE
   -I$N/libm/common -isystem $N/libc/include)
for s in math/{ef_pow,ef_rem_pio2,ef_sqrt,kf_cos,kf_rem_pio2,kf_sin,kf_tan,sf_atan,sf_cos,sf_fabs,sf_floor,sf_isinf,sf_isnan,sf_sin,sf_tan,wf_pow,wf_sqrt} \
         common/{sf_copysign,sf_finite,sf_scalbn,s_lib_ver,s_matherr}; do
    "$PY" tools/ee_float_ir.py --mode lib -o "$OUT/$(basename $s).o" "$N/libm/$s.c" -- "${F[@]}" </dev/null
done
"$PY" tools/ee_float_ir.py --mode lib -o "$OUT/libm_errno.o" game/libm_errno.c -- "${F[@]}" </dev/null
