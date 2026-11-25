"""Offline regression coverage for automatch source transforms and compiler feedback."""
import argparse
import io
import os
import runpy
import sys
from types import SimpleNamespace
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch
import automatch as am


class ContextRepair(unittest.TestCase):
    """D16: m2c rejects a whole context on one statement; drop only that statement and retry."""
    ctx = 'typedef struct S {\n    int a;\n    int b;\n} S;\nextern Local tbl[];\nextern S s;\n'

    def test_drops_single_line_statement(self):
        self.assertEqual(am.drop_context_statement(self.ctx, 5),
                         'typedef struct S {\n    int a;\n    int b;\n} S;\nextern S s;\n')

    def test_drops_whole_block_for_inner_line(self):
        self.assertEqual(am.drop_context_statement(self.ctx, 2), 'extern Local tbl[];\nextern S s;\n')

    def test_line_outside_text(self):
        self.assertIsNone(am.drop_context_statement(self.ctx, 99))

    def test_m2c_run_retries_after_dropping(self):
        with tempfile.TemporaryDirectory() as d, patch.object(am, 'WORK', d):
            Path(d, 'ctx.h').write_text(self.ctx)
            bad = 'Decompilation failure:\n\nSyntax error when parsing C context.\nbefore: tbl at line 5, column 14\n'
            with patch.object(am, '_m2c_run_once', side_effect=[bad, 'void f(void) {}\n']) as run:
                self.assertEqual(am._m2c_run('x.s', 'mipsel-gcc-c'), 'void f(void) {}\n')
            self.assertEqual(run.call_count, 2)
            self.assertNotIn('Local', Path(d, 'ctx.h').read_text())


class SelfPrototype(unittest.TestCase):
    slot = 'INCLUDE_ASM("asm/nonmatchings/tu", target);\n'

    def test_declares_target_above_earlier_call(self):
        source = '#include "a.h"\nvoid user(PLW *wk) {\n    target(wk);\n}\n' + self.slot
        out = am.add_self_prototype(source, 'target', 'void target(PLW *wk) {')
        self.assertEqual(out, '#include "a.h"\nvoid target(PLW *wk);\nvoid user(PLW *wk) {\n    target(wk);\n}\n' + self.slot)

    def test_unchanged_when_declared_or_not_called_earlier(self):
        declared = '#include "a.h"\nvoid target(PLW *wk);\nvoid user(PLW *wk) {\n    target(wk);\n}\n' + self.slot
        self.assertEqual(am.add_self_prototype(declared, 'target', 'void target(PLW *wk) {'), declared)
        uncalled = '#include "a.h"\n' + self.slot
        self.assertEqual(am.add_self_prototype(uncalled, 'target', 'void target(PLW *wk) {'), uncalled)


class SdivElse(unittest.TestCase):
    def test_branchy_halve_becomes_division(self):
        import automatch_variants as v
        code = ('void f(PLW *wk) {\n    s16 t;\n    s32 x;\n\n    t = wk->a;\n'
                '    if (t < 0) {\n        x = (s32) (t + 1) >> 1;\n    } else {\n        x = t >> 1;\n    }\n}\n')
        self.assertIn('    x = t / 2;\n', v.sdiv_pow2(code))
        self.assertIsNone(v.sdiv_pow2(code.replace('t + 1', 't + 2')))


