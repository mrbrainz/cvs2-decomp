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

    def test_context_cache_reference_protects_only_its_entry(self):
        import scratch_context_cache as cache
        entries=[]
        for i in range(2):
            src=self.root/f'header{i}.h'; src.write_text(f'header {i}')
            with cache.context(self.root/'try/cache/contexts',src,'tool',[]) as header:
                entries.append(header.parent)
        (self.root/'docs').mkdir()
        (self.root/'docs/context.md').write_text('`try/'+str(entries[0].relative_to(self.root/'try'))+'`')
        kept={r['cache_entry'] for r in gc.plan(self.root,0)['candidates']}
        self.assertEqual(kept,{str(entries[1].relative_to(self.root/'try'))})


class LegacyGCTests(unittest.TestCase):
    def setUp(self):
        import match_db
        self.tmp=tempfile.TemporaryDirectory(); self.addCleanup(self.tmp.cleanup)
        self.root=Path(self.tmp.name).resolve(); self.t=self.root/'try'
        self.ps=patch.object(inv,'processes',return_value={'known':True,'matching_pids':[]}); self.ps.start(); self.addCleanup(self.ps.stop)
        for d in ('daemon-a','matching/attempt-1','runs/r1','ladder/old','dashboard-local/x','am/w123'):
            (self.t/d).mkdir(parents=True); (self.t/d/'f.txt').write_text('x'*100)
        (self.t/'am/results.txt').write_text('f tu MATCH 4\n'); (self.t/'am/keep.c').write_text('draft'); (self.t/'ladder/state.json').write_text('{}')
        (self.t/'dashboard-local/run.lock').write_text('')
        self.db=self.t/'matching'
        match_db.connect(self.db/'matching.db').close()
        self.match_db=match_db

    def cutover(self):
        con=self.match_db.connect(self.db/'matching.db'); con.execute("INSERT OR REPLACE INTO meta VALUES('cutover','now')"); con.close()

    def test_requires_cutover_then_plans_exact_set_and_keeps_drafts(self):
        p=gc.legacy_plan(self.root,0); self.assertTrue(p['blockers']); self.assertEqual(p['candidates'],[])
        self.cutover(); p=gc.legacy_plan(self.root,0)
        paths={c['path'] for c in p['candidates']}
        self.assertEqual(paths,{'daemon-a','matching/attempt-1','runs/r1','ladder/old','ladder/state.json','dashboard-local/x',
                                'am/results.txt','am/w123'})
        self.assertNotIn('am/keep.c',paths); self.assertNotIn('dashboard-local/run.lock',paths)
        with self.assertRaises(ValueError): gc.legacy_apply(p,'wrong')
        r=gc.legacy_apply(p,p['approval_id']); self.assertEqual(len(r['removed']),8)
        self.assertTrue((self.t/'am/keep.c').exists()); self.assertFalse((self.t/'daemon-a').exists())
        self.assertEqual(gc.legacy_plan(self.root,0)['candidates'],[])

    def test_referenced_draft_blocks_its_directory_until_backfilled(self):
        self.cutover()
        with self.match_db.tasks_state(self.db) as s:
            s['tasks']['tu/a']={'status':'available','history':[],'seed':{'draft':str(self.t/'runs/r1/f.txt'),'score':2}}
        paths={c['path'] for c in gc.legacy_plan(self.root,0)['candidates']}
        self.assertNotIn('runs/r1',paths); self.assertIn('daemon-a',paths)
        self.match_db.backfill_drafts(self.db)
        self.assertIn('runs/r1',{c['path'] for c in gc.legacy_plan(self.root,0)['candidates']})

    def test_active_claim_and_changed_candidate_stop_apply(self):
        self.cutover(); p=gc.legacy_plan(self.root,0)
        (self.t/'daemon-a'/'new.txt').write_text('changed')
        with self.assertRaises(ValueError): gc.legacy_apply(p,p['approval_id'])
        self.assertTrue((self.t/'daemon-a').exists())
        with self.match_db.tasks_state(self.db) as s:
            s['tasks']['tu/a']={'status':'claimed','history':[]}
        self.assertTrue(gc.legacy_plan(self.root,0)['blockers'])


if __name__=='__main__': unittest.main()
