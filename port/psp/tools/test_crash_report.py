#!/usr/bin/env python3
import unittest

from crash_report import annotate

REPORT = """
==== CRASH ====
epc 08804014 ra 08804008 badvaddr 00000004
code 08804000-08804100 end 08900000 (text 256 bytes)
  stack: 08804024 09000000
r1 08804014
==== end ====
"""
SYMS = [(0, "main"), (0x10, "fight"), (0x20, "draw")]


class CrashReport(unittest.TestCase):
    def test_names(self):
        out = "\n".join(annotate(REPORT, SYMS, 0, 0x100))
        for want in ("08804014  fight+0x4", "08804008  main+0x8", "08804024  draw+0x4"):
            self.assertIn(want, out)
        self.assertNotIn("09000000  ", out)
        self.assertEqual(out.count("fight+0x4"), 1)

    def test_other_build(self):
        out = "\n".join(annotate(REPORT, SYMS, 0, 0x200))
        self.assertIn("other build", out)
        self.assertNotIn("fight", out)


if __name__ == "__main__":
    unittest.main()
