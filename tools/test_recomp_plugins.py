#!/usr/bin/env python3
"""P141: build and run port/recomp/test_plugins.cpp (plugin manifests and the enabled list, generated fixtures)."""
import subprocess
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


class PluginLoaderTest(unittest.TestCase):
    def test_plugins(self):
        with tempfile.TemporaryDirectory() as tmp:
            exe = Path(tmp) / 'test_plugins'
            subprocess.run(['c++', '-std=c++17', '-O1', '-Wall', str(ROOT / 'port/recomp/plugins.cpp'),
                            str(ROOT / 'port/recomp/test_plugins.cpp'), '-o', str(exe)], check=True)
            out = subprocess.run([str(exe), str(Path(tmp) / 'fixtures')], capture_output=True, text=True)
            self.assertEqual(out.returncode, 0, out.stderr)
            self.assertIn('test_plugins: OK', out.stdout)


if __name__ == '__main__':
    unittest.main()
