#!/usr/bin/env python3
"""R161: Gate Auto-Fixer classification and deterministic call-arity repair."""
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parent))
import match_gate_fix as G


class ArityTests(unittest.TestCase):
    ERR = ("### mwccps2.exe Compiler:\n#     113: sign_pit04_mv(arg0);\n#   Error:                   ^\n"
           "#   function call 'sign_pit04_mv(void *)' does not match\n#   'sign_pit04_mv(void *, int, int)'\n")

    def test_parse(self):
        self.assertEqual(G.parse_arity_error(self.ERR), ('sign_pit04_mv', 1, 3))
        self.assertEqual(G.parse_arity_error("function call 'f()' does not match\n#   'f(struct PLW *)'"), ('f', 0, 1))
        self.assertIsNone(G.parse_arity_error('#   type mismatch'))

    def test_pad_with_zero(self):
        src = 'void g(void *arg0) {\n    sign_pit04_mv(arg0);\n    x = sign_pit04_mv(arg0, 1, 2);\n}\n'
        self.assertEqual(G.rewrite_calls(src, 'sign_pit04_mv', 1, 3),
                         'void g(void *arg0) {\n    sign_pit04_mv(arg0, 0, 0);\n    x = sign_pit04_mv(arg0, 1, 2);\n}\n')

    def test_drop_extra_and_nested_commas(self):
        src = '    f(a(1, 2), 3, 4);\n'
        self.assertEqual(G.rewrite_calls(src, 'f', 3, 1), '    f(a(1, 2));\n')

    def test_zero_args_gain_one(self):
        self.assertEqual(G.rewrite_calls('    dm20_mes_move();\n', 'dm20_mes_move', 0, 1), '    dm20_mes_move( 0);\n')

    def test_definition_and_prototype_untouched(self):
        src = 'void f(void *a) {\n}\nvoid f(void *a);\n    f(a);\n'
        out = G.rewrite_calls(src, 'f', 1, 2)
        self.assertEqual(out, 'void f(void *a) {\n}\nvoid f(void *a);\n    f(a, 0);\n')
        self.assertIsNone(G.rewrite_calls('void f(void *a);\n', 'f', 1, 2))


class ScalarIndexTests(unittest.TestCase):
    NAMES = {'unk_025', 'unk_08F'}

    def test_rewrites_lvalues_and_rvalues(self):
        src = '    wk->unk_025[1] = 4;\n    x = var_t0->unk_025[0];\n    y = a->b->unk_08F[idx + 1] + 2;\n'
        self.assertEqual(G.rewrite_scalar_index(src, self.NAMES),
                         '    (*(&wk->unk_025 + (1))) = 4;\n    x = (*(&var_t0->unk_025 + (0)));\n'
                         '    y = (*(&a->b->unk_08F + (idx + 1))) + 2;\n')

    def test_other_members_untouched(self):
        self.assertIsNone(G.rewrite_scalar_index('    z = p->unk_4C8[3];\n', self.NAMES))

    def test_plw_scalars_come_from_plw_txt(self):
        names = G.plw_scalars()
        self.assertIn('unk_025', names)
        self.assertNotIn('unk_4C8', names)


class UninitTests(unittest.TestCase):
    def test_declares_missing_parameters(self):
        src = 'void f(PLW *wk) {\n    s32 uninit_a1;\n    g(uninit_a1);\n}\n'
        self.assertEqual(G.fix_uninit(src, 'f', 's32'), 'void f(PLW *wk, s32 arg1) {\n    g(arg1);\n}\n')
        self.assertIsNone(G.fix_uninit('void f(PLW *wk) {\n}\n', 'f', 's32'))


class VectorTests(unittest.TestCase):
    def test_four_float_copy(self):
        src = ('void f(void *d, void *s) {\n'
               '    M2C_FIELD(d, s64 *, 0x60) = (s64) M2C_FIELD(s, s64 *, 0);\n'
               '    M2C_FIELD(d, s64 *, 0x68) = (f32) (second half of s64);\n'
               '    M2C_FIELD(d, f32 *, 0x6C) = (f32) M2C_FIELD(s, s64 *, 8);\n}\n')
        asm = ''.join(f'lwc1 $f{3-i}, 0x{4*i:X}($v1)\n' for i in range(4))
        asm += ''.join(f'swc1 $f{3-i}, 0x{0x60+4*i:X}($s1)\n' for i in range(4))
        self.assertIn('struct r170_vec4 { f32 x, y, z, w; };', G.synthesize_vec3(src, asm))

    def test_two_s64_stores_with_matching_four_float_copy(self):
        src = ('void f(void *d, void *s) {\n'
               '    M2C_FIELD(d, s64 *, 0x60) = (s64) M2C_FIELD(s, s64 *, 0);\n'
               '    M2C_FIELD(d, s64 *, 0x68) = (s64) M2C_FIELD(s, s64 *, 8);\n}\n')
        asm = ''.join(f'lwc1 $f{3-i}, 0x{4*i:X}($v1)\n' for i in range(4))
        asm += ''.join(f'swc1 $f{3-i}, 0x{0x60+4*i:X}($s1)\n' for i in range(4))
        self.assertIn('struct r170_vec4', G.synthesize_vec3(src, asm))
        self.assertIsNone(G.synthesize_vec3(src, asm.replace('$f2, 0x64', '$f3, 0x64')))

    def test_three_float_copy_requires_matching_assembly(self):
        src = ('#include "common.h"\nvoid f(void *d, void *s) {\n'
               '    M2C_FIELD(d, f32 *, 0x48) = (f32) M2C_FIELD(s, f32 *, 0);\n'
               '    M2C_FIELD(d, f32 *, 0x4C) = (f32) (second half of s64);\n'
               '    M2C_FIELD(d, f32 *, 0x50) = (f32) M2C_FIELD(s, s64 *, 4);\n}\n')
        asm = ('lwc1 $f2, 0x0($v1)\nlwc1 $f1, 0x4($v1)\nlwc1 $f0, 0x8($v1)\n'
               'swc1 $f2, 0x48($s1)\nswc1 $f1, 0x4C($s1)\nswc1 $f0, 0x50($s1)\n')
        out = G.synthesize_vec3(src, asm)
        self.assertIn('struct r170_vec3', out)
        self.assertNotIn('second half of s64', out)
        self.assertIsNone(G.synthesize_vec3(src, asm.replace('$f1, 0x4C', '$f3, 0x4C')))
        self.assertIsNone(G.synthesize_vec3(src, asm.replace('0x50($s1)', '0x54($s1)')))


