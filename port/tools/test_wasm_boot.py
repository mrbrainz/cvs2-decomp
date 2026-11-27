#!/usr/bin/env python3
"""Tests for the wasm32 boot-slice tools (wasm_fix.py, wasm_link.py); synthetic inputs, no disc data."""
import os
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import wasm_fix
import wasm_link


class Fix(unittest.TestCase):
    def test_asm_function_becomes_extern(self):
        src = 'static asm void f(void);\nvoid g(void) { f(); }\nstatic asm void f(void) {\n    jr ra\n}\nint h;\n'
        out, bodies = wasm_fix.strip_asm(src)
        self.assertEqual(bodies, 1)
        self.assertEqual(out, 'extern void f(void);\nvoid g(void) { f(); }\nint h;\n')

    def test_function_declared_as_data(self):
        out = wasm_fix.fix_function_decls('extern u8 cb[];\nextern u8 tbl[];\n    extern s32 cb;\n', {'cb'})
        self.assertEqual(out, 'extern void cb();\nextern u8 tbl[];\n    extern void cb();\n')

    def test_stale_redeclaration_fix_stops(self):
        with self.assertRaises(SystemExit):
            wasm_fix.fix_redecl('key', 'int x;\n')


class Link(unittest.TestCase):
    def test_parse(self):
        log = ('wasm-ld: warning: function signature mismatch: f\n'
               '>>> defined as (i32, f32) -> void in a.o\n>>> defined as () -> i32 in lib.a(b.o)\n')
        self.assertEqual(wasm_link.parse_mismatches(log),
                         [('f', [((('i32', 'f32'), 'void'), 'a.o'), (((), 'i32'), 'lib.a(b.o)')])])

    def test_adapter_matches_arguments_by_register_file(self):
        decl, body = wasm_link.adapter('f', 'g', (('f32', 'i32', 'i32'), 'void'), (('i32', 'f32'), 'i32'))
        self.assertEqual(decl, 'void f(float, int, int);')
        self.assertEqual(body, 'int g(int a0, float a1) { f(a1, a0, 0); return 0; }')

    def test_adapter_drops_extra_arguments(self):
        _, body = wasm_link.adapter('f', 'g', ((), 'i32'), (('i32',), 'void'))
        self.assertEqual(body, 'void g(int a0) { f(); }')


if __name__ == '__main__':
    unittest.main()
