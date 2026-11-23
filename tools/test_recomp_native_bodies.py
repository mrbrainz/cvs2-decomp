#!/usr/bin/env python3
"""Tests for tools/recomp_native_bodies.py (synthetic disassembly and C; no ELF or compiler needed)."""
import pathlib
import sys
import unittest

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import recomp_native_bodies as rnb


def ins(*lines):
    return [tuple((l.split(None, 1) + [''])[:2]) for l in lines]


class ParseTest(unittest.TestCase):
    def test_objdump_lines(self):
        text = ('  2740f0:\t8c820010 \tlw\tv0,16(a0)\n'
                '  2740f4:\t03e00008 \tjr\tra\n'
                '  2740f8:\t00000000 \tnop\n')
        self.assertEqual(rnb.parse_objdump(text), [('lw', 'v0,16(a0)'), ('jr', 'ra'), ('nop', '')])


class ClassifyTest(unittest.TestCase):
    def test_arg_pointer_leaf_is_ok(self):
        body = ins('lh v0,0x10(a0)', 'addiu v1,a0,8', 'sh a1,4(v1)', 'jr ra', 'nop')
        self.assertEqual(rnb.classify(body, ('a0',)), 'ok')

    def test_rejections(self):
        self.assertEqual(rnb.classify(ins('jal 0x123', 'nop')), 'call')
        self.assertEqual(rnb.classify(ins('break 0x7')), 'call')
        self.assertEqual(rnb.classify(ins('jr v0', 'nop')), 'jumptable')
        self.assertEqual(rnb.classify(ins('add.s $f0,$f12,$f13', 'jr ra')), 'fpu-vu')
        self.assertEqual(rnb.classify(ins('lwc1 $f0,0(a0)', 'jr ra')), 'fpu-vu')
        self.assertEqual(rnb.classify(ins('lw v0,-0x7000(gp)', 'jr ra')), 'gp')

    def test_loaded_or_global_base_is_rejected(self):
        self.assertEqual(rnb.classify(ins('lw v0,0x24(a0)', 'lw v0,0(v0)', 'jr ra'), ('a0',)), 'mem-not-arg')
        self.assertEqual(rnb.classify(ins('lui v0,0x48', 'lw v0,0x1780(v0)', 'jr ra'), ('a0',)), 'mem-not-arg')

    def test_int_argument_is_not_a_base(self):
        self.assertEqual(rnb.classify(ins('lw v0,0(a1)', 'jr ra'), ('a0',)), 'mem-not-arg')
        self.assertEqual(rnb.classify(ins('sh a1,4(a0)', 'jr ra'), ('a0',)), 'ok')

    def test_pointer_escape_is_rejected(self):
        self.assertEqual(rnb.classify(ins('sw a0,0x20(a1)', 'jr ra'), ('a0', 'a1')), 'stores-ptr')
        self.assertEqual(rnb.classify(ins('move v0,a0', 'jr ra'), ('a0',)), 'returns-ptr')

    def test_redefined_argument_register_is_rejected(self):
        body = ins('lw a0,0(a0)', 'lh v0,4(a0)', 'jr ra')
        self.assertEqual(rnb.classify(body, ('a0',)), 'mem-not-arg')


class WritesV0Test(unittest.TestCase):
    def test_v0_definition(self):
        self.assertTrue(rnb.writes_v0(ins('lh v0,0x10(a0)', 'jr ra')))
        self.assertTrue(rnb.writes_v0(ins('addiu v0,zero,1', 'jr ra')))
        # pl_at_mv_x: C says s32, the body only stores and never defines v0
        self.assertFalse(rnb.writes_v0(ins('lb a1,177(a0)', 'beqz a1,298f78', 'sb zero,177(a0)', 'jr ra')))
        self.assertFalse(rnb.writes_v0(ins('sw v0,0(a0)', 'bnez v0,1234', 'jr ra')))


SRC = '''#include "common.h"
#include "plw.h"
s32 pl_walk_ck();
static s32 helper(PLW *wk, s16 n) {
    wk->x = n;
    return 1;
}

void no_args(void) {
}
'''


class ExtractTest(unittest.TestCase):
    def test_static_definition(self):
        ret, params, body = rnb.extract(SRC, 'helper')
        self.assertEqual(ret, 's32')
        self.assertEqual(params, [('PLW *', 'wk'), ('s16', 'n')])
        self.assertTrue(body.startswith('s32 helper(PLW *wk, s16 n) {') and body.endswith('\n}'))

    def test_void_params_and_missing(self):
        self.assertEqual(rnb.extract(SRC, 'no_args')[:2], ('void', []))
        self.assertIsNone(rnb.extract(SRC, 'pl_walk_ck'))

    def test_wrapper_maps_pointers_to_guest_ram(self):
        ret, params, body = rnb.extract(SRC, 'helper')
        c = rnb.wrapper_source('helper', ret, params, ['#include "plw.h"\n'], body)
        self.assertIn('s32 cvs2n_helper(PLW *wk, s16 n)', c)
        self.assertIn('(PLW *)(ram + (a[0] & 0x1FFFFFFu))', c)
        self.assertIn('(s16)(s32)a[1]', c)
        self.assertIn('return (unsigned long long)(long long)cvs2n_helper(', c)


class GuestHeaderTest(unittest.TestCase):
    def test_pointer_members_become_u32(self):
        text = ('typedef struct PLW {\n'
                '    /* 0x000 */ s16 x;\n'
                '    /* 0x004 */ struct PLW *target;\n'
                '    /* 0x008 */ u8 *tbl[2];\n'
                '    /* 0x010 */ void (*cb)(struct PLW *);\n'
                '} PLW;\n')
        out = rnb.guest_plw(text)
        self.assertIn('/* 0x004 */ u32 target;', out)
        self.assertIn('/* 0x008 */ u32 tbl[2];', out)
        self.assertIn('/* 0x010 */ u32 cb;', out)
        self.assertIn('/* 0x000 */ s16 x;', out)


class TableTest(unittest.TestCase):
    def test_table_lists_bound_bodies_only(self):
        rows = [dict(status='bound', address='0x2740F0', name='blocking_ck', returns='void', params=['PLW *'], ptrmask=1),
                dict(status='call', address='0x100000', name='x')]
        t = rnb.table_source(rows)
        self.assertIn('{0x2740F0u, "blocking_ck", 0, 1, 1u, cvs2w_blocking_ck}', t)
        self.assertIn('kNativeCount = 1', t)
        self.assertIn('kNativeCount = 0', rnb.table_source([]))


if __name__ == '__main__':
    unittest.main()
