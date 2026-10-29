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


if __name__=='__main__': unittest.main()
