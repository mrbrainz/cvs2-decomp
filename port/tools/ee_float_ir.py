#!/usr/bin/env python3
"""P156: compile guest C for wasm32 with the EE's float behaviour (include/ee_float.h).

emcc writes unoptimised-pass LLVM IR, rewrite() turns every single-precision operation whose result differs
between the host and the EE into a call, and emcc compiles the IR (the calls inline). Double operations,
compares and negation stay: they mean the same on both. Anything else that computes a float stops the build.

  --mode game   float->int as the MWCC helpers fptosi/fptoui (matched game C)
  --mode lib    float->int as cvt.w.s (library code the retail game built with GCC), double NaN->float as dptofp
In both modes a __builtin_sqrtf is sqrt.s; --sqrtf also takes calls to the C function sqrtf.

Usage: ee_float_ir.py [--mode game|lib] [--sqrtf] -o OBJ SRC -- emcc-flags..."""
import argparse
import pathlib
import re
import subprocess
import sys

HEADER = pathlib.Path(__file__).resolve().parent.parent / 'include' / 'ee_float.h'

VALUE = r'(?:%[-\w.$"]+|-?\d[\d.]*(?:e[+-]?\d+)?|f?0x[0-9A-Fa-f]+|undef|poison|zeroinitializer)'
FLAGS = r'(?:(?:nnan|ninf|nsz|arcp|contract|afn|reassoc|fast|nneg|nsw|nuw|exact) )*'
HEAD = r'^(?P<ind>\s*)(?P<res>%[-\w.$"]+) = '
TAIL = r'(?P<meta>(?:, !.*)?)$'
ARITH = re.compile(HEAD + r'(?P<op>fadd|fsub|fmul|fdiv) ' + FLAGS + r'float (?P<a>' + VALUE + r'), (?P<b>' + VALUE + r')' + TAIL)
TO_FLOAT = re.compile(HEAD + r'(?P<op>sitofp|uitofp) ' + FLAGS + r'i(?P<n>\d+) (?P<a>' + VALUE + r') to float' + TAIL)
TO_INT = re.compile(HEAD + r'(?P<op>fptosi|fptoui) float (?P<a>' + VALUE + r') to i(?P<n>\d+)' + TAIL)
DEMOTE = re.compile(HEAD + r'fptrunc ' + FLAGS + r'double (?P<a>' + VALUE + r') to float' + TAIL)
SQRT = re.compile(r'call ' + FLAGS + r'float @llvm\.sqrt\.f32\(')
SQRTF = re.compile(r'call ' + FLAGS + r'float @sqrtf\(')
# single-precision work this rewrite does not model (vectors, fused ops, rounding intrinsics, constant exprs)
UNKNOWN = re.compile(r'\b(?:f(?:add|sub|mul|div|rem) ' + FLAGS + r'(?:float|<\d+ x float>)'
                     r'|f(?:add|sub|mul|div|rem) \(float|frem |(?:si|ui)tofp \(|fpto[su]i \(|(?:si|ui)tofp [^\n]* to <\d+ x float>|fpto[su]i <\d+ x float>)'
                     r'|@llvm\.(?!fabs\.|copysign\.)[\w.]*\.(?:v\d+)?f32\b'
                     r'|atomicrmw f(?:add|sub)')