class PrototypeHoisting(unittest.TestCase):
    def test_exact_narrow_static_and_local_typedef(self):
        source = ('typedef unsigned char Byte;\n'
                  'INCLUDE_ASM("asm/nonmatchings/tu", target);\n'
                  'static void callee(Byte value);\n')
        expected = ('typedef unsigned char Byte;\nstatic void callee(Byte value);\n'
                    'INCLUDE_ASM("asm/nonmatchings/tu", target);\n')
        self.assertEqual(am.hoist_callee_prototypes(source, 'target',
                         'void target(void) { callee(1); }'), expected)

    def test_only_file_scope_callees_and_no_conditional_crossing(self):
        source = ('INCLUDE_ASM("asm/nonmatchings/tu", target);\n'
                  'void unrelated(int x);\n'
                  'void wrapper(void) {\nvoid callee(int x);\n}\n'
                  '#ifdef OPTION\nvoid callee(int x);\n#endif\n')
        self.assertEqual(am.hoist_callee_prototypes(source, 'target',
                         'void target(void) { callee(1); }'), source)

    def test_apply_uses_exact_prototype_instead_of_unprototyped_guess(self):
        source = ('#include "common.h"\n#include "plw.h"\n'
                  'INCLUDE_ASM("asm/nonmatchings/tu", target);\n'
                  'void callee(void *wk, s8 value);\n')
        with tempfile.TemporaryDirectory() as d:
            Path(d, 'target.c').write_text('void target(void *wk) { callee(wk, 1); }\n')
            with patch.object(am, 'OUT', d):
                result = am._apply_one(source, 'tu', 'target')
        self.assertEqual(result.count('void callee(void *wk, s8 value);'), 1)
        self.assertLess(result.index('void callee('), result.index('void target('))
        self.assertNotIn('void callee();', result)

    def apply(self, source, draft):
        with tempfile.TemporaryDirectory() as d:
            Path(d, 'target.c').write_text(draft)
            with patch.object(am, 'OUT', d):
                return am._apply_one(source, 'tu', 'target')

    def test_union_view_removes_every_copy_of_the_clashing_extern(self):
        # D16: esel.c declared `extern s8 CS_Train_Work[];` twice; only the first copy was removed and the
        # second became `extern s8 CS_Train_Work.v_s8[];`, a compile error for every draft in the TU
        source = ('#include "common.h"\n#include "plw.h"\nextern s8 CS_Train_Work[];\n'
                  'void a(void) { CS_Train_Work[1] = 0; }\nextern s8 CS_Train_Work[];\n'
                  'void b(void) { CS_Train_Work[2] = 0; }\nINCLUDE_ASM("asm/nonmatchings/tu", target);\n')
        result = self.apply(source, 'extern u8 CS_Train_Work[];\nvoid target(void) { CS_Train_Work[3] = 1; }\n')
        self.assertNotIn('CS_Train_Work.v_s8[]', result)
        self.assertNotIn('extern s8 CS_Train_Work[];', result)
        self.assertIn('} CS_Train_Work;', result)
        self.assertIn('CS_Train_Work.v_s8[2] = 0;', result)
        self.assertIn('CS_Train_Work.v_u8[3] = 1;', result)

    def test_knr_definition_preserves_existing_caller_declaration(self):
        source = ('#include "common.h"\n#include "plw.h"\ns32 target();\n'
                  'void caller(void) { target(); }\n'
                  'INCLUDE_ASM("asm/nonmatchings/tu", target);\n')
        draft = 's32 target(arg)\nvoid *arg;\n{\n    return arg != 0;\n}\n'
        result = self.apply(source, draft)
        self.assertIn('s32 target();\nvoid caller(void) { target(); }', result)
        self.assertIn(draft.strip(), result)

    def test_knr_definition_keeps_later_word_prototype(self):
        source = ('#include "common.h"\n#include "plw.h"\n'
                  'INCLUDE_ASM("asm/nonmatchings/tu", target);\n'
                  's32 target(s32, s32);\n')
        draft = 's32 target(a, b)\nu16 a;\ns32 b;\n{\n    return a + b;\n}\n'
        result = self.apply(source, draft)
        self.assertIn('s32 target(s32, s32);', result)
        self.assertIn(draft.strip(), result)

    def test_apply_casts_word_callers_to_draft_pointer_parameter(self):
        # R63 (s96 pl02/com_spin_k): TU said s32 target(s32); the matched draft takes PLW *.
        source = ('#include "common.h"\n#include "plw.h"\ns32 target(s32);\n'
                  's32 caller(s32 arg0) {\n    if ((other(arg0) == 0) && (target(arg0) == 0)) {\n'
                  '        target(arg0 + 4);\n    }\n    return target(arg0);\n}\n'
                  'INCLUDE_ASM("asm/nonmatchings/tu", target);\n')
        result = self.apply(source, 's32 target(PLW *arg0) {\n    return arg0 != 0;\n}\n')
        self.assertIn('s32 target(PLW *arg0);\n', result)
        self.assertIn('(other(arg0) == 0) && (target((PLW *) arg0) == 0)', result)
        self.assertIn('target((PLW *)(arg0 + 4));', result)
        self.assertIn('return target((PLW *) arg0);', result)
        self.assertIn('s32 target(PLW *arg0) {\n    return arg0 != 0;', result)  # draft untouched

    def test_apply_restores_dropped_chain_arg(self):
        # R75 (s97 pl02/com_houyoku, pl0a/cmd_psyco): m2c called target() with no args.
        chain = ('#include "common.h"\n#include "plw.h"\ns32 target();\n'
                 's32 caller(s32 arg0) {\n    if ((target() == 0) && (other(arg0) == 0)) {\n'
                 '        return 1;\n    }\n    return 0;\n}\n'
                 'INCLUDE_ASM("asm/nonmatchings/tu", target);\n')
        result = self.apply(chain, 's32 target(PLW *arg0) {\n    return arg0 != 0;\n}\n')
        self.assertIn('if ((target((PLW *) arg0) == 0) && (other(arg0) == 0))', result)
        result = self.apply(chain, 's32 target(s32 arg0) {\n    return arg0;\n}\n')
        self.assertIn('if ((target(arg0) == 0) && (other(arg0) == 0))', result)

    def test_apply_leaves_lone_zero_arg_call(self):
        # No sibling passes arg0 on the line: not the m2c chain shape, leave it.
        source = ('#include "common.h"\n#include "plw.h"\ns32 target();\n'
                  'void caller(s32 arg0) {\n    if (target() == 0) {\n        other();\n    }\n}\n'
                  'INCLUDE_ASM("asm/nonmatchings/tu", target);\n')
        result = self.apply(source, 's32 target(PLW *arg0) {\n    return 0;\n}\n')
        self.assertIn('if (target() == 0)', result)

    def test_apply_casts_only_word_pointer_pairs(self):
        source = ('#include "common.h"\n#include "plw.h"\nvoid target(s32, s32, s16);\n'
                  'void caller(s32 a, PLW *b) {\n    target(a, a, a);\n}\n'
                  'INCLUDE_ASM("asm/nonmatchings/tu", target);\n')
        result = self.apply(source, 'void target(s32 a, void *b, s8 c) {\n}\n')
        self.assertIn('    target(a, (void *) a, a);\n', result)  # s16 -> s8 is narrow: no cast

    def test_apply_casts_draft_callee_args_to_tu_prototype(self):
        # R63 (s96 pl01/cmd_zenten_ck): the TU's callee prototype wins over the draft's.
        source = ('#include "common.h"\n#include "plw.h"\nextern s32 punch(PLW *, s32 *);\n'
                  'INCLUDE_ASM("asm/nonmatchings/tu", target);\n')
        result = self.apply(source, 'extern void punch(PLW *pl, s32 arg1);\n'
                            'void target(PLW *pl, s32 v) {\n    punch(pl, v);\n}\n')
        self.assertIn('    punch(pl, (s32 *) v);\n', result)
        self.assertNotIn('void punch(PLW *pl, s32 arg1);', result)

    def test_split_args_and_param_type(self):
        self.assertEqual(am.split_args('f(a, b), c[1, 2], d'), ['f(a, b)', ' c[1, 2]', ' d'])
        self.assertEqual([am.param_type(p) for p in ('PLW *arg0', 's32', 'unsigned int x', 'void *')],
                         ['PLW *', 's32', 'unsigned int', 'void *'])

    def test_apply_keeps_whole_struct_blocks(self):
        source = ('#include "common.h"\n#include "plw.h"\n'
                  'struct Old { int a; };\n'
                  'INCLUDE_ASM("asm/nonmatchings/tu", target);\n')
        draft = ('struct S {\n    char unk_000[256];\n};\n'
                 'struct Old {\n    int a;\n};\n'
                 'extern struct S *gS;\n'
                 'void target(void) { gS->unk_000[6] = 1; }\n')
        with tempfile.TemporaryDirectory() as d:
            Path(d, 'target.c').write_text(draft)
            with patch.object(am, 'OUT', d):
                result = am._apply_one(source, 'tu', 'target')
        self.assertIn('struct S {\n    char unk_000[256];\n};', result)
        self.assertEqual(result.count('struct Old {'), 1)  # TU's own; the draft's copy is dropped
        self.assertEqual(result.count('struct Old { int a; };'), 1)
        self.assertLess(result.index('struct S {'), result.index('extern struct S *gS;'))

    def test_comments_callbacks_multiple_declarations_and_idempotence(self):
        source = ('/* unmatched brace { */\n'
                  'INCLUDE_ASM("asm/nonmatchings/tu", target);\n'
                  'extern void first(void (*callback)(int));\n'
                  'void second(unsigned char x);\n')
        body = 'void target(void) { first(0); second(1); }'
        result = am.hoist_callee_prototypes(source, 'target', body)
        self.assertLess(result.index('extern void first'), result.index('INCLUDE_ASM'))
        self.assertLess(result.index('void second'), result.index('INCLUDE_ASM'))
        self.assertEqual(am.hoist_callee_prototypes(result, 'target', body), result)

    def test_r192_hoists_static_function_referenced_as_value(self):
        # key/kb_input_init passes tk_eff_mv_window as a pointer; its static TU prototype sits
        # after the slot, and the draft's own prototype is dropped, so it must move up.
        source = ('INCLUDE_ASM("asm/nonmatchings/key", target);\n'
                  'void other(void) {}\n'
                  'static void cb();\n'
                  'static void cb(void *arg0) {}\n')
        body = 'void target(void) { set(1, 7, (s32 *) cb); }'
        result = am.hoist_callee_prototypes(source, 'target', body)
        self.assertLess(result.index('static void cb();'), result.index('INCLUDE_ASM'))
        self.assertEqual(result.count('static void cb();'), 1)
        self.assertIn('static void cb(void *arg0) {}', result)

    def test_unaffected_source_is_identical(self):
        source = ('void callee(signed char x);\n'
                  'INCLUDE_ASM("asm/nonmatchings/tu", target);\n'
                  'void unrelated(int x);\n')
        self.assertEqual(am.hoist_callee_prototypes(source, 'target',
                         'void target(void) { callee(1); }'), source)

    def test_hoist_callee_prototypes_unprototyped_on_intermediate_zero_arg_call(self):
        # When an intermediate function has a 0-arg call callee(), moving a parameterized
        # prototype ret callee(params) above the 0-arg call would cause a compiler error.
        # It should be rewritten to unprototyped ret callee(); and the original kept.
        source = ('INCLUDE_ASM("asm/nonmatchings/tu", target);\n'
                  'void middle(void) { callee(); }\n'
                  'void callee(void *wk);\n')
        expected = ('void callee();\n'
                    'INCLUDE_ASM("asm/nonmatchings/tu", target);\n'
                    'void middle(void) { callee(); }\n'
                    'void callee(void *wk);\n')
        result = am.hoist_callee_prototypes(source, 'target',
                                            'void target(void *wk) { callee(wk); }')
        self.assertEqual(result, expected)

    def test_hoist_callee_prototypes_skips_narrow_float_with_intermediate_zero_arg_call(self):
        # Narrow or float return types conflict if unprototyped: skip moving rather than rewrite
        source = ('INCLUDE_ASM("asm/nonmatchings/tu", target);\n'
                  'void middle(void) { callee(); }\n'
                  's8 callee(s8 x);\n')
        result = am.hoist_callee_prototypes(source, 'target',
                                            'void target(void) { callee(1); }')
        self.assertEqual(result, source)


class GuardSwitch(unittest.TestCase):
    def test_bitmask_guard_preserves_signature_tail_and_following_function(self):
        code = ('void set(void *wk, s32 type) {\n'
                '    if (type & 0xFF) {\n        return;\n    }\n'
                '    use(wk, 7);\n}\nvoid other(void) {\n    use(0, 1);\n}\n')
        result = am.guard_switch(code)
        self.assertIn('void set(void *wk, s32 type)', result)
        self.assertIn('switch (type & 0xFF)', result)
        self.assertIn('case 0:\n        use(wk, 7);\n        break;', result)
        self.assertTrue(result.endswith('void other(void) {\n    use(0, 1);\n}\n'))
        self.assertIsNone(am.guard_switch(result))

    def test_other_guard_types_are_not_transformed(self):
        for expr in ('wk', 'type == 0', 'check(type)', '(type & 255) != 0'):
            code = ('void set(void *wk, s32 type) {\n    if (' + expr +
                    ') {\n        return;\n    }\n    use(wk);\n}\n')
            self.assertIsNone(am.guard_switch(code))

    def test_nested_tail_is_retained(self):
        code = ('void set(s32 type) {\n    if (type & 255) {\n'
                '        return;\n    }\n    if (check()) {\n'
                '        use();\n        return;\n    }\n}\n')
        result = am.guard_switch(code)
        self.assertIn('        if (check()) {\n            use();\n'
                      '            return;\n        }', result)