class ReturnCaptureTests(unittest.TestCase):
    def test_capture_and_declaration(self):
        src = 'void check(s32);\nvoid f(void) {\n    s32 uninit_v0;\n    check(1);\n    if (uninit_v0 == 0) {\n    }\n}\n'
        out = G.capture_uninit_v0(src)
        self.assertEqual(out, src.replace('void check', 's32 check').replace('uninit_v0', 'temp_v0').replace('    check(1);', '    temp_v0 = check(1);'))

    def test_missing_prototype_and_existing_temp(self):
        src = ('#include "common.h"\nvoid f(void) {\n    s32 uninit_v0;\n    s32 temp_v0;\n'
               '    check();\n    if (uninit_v0 == 0) {\n    }\n}\n')
        out = G.capture_uninit_v0(src)
        self.assertIn('s32 check();', out)
        self.assertIn('r170_v0 = check();', out)
        self.assertNotIn('uninit_v0', out)

    def test_rejects_ambiguous_uses_and_missing_prototype(self):
        src = 'void f(void) {\n    s32 uninit_v0;\n    check();\n    x = uninit_v0;\n}\n'
        self.assertIsNone(G.capture_uninit_v0(src))
        self.assertIsNone(G.capture_uninit_v0('void check();\n' + src.replace('}\n', '    y = uninit_v0;\n}\n')))


class ClassTests(unittest.TestCase):
    def cls(self, text, remaining=('tu/fn',), exists=True):
        with mock.patch.object(Path, 'is_file', return_value=exists), mock.patch.object(Path, 'read_text', return_value=text):
            return G.static_class('tu/fn', {'best': '/x/fn.c'}, set(remaining))[0]

    def test_classes(self):
        self.assertEqual(self.cls('', remaining=()), 'stale')
        self.assertEqual(self.cls('', exists=False), 'no-draft')
        self.assertEqual(self.cls('/* m2c error */\nint other;\n'), 'no-draft')
        self.assertEqual(self.cls('void fn(void *a) {\n x = (second half of s64);\n}\n'), 's64')
        self.assertEqual(self.cls('void fn(void *a) {\n s32 saved_reg_s1;\n y = saved_reg_s1;\n}\n'), 'stack')
        self.assertEqual(self.cls('void fn(void *a) {\n g(a);\n}\n'), 'compile')


class OrphanDefaultTests(unittest.TestCase):
    def test_empty_else_label_removed(self):
        src = '    if (x) {\n        switch (x) {\n        }\n    } else {\n    default:\n    }\n'
        self.assertEqual(G.drop_empty_else_default(src), src.replace('    default:\n', ''))

    def test_nested_switches_are_not_rewritten(self):
        src = 'switch (x) { switch (y) { }\n        }\n    } else {\n    default:\n    }\n'
        self.assertIsNone(G.drop_empty_else_default(src))

    def test_nonempty_default_preserved(self):
        src = '    default:\n        return 0;\n    }\n'
        self.assertIsNone(G.drop_empty_else_default(src))


class BlockedTests(unittest.TestCase):
    def test_done_unscored_remains_repairable(self):
        import match_db
        with tempfile.TemporaryDirectory() as tmp:
            store = Path(tmp)
            match_db.ladder_save(store, {
                'tu/unscored': {'done': True, 'best_score': None},
                'tu/scored': {'done': True, 'best_score': 3},
                'tu/integrated': {'done': True, 'gate': 'integrated'},
            })
            self.assertEqual(set(G.blocked(store)), {'tu/unscored'})


class SaveRecordTests(unittest.TestCase):
    def test_save_record_clears_downstream_tiers(self):
        import match_db
        with tempfile.TemporaryDirectory() as tmp:
            store = Path(tmp)
            rec = {
                'target': 'tu/f',
                'best': '/old.c',
                'best_score': 10,
                'gate': 'wait',
                'done': True,
                'tiers': {'t0': {'score': 10}, 't1': {'score': 8}, 't2': {'skipped': 'no draft'}, 't4': {'calls': 1}}
            }
            match_db.ladder_save(store, {'tu/f': rec})
            G._save_record('tu/f', Path('/new.c'), 5, store=store)
            loaded = match_db.ladder_load(store, {'tu/f'})['tu/f']
            self.assertEqual(loaded['best'], '/new.c')
            self.assertEqual(loaded['best_score'], 5)
            self.assertIsNone(loaded.get('gate'))
            self.assertFalse(loaded['done'])
            self.assertIn('t0', loaded['tiers'])
            for t in ('t1', 't2', 't3', 't4', 't5'):
                self.assertNotIn(t, loaded['tiers'])


if __name__ == '__main__':
    unittest.main()
