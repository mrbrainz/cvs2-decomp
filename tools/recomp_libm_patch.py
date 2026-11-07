#!/usr/bin/env python3
"""P41: give the analyzer-stubbed libm entries the game's soft-double ABI.

The analyzer stubs libm names (cos, sin, atan, atan2, fabs, floor, sqrt) to ps2_stubs handlers that read a
float from $f12 and return it in $f0. This game's libm passes doubles in GPRs (a0/a1) and returns them in v0
(dp* helpers), so the stub returned garbage: cos(0) came back 0 and every joint matrix built by
plmatRotXYZ33/plvecRotX was zero (P41). The stub body is replaced by a host libm call in the soft-double ABI.
Idempotent; edits ignored generated output only. The other libm entries (__kernel_*, __ieee754_*, rint) are
kept as guest code by recomp_cfg.py (SOFT_DOUBLE_LIBM).
"""
import pathlib, re, sys

FUNCS = {'atan': 1, 'atan2': 2, 'cos': 1, 'sin': 1, 'fabs': 1, 'floor': 1, 'sqrt': 1}
STUB_RE = re.compile(r'    ctx->pc = getRegU32\(ctx, 31\);\n    ps2_stubs::\w+\(rdram, ctx, runtime\); \n')
MARK = '// P41 soft-double libm'


def body(name, nargs):
    call = 'std::%s(x)' % name if nargs == 1 else 'std::%s(x, y)' % name
    return ('    ctx->pc = getRegU32(ctx, 31);\n    ' + MARK + '\n'
            '    { uint64_t xa = GPR_U64(ctx, 4), ya = GPR_U64(ctx, 5); double x, y; memcpy(&x, &xa, 8); memcpy(&y, &ya, 8); (void)y;\n'
            '      double r = %s; uint64_t ra; memcpy(&ra, &r, 8); SET_GPR_U64(ctx, 2, ra); }\n' % call)


def patch(generated):
    stats = dict(patched=0, already=0)
    for path in sorted(pathlib.Path(generated).glob('*.cpp')):
        m = re.match(r'(\w+?)_0x[0-9a-f]+\.cpp$', path.name)
        if not m or m[1] not in FUNCS:
            continue
        text = path.read_text()
        if MARK in text:
            stats['already'] += 1
            continue
        new, n = STUB_RE.subn(lambda _: body(m[1], FUNCS[m[1]]), text)
        if n != 1:
            continue
        if '#include <cmath>' not in new:
            new = '#include <cmath>\n#include <cstring>\n#include "ps2_runtime_macros.h"\n' + new
        path.write_text(new)
        stats['patched'] += 1
    return stats


if __name__ == '__main__':
    print(patch(sys.argv[1]))
