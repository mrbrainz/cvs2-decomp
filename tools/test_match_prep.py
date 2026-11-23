"""R230: match_prep.py apply (exact-once edits, gate, commit alone, restore on failure). No compiler, no disc."""
import os
from pathlib import Path
import subprocess
import tempfile
import unittest
from unittest import mock

import match_prep as mp

TU = 'void callee();\nINCLUDE_ASM("asm/nonmatchings/tu", f);\nvoid g(void) { callee(1); }\n'
ROW = '| Match | Matching / automatch | src/*.c | {owner} | {status} |\n'


class Apply(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name)
        (self.root / 'src').mkdir()
        (self.root / 'src/tu.c').write_text(TU)
        self.context('–', 'free')
        for args in (['init', '-q'], ['config', 'user.email', 't@example.com'], ['config', 'user.name', 't'],
                     ['add', 'src/tu.c', 'CONTEXT.md'], ['commit', '-q', '-m', 'init']):
            subprocess.run(['git', *args], cwd=self.root, check=True, capture_output=True)
        self.gate_calls = []

    def context(self, owner, status):
        (self.root / 'CONTEXT.md').write_text(ROW.format(owner=owner, status=status))

    def gates(self, result=None):
        def run(root, log):
            self.gate_calls.append((root / 'src/tu.c').read_text())
            return result
        return run

    def run_apply(self, specs, gates=None, counts=(978, 978), **kw):
        seq = iter(counts)
        return mp.apply('tu/f', specs, root=self.root, gates=gates or self.gates(),
                        count=lambda root: next(seq), **kw)

    def log(self):
        return subprocess.run(['git', 'log', '--format=%s%n%b', '-1'], cwd=self.root,
                              capture_output=True, text=True).stdout

    def test_applies_gates_and_commits_alone(self):
        (self.root / 'other.txt').write_text('x')
        subprocess.run(['git', 'add', 'other.txt'], cwd=self.root, check=True)  # staged elsewhere: not swept in
        r = self.run_apply(['void callee();=>void callee(s32 a);', 'INCLUDE_ASM=>static void h(void);\\nINCLUDE_ASM'],
                           coauthor='Claude <noreply@anthropic.com>')
        self.assertTrue(r['applied'])
        text = (self.root / 'src/tu.c').read_text()
        self.assertIn('void callee(s32 a);\nstatic void h(void);\nINCLUDE_ASM', text)
        self.assertEqual(self.gate_calls, [text])
        self.assertIn('Match: TU prep for tu/f, +0 matched (978 game INCLUDE_ASM)', self.log())
        self.assertIn('Co-Authored-By: Claude', self.log())
        files = subprocess.run(['git', 'show', '--name-only', '--format=', 'HEAD'], cwd=self.root,
                               capture_output=True, text=True).stdout.split()
        self.assertEqual(files, ['src/tu.c'])

    def test_exact_once(self):
        with self.assertRaisesRegex(mp.PrepError, 'occurs 0 times'):
            self.run_apply(['nothere=>x'])
        with self.assertRaisesRegex(mp.PrepError, 'occurs 2 times'):
            self.run_apply(['callee=>x'])
        with self.assertRaisesRegex(mp.PrepError, 'exactly one'):
            self.run_apply(['no separator'])
        self.assertEqual((self.root / 'src/tu.c').read_text(), TU)
        self.assertEqual(self.gate_calls, [])

    def test_gate_failure_restores(self):
        with self.assertRaisesRegex(mp.PrepError, 'check.py failed'):
            self.run_apply(['void callee();=>void callee(s32 a);'], gates=self.gates('check.py failed'))
        self.assertEqual((self.root / 'src/tu.c').read_text(), TU)
        self.assertIn('init', self.log())

    def test_count_change_refused(self):
        with self.assertRaisesRegex(mp.PrepError, '978 -> 977'):
            self.run_apply(['void callee();=>void callee(s32 a);'], counts=(978, 977))
        self.assertEqual((self.root / 'src/tu.c').read_text(), TU)

    def test_row_and_dirty_tu_refused(self):
        self.context('someone 2026-11-23', 'claimed')
        with mock.patch.dict(os.environ, {'MATCH_ROW_OWNER': ''}), self.assertRaisesRegex(mp.PrepError, 'held by someone'):
            self.run_apply(['void callee();=>void callee(s32 a);'])
        with mock.patch.dict(os.environ, {'MATCH_ROW_OWNER': 'someone 2026-11-23'}):
            (self.root / 'src/tu.c').write_text(TU + '\n')
            with self.assertRaisesRegex(mp.PrepError, 'uncommitted'):
                self.run_apply(['void callee();=>void callee(s32 a);'])

    def test_dry_run_touches_nothing(self):
        r = self.run_apply(['void callee();=>void callee(s32 a);'], dry_run=True)
        self.assertFalse(r['applied'])
        self.assertEqual((self.root / 'src/tu.c').read_text(), TU)
        self.assertEqual(self.gate_calls, [])


if __name__ == '__main__':
    unittest.main()
