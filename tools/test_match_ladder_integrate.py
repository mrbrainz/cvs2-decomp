"""Integration transaction tests: real scratch git history, fake compiler/apply gates."""
import json
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest
from unittest.mock import patch

import match_ladder_integrate as I


class IntegrationFixture(unittest.TestCase):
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


class IntegrationTests(IntegrationFixture):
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




class AcrossRunsTests(IntegrationFixture):
    def test_dedupe_marks_all_origins(self):
        newer = self.root / 'try/ladder/new/state.json'
        newer.parent.mkdir()
        newer.write_text(json.dumps(self.records))
        paths = I.states(self.root)
        selected = I.candidates(self.root, paths)
        self.assertEqual(len(selected), 2)
        self.assertEqual(len(selected['pl00/f']['origins']), 2)
        result = I.integrate(self.root, paths)
        self.assertEqual(len(result['integrated']), 2)
        for path in paths:
            self.assertEqual(json.loads(path.read_text())['pl00/f']['integrated']['commit'], result['commit'])

    def test_already_integrated_and_library_skipped(self):
        (self.root / 'src/pl00.c').write_text('void f(void) {}\nINCLUDE_ASM("asm/nonmatchings/pl00", g);\n')
        (self.root / 'src/lobby.c').write_text('INCLUDE_ASM("asm/nonmatchings/lobby", h);\n')
        self.records['lobby/h'] = dict(best_score=0, best='unused.c')
        self.path.write_text(json.dumps(self.records))
        self.assertEqual(list(I.candidates(self.root, [self.path])), ['pl00/g'])

    def test_rejected_draft_needs_fix_until_draft_or_source_changes(self):
        """A rejection leaves the outstanding count; a new draft or TU edit makes it eligible again."""
        tried = {t: i['draft'] for t, i in I.candidates(self.root, [self.path]).items()}
        I.mark_rejected(self.root, [self.path], {'pl00/f': 'Apply did not pass'}, tried)
        needs_fix = {}
        self.assertEqual(list(I.candidates(self.root, [self.path], needs_fix)), ['pl00/g'])
        self.assertEqual(needs_fix, {'pl00/f': 'Apply did not pass'})
        newer = self.path.with_name('newer.json')
        newer.write_text(json.dumps({'pl00/f': dict(best_score=0, best='newer.c')}))
        needs_fix = {}
        self.assertEqual(I.candidates(self.root, [newer, self.path], needs_fix)['pl00/f']['draft'], 'newer.c')
        self.assertEqual(needs_fix, {})
        p = self.root / 'src/pl00.c'
        p.write_text('/* edited */\n' + p.read_text())
        self.assertIn('pl00/f', I.candidates(self.root, [self.path]))

    def test_rejection_reasons_are_readable(self):
        log = self.root / 'try/x.rescore.log'
        log.parent.mkdir(parents=True, exist_ok=True)
        log.write_text("### mwcceppc Compiler:\n#      In: tu.c\n#    From: tu.c\n# ---------\n#     12:     f(arg1);\n"
                       "#   Error:       ^^^^\n#   illegal implicit conversion from 'struct PLW *' to\n#   'int'\n\n"
                       "Errors caused tool to abort.\ncompile\n")
        self.assertEqual(I.readable(self.root, f'{sys.executable} failed (1); see {log}'),
                         "Does not compile in its source file: illegal implicit conversion from 'struct PLW *' to 'int'"
                         ' (log: try/x.rescore.log)')
        log.write_text('pl00/f: 2 diff lines\n')
        self.assertEqual(I.readable(self.root, f'Not MATCH in current TU; see {log}'),
                         'Not a match in its source file (2 diff lines) (log: try/x.rescore.log)')
        self.assertEqual(I.readable(self.root, 'Switch-table migration needs manual integration.'),
                         'Switch-table migration needs manual integration.')

    def test_rejection_marks_only_the_tried_draft(self):
        older = self.path.with_name('older.json')
        older.write_text(json.dumps({'pl00/f': dict(best_score=0, best='older.c')}))
        tried = {t: i['draft'] for t, i in I.candidates(self.root, [self.path, older]).items()}
        I.mark_rejected(self.root, [self.path, older], {'pl00/f': 'compile'}, tried)
        self.assertNotIn('integration_failed', json.loads(older.read_text())['pl00/f'])
        self.assertEqual(I.candidates(self.root, [self.path, older])['pl00/f']['draft'], 'older.c')

    def test_newest_draft_wins(self):
        newer = self.path.with_name('newer.json')
        newer.write_text(json.dumps({'pl00/f': dict(best_score=0, best='newer.c')}))
        selected = I.candidates(self.root, [newer, self.path])
        self.assertEqual(selected['pl00/f']['draft'], 'newer.c')

    def test_changed_tu_rescored_before_apply(self):
        p = self.root / 'src/pl00.c'
        p.write_text('/* TU changed since ladder match */\n' + p.read_text())
        self.git('add', 'src/pl00.c')
        self.git('commit', '-qm', 'changed TU')
        self.failed_score = {'pl00/f', 'pl00/g'}
        with patch.object(I, 'score', side_effect=self.score) as rescore:
            result = self.integrate()
        self.assertEqual(rescore.call_count, 2)
        self.assertEqual(result['integrated'], [])
        self.assertEqual(len(result['failed']), 2)
        self.assertEqual(I.count(self.root), 2)
        self.assert_released()


