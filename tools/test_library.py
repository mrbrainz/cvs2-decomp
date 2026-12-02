#!/usr/bin/env python3
"""config/library_tus.txt is the one game/library list: tools/library.py reads it, and no tool keeps a copy."""
import re
import subprocess
import tempfile
import unittest
from pathlib import Path

import library

ROOT = Path(__file__).resolve().parent.parent


class LibraryFileTests(unittest.TestCase):
    def test_every_entry_is_a_real_tu(self):
        tus = set(re.findall(r', c, (\w+)\]', (ROOT / 'config/cvs2.yaml').read_text()))
        self.assertEqual(sorted(library.TUS - tus), [], 'config/library_tus.txt names a TU config/cvs2.yaml lacks')

    def test_known_decisions(self):
        for tu in ('sprint', 'crt0', 'lobby', 'rfu000', 'setresult', 'kputchar'):
            self.assertTrue(library.is_library_tu(tu), tu)
        for tu in ('pl_2BD270', 'adns', 'ef_2C4190'):
            self.assertFalse(library.is_library_tu(tu), tu)
        self.assertTrue(library.is_library('adns', 'ADNS_Initialize'))
        self.assertTrue(library.is_library_target('game/sceCdRead'))
        self.assertFalse(library.is_library_fn('scene_draw'))

    def test_root_defaults_to_repo(self):  # match_progress passes root=None from its CLI
        self.assertEqual(library.tus(None), library.TUS)
        self.assertEqual(library.tus(), library.TUS)
        self.assertEqual(library.tus('/nonexistent'), frozenset())
        self.assertEqual(library.load('/nonexistent'), (frozenset(), None))  # match_progress on an empty checkout

    def test_parse(self):
        with tempfile.TemporaryDirectory() as d:
            (Path(d) / 'config').mkdir()
            (Path(d) / library.FILE).write_text('# c\nadx_1  # trailing\n\nfn SVM_|foo_\n')
            tus, fn = library.load(d)
            self.assertEqual(tus, {'adx_1'})
            self.assertTrue(fn.match('foo_bar') and not fn.match('xfoo_'))
            (Path(d) / library.FILE).write_text('adx-1\n')
            with self.assertRaises(ValueError):
                library.load(d)


class SingleSourceTests(unittest.TestCase):
    """A second list is how the dashboard came to count sprint as game code (2026-12-01)."""

    def tracked(self):
        out = subprocess.run(['git', 'ls-files', 'tools', 'port/tools'], cwd=ROOT, capture_output=True, text=True,
                             check=True, stdin=subprocess.DEVNULL).stdout.split()
        skip = ('tools/libmatch/', 'tools/test_library.py', 'tools/dashboard-tauri/target/')
        return [p for p in out if p.endswith(('.py', '.rs', '.mjs', '.js')) and not p.startswith(skip)]

    def test_no_tool_keeps_its_own_list(self):
        # Several library TU names in one line or literal: the shape of a copied list.
        names = ('kputchar', 'init_11A580', 'supplement', 'setresult', 'rfu000', 'sprintf', 'udivdi3')
        offenders = []
        for p in self.tracked():
            for n, line in enumerate((ROOT / p).read_text(errors='replace').splitlines(), 1):
                if sum(name in line for name in names) >= 3 or re.search(r'adxps2\|', line):
                    offenders.append(f'{p}:{n}')
        self.assertEqual(offenders, [], 'read config/library_tus.txt (tools/library.py / core/src/library.rs) instead')

    def test_rust_core_reads_the_file(self):
        rs = (ROOT / 'tools/dashboard-tauri/core/src/library.rs').read_text()
        self.assertIn('"config/library_tus.txt"', rs)


if __name__ == '__main__':
    unittest.main()
