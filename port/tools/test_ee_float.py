#!/usr/bin/env python3
"""P156 tests: the IR rewrite (ee_float_ir.py) on synthetic input; include/ee_float.h against the recomp's
operations (tests/test_ee_float.cpp, skipped without the local PS2Recomp headers); and a synthetic unit compiled
with EE float behaviour and run under node. No disc data."""
import os
import pathlib
import platform
import shutil
import subprocess
import sys
import tempfile
import unittest

here = pathlib.Path(__file__).resolve().parent
port = here.parent
sys.path.insert(0, str(here))
import ee_float_ir  # noqa: E402

RECOMP = port.parent / 'tools' / 'compilers' / 'ps2recomp'
SSE2NEON = RECOMP / 'out' / '_deps' / 'sse2neon-src'


def one(line, **kw):
    out, count = ee_float_ir.rewrite('define void @f() {\n%s\n}' % line, **kw)
    return out.split('\n')[1:-1], count


class Rewrite(unittest.TestCase):
    def test_arithmetic(self):
        self.assertEqual(one('  %3 = fadd float %1, f0x40C90FDB, !dbg !7'),
                         (['  %3 = call float @eef_fadd(float %1, float f0x40C90FDB), !dbg !7'], 1))
        self.assertEqual(one('  %q = fdiv float 1.000000e+00, %b')[0],
                         ['  %q = call float @eef_fdiv(float 1.000000e+00, float %b)'])

    def test_double_work_and_compares_stay(self):
        for line in ('  %3 = fadd double %1, %2', '  %4 = fcmp olt float %1, %2', '  %5 = fneg float %1',
                     '  %6 = fptrunc double %1 to float', '  %7 = fptosi double %1 to i32',
                     '  %8 = sitofp i16 %1 to float'):
            self.assertEqual(one(line), ([line], 0))

    def test_conversions_by_mode(self):
        self.assertEqual(one('  %2 = fptosi float %1 to i32')[0], ['  %2 = call i32 @eef_fptosi(float %1)'])
        self.assertEqual(one('  %2 = fptoui float %1 to i32')[0], ['  %2 = call i32 @eef_fptoui(float %1)'])
        self.assertEqual(one('  %2 = fptoui float %1 to i16')[0],
                         ['  %ee.int0 = call i32 @eef_fptosi(float %1)', '  %2 = trunc i32 %ee.int0 to i16'])
        self.assertEqual(one('  %2 = fptosi float %1 to i32', mode='lib')[0],
                         ['  %2 = call i32 @eef_cvt_w_s(float %1)'])
        self.assertEqual(one('  %2 = uitofp i32 %1 to float')[0], ['  %2 = call float @eef_u2f(i32 %1)'])

    def test_library_double_to_float(self):
        self.assertEqual(one('  %2 = fptrunc double %1 to float', mode='lib')[0],
                         ['  %2 = call float @eef_d2f(double %1)'])

    def test_sqrt(self):
        line = '  %2 = call float @sqrtf(float noundef %1)'
        self.assertEqual(one(line), ([line], 0))
        self.assertEqual(one(line, sqrtf=True)[0], ['  %2 = call float @eef_fsqrt(float noundef %1)'])
        self.assertEqual(one('  %2 = call float @llvm.sqrt.f32(float %1)')[0],
                         ['  %2 = call float @eef_fsqrt(float %1)'])

    def test_the_operations_themselves_are_left_alone(self):
        ir = 'define internal float @eef_x() {\n  %1 = fadd float %a, %b\n}\ndefine void @g() {\n  %1 = fadd float %a, %b\n}'
        out, count = ee_float_ir.rewrite(ir)
        self.assertEqual(count, 1)
        self.assertIn('@eef_x() {\n  %1 = fadd float %a, %b', out)

    def test_unmodelled_work_stops(self):
        for line in ('  %3 = fadd <4 x float> %1, %2', '  %3 = frem float %1, %2',
                     '  %3 = call float @llvm.fmuladd.f32(float %1, float %2, float %0)',
                     '  %3 = sitofp i64 %1 to float', '  %3 = fptosi float %1 to i64',
                     '  store float fadd (float 1.0, float 2.0), ptr %1'):
            with self.subTest(line):
                with self.assertRaises(ValueError):
                    one(line)


@unittest.skipUnless((SSE2NEON / 'sse2neon.h').exists() or platform.machine() == 'x86_64',
                     'needs the local PS2Recomp headers')
@unittest.skipUnless((RECOMP / 'ps2xRuntime' / 'include').is_dir(), 'needs the local PS2Recomp headers')
class AgainstRecomp(unittest.TestCase):
    def test_same_bits(self):
        with tempfile.TemporaryDirectory() as tmp:
            exe = os.path.join(tmp, 't')
            cmd = ['c++', '-std=c++20', '-O2', '-frounding-math', '-ffp-contract=off', '-w',
                   '-I', RECOMP / 'ps2xRuntime' / 'include', '-I', RECOMP / 'ps2xIOP' / 'include', '-I', port / 'recomp', '-I', port / 'include',
                   port / 'tests' / 'test_ee_float.cpp', '-o', exe]
            if platform.machine() != 'x86_64':
                cmd[1:1] = ['-DUSE_SSE2NEON', '-I', SSE2NEON]
            else:
                cmd[1:1] = ['-msse4.1']
            subprocess.run(list(map(str, cmd)), check=True, stdin=subprocess.DEVNULL)
            r = subprocess.run([exe], capture_output=True, text=True)
            self.assertEqual(r.returncode, 0, r.stdout)
            print(r.stdout.strip(), file=sys.stderr)


GUEST = r'''
#include <math.h>
#include <stdio.h>
#include <string.h>
static void show(const char *n, float v) { unsigned u; memcpy(&u, &v, 4); printf("%s %08x\n", n, u); }
int main(void) {
    volatile float one = 1, three = 3, five = 5, tiny = 0x1.8p-24f, big = 3e38f, huge = 1e10f;
    volatile double tenth = 0.1;
    volatile int n = 16777219;
    show("div", one / three);
    show("add", one + tiny);
    show("mul", big * three);
    show("sqrt", sqrtf(five));
    show("int", (float)n);
    show("demote", (float)tenth);
    printf("cvt %d %d\n", (int)huge, (int)-huge);
    return 0;
}
'''
# chopped add and int->float, division and double->float to nearest; an overflowing product stops at the largest
# host float, as the recomp's does under round-toward-zero
EE = ['div 3eaaaaab', 'add 3f800000', 'mul 7f7fffff', 'sqrt 400f1bbc', 'int 4b800001', 'demote 3dcccccd',
      'cvt 2147483647 -2147483648']


@unittest.skipUnless(shutil.which('emcc') and shutil.which('node'), 'needs emcc and node')
class Wasm(unittest.TestCase):
    def test_compiled_unit_has_ee_behaviour(self):
        with tempfile.TemporaryDirectory() as tmp:
            d = pathlib.Path(tmp)
            (d / 'g.c').write_text(GUEST)
            n = ee_float_ir.compile_ee(['-O1', '-g', '-fno-builtin'], d / 'g.c', d / 'g.o', sqrtf=True)
            self.assertGreater(n, 5)
            subprocess.run(['emcc', str(d / 'g.o'), '-o', str(d / 'g.js')], check=True, stdin=subprocess.DEVNULL)
            r = subprocess.run(['node', str(d / 'g.js')], capture_output=True, text=True, check=True)
            self.assertEqual(r.stdout.split('\n')[:-1], EE)


if __name__ == '__main__':
    unittest.main()
