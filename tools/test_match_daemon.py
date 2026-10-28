#!/usr/bin/env python3
"""Offline tests for match_daemon / match_bundle helpers (no compiler, no model)."""
import os
import tempfile
import time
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


class IncludeTest(unittest.TestCase):
    def test_bare_reply_gets_tu_includes_plus_plw(self):
        with tempfile.TemporaryDirectory() as root:
            (Path(root) / 'src').mkdir()
            (Path(root) / 'src/tu.c').write_text('#include "common.h"\n#include "x.h"\nINCLUDE_ASM("a", f);\n')
            with patch.object(d, 'ROOT', Path(root)):
                out = d.with_includes('void f(void) {}\n', 'tu')
                self.assertTrue(out.startswith('#include "common.h"\n#include "x.h"\n#include "plw.h"\n'))
                self.assertTrue(out.endswith('void f(void) {}\n'))
                own = '#include "common.h"\nvoid f(void) {}\n'
                self.assertEqual(d.with_includes(own, 'tu'), own)  # reply's own includes win


class StopTest(unittest.TestCase):
    def test_stop_reason(self):
        self.assertIsNone(d.stop_reason(None, None, 5.0))
        self.assertEqual(d.stop_reason(100, None, 0, now=100), 'until')
        self.assertIsNone(d.stop_reason(100, 1.0, 0.5, now=99))
        self.assertEqual(d.stop_reason(None, 1.0, 1.0), 'max-usd')

    def test_until_rolls_to_tomorrow(self):
        now = time.mktime((2026, 10, 28, 12, 0, 0, 0, 0, -1))
        self.assertEqual(d.until_ts('13:00', now) - now, 3600)
        self.assertEqual(d.until_ts('11:00', now) - now, 23 * 3600)


if __name__ == '__main__':
    unittest.main()