class CommandSharedReturn(unittest.TestCase):
    def test_command_success_and_failure_share_outer_return(self):
        # R72: pl00 fire_hadou/syoryu and pl0a warp_CL match this existing rule.
        for guard in ('', '        if (buttons() != 1) {\n            return 0;\n        }\n'):
            with self.subTest(early_button_guard=bool(guard)):
                code = ('s32 command(s32 wk) {\n    if (input(wk) == 1) {\n' + guard +
                        '        if (allowed(wk) == 1) {\n            set(wk);\n'
                        '            return 1;\n        }\n        return 0;\n'
                        '    }\n    return 0;\n}\n')
                expected = code.replace('        return 0;\n    }\n    return 0;',
                                        '    }\n    return 0;')
                result = am.drop_dup_ret(code)
                self.assertEqual(result, expected)
                self.assertIsNone(am.drop_dup_ret(result))

    def test_different_failure_value_and_intervening_statement_stay(self):
        for tail in ('    return -1;', '    cleanup();\n    return 0;'):
            code = ('s32 command(s32 wk) {\n    if (input(wk)) {\n'
                    '        return 0;\n    }\n' + tail + '\n}\n')
            self.assertIsNone(am.drop_dup_ret(code))


class PrototypeCollection(unittest.TestCase):
    def test_source_precedence_local_typedef_filter_and_shared_types(self):
        files = {
            'src/a.c': ('typedef struct { int x; } Local;\n'
                        'void local_only(Local *x);\nvoid shared(Shared x);\n'
                        's32 duplicate(s8 x);\nextern s32 values[2];\n'),
            'src/z.c': 'void duplicate(void *x);\nextern s8 flag;\n',
            'include/common.h': 'typedef unsigned char Shared;\n',
        }
        def listing(path):
            return {'src': ['z.c', 'ignored.txt', 'a.c'],
                    'include': ['common.h', 'ignored.inc']}[path]
        with patch.object(am.os, 'listdir', side_effect=listing), \
                patch.object(am, 'open', side_effect=lambda p: io.StringIO(files[p]), create=True):
            self.assertEqual(am.prototypes(), {
                'shared': 'void shared(Shared x);',
                'duplicate': 's32 duplicate(s8 x);',
                'values': 'extern s32 values[2];', 'flag': 'extern s8 flag;',
            })

    def test_r208_ee_register_names(self):
        text = ('  addiu      $a0, $sp, 0x70\n  paddub     $t0, $s1, $zero\n  move       $t3, $t7\n'
                '  sw         $t4, 0x0($v0)\n  jal        f\n')
        out = am.ee_register_names(text)
        self.assertIn('paddub     $a4, $s1, $zero', out)   # o32 $t0 is the 5th EE argument register
        self.assertIn('move       $a7, $t3', out)          # $t7 ($15) is mipsee's t3
        self.assertIn('sw         $t0, 0x0($v0)', out)     # $t4 ($12) is mipsee's t0
        self.assertIn('addiu      $a0, $sp, 0x70', out)

    def test_r207_div_zero_check_pragma(self):
        code = 'void f(s32 a, s32 b) {\n    s32 x;\n\n    if (b == 0) {\n        M2C_BREAK(0);\n    }\n    x = a / b;\n}\n'
        out = am.div_zero_check(code, '  break      0, 7\n')
        self.assertNotIn('M2C_BREAK', out)
        self.assertIn('void f(s32 a, s32 b) {\n#pragma divbyzerocheck on\n', out)
        self.assertTrue(out.rstrip().endswith('}\n#pragma divbyzerocheck off'))
        self.assertEqual(am.div_zero_check(code, 'no trap'), code)  # only for the trap the asm really has

    def test_r207_jtbl_left_in_argument_becomes_uninit(self):
        code = '#include "common.h"\nvoid f(void) {\n    restore((s32) &jtbl_anon_110, &Sys->unk_000[6], Sys);\n}\n'
        out = am.fixup(code, '')
        self.assertIn('    s32 uninit_jtbl;\n', out)
        self.assertIn('restore(uninit_jtbl, &Sys->unk_000[6], Sys);', out)

    def test_r206_split_f64_pairs(self):
        p = '    /* ABD40 001ABCC0 080081C4 */  '
        lines = [p + 'lwc1       $f1, 0x8($a0)', p + 'lwc1       $f0, 0xC($a0)',   # pair: split
                 p + 'swc1       $f1, 0x68($s0)', p + 'swc1       $f0, 0x6C($s0)',  # pair: split
                 p + 'lwc1       $f2, 0x0($v1)', p + 'lwc1       $f1, 0x4($v1)',   # f2/f1 not a pair
                 p + 'swc1       $f2, 0x30($s0)', p + 'swc1       $f3, 0x34($v0)']  # other base
        out = am.split_f64_pairs(lines)
        self.assertEqual(out[1].strip(), '/* ABD40 001ABCC0 080081C4 */  nop')
        self.assertEqual(out[4].strip(), '/* ABD40 001ABCC0 080081C4 */  nop')
        self.assertEqual(len(out), len(lines) + 2)
        self.assertEqual([l for l in out if 'nop' not in l], lines)

    def test_r203_static_asm_and_tu_local_struct_tags(self):
        # src/cs_2DACE0.c `static asm void f(void);` and st00.c `struct stage_v3 {` broke every m2c context
        files = {
            'src/a.c': ('static asm void pause072(void);\nstruct stage_v3 { f32 x, y, z; };\n'
                        'extern struct { struct stage_v3 a, b; } pull_tbl[];\nvoid uses(struct hdr_tag *p);\n'),
            'include/common.h': 'struct hdr_tag { int x; };\n',
        }
        def listing(path):
            return {'src': ['a.c'], 'include': ['common.h']}[path]
        with patch.object(am.os, 'listdir', side_effect=listing), \
                patch.object(am, 'open', side_effect=lambda p: io.StringIO(files[p]), create=True):
            got = am.prototypes()
        self.assertEqual(got['pause072'], 'static void pause072(void);')
        self.assertNotIn('pull_tbl', got)
        self.assertEqual(got['uses'], 'void uses(struct hdr_tag *p);')
        self.assertEqual(am.strip_asm('asm void f(void);'), 'void f(void);')


class DraftFixup(unittest.TestCase):
    def test_unknown_types_null_and_byte_pointer_arithmetic(self):
        code = ('? target(void *arg0) {\n'
                '    void *temp_v0;\n    temp_v0 = (void *)arg0 + 4;\n'
                '    return (?) NULL;\n}\n')
        self.assertEqual(am.fixup(code), am.HDR +
                         's32 target(void *arg0) {\n    void *temp_v0;\n'
                         '    temp_v0 = (u8 *)arg0 + 4;\n    return (s32) 0;\n}\n')

    def test_unset_registers_get_typed_deduplicated_locals(self):
        code = ('s32 target(void) {\n'
                '    use(M2C_ERROR(/* Read from unset register $f2 */));\n'
                '    use(M2C_ERROR(/* Read from unset register $v0 */));\n'
                '    return M2C_ERROR(/* Read from unset register $v0 */);\n}\n')
        self.assertEqual(am.fixup(code), am.HDR +
                         's32 target(void) {\n    f32 uninit_f2;\n    s32 uninit_v0;\n'
                         '    use(uninit_f2);\n    use(uninit_v0);\n'
                         '    return uninit_v0;\n}\n')

    def test_unsupported_decompilation_is_rejected(self):
        for code in ('Decompilation failure', 'M2C_ERROR("unsupported")',
                     'void target(void) { M2C_UNHANDLED(); }',
                     'void target(void) { return jtbl_unresolved; }'):
            with self.subTest(code=code):
                self.assertIsNone(am.fixup(code))

    def test_global_field_view_respects_gp_addressing(self):
        code = ('extern M2C_UNK table;\ns32 target(void) {\n'
                '    return M2C_FIELD(&table, s16 *, 2);\n}\n')
        for asm, size in (('', ''), ('lw $v0, %gp_rel(table)($gp)', '4')):
            with self.subTest(gp=bool(asm)):
                self.assertEqual(am.fixup(code, asm), am.HDR +
                                 f'extern s16 table[{size}];\ns32 target(void) {{\n'
                                 '    return table[1];\n}\n')

    def test_spilled_jump_table_argument_is_removed_but_field_macro_is_kept(self):
        code = ('void helper(void *table);\nvoid target(void) {\n'
                '    helper(&jtbl_switch);\n}\n')
        self.assertEqual(am.fixup(code), am.HDR +
                         'void helper();\nvoid target(void) {\n    helper();\n}\n')
        code = 's32 target(void *p) {\n    return M2C_FIELD(p, s32 *, 4);\n}\n'
        self.assertEqual(am.fixup(code), am.HDR + am.M2C_INC + code)

    def test_signed_extension_casts_keep_width(self):
        for shift, typ in (('30', 's16'), ('38', 's8'), ('20', 's32')):
            with self.subTest(typ=typ):
                code = ('s32 target(s32 x) {\n    return '
                        f'((s64) ((s64) x << 0x{shift}) >> 0x{shift});\n}}\n')
                self.assertEqual(am.fixup(code), am.HDR +
                                 f's32 target(s32 x) {{\n    return ({typ}) x;\n}}\n')


