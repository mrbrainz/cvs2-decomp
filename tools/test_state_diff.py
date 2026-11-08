#!/usr/bin/env python3
"""Unit tests for tools/state_diff.py."""

import unittest
import os
import tempfile
import zipfile
import subprocess
import sys

class TestStateDiff(unittest.TestCase):
    def test_load_fields(self):
        sys.path.insert(0, os.path.join(os.path.dirname(__file__), "."))
        from state_diff import load_plw_fields
        fields = load_plw_fields("include/fields/PLW.txt")
        self.assertGreater(len(fields), 100)
        # Check that common fields are parsed
        names = [f["name"] for f in fields]
        self.assertIn("unk_000", names)
        self.assertIn("frm_time", names)
        self.assertIn("hurt_tbl[3]", names)

    def test_diff_execution(self):
        # Create two 32MB dummy RAM buffers
        ram_a = bytearray(32 * 1024 * 1024)
        ram_b = bytearray(32 * 1024 * 1024)

        # Modify a known PLW field
        p1 = 0x00481780
        ram_a[p1 + 0x0B2] = 0x04 # frm_time
        ram_b[p1 + 0x0B2] = 0x01

        with tempfile.NamedTemporaryFile(suffix=".bin", delete=False) as f_a:
            f_a.write(ram_a)
            path_a = f_a.name

        with tempfile.NamedTemporaryFile(suffix=".p2s", delete=False) as f_b:
            path_b = f_b.name

        # Put ram_b inside zip as eeMemory.bin
        with zipfile.ZipFile(path_b, "w") as z:
            z.writestr("eeMemory.bin", ram_b)

        try:
            cmd = [sys.executable, "tools/state_diff.py", path_a, path_b]
            proc = subprocess.run(cmd, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
            self.assertEqual(proc.returncode, 0)
            self.assertIn("frm_time", proc.stdout)
            self.assertIn("Differing bytes: 1 / 1488", proc.stdout)
        finally:
            os.unlink(path_a)
            os.unlink(path_b)

if __name__ == "__main__":
    unittest.main()
