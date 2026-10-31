"""Integration transaction tests: real scratch git history, fake compiler/apply gates."""
import json
from pathlib import Path
import subprocess
import tempfile
import unittest
from unittest.mock import patch

import match_ladder_integrate as I


class IntegrationTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        for name in ('src', 'docs', 'try/am', 'try/ladder/old'):
            (self.root / name).mkdir(parents=True)
        (self.root / 'CONTEXT.md').write_text(
            f'{I.MATCH} files | – | free |\n{I.DOCS} files | – | free |\n- Last updated yesterday\n')
        (self.root / 'docs/HISTORY.md').write_text('# History\n')
        (self.root / 'src/pl00.c').write_text('INCLUDE_ASM("asm/nonmatchings/pl00", f);\nINCLUDE_ASM("asm/nonmatchings/pl00", g);\n')
        self.original = (self.root / 'src/pl00.c').read_bytes()
        self.path = self.root / 'try/ladder/old/state.json'
        self.records = {}
        for fn in ('f', 'g'):
            draft = self.path.with_name(fn + '.c')
            draft.write_text(f'void {fn}(void) {{}}\n')
            self.records['pl00/' + fn] = dict(best_score=0, best=str(draft), tiers={})
        self.path.write_text(json.dumps(self.records))
        self.git('init', '-q')
        self.git('config', 'user.name', 'Test')
        self.git('config', 'user.email', 'test@example.invalid')
        self.git('add', 'CONTEXT.md', 'docs/HISTORY.md', 'src/pl00.c')
        self.git('commit', '-qm', 'initial')
        self.failed_apply = set()
        self.failed_score = set()
        self.gate_calls = []
        self.real_command = I.command
        self.addCleanup(patch.stopall)
        patch.object(I, 'command', side_effect=self.command).start()
        patch.object(I, 'score', side_effect=self.score).start()
        patch.object(I, 'build', side_effect=self.build).start()
        patch.object(I, 'has_tables', return_value=False).start()

    def git(self, *args):
        return subprocess.run(['git', *args], cwd=self.root, check=True, capture_output=True, text=True).stdout

    def command(self, root, args, log=None):
        if 'tools/automatch.py' in args:
            for target in self.records:
                if target in self.failed_apply:
                    continue
                tu, fn = target.split('/')
                p = self.root / 'src' / (tu + '.c')
                p.write_text(p.read_text().replace(f'INCLUDE_ASM("asm/nonmatchings/{tu}", {fn});', f'void {fn}(void) {{}}'))
            return ''
        return self.real_command(root, args, log)

    def score(self, root, target, draft, log):
        if target in self.failed_score:
            raise ValueError('prototype mismatch')

    def build(self, root, log):
        self.gate_calls.append(Path(log).name)

    def integrate(self):
        return I.integrate(self.root, [self.path])

    def assert_released(self):
        for marker in (I.MATCH, I.DOCS):
            self.assertEqual(I.row((self.root / 'CONTEXT.md').read_text(), marker)[2], 'free')
        self.assertEqual(self.git('status', '--porcelain', '--untracked-files=no'), '')

    def test_success_commits_marks_state_and_handoff(self):
        result = self.integrate()
        self.assertEqual(result['integrated'], ['pl00/f', 'pl00/g'])
        self.assertTrue(result['commit'])
        self.assertEqual(I.count(self.root), 0)
        self.assertEqual(json.loads(self.path.read_text())['pl00/f']['integrated']['commit'], result['commit'])
        self.assertIn('2 -> 0 INCLUDE_ASM', self.git('log', '-1', '--format=%B'))
        self.assertIn('pl00/f', (self.root / 'docs/HISTORY.md').read_text())
        self.assertEqual(self.gate_calls, ['baseline', 'final'])
        self.assert_released()

    def test_partial_apply_lists_failure(self):
        self.failed_apply = {'pl00/g'}
        result = self.integrate()
        self.assertEqual(result['integrated'], ['pl00/f'])
        self.assertIn('pl00/g', result['failed'])
        self.assertEqual(I.count(self.root), 1)
        self.assert_released()

    def test_rescore_failure_skips_without_guessing(self):
        self.failed_score = {'pl00/f', 'pl00/g'}
        result = self.integrate()
        self.assertEqual(len(result['failed']), 2)
        self.assertIsNone(result['commit'])
        self.assertEqual((self.root / 'src/pl00.c').read_bytes(), self.original)
        self.assert_released()

    def test_final_build_failure_restores_source_and_scratch(self):
        draft = self.root / 'try/am/f.c'
        draft.write_text('previous draft')
        (self.root / 'try/am/results.txt').write_text('f pl00 diff=4\n')
        def fail(root, log):
            if Path(log).name == 'final':
                raise ValueError('byte equality failed')
        with patch.object(I, 'build', side_effect=fail):
            with self.assertRaisesRegex(ValueError, 'byte equality'):
                self.integrate()
        self.assertEqual((self.root / 'src/pl00.c').read_bytes(), self.original)
        self.assertEqual(draft.read_text(), 'previous draft')
        self.assertEqual((self.root / 'try/am/results.txt').read_text(), 'f pl00 diff=4\n')
        self.assertNotIn('integrated', json.loads(self.path.read_text())['pl00/f'])
        self.assert_released()

    def test_foreign_row_refused(self):
        I.set_row(self.root, I.MATCH, 'other', 'claimed')
        with self.assertRaisesRegex(ValueError, 'claimed by other'):
            self.integrate()
        self.assertEqual(self.gate_calls, [])

    def test_active_worker_refused(self):
        folder = self.root / 'try/matching'
        folder.mkdir(parents=True)
        (folder / 'queue.json').write_text(json.dumps({'tasks': {'pl00/f': {'status': 'running'}}}))
        with self.assertRaisesRegex(ValueError, 'Queue work is active'):
            self.integrate()

    def test_shared_reader_refused(self):
        with I.matching.Queue(self.root / 'try/matching').integration(shared=True):
            with self.assertRaisesRegex(ValueError, 'lock busy'):
                self.integrate()

    def test_nothing_to_integrate(self):
        self.path.write_text('{}')
        before = self.git('rev-parse', 'HEAD')
        self.assertEqual(self.integrate()['integrated'], [])
        self.assertEqual(self.git('rev-parse', 'HEAD'), before)
        self.assertEqual(self.gate_calls, [])

    def test_dirty_source_refused(self):
        (self.root / 'src/pl00.c').write_text('WIP')
        with self.assertRaisesRegex(ValueError, 'Tracked changes'):
            self.integrate()

    def test_commit_hook_failure_restores_source(self):
        original_commit = I.commit
        def fail(root, message, paths):
            if message.startswith('match: Auto-match'):
                raise ValueError('hook failed')
            return original_commit(root, message, paths)
        with patch.object(I, 'commit', side_effect=fail):
            with self.assertRaisesRegex(ValueError, 'hook failed'):
                self.integrate()
        self.assertEqual((self.root / 'src/pl00.c').read_bytes(), self.original)
        self.assert_released()

    def test_tables_reported_without_apply(self):
        with patch.object(I, 'has_tables', return_value=True):
            result = self.integrate()
        self.assertEqual(len(result['failed']), 2)
        self.assertEqual(I.count(self.root), 2)
        self.assert_released()


if __name__ == '__main__':
    unittest.main()