class CompilerCastRepair(unittest.TestCase):
    @staticmethod
    def diagnostic(line, message):
        return f'### mwccps2.exe Compiler:\n# {line:5d}: source\n#   Error: ^\n#   {message}\n'

    def test_assignment_and_return_cast_only_reported_line(self):
        code = ('void *target(void) {\n    void *p;\n    p = fetch();\n'
                '    return fetch();\n}\n')
        for line, old, new in ((3, 'p = fetch();', 'p = (void *) (fetch());'),
                               (4, 'return fetch();', 'return (void *) (fetch());')):
            with self.subTest(line=line):
                diag = self.diagnostic(line, "illegal implicit conversion from 'int' to 'void *'")
                self.assertEqual(am.cast_repair(code, diag), code.replace(old, new))

    def test_unrelated_void_out_of_range_and_already_cast_are_rejected(self):
        code = 's32 target(void) {\n    return (s32) (value);\n}\n'
        for line, message in ((2, 'syntax error'),
                              (2, "illegal implicit conversion from 'void' to 'int'"),
                              (99, "illegal implicit conversion from 'void *' to 'int'"),
                              (2, "illegal implicit conversion from 'void *' to 'int'")):
            with self.subTest(line=line, message=message):
                self.assertIsNone(am.cast_repair(code, self.diagnostic(line, message)))
        self.assertIsNone(am.cast_repair(code, ''))

    def test_first_error_controls_repair(self):
        code = 'void *target(void) {\n    return fetch();\n}\n'
        diag = (self.diagnostic(2, 'syntax error') +
                self.diagnostic(2, "illegal implicit conversion from 'int' to 'void *'"))
        self.assertIsNone(am.cast_repair(code, diag))

    def test_callback_forward_declaration_and_saved_register_local(self):
        code = am.HDR + 'void target(void) {\n    use(callback);\n}\n'
        with patch.object(am, '_funcs', return_value={'callback'}):
            self.assertEqual(am.cast_repair(code, self.diagnostic(4, "undefined identifier 'callback'")),
                             am.HDR + 'void callback();\nvoid target(void) {\n    use(callback);\n}\n')
        code = am.HDR + 's32 target(void) {\n    return saved_reg_s0;\n}\n'
        with patch.object(am, '_funcs', return_value=set()):
            self.assertEqual(am.cast_repair(code, self.diagnostic(4, "undefined identifier 'saved_reg_s0'")),
                             am.HDR + 's32 target(void) {\n    s32 saved_reg_s0;\n'
                             '    return saved_reg_s0;\n}\n')


class DefaultElseBlock(unittest.TestCase):
    def test_multistatement_nested_body_and_following_code_are_preserved(self):
        code = ('void target(void) {\n    x = 7;\n    if (ready) {\n'
                '        x = 9;\n        if (nested) {\n            use(x);\n'
                '        }\n    }\n    finish(x);\n}\n')
        expected = ('void target(void) {\n    if (ready) {\n'
                    '        x = 9;\n        if (nested) {\n            use(x);\n'
                    '        }\n    } else {\n        x = 7;\n    }\n    finish(x);\n}\n')
        result = am.default_else_block(code)
        self.assertEqual(result, expected)
        self.assertIsNone(am.default_else_block(result))

    def test_existing_else_different_variable_and_unclosed_body_stay(self):
        for code in ('void f(void) {\n    x = 1;\n    if (c) {\n        x = 2;\n'
                     '    } else {\n        x = 3;\n    }\n}\n',
                     'void f(void) {\n    x = 1;\n    if (c) {\n        y = 2;\n    }\n}\n',
                     'void f(void) {\n    x = 1;\n    if (c) {\n        x = 2;\n'):
            with self.subTest(code=code):
                self.assertIsNone(am.default_else_block(code))


class NotEqualChainSwitch(unittest.TestCase):
    code = ('void target(s32 v) {\n    if (v != 2) {\n        if (v != 1) {\n'
            '            fallback();\n        } else {\n            one();\n'
            '        }\n    } else {\n        two();\n    }\n    finish();\n}\n')

    def test_sorted_cases_default_zero_and_tail(self):
        expected = ('void target(s32 v) {\n    switch (v) {\n'
                    '    case 0:\n    default:\n        fallback();\n        break;\n'
                    '    case 1:\n        one();\n        break;\n'
                    '    case 2:\n        two();\n        break;\n'
                    '    }\n    finish();\n}\n')
        self.assertEqual(am.ne_chain_switch(self.code), expected)
        self.assertEqual(am.ne_chain_switch(self.code, zero=False),
                         expected.replace('    case 0:\n', ''))
        self.assertIsNone(am.ne_chain_switch(expected))

    def test_existing_zero_and_return_do_not_duplicate_labels_or_breaks(self):
        result = am.ne_chain_switch(self.code.replace('v != 1', 'v != 0')
                                    .replace('one();', 'return;'))
        self.assertEqual(result.count('case 0:'), 1)
        self.assertIn('    case 0:\n        return;\n    default:', result)

    def test_duplicates_loop_control_or_different_selector_are_rejected(self):
        for code in (self.code.replace('v != 1', 'v != 2'),
                     self.code.replace('one();', 'break;'),
                     self.code.replace('fallback();', 'continue;'),
                     self.code.replace('v != 1', 'other != 1')):
            with self.subTest(code=code):
                self.assertIsNone(am.ne_chain_switch(code))


class TrimCallArguments(unittest.TestCase):
    def trim(self, code, declarations, params=None):
        with patch.object(am, '_PARAMS', params or {}):
            return am.trim_call_args(code, 'target', declarations)

    def test_nested_arguments_prototype_and_call_are_trimmed_consistently(self):
        code = ('void callee(s32 x, s32 extra);\nvoid target(s32 x) {\n'
                '    callee(nested(x, 2), stale);\n}\n')
        expected = ('void callee(s32 x);\nvoid target(s32 x) {\n'
                    '    callee(nested(x, 2));\n}\n')
        declarations = {'callee': 'void callee(s32 x);'}
        self.assertEqual(self.trim(code, declarations), expected)
        self.assertEqual(self.trim(expected, declarations), expected)

    def test_declaration_wins_over_fallback_map_and_void_drops_all(self):
        code = 'void target(void) {\n    callee(a, b);\n    reset(a);\n}\n'
        self.assertEqual(self.trim(code, {'callee': 'void callee(s32);',
                                         'reset': 'void reset(void);'},
                                   {'callee': 2, 'reset': 1}),
                         'void target(void) {\n    callee(a);\n    reset();\n}\n')

    def test_unknown_variadic_target_and_member_calls_are_untouched(self):
        code = ('void target(s32 a, s32 b) {\n    target(a, b);\n'
                '    unknown(a, b);\n    print(a, b);\n'
                '    obj.callee(a, b);\n    obj->callee(a, b);\n}\n')
        self.assertEqual(self.trim(code, {'target': 'void target(void);',
                                         'print': 'void print(s32, ...);',
                                         'callee': 'void callee(void);'}, {'print': 1}), code)

    def test_weak_prototype_uses_fallback_and_incomplete_call_stays(self):
        code = 'void target(void) {\n    weak(a, b);\n    weak(a, nested(;\n}\n'
        self.assertEqual(self.trim(code, {'weak': 'M2C_UNK weak(M2C_UNK);'}, {'weak': 1}),
                         'void target(void) {\n    weak(a);\n    weak(a, nested(;\n}\n')


