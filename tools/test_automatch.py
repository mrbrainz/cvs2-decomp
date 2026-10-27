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


if __name__ == '__main__':
    unittest.main()