class LegacyRunTests(IntegrationFixture):
    def test_live_manifest_refuses_and_dead_pid_does_not(self):
        import os
        p = self.root / 'try/runs/legacy/run.json'
        p.parent.mkdir(parents=True)
        p.write_text(json.dumps(dict(purpose='ladder', status='running', pid=os.getpid())))
        self.assertEqual(len(I.active_runs(self.root)), 1)
        with self.assertRaisesRegex(ValueError, 'A ladder run is active'):
            self.integrate()
        p.write_text(json.dumps(dict(purpose='ladder', status='running', pid=2147483647)))
        self.assertEqual(I.active_runs(self.root), [])
        self.assertEqual(len(self.integrate()['integrated']), 2)

if __name__ == '__main__':
    unittest.main()


class ApplyReasonParsing(unittest.TestCase):
    def test_reads_rejected_lines_from_apply_log(self):
        with tempfile.TemporaryDirectory() as folder:
            log = Path(folder) / 'apply.log'
            log.write_text("[1/1] tu 0/2 ok\nf: REJECTED draft could not be spliced into the TU\n"
                           "g: REJECTED compile error: Error: bad\nh: REJECTED build not byte-identical: 4 differing bytes, first in k\n")
            self.assertEqual(I.apply_reasons(log), {
                'f': 'draft could not be spliced into the TU', 'g': 'compile error: Error: bad',
                'h': 'build not byte-identical: 4 differing bytes, first in k'})
            self.assertEqual(I.apply_reasons(Path(folder) / 'missing.log'), {})


class SourceStatus(unittest.TestCase):
    DEF = "int f(int a) {\n    return a;\n}\n"
    ASM = 'INCLUDE_ASM("asm/nonmatchings/tu", f);\n'

    def status(self, work, head, log='abc1234\n'):
        with tempfile.TemporaryDirectory() as folder:
            (Path(folder) / 'src').mkdir()
            (Path(folder) / 'src/tu.c').write_text(work)
            calls = []
            def git(*args):
                calls.append(args)
                return head if args[0] == 'show' else log
            return I.source_status(folder, 'tu/f', git), calls

    def test_historical_commit_without_marker(self):
        self.assertEqual(self.status(self.DEF, self.DEF)[0], dict(state='committed', commit='abc1234'))

    def test_uncommitted_replacement(self):
        result, calls = self.status(self.DEF, self.ASM)
        self.assertEqual(result, dict(state='uncommitted'))
        self.assertEqual([c[0] for c in calls], ['show'])

    def test_genuine_unmatched_candidate_is_not_committed(self):
        self.assertIsNone(self.status(self.ASM, self.ASM)[0])

    def test_historical_commit_stays_excluded_from_integration(self):
        with tempfile.TemporaryDirectory() as folder:
            (Path(folder) / 'src').mkdir()
            (Path(folder) / 'src/tu.c').write_text(self.DEF)
            state = Path(folder) / 'state.json'
            state.write_text(json.dumps({'tu/f': dict(target='tu/f', best_score=0, best='x.c', tiers={})}))
            self.assertEqual(I.candidates(folder, [state]), {})

    def test_adapter_rows_carry_source_state(self):
        from unittest.mock import patch
        from match_dashboard_cvs2 import Cvs2Adapter
        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            (root / 'CONTEXT.md').write_text('| Match | Matching / automatch | files | – | free |\n')
            (root / 'src').mkdir()
            (root / 'src/tu.c').write_text(self.DEF)
            run = root / 'try/ladder/r1'
            run.mkdir(parents=True)
            rec = lambda t, **k: dict(target=t, best_score=0, tiers={}, **k)
            (run / 'state.json').write_text(json.dumps({'tu/f': rec('tu/f'), 'tu/g': rec('tu/g', integrated=dict(commit='z'))}))
            adapter = Cvs2Adapter(root)
            with patch.object(I, 'source_status', return_value=dict(state='committed', commit='abc1234')) as source:
                rows = {r['target']: r for r in adapter.ladder_status()['rows']}
            self.assertEqual(rows['tu/f']['source'], dict(state='committed', commit='abc1234'))
            self.assertNotIn('source', rows['tu/g'])
            self.assertEqual(source.call_count, 1)