class CompilerScore(unittest.TestCase):
    code = am.HDR + 'void target(void) {}\n'

    def score(self, output, returncode=0):
        written = []
        with tempfile.TemporaryDirectory() as d, patch.object(am, 'OUT', d), patch.object(am, 'WORK', d), \
                patch.object(am, 'sh', side_effect=lambda cmd: written.append(Path(d, 'score', 'target.c').read_text())
                             or SimpleNamespace(stdout=output, returncode=returncode)):
            result = am._score('target', 'synthetic.s', self.code)
            self.assertEqual(written[0], self.code)
            self.assertEqual(os.listdir(d), ['score'])  # scratch file removed; OUT/<fn>.c untouched (TD-008)
            return result

    def test_match_and_diff_ranking_and_unrecognized_output(self):
        self.assertEqual(self.score('-c -O3,p: MATCH\n'), ('MATCH', 0, self.code))
        for n in (2, 19):
            with self.subTest(diff=n):
                self.assertEqual(self.score(f'-c -O3,p: {n} diff lines\n'),
                                 (f'diff={n}', 1 + n / 1e6, self.code))
        self.assertEqual(self.score('unexpected output\n'), ('compile', 2, self.code))
        self.assertLess(self.score(': 2 diff lines')[1], self.score(': 19 diff lines')[1])

    def test_no_decompilation_does_not_write_or_launch_compiler(self):
        with patch.object(am, 'open', create=True) as writer, patch.object(am, 'sh') as compiler:
            self.assertEqual(am._score('target', 'synthetic.s', None), ('m2c', 3, None))
        writer.assert_not_called()
        compiler.assert_not_called()

    def test_compile_failure_is_not_parsed_as_match(self):
        with patch.object(am, 'cast_repair', return_value=None):
            self.assertEqual(self.score('MATCH mentioned in compiler error', returncode=1),
                             ('compile', 2, self.code))

    def test_successful_repair_recompiles_and_retains_repaired_source(self):
        repaired = self.code.replace('{}', '{ return; }')
        seen = []
        with tempfile.TemporaryDirectory() as d, patch.object(am, 'OUT', d), patch.object(am, 'WORK', d):
            def compiler(command):
                seen.append(Path(d, 'score', 'target.c').read_text())
                return SimpleNamespace(returncode=1 if len(seen) == 1 else 0,
                                       stdout='diagnostic' if len(seen) == 1 else ': MATCH')
            with patch.object(am, 'sh', side_effect=compiler), \
                    patch.object(am, 'cast_repair', return_value=repaired) as repair:
                self.assertEqual(am._score('target', 'synthetic.s', self.code), ('MATCH', 0, repaired))
            self.assertEqual(seen, [self.code, repaired])
            repair.assert_called_once_with(self.code, 'diagnostic')

    def test_scoring_adds_required_m2c_header_before_compile(self):
        code = am.HDR + 's64 target(void) { return 0; }\n'
        expected = am.HDR + am.M2C_INC + 's64 target(void) { return 0; }\n'
        with tempfile.TemporaryDirectory() as d, patch.object(am, 'WORK', d), \
                patch.object(am, 'sh', side_effect=lambda cmd: SimpleNamespace(
                    returncode=0, stdout=': MATCH' if Path(d, 'score', 'target.c').read_text() == expected else '')):
            self.assertEqual(am._score('target', 'synthetic.s', code), ('MATCH', 0, expected))

    def test_repair_loop_is_bounded(self):
        with tempfile.TemporaryDirectory() as d, patch.object(am, 'WORK', d), \
                patch.object(am, 'sh', return_value=SimpleNamespace(returncode=1, stdout='diagnostic')) as compiler, \
                patch.object(am, 'cast_repair', side_effect=lambda code, _: code + '\n') as repair:
            self.assertEqual(am._score('target', 'synthetic.s', self.code),
                             ('compile', 2, self.code + '\n' * 10))
            self.assertEqual(compiler.call_count, 10)
            self.assertEqual(repair.call_count, 10)


    def test_interrupted_scoring_leaves_previous_draft(self):
        # TD-008: a crash or Ctrl-C mid-score must not replace OUT/<fn>.c with the variant being scored.
        with tempfile.TemporaryDirectory() as d, patch.object(am, 'OUT', d), patch.object(am, 'WORK', d), \
                patch.object(am, 'sh', side_effect=KeyboardInterrupt):
            Path(d, 'target.c').write_text('best so far')
            with self.assertRaises(KeyboardInterrupt):
                am._score('target', 'synthetic.s', self.code)
            self.assertEqual(Path(d, 'target.c').read_text(), 'best so far')
            self.assertFalse(Path(d, 'score', 'target.c').exists())


class DefaultElseBlock(unittest.TestCase):
    def test_nested_ifs_rewrite_both_levels_without_garbling(self):
        # TD-004: the old splice mixed original and edited offsets (`} = 3;` debris).
        code = ('void f(int c, int e) {\n    x = 1;\n    if (c) {\n        x = 2;\n        y = 3;\n'
                '        if (e) {\n            y = 4;\n            z = 5;\n        }\n    }\n    w = 6;\n}\n')
        self.assertEqual(am.default_else_block(code),
                         'void f(int c, int e) {\n    if (c) {\n        x = 2;\n        if (e) {\n'
                         '            y = 4;\n            z = 5;\n        } else {\n            y = 3;\n        }\n'
                         '    } else {\n        x = 1;\n    }\n    w = 6;\n}\n')

    def test_sibling_ifs_both_rewritten(self):
        code = ('void f(int c, int e) {\n    x = 1;\n    if (c) {\n        x = 2;\n        a();\n    }\n'
                '    y = 3;\n    if (e) {\n        y = 4;\n        b();\n    }\n}\n')
        out = am.default_else_block(code)
        self.assertEqual(out.count('} else {'), 2)
        self.assertEqual(out.count('{'), out.count('}'))
        self.assertIsNone(am.default_else_block(out))


class NestedSwitchBreak(unittest.TestCase):
    code = ('void f(PLW *wk) {\n    if (wk->a) {\n        return;\n    }\n    if (wk->b == 0) {\n'
            '        switch (wk->c) {                    /* switch 1; irregular */\n        case 0:\n            g();\n            return;\n'
            '        }\n    } else {\n        switch (wk->c) {\n        case 1:\n            h();\n            return;\n'
            '        }\n    }\n}\n')

    def test_tail_position_switches_use_break_but_early_return_stays(self):
        import automatch_variants as v
        out = v.switch_break(self.code)
        self.assertEqual(out.count('break;'), 2)
        self.assertEqual(out.count('return;'), 1)
        self.assertEqual(out.count('{'), out.count('}'))

    def test_switch_followed_by_code_is_left_alone(self):
        import automatch_variants as v
        code = self.code.replace('    } else {\n        switch', '    } else {\n        k();\n        switch').replace('        }\n    }\n}\n', '        }\n    }\n    tail();\n}\n')
        self.assertIsNone(v.switch_break(code))


class NarrowShift(unittest.TestCase):
    def test_s64_temp_retyped_to_s16(self):
        import automatch_variants as v
        code = ("void f(PLW *wk) {\n    s64 var_v0;\n\n    var_v0 = (s64) ((wk->pos_x - 1) << 0x30) >> 0x30;\n"
                "    if ((s16) var_v0 < 0) {\n        k();\n    }\n}\n")
        out = v.narrow_shift(code)
        self.assertIn("s16 var_v0;", out)
        self.assertIn("var_v0 = (s16) ((wk->pos_x - 1));", out)
        self.assertIn("if (var_v0 < 0)", out)

    def test_s8_and_not_applicable(self):
        import automatch_variants as v
        self.assertIn("(s8) (g())", v.narrow_shift("void f() {\n    return (s64) (g() << 0x38) >> 0x38;\n}\n"))
        self.assertIsNone(v.narrow_shift("void f() {\n    x = a << 0x30;\n}\n"))


class HoistArrayPtr(unittest.TestCase):
    code = ("void f(PLW *wk) {\n    u8 temp_v1;\n\n    temp_v1 = wk->unk_142;\n    if (temp_v1) {\n"
            "        wk->unk_3C0[0] = 0x1E;\n    } else {\n        wk->unk_3C0[0] = 0x2D;\n        wk->unk_3C0[1] = 1;\n    }\n}\n")

    def test_hoists_repeated_array_element_base(self):
        import automatch_variants as v
        out = v.hoist_array_ptr(self.code, {'unk_3C0': 'u8'})
        self.assertIn("    u8 temp_v1;\n    u8 *hp_unk_3C0 = &wk->unk_3C0[0];\n", out)
        self.assertIn("*hp_unk_3C0 = 0x1E;", out)
        self.assertIn("hp_unk_3C0[1] = 1;", out)

    def test_not_applicable(self):
        import automatch_variants as v
        self.assertIsNone(v.hoist_array_ptr(self.code, {}))
        self.assertIsNone(v.hoist_array_ptr("void f(PLW *wk) {\n    wk->unk_3C0[0] = 1;\n}\n", {'unk_3C0': 'u8'}))
        self.assertIsNotNone(v.hoist_array_ptr(self.code))  # real PLW.txt type lookup


