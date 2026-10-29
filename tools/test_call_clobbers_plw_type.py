"""TD-063: same-named functions in different TUs must not share clobber sets or PLW evidence."""
import contextlib
import io
import json
import os
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import patch

import call_clobbers
import plw_type


@contextlib.contextmanager
def project(files):
    """Temp project root with the given files, as the working directory."""
    cwd = os.getcwd()
    with tempfile.TemporaryDirectory() as d:
        for name, text in files.items():
            Path(d, name).parent.mkdir(parents=True, exist_ok=True)
            Path(d, name).write_text(text)
        os.chdir(d)
        try:
            yield Path(d)
        finally:
            os.chdir(cwd)


def asm(*lines):
    return "".join(f"/* {0x100 + 4 * i:X} */ {l}\n" for i, l in enumerate(lines)) + "/* 0 */ jr $ra\n"


class CallClobbers(unittest.TestCase):
    def run_main(self, files):
        with project(files) as d, patch.object(sys, "argv", ["call_clobbers.py", "out.json"]), \
                contextlib.redirect_stdout(io.StringIO()) as out:
            call_clobbers.main()
            return json.loads((d / "out.json").read_text()), json.loads((d / "call_params.json").read_text()), out.getvalue()

    def test_ambiguous_name_and_its_callers_are_left_out(self):
        clobbers, params, out = self.run_main({
            "asm/nonmatchings/a/helper.s": asm("addiu $t0, $a0, 1"),
            "asm/nonmatchings/b/helper.s": asm("addiu $t5, $a1, 1"),
            "asm/nonmatchings/a/caller.s": asm("jal helper", "nop"),
            "asm/nonmatchings/a/leaf.s": asm("addiu $v0, $a0, 2"),
        })
        self.assertEqual(set(clobbers), {"leaf"})
        self.assertNotIn("helper", params)
        self.assertIn("1 ambiguous names left out: helper", out)

    def test_unique_names_unchanged(self):
        clobbers, params, _ = self.run_main({
            "asm/nonmatchings/a/helper.s": asm("addiu $t0, $a0, 1"),
            "asm/nonmatchings/a/caller.s": asm("jal helper", "nop"),
        })
        self.assertEqual(set(clobbers), {"helper", "caller"})
        self.assertIn("t0", clobbers["caller"])
        self.assertEqual(params["helper"], 1)


class PlwType(unittest.TestCase):
    A = ("static void helper(PLW *w) {\n    w->x = 1;\n}\n\n"
         "void fa(void *v) {\n    M2C_FIELD(v, s32 *, 0x10) = 1;\n    helper(v);\n}\n")
    B = ("static void helper(s32 n) {\n    n = 1;\n}\n\n"
         "void fb(void *v) {\n    M2C_FIELD(v, s32 *, 0x10) = 1;\n    helper(v);\n}\n")

    def run_dry(self, files):
        with project(files), patch.object(sys, "argv", ["plw_type.py", "--dry", *sorted(files)]), \
                contextlib.redirect_stdout(io.StringIO()) as out:
            plw_type.main()
        return out.getvalue()

    def test_static_helper_evidence_stays_in_its_own_file(self):
        out = self.run_dry({"src/a.c": self.A, "src/b.c": self.B})
        self.assertIn("src/a.c: 1", out)  # helper there takes PLW *
        self.assertNotIn("src/b.c", out)  # its own helper takes s32: no evidence
        self.assertIn("total 1", out)

    def test_resolver(self):
        resolve = plw_type.resolver({"a.c": self.A, "b.c": self.B, "c.c": "void only(PLW *w) {\n}\n"})
        self.assertEqual(resolve("a.c", "helper"), ("a.c", "helper"))
        self.assertEqual(resolve("b.c", "helper"), ("b.c", "helper"))
        self.assertIsNone(resolve("c.c", "helper"))  # defined in two other files: ambiguous
        self.assertEqual(resolve("a.c", "only"), ("c.c", "only"))
        self.assertIsNone(resolve("a.c", "missing"))


if __name__ == "__main__":
    unittest.main()
