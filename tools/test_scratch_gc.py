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

    def test_legacy_m2c_cache_requires_header_and_unreferenced_path(self):
        folder=self.root/'try/am/w123'; folder.mkdir(parents=True)
        sidecar=folder/'ctx.h.m2c'; sidecar.write_bytes(b'cached parsed types')
        self.assertFalse(gc.plan(self.root,0)['candidates'])
        header=folder/'ctx.h'; header.write_text('types')
        p=gc.plan(self.root,0); self.assertEqual(len(p['candidates']),1)
        self.assertEqual(p['candidates'][0]['path'],'am/w123/ctx.h.m2c')
        (self.root/'docs').mkdir(); ref=self.root/'docs/evidence.md'
        ref.write_text('`try/am/w123/ctx.h.m2c`')
        self.assertFalse(gc.plan(self.root,0)['candidates'])
        with self.assertRaises(ValueError): gc.apply(p,p['approval_id'])
        self.assertTrue(sidecar.exists()); self.assertTrue(header.exists())

    def test_shared_context_cache_reachability(self):
        import scratch_context_cache as cache
        src=self.root/'header.h'; src.write_text('header')
        store=self.root/'try/cache/contexts'
        with cache.context(store,src,'tool',[]) as header:
            header.with_suffix('.h.m2c').write_text('parsed')
        p=gc.plan(self.root,0)
        self.assertEqual(len(p['candidates']),3)
        self.assertFalse(any(r['path'].endswith('cache.lock') for r in p['candidates']))
        (self.root/'docs').mkdir(); ref=self.root/'docs/context.md'
        ref.write_text('`try/'+str(header.relative_to(self.root/'try'))+'`')
        self.assertFalse(gc.plan(self.root,0)['candidates'])
        with self.assertRaises(ValueError): gc.apply(p,p['approval_id'])


if __name__=='__main__': unittest.main()
