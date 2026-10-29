"""Regression coverage for preserving TU prototypes during draft integration."""
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch
import automatch as am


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

    def test_unaffected_source_is_identical(self):
        source = ('void callee(signed char x);\n'
                  'INCLUDE_ASM("asm/nonmatchings/tu", target);\n'
                  'void unrelated(int x);\n')
        self.assertEqual(am.hoist_callee_prototypes(source, 'target',
                         'void target(void) { callee(1); }'), source)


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


if __name__ == '__main__':
    unittest.main()