def rewrite_line(line, mode, n):
    """The replacement lines of one instruction, or None to keep it. n numbers the temporaries."""
    m = ARITH.match(line)
    if m:
        return ['%s%s = call float @eef_%s(float %s, float %s)%s' % (
            m['ind'], m['res'], m['op'], m['a'], m['b'], m['meta'])]
    m = TO_FLOAT.match(line)
    if m:
        bits = int(m['n'])
        if bits <= 24:  # exact whatever the rounding
            return None
        if bits != 32:
            raise ValueError('unmodelled conversion: ' + line.strip())
        fn = 'eef_i2f' if m['op'] == 'sitofp' else 'eef_u2f'
        return ['%s%s = call float @%s(i32 %s)%s' % (m['ind'], m['res'], fn, m['a'], m['meta'])]
    m = DEMOTE.match(line)
    if m and mode == 'lib':
        return ['%s%s = call float @eef_d2f(double %s)%s' % (m['ind'], m['res'], m['a'], m['meta'])]
    m = TO_INT.match(line)
    if m:
        bits, signed = int(m['n']), m['op'] == 'fptosi'
        if bits > 32:
            raise ValueError('unmodelled conversion: ' + line.strip())
        if mode == 'lib':
            if not signed and bits == 32:
                raise ValueError('unsigned conversion in library code: ' + line.strip())
            fn = 'eef_cvt_w_s'
        else:  # MWCC converts to the narrower integer types through fptosi
            fn = 'eef_fptoui' if not signed and bits == 32 else 'eef_fptosi'
        res = m['res'] if bits == 32 else '%%ee.int%d' % n
        out = ['%s%s = call i32 @%s(float %s)%s' % (m['ind'], res, fn, m['a'], m['meta'])]
        if bits != 32:
            out.append('%s%s = trunc i32 %s to i%d%s' % (m['ind'], m['res'], res, bits, m['meta']))
        return out
    return None


def rewrite(ir, mode='game', sqrtf=False):
    """(new IR, number of operations replaced). Functions named eef_* are the operations themselves."""
    out, skip, count = [], False, 0
    for line in ir.split('\n'):
        if line.startswith('define '):
            skip = '@eef_' in line
        if not skip and line[:1].isspace():
            new = rewrite_line(line, mode, count)
            if new is None:
                new_line = SQRT.sub('call float @eef_fsqrt(', line)
                if sqrtf:
                    new_line = SQRTF.sub('call float @eef_fsqrt(', new_line)
                if new_line != line:
                    new = [new_line]
                elif UNKNOWN.search(line):
                    raise ValueError('unmodelled float operation: ' + line.strip())
            if new is not None:
                out += new
                count += 1
                continue
        elif line.startswith('}'):
            skip = False
        out.append(line)
    return '\n'.join(out), count


def compile_ee(flags, src, obj, mode='game', sqrtf=False):
    """Compile src to the wasm object obj with `emcc` flags and EE float behaviour."""
    obj = pathlib.Path(obj)
    raw, ee = obj.with_suffix('.host.ll'), obj.with_suffix('.ee.ll')
    flags = [*flags, '-ffp-contract=off']
    subprocess.run(['emcc', *flags, '-include', str(HEADER), '-S', '-emit-llvm', '-Xclang', '-disable-llvm-passes',
                    str(src), '-o', str(raw)], check=True, stdin=subprocess.DEVNULL)
    try:
        text, count = rewrite(raw.read_text(), mode, sqrtf)
    except ValueError as e:
        sys.exit('ee_float_ir: %s: %s' % (src, e))
    ee.write_text(text)
    # the IR carries what the preprocessor and front end were told; only code generation flags apply now
    codegen = [f for f in flags if re.match(r'-(O\d?|g|f(?:wrapv|common|no-builtin|p-contract=off|sanitize=.*|PIC|visibility=.*))$', f)]
    subprocess.run(['emcc', *codegen, '-Wno-unused-command-line-argument', '-c', str(ee), '-o', str(obj)],
                   check=True, stdin=subprocess.DEVNULL)
    return count


def main(argv=None):
    argv = sys.argv[1:] if argv is None else argv
    if '--' not in argv:
        sys.exit(__doc__)
    cut = argv.index('--')
    ap = argparse.ArgumentParser()
    ap.add_argument('--mode', choices=('game', 'lib'), default='game')
    ap.add_argument('--sqrtf', action='store_true')
    ap.add_argument('-o', dest='obj', required=True)
    ap.add_argument('src')
    a = ap.parse_args(argv[:cut])
    compile_ee(argv[cut + 1:], a.src, a.obj, a.mode, a.sqrtf)


if __name__ == '__main__':
    main()