class SpliceParity(unittest.TestCase):
    """tucmp, queue re-score and integration all go through automatch.splice_draft (R124)."""
    def splice(self, source, fn, draft):
        import tempfile, os
        import automatch as am
        old_out = am.OUT
        with tempfile.TemporaryDirectory() as folder:
            path = os.path.join(folder, "anything.c")
            open(path, "w").write(draft)
            result = am.splice_draft(source, 'tu', fn, path)
            self.assertEqual(am.OUT, old_out)
            with tempfile.TemporaryDirectory() as direct:
                open(os.path.join(direct, fn + ".c"), "w").write(draft)
                am.OUT = direct
                try:
                    self.assertEqual(am._apply_one(source, 'tu', fn), result)
                finally:
                    am.OUT = old_out
        return result

    def test_r222_helper_definition_before_fn_is_kept_whole(self):
        source = '#include "common.h"\nextern s32 g;\nINCLUDE_ASM("asm/nonmatchings/tu", f);\nvoid h(void) {}\n'
        helper = ('static inline s32 helper(s32 x) {\n    /* } */\n    if (x > 3) {\n        return x + g + \'}\';\n'
                  '    }\n    return 0;\n}\n')
        out = self.splice(source, 'f', '#include "common.h"\nextern s32 g;\n\n' + helper + '\nvoid f(s32 a) {\n    g = helper(a);\n}\n')
        self.assertIn(helper, out)
        self.assertLess(out.index('extern s32 g;'), out.index('static inline s32 helper'))
        self.assertLess(out.index('static inline s32 helper'), out.index('void f(s32 a) {'))
        self.assertLess(out.index('void f(s32 a) {'), out.index('void h(void) {}'))
        self.assertNotIn('INCLUDE_ASM', out)

    def test_d24_anonymous_union_declaration_is_shared(self):
        decl = 'extern union { u16 h[0x14]; s8 b[0x28]; } buf;'
        source = ('#include "common.h"\nvoid g(void) {\n}\n' + decl + '\nvoid h(void) {\n    buf.h[0] = 1;\n}\n'
                  'INCLUDE_ASM("asm/nonmatchings/tu", f);\n')
        out = self.splice(source, 'f', '#include "common.h"\n' + decl + '\nvoid f(void) {\n    buf.b[1] = 2;\n}\n')
        self.assertEqual(out.count(decl), 1)  # one declaration, moved above every user (distinct anonymous types)
        self.assertLess(out.index(decl), out.index('void h(void)'))

    def test_r240_struct_typed_global_keeps_byte_offsets(self):
        source = ('#include "common.h"\ntypedef struct { f32 x, y, z, w; } Fad;\nextern Fad fad_tbl[];\n'
                  'INCLUDE_ASM("asm/nonmatchings/tu", f);\n')
        out = self.splice(source, 'f', '#include "common.h"\nextern u8 fad_tbl[];\nvoid f(s32 i) {\n'
                          '    a = *(f32 *)(fad_tbl + i * 0x10 + 4);\n    p = (u8 *)fad_tbl + 0x20;\n}\n')
        self.assertIn('a = fad_tbl[i].y;', out)  # uncasted byte arithmetic would scale by sizeof(Fad)
        self.assertIn('p = (u8 *)fad_tbl + 0x20;', out)  # already a byte view: kept
        self.assertNotIn('extern u8 fad_tbl', out)

    def test_r222_helper_the_tu_already_has_is_refused(self):
        draft = '#include "common.h"\nstatic s32 helper(s32 x) {\n    return x;\n}\nvoid f(s32 a) {\n    helper(a);\n}\n'
        for source in ('#include "common.h"\nstatic s32 helper(s32 x) {\n    return x + 1;\n}\nINCLUDE_ASM("asm/nonmatchings/tu", f);\n',
                       '#include "common.h"\nINCLUDE_ASM("asm/nonmatchings/tu", f);\nINCLUDE_ASM("asm/nonmatchings/tu", helper);\n'):
            with self.assertRaisesRegex(ValueError, r'helper helper\(\), which src/tu.c already has'):
                self.splice(source, 'f', draft)

    def test_pl_dm_to_clr_earlier_unprototyped_call_gets_self_prototype(self):
        source = ('#include "common.h"\nvoid caller(PLW *wk) {\n    pl_dm_to_clr(wk);\n}\n'
                  'INCLUDE_ASM("asm/nonmatchings/tu", pl_dm_to_clr);\n')
        out = self.splice(source, 'pl_dm_to_clr', '#include "common.h"\nvoid pl_dm_to_clr(PLW *wk) {\n    wk->step = 0;\n}\n')
        self.assertLess(out.index('void pl_dm_to_clr(PLW *wk);'), out.index('void caller'))
        self.assertIn('void pl_dm_to_clr(PLW *wk) {', out)
        self.assertNotIn('INCLUDE_ASM', out)

    def test_cs_pausemove01_hand_draft_hoists_callee_prototypes(self):
        source = ('#include "common.h"\nINCLUDE_ASM("asm/nonmatchings/tu", CS_PauseMove01);\n'
                  'void CS_PauseMove012(void *arg0);\nvoid CS_PauseMove012(void *arg0) {\n}\n')
        draft = ('#include "common.h"\nvoid CS_PauseMove01(void *arg0) {\n    CS_PauseMove012(arg0);\n}\n')
        out = self.splice(source, 'CS_PauseMove01', draft)
        self.assertLess(out.index('void CS_PauseMove012(void *arg0);'), out.index('void CS_PauseMove01(void *arg0) {'))

    def test_r201_unprototyped_marker_keeps_tu_callers(self):
        source = ('#include "common.h"\ns32 key_ck();\nvoid caller(PLW *wk) {\n    if (key_ck() == 0) {}\n}\n'
                  'INCLUDE_ASM("asm/nonmatchings/tu", key_ck);\n')
        draft = '#include "common.h"\n/* splice: unprototyped */\ns32 key_ck(PLW *wk) {\n    return wk->step;\n}\n'
        out = self.splice(source, 'key_ck', draft)
        self.assertIn('s32 key_ck();\n', out)
        self.assertIn('if (key_ck() == 0)', out)  # caller untouched
        self.assertNotIn('splice: unprototyped', out)
        self.assertIn('s32 key_ck(PLW *wk) {', out)
        # without the marker the TU declaration takes the draft prototype (old behaviour)
        self.assertIn('s32 key_ck(PLW *wk);', self.splice(source, 'key_ck', draft.replace('/* splice: unprototyped */\n', '')))
        # a full TU prototype is replaced too; narrow parameters refuse the marker
        out = self.splice(source.replace('s32 key_ck();', 's32 key_ck(PLW *);'), 'key_ck',
                          draft.replace('(PLW *wk)', '(PLW *wk, s32 *p)'))
        self.assertIn('s32 key_ck();\n', out)
        narrow = self.splice(source, 'key_ck', draft.replace('(PLW *wk)', '(s8 n)').replace('wk->step', 'n'))
        self.assertIn('s32 key_ck(s8 n);', narrow)

    def test_r202_unprototyped_draft_with_later_callers_gets_knr_definition(self):
        source = ('#include "common.h"\nINCLUDE_ASM("asm/nonmatchings/tu", entry_init);\n'
                  'void caller(void) {\n    entry_init();\n}\n')
        draft = '#include "common.h"\n/* splice: unprototyped */\nvoid entry_init(void *arg0) {\n    g(arg0);\n}\n'
        out = self.splice(source, 'entry_init', draft)
        self.assertIn('void entry_init(arg0)\nvoid *arg0;\n{\n    g(arg0);', out)
        self.assertIn('    entry_init();\n', out)
        import automatch as am
        self.assertIsNone(am.knr_definition('void f(s32) {', 'f'))            # unnamed parameter
        self.assertIsNone(am.knr_definition('void f(void (*cb)(s32)) {', 'f'))  # function pointer

    def test_r201_unproto_signature(self):
        import automatch as am
        self.assertEqual(am.unproto_signature('static s32 f(PLW *wk, s8 *p) {', 'f'), 'static s32 f();')
        self.assertIsNone(am.unproto_signature('void f(s16 a) {', 'f'))
        self.assertIsNone(am.unproto_signature('void f(void *a) {', 'f', 'f32'))  # callers compiled against f32

    def test_r201_hoist_marker_moves_tu_typedef_and_decl(self):
        source = ('#include "common.h"\nINCLUDE_ASM("asm/nonmatchings/tu", mov05);\n\n'
                  'typedef struct {\n    f32 x, y;\n} Fad;\nextern Fad fad_tbl[];\nvoid user(void) {\n}\n')
        draft = ('#include "common.h"\n/* splice: hoist fad_tbl */\nvoid mov05(void) {\n'
                 '    ((u8 *)&fad_tbl)[0] = 0;\n}\n')
        out = self.splice(source, 'mov05', draft)
        self.assertLess(out.index('} Fad;'), out.index('extern Fad fad_tbl[];'))
        self.assertLess(out.index('extern Fad fad_tbl[];'), out.index('void mov05(void) {'))
        self.assertEqual(out.count('} Fad;'), 1)
        self.assertEqual(out.count('extern Fad fad_tbl[];'), 1)
        self.assertIn('void user(void)', out)

    def test_d17_hoist_marker_moves_inline_struct_extern(self):
        source = ('#include "common.h"\nINCLUDE_ASM("asm/nonmatchings/tu", sel);\n\n'
                  'extern struct {\n    u8 pad[4];\n    u16 timer; /* UNVERIFIED */\n} SelectWork;\n'
                  'void user(void) {\n    SelectWork.timer = 0;\n}\n')
        draft = ('#include "common.h"\n/* splice: hoist SelectWork */\nvoid sel(void) {\n'
                 '    SelectWork.timer++;\n}\n')
        out = self.splice(source, 'sel', draft)
        self.assertLess(out.index('} SelectWork;'), out.index('void sel(void) {'))
        self.assertEqual(out.count('} SelectWork;'), 1)
        self.assertIn('void user(void)', out)
        import automatch as am
        inner = 'void f(void) {\n    struct {\n        s32 a;\n    } x;\n}\nINCLUDE_ASM("asm/nonmatchings/tu", g);\n'
        self.assertIsNone(am._inline_struct_decl(inner, 0, 'x'))  # block scope, not file scope

    def test_d17_callee_prototype_brings_later_param_typedef(self):
        source = ('#include "common.h"\nINCLUDE_ASM("asm/nonmatchings/tu", mov);\n\n'
                  'typedef struct { f32 x, y, z; } sp_v3;\nvoid calc(sp_v3 *a, s16 n);\n'
                  'void calc(sp_v3 *a, s16 n) {\n}\n')
        draft = '#include "common.h"\nvoid mov(void) {\n    calc(0, 1);\n}\n'
        out = self.splice(source, 'mov', draft)
        self.assertLess(out.index('} sp_v3;'), out.index('void calc(sp_v3 *a, s16 n);'))
        self.assertLess(out.index('void calc(sp_v3 *a, s16 n);'), out.index('void mov(void) {'))
        self.assertEqual(out.count('} sp_v3;'), 1)
        self.assertIn('void calc(sp_v3 *a, s16 n) {', out)

    def test_r208_forward_decl_of_later_tu_function_kept(self):
        source = ('#include "common.h"\nINCLUDE_ASM("asm/nonmatchings/tu", entry_move);\n'
                  'static void cursor5_mv(PLW *wk) {\n}\nvoid other(void) {\n}\n')
        draft = ('#include "common.h"\nstatic void cursor5_mv(PLW *wk);\nvoid other(s32 a);\n'
                 'void entry_move(void) {\n    tk_eff_set(0, cursor5_mv);\n    other(1);\n}\n')
        out = self.splice(source, 'entry_move', draft)
        self.assertLess(out.index('static void cursor5_mv(PLW *wk);'), out.index('void entry_move(void) {'))
        self.assertNotIn('void other(s32 a);', out)  # a guessed prototype that differs is still dropped

    def test_r209_helper_body_in_draft_head_does_not_leak(self):
        source = ('#include "common.h"\nstatic void *ins(void *a) {\n    void *v;\n    return a;\n}\n'
                  'INCLUDE_ASM("asm/nonmatchings/tu", add);\n')
        draft = ('#include "common.h"\nstatic void *ins(void *a) {\n    void *v;\n    return a;\n}\n\n'
                 'void add(s32 a) {\n    ins(0);\n}\n')
        out = self.splice(source, 'add', draft)
        self.assertEqual(out.count('    void *v;'), 1)
        self.assertNotIn('\n    return a;\nvoid add', out)

    def test_r209_block_scope_struct_does_not_hide_draft_definition(self):
        source = ('#include "common.h"\nvoid g(void) {\n    struct ge_vec4 { f32 x,y,z,w; };\n}\n'
                  'INCLUDE_ASM("asm/nonmatchings/tu", f);\n')
        draft = '#include "common.h"\nstruct ge_vec4 { f32 x,y,z,w; };\nvoid f(struct ge_vec4 *v) {\n    v->y = 0;\n}\n'
        out = self.splice(source, 'f', draft)
        self.assertLess(out.index('\nstruct ge_vec4 { f32 x,y,z,w; };'), out.index('void f(struct ge_vec4 *v) {'))

    def test_r203_tu_data_declaration_of_fn_becomes_prototype(self):
        source = ('#include "common.h"\nextern u8 bat_main[];\n'
                  'void set(void **p) {\n    *p = (void *)bat_main;\n}\n'
                  'INCLUDE_ASM("asm/nonmatchings/tu", bat_main);\n')
        out = self.splice(source, 'bat_main', '#include "common.h"\nvoid bat_main(void *arg0) {\n}\n')
        self.assertNotIn('extern u8 bat_main[];', out)
        self.assertLess(out.index('void bat_main(void *arg0);'), out.index('void set('))
        self.assertIn('void bat_main(void *arg0) {\n}', out)

    def test_r203_identical_typedef_dropped_and_hoisted(self):
        source = ('#include "common.h"\nINCLUDE_ASM("asm/nonmatchings/tu", t04);\n'
                  'typedef struct { f32 x, y, z; } V3f;\nvoid user(V3f *v) {\n}\n')
        draft = ('#include "common.h"\ntypedef struct {\n    f32 x, y, z;\n} V3f;\n'
                 'void t04(V3f *v) {\n    v->x = 0.0f;\n}\n')
        out = self.splice(source, 't04', draft)
        self.assertEqual(out.count('V3f;'), 1)
        self.assertLess(out.index('} V3f;'), out.index('void t04(V3f *v) {'))
        self.assertIn('void user(V3f *v)', out)

    def test_r203_different_typedef_renamed_in_draft(self):
        source = ('#include "common.h"\ntypedef struct { s16 money; } GrooveWork;\nextern GrooveWork gw;\n'
                  'INCLUDE_ASM("asm/nonmatchings/tu", ed00);\n')
        draft = ('#include "common.h"\ntypedef struct { s16 money; s8 gauge; } GrooveWork;\n'
                 'void ed00(GrooveWork *w) {\n    w->gauge = 0;\n}\n')
        out = self.splice(source, 'ed00', draft)
        self.assertIn('} GrooveWork;\nextern GrooveWork gw;', out)
        self.assertIn('} GrooveWork_ed00;', out)
        self.assertIn('void ed00(GrooveWork_ed00 *w) {', out)

    def test_callers_do_not_carry_their_own_splice(self):
        import re
        from pathlib import Path
        for name in ('tucmp.py', 'matching.py'):
            text = (Path(__file__).parent / name).read_text()
            self.assertIn('splice_draft', text, name)
            self.assertNotRegex(text, r'am\._apply_one|am\.OUT\s*=', name)

    def test_missing_definition_or_slot_gives_none(self):
        self.assertIsNone(self.splice('INCLUDE_ASM("asm/nonmatchings/tu", f);\n', 'f', 'void g(void) {\n}\n'))
        self.assertIsNone(self.splice('void f(void) {\n}\n', 'f', 'void f(void) {\n}\n'))


