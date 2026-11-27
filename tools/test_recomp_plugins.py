#!/usr/bin/env python3
"""P141/P114: build and run port/recomp/test_plugins.cpp (plugin manifests, enabled list) and test_texpack.cpp
(texture pack loader) on generated fixtures."""
import platform
import subprocess
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
RECOMP = ROOT / 'port/recomp'


def build_and_run(test, sources, tmp):
    exe = Path(tmp) / test
    libs = ['-lz'] + ([] if platform.system() == 'Darwin' else ['-lcrypto'])
    subprocess.run(['c++', '-std=c++17', '-O1', '-Wall', *[str(RECOMP / s) for s in sources],
                    str(RECOMP / f'{test}.cpp'), '-o', str(exe), *libs], check=True)
    return subprocess.run([str(exe), str(Path(tmp) / 'fixtures')], capture_output=True, text=True)


class PluginLoaderTest(unittest.TestCase):
    def test_plugins(self):
        with tempfile.TemporaryDirectory() as tmp:
            out = build_and_run('test_plugins', ['plugins.cpp'], tmp)
            self.assertEqual(out.returncode, 0, out.stderr)
            self.assertIn('test_plugins: OK', out.stdout)

    def test_texpack(self):
        with tempfile.TemporaryDirectory() as tmp:
            out = build_and_run('test_texpack', ['plugins.cpp', 'sha256.cpp', 'texpack.cpp', 'png_read.cpp'], tmp)
            self.assertEqual(out.returncode, 0, out.stderr)
            self.assertIn('test_texpack: OK', out.stdout)


if __name__ == '__main__':
    unittest.main()
