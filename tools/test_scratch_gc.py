import json
import os
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch
import scratch_gc as gc
import scratch_inventory as inv
import scratch_runs as runs


class GCTests(unittest.TestCase):
    def setUp(self):
        self.tmp=tempfile.TemporaryDirectory(); self.addCleanup(self.tmp.cleanup)
        self.root=Path(self.tmp.name).resolve(); (self.root/'try').mkdir()
        self.ps=patch.object(inv,'processes',return_value={'known':True,'matching_pids':[]}); self.ps.start(); self.addCleanup(self.ps.stop)

    def fixture(self):
        empty=self.root/'try/daemon-empty'; empty.mkdir()
        unknown=self.root/'try/valuable.c'; unknown.write_text('keep')
        run=runs.create('test',repo=self.root); f=run/'cache/object.o'; f.write_text('cache'); runs.artifact(run,f,'cache'); runs.finish(run)
        return empty,run,f

    def test_approved_exact_plan_and_idempotence(self):
        empty,run,f=self.fixture(); p=gc.plan(self.root,0)
        self.assertEqual(len(p['candidates']),2)
        with self.assertRaises(ValueError): gc.apply(p,'wrong')
        result=gc.apply(p,p['approval_id']); self.assertEqual(len(result['removed']),2)
        self.assertFalse(empty.exists()); self.assertFalse(f.exists()); self.assertTrue((self.root/'try/valuable.c').exists())
        self.assertEqual(gc.plan(self.root,0)['candidates'],[])
        with self.assertRaises(ValueError): gc.apply(p,p['approval_id'])

    def test_pin_and_race_prevent_all_deletion(self):
        empty,run,f=self.fixture(); p=gc.plan(self.root,0); runs.pin(run)
        with self.assertRaises(ValueError): gc.apply(p,p['approval_id'])
        self.assertTrue(empty.exists()); self.assertTrue(f.exists())
        self.assertEqual(len(gc.plan(self.root,0)['candidates']),1)

    def test_active_unknown_references_and_symlink(self):
        empty,run,f=self.fixture()
        (self.root/'docs').mkdir(); (self.root/'docs/evidence.md').write_text('`try/'+str(f.relative_to(self.root/'try'))+'`')
        self.assertEqual(len(gc.plan(self.root,0)['candidates']),1)
        with patch.object(inv,'processes',return_value={'known':False,'matching_pids':[]}): self.assertTrue(gc.plan(self.root,0)['blockers'])
        with patch.object(inv,'processes',return_value={'known':True,'matching_pids':[123]}): self.assertTrue(gc.plan(self.root,0)['blockers'])
        (self.root/'try/matching').mkdir(); (self.root/'try/matching/queue.json').write_text(json.dumps({'tasks':{'tu/f':{'status':'claimed'}}}))
        self.assertTrue(gc.plan(self.root,0)['blockers'])
        (self.root/'try/escape').symlink_to(self.root/'docs',target_is_directory=True)
        with self.assertRaises(ValueError): gc.safe_path(self.root/'try','escape/evidence.md')


if __name__=='__main__': unittest.main()
