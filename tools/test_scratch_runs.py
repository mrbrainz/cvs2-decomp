from concurrent.futures import ThreadPoolExecutor
import json
from pathlib import Path
import tempfile
import unittest
import scratch_runs as runs


class RunTests(unittest.TestCase):
    def test_lifecycle_and_concurrent_creation(self):
        with tempfile.TemporaryDirectory() as tmp:
            root=Path(tmp)
            with ThreadPoolExecutor(4) as pool:
                paths=list(pool.map(lambda _: runs.create('test',repo=root,settings={'api_token':'SECRET','attempts':2}), range(8)))
            self.assertEqual(len(set(paths)),8)
            run=paths[0]; self.assertNotIn('SECRET',(run/'run.json').read_text())
            runs.pin(run); self.assertTrue(runs.read(run)['pinned'])
            (run/'best.c').write_text('draft')
            runs.artifact(run,run/'best.c','draft')
            with self.assertRaises(ValueError): runs.artifact(run,root/'escape')
            runs.finish(run,outcome={'best':'best.c'})
            self.assertEqual(runs.read(run)['status'],'completed')
            self.assertEqual(runs.read(run)['artifacts'][0]['retention'],'draft')

    def test_failure_and_symlink(self):
        with tempfile.TemporaryDirectory() as tmp:
            root=Path(tmp)
            with self.assertRaises(RuntimeError):
                with runs.operation('fail',repo=root) as path:
                    raise RuntimeError('secret error payload')
            self.assertEqual(runs.read(path)['status'],'failed')
            self.assertNotIn('secret error payload',(path/'run.json').read_text())
            link=root/'link'; link.symlink_to(path,target_is_directory=True)
            with self.assertRaises(ValueError): runs.read(link)


class EphemeralScopeTests(unittest.TestCase):
    """R145: attempt work directories live under the OS temp area and vanish on exit."""

    def test_cleaning_scope_deletes_tree_and_keeps_compact_record(self):
        import os, sqlite3
        with tempfile.TemporaryDirectory() as tmp:
            repo = Path(tmp)
            with runs.scope('ladder', repo=repo) as run:
                self.assertTrue(str(run).startswith(str(runs.WORK_ROOT / runs.WORK_PREFIX)))
                with runs.scope('cpu-tier', 'tu/f', repo) as child:
                    (child / 'cache/x.o').write_text('obj')
                    self.assertTrue(child.is_relative_to(run))
                    with runs.locked(child) as data:
                        data['result'] = {'score': 3}
                runs.release_children()
                self.assertFalse((run / 'operations').exists())
                self.assertTrue((run / 'run.json').exists())
            self.assertFalse(run.exists())
            self.assertFalse((repo / 'try/runs').exists())  # nothing persistent under try/
            con = sqlite3.connect(repo / 'try/matching/matching.db')
            rows = con.execute('SELECT purpose,status FROM runs ORDER BY purpose').fetchall()
            self.assertEqual(rows, [('cpu-tier', 'completed'), ('ladder', 'completed')])
            summary = json.loads(con.execute("SELECT summary_json FROM runs WHERE purpose='cpu-tier'").fetchone()[0])
            self.assertEqual(summary['result'], {'score': 3})

    def test_non_cleaning_scope_and_keep_flag_retain_directory(self):
        import os
        from unittest.mock import patch
        with tempfile.TemporaryDirectory() as tmp:
            with runs.scope('model-attempts', 'tu/f', Path(tmp)) as run:
                (run / 'targets/best.c').parent.mkdir(exist_ok=True); (run / 'targets/best.c').write_text('c')
            self.assertTrue((run / 'targets/best.c').exists())  # its draft path escapes to the caller
            import shutil; shutil.rmtree(run)
            with patch.dict(os.environ, {'MATCH_KEEP_WORK': '1'}), runs.scope('ladder', repo=Path(tmp)) as kept:
                pass
            self.assertTrue(kept.exists())
            shutil.rmtree(kept)

    def test_failed_scope_still_deleted_and_recorded(self):
        import sqlite3
        with tempfile.TemporaryDirectory() as tmp:
            with self.assertRaises(RuntimeError):
                with runs.scope('ladder-permute', 'tu/f', Path(tmp)) as run:
                    raise RuntimeError('boom')
            self.assertFalse(run.exists())
            status = sqlite3.connect(Path(tmp) / 'try/matching/matching.db').execute('SELECT status FROM runs').fetchone()[0]
            self.assertEqual(status, 'failed')


if __name__=='__main__': unittest.main()
