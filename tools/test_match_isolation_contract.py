"""Offline tests for isolation-test diagnostics and owned scratch cleanup."""
from pathlib import Path
import json
import subprocess
import tempfile
import unittest
from unittest.mock import patch

import test_match_isolation as isolation


class IsolationContract(unittest.TestCase):
    def test_default_fixture_cleans_success_and_failure(self):
        with tempfile.TemporaryDirectory() as parent:
            with isolation.fixture_directory(parent=parent) as fixture:
                owned = fixture
                (fixture / 'worker').mkdir()
                (fixture / 'worker/evidence').write_text('test')
            self.assertFalse(owned.exists())
            with self.assertRaisesRegex(RuntimeError, 'intentional'):
                with isolation.fixture_directory(parent=parent) as fixture:
                    owned = fixture
                    raise RuntimeError('intentional')
            self.assertFalse(owned.exists())

    def test_keep_scratch_is_explicit(self):
        with tempfile.TemporaryDirectory() as parent:
            with isolation.fixture_directory(keep=True, parent=parent) as fixture:
                owned = fixture
            self.assertTrue(owned.is_dir())

    def test_failed_worker_includes_both_streams(self):
        result = subprocess.CompletedProcess([], 2, 'compiler stdout', 'compiler stderr')
        with patch.object(isolation.subprocess, 'run', return_value=result):
            with self.assertRaises(RuntimeError) as error:
                isolation.run_worker(Path('assignments'), 'worker-a', Path('workers'))
        self.assertIn('exit=2', str(error.exception))
        self.assertIn('compiler stdout', str(error.exception))
        self.assertIn('compiler stderr', str(error.exception))

    def test_expected_failure_retains_diagnostics_and_owned_manifest(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            manifest = root / 'manifest.json'
            manifest.write_text(json.dumps({'run_directory': str(root),
                                             'smoke': 'failed', 'candidates': []}))
            result = subprocess.CompletedProcess([], 1, str(manifest) + '\n', 'preprocessor failed\n')
            with patch.object(isolation.subprocess, 'run', return_value=result) as run:
                with patch('sys.stderr') as stderr:
                    evidence = isolation.run_worker(root / 'assignments', 'worker-a', root,
                                                    expect_failure=True)
            self.assertEqual(evidence['candidates'], [])
            self.assertIn('--run-parent', run.call_args.args[0])
            self.assertEqual(run.call_args.kwargs['stdin'], subprocess.DEVNULL)
            self.assertTrue(stderr.write.called)

    def test_unexpected_success_is_failure(self):
        result = subprocess.CompletedProcess([], 0, 'stdout', 'stderr')
        with patch.object(isolation.subprocess, 'run', return_value=result):
            with self.assertRaisesRegex(RuntimeError, 'exit=0'):
                isolation.run_worker(Path('a'), 'worker-a', Path('b'), expect_failure=True)

    def test_rejects_manifest_outside_owned_fixture(self):
        result = subprocess.CompletedProcess([], 0, '/outside/manifest.json\n', '')
        with patch.object(isolation.subprocess, 'run', return_value=result):
            with self.assertRaisesRegex(RuntimeError, 'Invalid worker evidence'):
                isolation.run_worker(Path('a'), 'worker-a', Path('/owned'))




class SuppliedDraftRetention(unittest.TestCase):
    def test_manifest_draft_retains_exact_scored_source(self):
        import match_worker as worker
        with tempfile.TemporaryDirectory() as folder:
            draft = Path(folder) / 'function.c'
            with patch.object(worker.am, '_score', return_value=('MATCH', 0, 'repaired source\n')):
                self.assertEqual(worker.score_supplied_draft('function', 'original.s', 'input source', draft), 'MATCH')
            self.assertEqual(draft.read_text(), 'repaired source\n')
            with patch.object(worker.am, '_score', return_value=('diff=1', 1, 'near miss\n')):
                self.assertEqual(worker.score_supplied_draft('function', 'original.s', 'input source', draft), 'diff=1')
            self.assertEqual(draft.read_text(), 'near miss\n')

if __name__ == '__main__':
    unittest.main()