class ApplyReasons(unittest.TestCase):
    NM = "00100000 T a\n00100100 T b\n00100100 T b.NON_MATCHING\n00100200 T c\n"

    def test_function_at_and_mismatch_text(self):
        import automatch as am
        self.assertEqual(am.function_at(0x180, self.NM), 'b')
        out = "MISMATCH: sizes 0x1 vs 0x1, 12 differing bytes in the common 0x1\n  off 0x104: 00 != 01\n"
        self.assertEqual(am.mismatch_reason(out, self.NM), "build not byte-identical: 12 differing bytes, first at 0x104 in a")

    def test_compile_reason_takes_first_error(self):
        import automatch as am
        out = "[1/2] mwcc\nFAILED: build/x.o\n### mwccps2 Compiler:\n#   Error: illegal use of void\n"
        self.assertEqual(am.compile_reason(out), "compile error: #   Error: illegal use of void")

    def test_apply_batch_reports_each_rejection(self):
        import io, contextlib
        from unittest.mock import patch
        import automatch as am
        import tempfile, os
        with tempfile.TemporaryDirectory() as d, patch.object(am, 'OUT', d):
            for fn in ('f', 'g'):
                open(f"{d}/{fn}.c", "w").write("void x(){}")
            path = f"{d}/tu.c"
            open(path, "w").write("orig")
            buf = io.StringIO()
            with contextlib.redirect_stdout(buf), patch.object(am, '_apply_one', side_effect=lambda src, tu, fn: None if fn == 'f' else "new"), \
                    patch.object(am, '_build_status', return_value=(False, "build not byte-identical: 4 differing bytes")), patch.object(am, '_fn_tables', return_value=[]):
                am._apply_batch(path, "orig", "tu", ['f', 'g'])
            self.assertIn("f: REJECTED draft could not be spliced into the TU", buf.getvalue())
            self.assertIn("g: REJECTED build not byte-identical: 4 differing bytes", buf.getvalue())


