"""D27: seeded multi-file mwccps2 wrapper (tools/mwcc_seeded.py): TU selection, argv parsing, object handling."""
import os
from pathlib import Path
import subprocess
import tempfile
import unittest
from unittest.mock import patch

import mwcc_seeded as m

YAML = """\
      - [0x1000, c, early]
      - [0x2000, asm, some_asm]
      - [0x36E30, c, set_136DB0]  # 16 funcs
      - [0x37000, c, later_a]
      - [0x38000, c, later_b]
"""


class SeededSet(unittest.TestCase):
    def test_only_tus_after_seed_tu(self):
        self.assertEqual(m.seeded_from(YAML), frozenset({"later_a", "later_b"}))

    def test_missing_seed_tu_is_an_error(self):
        with self.assertRaises(SystemExit):
            m.seeded_from("      - [0x1000, c, early]\n")

    def test_real_yaml_split(self):
        s = m.seeded_set()
        self.assertNotIn("set_136DB0", s)
        self.assertIn("pls26", s)

    def test_env_override(self):
        with patch.dict(os.environ, {"MWCC_SEED": "0"}):
            self.assertFalse(m.seeded("pls26"))
        with patch.dict(os.environ, {"MWCC_SEED": "1"}):
            self.assertTrue(m.seeded("set_136DB0"))

    def test_mwccgap_args(self):
        with patch.dict(os.environ, {"MWCC_SEED": "1"}):
            self.assertEqual(m.mwccgap_args("x"), "--mwcc-path tools/mwcc_seeded.py")
        with patch.dict(os.environ, {"MWCC_SEED": "0"}):
            a = m.mwccgap_args("x")
        self.assertIn("--use-wibo", a)
        self.assertIn("mwccps2.exe", a)

    def test_tu_of_asm(self):
        self.assertEqual(m.tu_of_asm("asm/nonmatchings/pls26/type05_int.s"), "pls26")
        self.assertIsNone(m.tu_of_asm("try/x/type05_int.s"))


class ParseArgs(unittest.TestCase):
    def test_mwccgap_argv(self):
        flags, out, src = m.parse_args(["-c", "-O3,p", "-c", "-Iinclude", "-o", "/t/result.o", "/t/x.c"])
        self.assertEqual(flags, ["-c", "-O3,p", "-c", "-Iinclude"])
        self.assertEqual((out, src), ("/t/result.o", "/t/x.c"))

    def test_rejects_missing_output_or_source(self):
        with self.assertRaises(ValueError):
            m.parse_args(["-c", "x.c"])
        with self.assertRaises(ValueError):
            m.parse_args(["-c", "-o", "x.o"])

    def test_rejects_seed_name_clash(self):
        with self.assertRaises(ValueError):
            m.parse_args(["-c", "-o", "a.o", "d/__mwcc_seed.c"])


class Main(unittest.TestCase):
    def fake_run(self, calls):
        def run(cmd, **kw):
            calls.append(cmd)
            objdir = cmd[cmd.index("-o") + 1]
            for src in cmd[cmd.index("-o") + 2:]:
                Path(objdir, Path(src).stem + ".o").write_bytes(Path(src).name.encode())
            return subprocess.CompletedProcess(cmd, 0)
        return run

    def test_seed_first_and_only_source_object_kept(self):
        calls = []
        with tempfile.TemporaryDirectory() as d, patch.object(m.subprocess, "run", self.fake_run(calls)):
            src = Path(d, "tu.c"); src.write_text("int x;\n")
            out = Path(d, "result.o")
            self.assertEqual(m.main(["-c", "-O3,p", "-o", str(out), str(src)]), 0)
            self.assertEqual(out.read_bytes(), b"tu.c")
            cmd = calls[0]
            self.assertTrue(cmd[0].endswith(m.WIBO) and cmd[1].endswith("mwccps2.exe"))
            self.assertEqual(cmd[2:4], ["-c", "-O3,p"])
            self.assertTrue(cmd[-2].endswith("__mwcc_seed.c"))
            self.assertEqual(cmd[-1], str(src))
            self.assertFalse(os.path.exists(os.path.dirname(cmd[-2])))  # temp dir removed

    def test_compile_failure_leaves_no_output(self):
        def fail(cmd, **kw):
            return subprocess.CompletedProcess(cmd, 1)
        with tempfile.TemporaryDirectory() as d, patch.object(m.subprocess, "run", fail):
            out = Path(d, "result.o")
            self.assertEqual(m.main(["-c", "-o", str(out), str(Path(d, "tu.c"))]), 1)
            self.assertFalse(out.exists())

    def test_seed_source_is_one_double_addition(self):
        self.assertIn("double", m.SEED_SRC)
        self.assertIn("a + b", m.SEED_SRC)


if __name__ == "__main__":
    unittest.main()
