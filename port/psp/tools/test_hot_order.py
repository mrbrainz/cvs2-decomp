#!/usr/bin/env python3
"""Unit tests for port/psp/tools/hot_order.py."""
import os
import sys
import tempfile
import unittest
from unittest import mock

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import hot_order  # noqa: E402


class TestHotOrder(unittest.TestCase):
    def test_parse_nm_output(self):
        nm_text = (
            "00001000 00000080 T func_a\n"
            "00001080 00000040 t func_b\n"
            "00002000 00000100 D global_data\n"
            "                 U external_sym\n"
            "000010c0 00000020 T psp_hot_dump\n"
        )
        syms = hot_order.parse_nm_output(nm_text)
        self.assertEqual(syms[0x1000], ("func_a", 0x80))
        self.assertEqual(syms[0x1080], ("func_b", 0x40))
        self.assertEqual(syms[0x10C0], ("psp_hot_dump", 0x20))
        self.assertNotIn(0x2000, syms)

    def test_load_hot_files_relocates_and_sums(self):
        with tempfile.TemporaryDirectory() as tmp:
            p1 = os.path.join(tmp, "hot1.txt")
            p2 = os.path.join(tmp, "hot2.txt")
            with open(p1, "w") as f:
                f.write("ref 088010c0\n08801000 10\n08801080 5\n")
            with open(p2, "w") as f:
                f.write("ref 089010c0\n08901000 15\n")
            calls = hot_order.load_hot_files([p1, p2], ref_link=0x10C0)
            self.assertEqual(calls[0x1000], 25)
            self.assertEqual(calls[0x1080], 5)

    def test_rank_and_pack_budget_and_core(self):
        syms = {
            0x1000: ("hot_big", 3 * 1024),
            0x2000: ("hot_med", 2 * 1024),
            0x3000: ("hot_small", 1 * 1024),
            0x4000: ("__cyg_profile_func_enter", 64),
            0x5000: ("psp_hot_dump", 64),
        }
        calls = {
            0x1000: 100,
            0x2000: 80,
            0x3000: 50,
            0x4000: 999,
            0x5000: 999,
            0x9999: 10,  # unmapped
        }
        # Budget 4 KB: hot_big (3 KB) fits, hot_med (2 KB) skipped, hot_small (1 KB) fits.
        placed, ncore, used, miss = hot_order.rank_and_pack(syms, calls, budget_kb=4, core_kb=3)
        self.assertEqual(placed, ["hot_big", "hot_small"])
        self.assertEqual(ncore, 1)
        self.assertEqual(used, 4 * 1024)
        self.assertEqual(miss, 1)

    def test_write_linker_script_phases_and_libs(self):
        with tempfile.TemporaryDirectory() as tmp:
            out_ld = os.path.join(tmp, "hot_order.ld")
            hot_order.write_linker_script(out_ld, ["fn_one", "fn_two", "fn_three"], ncore=2, used_bytes=8192)
            with open(out_ld) as f:
                text = f.read()
            self.assertIn("*(.text.fn_one)\n  *(.text.fn_two)\n", text)
            self.assertLess(text.index("*(.text.fn_two)"), text.index("*libpspgu.a:*(.text)"))
            self.assertLess(text.index("*psp_vfpu.o(.text)"), text.index("*(.text.fn_three)"))
            self.assertIn(".rodata : {\n  . = ALIGN(0x2000) + 0x1810;\n}", text)
            self.assertIn(".data : {\n  . = ALIGN(0x2000) + 0x1A00;\n}", text)
            self.assertIn(".bss : {\n  . = ALIGN(0x2000) + 0x1880;\n}", text)

    def test_main_requires_hot_dump_symbol(self):
        with tempfile.TemporaryDirectory() as tmp:
            hot = os.path.join(tmp, "hot.txt")
            out = os.path.join(tmp, "out.ld")
            with open(hot, "w") as f:
                f.write("ref 1000\n")
            with mock.patch.object(hot_order, "symbols", return_value={0x1000: ("foo", 32)}):
                with self.assertRaises(SystemExit):
                    hot_order.main(["dummy.elf", hot, "-o", out])

    def test_main_end_to_end_mock_nm(self):
        with tempfile.TemporaryDirectory() as tmp:
            hot = os.path.join(tmp, "hot.txt")
            out = os.path.join(tmp, "hot_order.ld")
            with open(hot, "w") as f:
                f.write("ref 08802000\n08801000 42\n")
            fake_syms = {
                0x1000: ("Main_Loop", 512),
                0x2000: ("psp_hot_dump", 64),
            }
            with mock.patch.object(hot_order, "symbols", return_value=fake_syms):
                hot_order.main(["cvs2_psp", hot, "-o", out])
            with open(out) as f:
                ld = f.read()
            self.assertIn("*(.text.Main_Loop)", ld)
            self.assertIn("ALIGN(0x2000) + 0x1810", ld)


if __name__ == "__main__":
    unittest.main()
