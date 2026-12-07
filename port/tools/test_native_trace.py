#!/usr/bin/env python3
"""Tests for port/tools/native_trace.py (P159, P192). Run: python3 port/tools/test_native_trace.py"""
import pathlib
import shutil
import tempfile
import unittest

import game_tus
import native_trace as nt

src = pathlib.Path(__file__).resolve().parents[2] / 'src'
# every conversion the game's call sites use (native_trace.py formats)
GAME = b'% 3d|% 4d|%+3d|%02X|%02d|%03d|%04d|%08d|%10u|%1c|%1d|%2d|%3d|%3s|%4d|%5d|%6d|%8u|%c|%d|%s'.split(b'|')


class NativeTrace(unittest.TestCase):
    def test_no_hidden_tu_is_linked(self):
        names = {p.stem for p in src.glob('*.c')}
        linked = set(game_tus.game_tus(names))
        self.assertEqual(nt.HIDDEN - names, set())           # the list names real TUs
        self.assertEqual(nt.HIDDEN & linked, set())
        self.assertEqual(set(nt.WATCHED) - linked, set())

    def test_conversions(self):
        self.assertEqual(nt.conversions(b'%02d:%s%%%*d'), [('%02d', 'i'), ('%s', 's'), ('*', 'i'), ('%*d', 'i')])
        self.assertEqual(nt.bad_kinds([b'%hd %d', b'%ld %.2f %p']), ['%.2f', '%ld', '%p'])

    def test_unprototyped(self):
        ll = ('define i32 @GTr(i32 %0, ...) {\n  call i32 (ptr, ptr, ...) @sprintf(ptr %1, ptr %2, i32 3)\n'
              '  call i32 @sprintf(ptr %1, ptr %2, i32 3)\n  call void (i32, ...) @GTr__as_i32i32_void(i32 1)\n'
              '  call i32 @GTr(i32 1, i32 2)\n  call i32 @strlen(ptr %1)\n')
        self.assertEqual(nt.unprototyped({'a': ll}), ([('a', 3, 'sprintf'), ('a', 5, 'GTr')], 2))

    def test_patch(self):
        c = ('#include "boot.h"\nstatic u32 w2c_boot_sprintf(w2c_boot*, u32, u32, u32);\n'
             'u32 w2c_boot_sprintf(w2c_boot* instance, u32 var_p0, u32 var_p1, u32 var_p2) {\n}\n'
             'u32 w2c_boot_vsprintf(w2c_boot* instance, u32 var_p0, u32 var_p1, u32 var_p2) {\n}\n'
             'void w2c_boot_dic(w2c_boot* instance) {\n  x();\n}\n')
        text, hits = nt.patch(c, {'dic', 'gone'})
        self.assertEqual(hits, ['dic'])
        self.assertIn('static u32 trace_inner_sprintf(w2c_boot* instance', text)
        self.assertIn('{\n  trace_hit("dic");\n  x();', text)

    @unittest.skipUnless(shutil.which('emcc') and shutil.which('node'), 'needs Emscripten and node')
    def test_musl_equals_newlib(self):
        cases = [c for f in GAME + [b'\x83\x5c%3s\x95\x5c%%', b'%d:%02d:%02d', b'%-5d|%5s|%-5s|%x|%u'] for c in nt.edge_cases(f)]
        with tempfile.TemporaryDirectory() as d:
            got = nt.both(cases + [b'%5d|'.hex() + ' i2a'], pathlib.Path(d))
        self.assertEqual([c for c, (a, b) in zip(cases, got) if a != b], [])
        self.assertEqual(got[-1], (b'   42|'.hex() + ':6',) * 2)


if __name__ == '__main__':
    unittest.main()