class TypedExternTests(unittest.TestCase):
    def test_mixed_record_layout_and_padding(self):
        import automatch_variants as variants
        code = 'extern u8 tbl[];\nvoid f() {\n x = *(tbl + 2 + (i * 4));\n}\n'
        declaration = 'extern struct { s16 timer; s8 fade; s8 voice; } tbl[];'
        out = variants.typed_extern(code, [declaration])
        self.assertIn('tbl[i].fade', out)
        self.assertIn(declaration, out)
        self.assertIsNone(variants.typed_extern(code.replace('i * 4', 'i * 8'), [declaration]))

    def test_record_declaration_and_named_fields(self):
        import automatch_variants as variants
        code = ('extern u8 tbl[];\nvoid f() {\n x = *(tbl + (i * 8));\n'
                ' y = *(tbl + 4 + (i * 8));\n}\n')
        declaration = 'extern struct { s32 first; s32 second; } tbl[];'
        out = variants.typed_extern(code, [declaration])
        self.assertIn(declaration, out)
        self.assertIn('tbl[i].first', out)
        self.assertIn('tbl[i].second', out)
        self.assertIsNone(variants.typed_extern(code, [declaration, 'extern struct { s32 a; s32 b; } tbl[];']))

    def test_unique_typed_declaration_and_scaled_index(self):
        import automatch_variants as variants
        code = 'extern u8 table[];\nvoid f(void) {\n    x = *((u8 *)table + (i * 4));\n}\n'
        out = variants.typed_extern(code, ['extern f32 table[];'])
        self.assertIn('extern f32 table[];', out)
        self.assertIn('table[i]', out)
        self.assertIsNone(variants.typed_extern(code, ['extern f32 table[];', 'extern u32 table[];']))
        self.assertIsNone(variants.typed_extern(code + 'table[0];\n', ['extern f32 table[];']))


class VariantRegistry(unittest.TestCase):
    # Legacy try_one order: ties keep the first candidate, so duplicates matter.
    names = ('default_last compound field_alias const_store_view drop_self_casts '
             'switch_break guard_switch dup_return ne_chain_switch scaled_loads harvested_externs capture_uninit_v0 '
             'scalar_table scalar_table scalar_table scalar_table chained_store '
             'chained_store add_wk_arg tbl_wk_arg sink_store plw_byte_off global_view '
             'cast_deref u8_tbl_word u8_tbl_word goto_return default_else '
             'default_else_block ternary_if if_ternary hoist_ptr hoist_array_ptr wk_sole_arg ge_gt '
             'ge_gt goto_tail sink_after_else drop_dup_ret pair_table rec_table '
             'fp_protos goto_store_sink goto_dup_stmt flip_cmp assign_in_if neg_const '
             'gt_m1 plw_params sdiv_pow2 u8_view u8_inc u8_dec ne_chain_case '
             'narrow_shift const_args trim_args').split()

    def test_eager_order_context_arguments_and_expanding_variants(self):
        import automatch_variants as variants
        calls = []
        def record(name):
            def call(*args):
                calls.append((name, args))
                return None if name == 'default_last' else name
            return call
        functions = {name: record(name) for name in self.names}
        def expand(name):
            calls.append((name, ('source',)))
            yield name + ':a'
            yield name + ':b'
        for name in ('switch_sort_variants', 'ternary_flip_variants'):
            functions[name] = lambda code, name=name: expand(name)
        decl = {'callee': 'void callee(void);'}
        result = variants.candidates('source', 'asm', decl, functions)
        self.assertIsInstance(result, list)
        self.assertEqual([name for name, _ in calls], self.names +
                         ['switch_sort_variants', 'ternary_flip_variants'])
        self.assertEqual(result[:3], ['source', None, 'compound'])
        self.assertEqual(result[-4:], ['switch_sort_variants:a', 'switch_sort_variants:b',
                                      'ternary_flip_variants:a', 'ternary_flip_variants:b'])
        self.assertEqual([args for name, args in calls if name == 'scalar_table'],
                         [('source',), ('source', 's8'), ('source', 's16'), ('source', 'u16')])
        self.assertEqual([args for name, args in calls if name == 'ge_gt'],
                         [('source',), ('source', True)])
        self.assertEqual(calls[-4:-2], [('const_args', ('source', 'asm')),
                                       ('trim_args', ('source', decl))])

    def test_empty_or_failed_draft_does_not_invoke_callbacks(self):
        import automatch_variants as variants
        for code in (None, ''):
            self.assertEqual(variants.candidates(code, '', {}, {}), [code])

    def test_compatibility_exports_share_the_pure_implementations(self):
        import automatch_variants as variants
        for name in set(self.names) - {'scalar_table', 'wk_sole_arg', 'u8_inc', 'trim_args', 'harvested_externs', 'capture_uninit_v0'}:
            with self.subTest(name=name):
                self.assertIs(getattr(am, name), getattr(variants, name))
        self.assertIs(am.pair_variants, variants.pair_variants)
        self.assertIs(am._balanced, variants._balanced)

    def test_main_execution_uses_its_own_out_work_and_caches(self):
        # Stop at CLI argument parsing, after definitions but before any real work.
        active = {}
        class Loaded(Exception):
            pass
        def parsed(parser, *args, **kwargs):
            active['globals'] = sys._getframe(1).f_globals
            raise Loaded
        with patch.dict(sys.modules):
            sys.modules.pop('automatch', None)
            with patch.object(argparse.ArgumentParser, 'parse_args', parsed):
                with self.assertRaises(Loaded):
                    runpy.run_path(am.__file__, run_name='__main__')
            self.assertNotIn('automatch', sys.modules)  # no reverse import
        runtime = active['globals']
        self.assertEqual(runtime['__name__'], '__main__')
        with tempfile.TemporaryDirectory() as d, patch.object(am, '_CALL_PARAMS', {'foreign': 2}), \
                patch.object(am, 'WORK', 'foreign-work'), \
                patch.dict(os.environ, MATCH_SCRATCH=str(Path(d, 'cache'))):
            Path(d, 'call_params.json').write_text('{"helper": 1}')
            runtime.update(OUT=d, _CALL_PARAMS=None, _SIZES={}, _PLW_BYTES=set(),
                           _PARAMS={}, prototypes=lambda: {})
            runtime['_worker_init'](False)
            self.assertEqual(Path(runtime['WORK']).parent, Path(d, 'cache'))
            self.assertEqual(am.WORK, 'foreign-work')
            code = 'void target(PLW *wk) {\n    helper(temp_a1);\n}\n'
            result = runtime['variant_candidates'](code, '', {}, runtime)
            self.assertIn(code.replace('helper(temp_a1)', 'helper(wk)'), result)
            self.assertEqual(runtime['_CALL_PARAMS'], {'helper': 1})
            self.assertEqual(am._CALL_PARAMS, {'foreign': 2})

    def test_try_one_preserves_first_best_and_deduplicates_scoring(self):
        with tempfile.TemporaryDirectory() as d, patch.object(am, 'OUT', d), \
                patch.object(am, 'context', return_value=True), \
                patch.object(am, 'm2c', return_value='void target(void) {}\n'), \
                patch.object(am, 'passthrough_protos', return_value=''), \
                patch.object(am, 'ctx_decls', side_effect=lambda code, *args: code), \
                patch.object(am, 'variant_candidates', return_value=['base', None, 'first', 'second', 'first']), \
                patch.object(am, 'pair_variants', return_value=iter(())):
            asm = Path(d, 'target.s')
            asm.write_text('glabel target\n')
            ranks = {'base': 1.000010, 'first': 1.000002, 'second': 1.000002}
            with patch.object(am, '_score', side_effect=lambda fn, asm, code:
                              ('diff=2' if code != 'base' else 'diff=10', ranks[code], code)) as score:
                self.assertEqual(am.try_one({}, 'target', 'ge', str(asm), False), 'diff=2')
            self.assertEqual([c.args[2] for c in score.call_args_list], ['base', 'first', 'second'])
            self.assertEqual(Path(d, 'target.c').read_text(), 'first')
            self.assertEqual(Path(d, 'target.draft').read_text(), 'first')


if __name__ == '__main__':
    unittest.main()
