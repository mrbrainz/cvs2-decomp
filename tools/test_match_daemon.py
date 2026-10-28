#!/usr/bin/env python3
"""Offline tests for match_daemon / match_bundle helpers (no compiler, no model)."""
import os
import sys
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parent))
import match_bundle as b  # noqa: E402
import match_daemon as d  # noqa: E402
import matching as m  # noqa: E402


class Daemon(unittest.TestCase):
    def test_extract_c_rejects_non_c_and_inline_asm(self):
        self.assertEqual(d.extract_c('```c\nint f(void) { return 1; }\n```'), ('int f(void) { return 1; }\n', None))
        self.assertEqual(d.extract_c('sure, here it is')[1], 'no ```c block')
        for bad in ('asm("nop");', '__asm__ volatile ("nop");', 'INCLUDE_ASM("a", f);', 'asm { nop }'):
            self.assertEqual(d.extract_c('```c\n' + bad + '\n```')[1], 'inline asm', bad)
        self.assertIsNone(d.extract_c('```c\nint asmcount; void f(void) { asmcount = 1; }\n```')[1])

    def test_cause_guess(self):
        self.assertIn('register', b.cause(['-addu v0,a0,a1', '+addu v1,a0,a1']))
        self.assertEqual(b.cause(['-sw a0,0(sp)', '-lw v0,4(sp)', '+lw v0,4(sp)', '+sw a0,0(sp)']), 'instruction order')
        self.assertEqual(b.cause(['-paddub v0,a0,zero']), 'target-only paddub')

    def test_row_owner_bypasses_legacy_claim(self):
        row = '| Match | Matching / automatch | src/*.c | me 2026 | claimed |'
        with patch.object(m.Path, 'read_text', return_value=row):
            with patch.dict(os.environ, {'MATCH_ROW_OWNER': 'me 2026'}):
                self.assertFalse(m.legacy_claim())
            with patch.dict(os.environ, {'MATCH_ROW_OWNER': 'other'}):
                self.assertTrue(m.legacy_claim())


if __name__ == '__main__':
    unittest.main()
