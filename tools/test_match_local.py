"""R90/R91 one-click plans, lifecycle, authoritative funnels and restart identity."""
from contextlib import contextmanager
import json
from pathlib import Path
import tempfile
from types import SimpleNamespace
import unittest
from unittest.mock import Mock, patch

import match_dashboard_cvs2 as adapter_module
import match_daemon as daemon
import match_local as local
import match_local_bench as bench


class LocalTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name)
        for directory in ('src', 'asm/nonmatchings/hr', 'try/matching', 'try/am'):
            (self.root / directory).mkdir(parents=True)
        (self.root / 'CONTEXT.md').write_text('| Match | Matching / automatch | files | – | free |\n')
        (self.root / 'src/hr.c').write_text('INCLUDE_ASM("asm/nonmatchings/hr", fresh);\nINCLUDE_ASM("asm/nonmatchings/hr", old);\nINCLUDE_ASM("asm/nonmatchings/hr", blocked);\n')
        for fn in ('fresh', 'old', 'blocked'):
            (self.root / 'asm/nonmatchings/hr' / (fn+'.s')).write_text('glabel '+fn+'\n  nop\n')
        import match_db
        with match_db.tasks_state(self.root / 'try/matching') as st:
            st['tasks'].update({'hr/old': dict(status='submitted', result='diff=2', history=[]), 'hr/blocked': dict(status='blocked', history=[])})
        self.options = dict(preset='smart', set='tu', tu='hr', count=3, attempts=2, until='23:59', max_calls=4)
        self.adapter = adapter_module.Cvs2Adapter(self.root, local_run=True)
        self.request = dict(self.options, token=self.adapter.local_token)
        self.initial_plan = local.smart_plan(self.root, self.options, ['hr/fresh','hr/old','hr/blocked'])

    def row(self, kind, target='hr/fresh', **kw):
        return dict(session='session', owner='owner', kind=kind, target=target, **kw)

    def manifest(self):
        plan = json.loads(json.dumps(self.initial_plan))
        return dict(session='session', owner='owner', state='completed', started='2026-10-30T10:00:00+00:00',
                    finished='2026-10-30T11:00:00+00:00', stop='exhausted', plan=plan, seeded=['hr/fresh'])

    def write_rows(self, rows):
        import match_db
        for r in rows:
            match_db.append_attempt(self.root / 'try/matching', r)

    def test_plan_read_only_filters_before_limit_and_auto_seeds_exact_set(self):
        import match_db
        before = match_db.read_tasks(self.root / 'try/matching')
        plan = local.smart_plan(self.root, self.options, ['hr/blocked','srd/foo','hr/fresh','hr/old'])
        self.assertEqual(plan['targets'], ['hr/fresh','hr/old'])
        self.assertEqual(plan['to_seed'], ['hr/fresh'])
        self.assertEqual([r['reason'] for r in plan['skipped']], ['queue blocked','library excluded'])
        self.assertEqual(match_db.read_tasks(self.root / 'try/matching'), before)
        self.assertEqual(plan['options']['context'], 'rich')
        self.assertEqual(plan['options']['policy'], 'progress')

    def test_unchanged_parking_skipped_with_exact_rich_fingerprint(self):
        inputs='fingerprint'
        with patch.object(local.scratch_runs, 'fingerprint', return_value=dict(inputs_sha256=inputs)):
            fp=daemon.target_fingerprint('hr/old',[None,None],context='rich',inputs=inputs)
            self.write_rows([self.row('park','hr/old',outcome='parked', limitations='fp='+fp, time='2026-10-30T10:00:00+00:00')])
            plan=local.smart_plan(self.root,self.options,['hr/old','hr/fresh'])
        self.assertEqual(plan['targets'], ['hr/fresh'])
        self.assertIn('parked unchanged',plan['skipped'][0]['reason'])

    def test_guards_invalid_limits_and_seed_failure_stays_visible(self):
        self.assertEqual(self.adapter.local_run_plan(b'{}')[0],403)
        self.assertEqual(self.adapter.local_run_start(json.dumps(dict(self.request,max_calls=-1)).encode())[0],400)
        state=self.adapter.local_run_status()
        self.assertIn('max_calls',state['launch_error'])
        self.assertEqual(self.adapter.local_run_plan(json.dumps(self.request).encode())[0],200)

    def launch(self):
        child=Mock(pid=12345)
        child.poll.return_value=None
        with patch.object(self.adapter,'local_run_status',return_value=dict(active=False,reason=None)), patch.object(adapter_module.subprocess,'Popen',return_value=child) as spawn, patch.object(adapter_module.threading,'Thread') as monitor, patch.object(local.scratch_runs,'fingerprint',return_value=dict(inputs_sha256='inputs')):
            code,response=self.adapter.local_run_start(json.dumps(self.request).encode())
        self.assertEqual(code,200,response)
        self.addCleanup(monitor.call_args.kwargs['args'][2].close)
        return spawn.call_args,response

    def test_one_click_launch_has_plan_caps_and_no_unrequested_commit(self):
        call,response=self.launch()
        cmd=call.args[0]
        for flag,value in (('--prompt-context','rich'),('--retry-policy','progress'),('--max-calls','4'),('--repair-cpu-seconds','120')):
            self.assertEqual(cmd[cmd.index(flag)+1],value)
        self.assertNotIn('--commit',cmd)
        manifest=local.read(self.adapter.local_manifest)
        self.assertEqual(manifest['plan']['to_seed'],['hr/fresh'])
        self.assertEqual(call.kwargs['env']['MATCH_SESSION_ID'],manifest['session'])
        import match_db
        self.assertEqual(match_db.runs_list(self.root / 'try/matching', purpose='pipeline-qwen')[0]['pid'],12345)

    def test_one_click_lifecycle_seeds_then_runs_and_persists_summary(self):
        _,_=self.launch()
        manifest=local.read(self.adapter.local_manifest)
        args=SimpleNamespace(local_run_manifest=str(self.adapter.local_manifest),owner=manifest['owner'],row_owner=None,until='23:59')
        events=[]
        def seed(*cmd,**kwargs): events.append(cmd)
        def run(args,targets):
            self.assertEqual(events[0],('seed','hr/fresh'))
            args.accounting=SimpleNamespace(reason='global-call-cap')
            rows=[dict(self.row('cpu',diff_after=0,tier='tier0'),session=manifest['session'],owner=manifest['owner']),
                  dict(self.row('result',outcome='verified'),session=manifest['session'],owner=manifest['owner'])]
            self.write_rows(rows)
        fake=SimpleNamespace(ROOT=self.root,matching=seed,run_session=run)
        with patch.dict('os.environ',MATCH_SESSION_ID=manifest['session']):
            local.execute(fake,args,manifest['plan']['targets'])
        result=local.read(self.adapter.local_manifest.with_name('summary.json'))
        self.assertEqual(result['totals']['seeded'],1)
        self.assertEqual(result['totals']['cpu_matches'],1)
        self.assertEqual(result['totals']['model_calls'],0)
        self.assertEqual(result['stop'],'global-call-cap')
        self.assertEqual(result['totals']['integrations'],0)  # verified != committed
        with patch.object(adapter_module.threading,'Thread'):
            restored=adapter_module.Cvs2Adapter(self.root)
        self.assertEqual(restored.local_summary()['totals'],result['totals'])

    def test_failed_seeding_never_dispatches_and_error_is_durable(self):
        self.launch()
        manifest=local.read(self.adapter.local_manifest)
        args=SimpleNamespace(local_run_manifest=str(self.adapter.local_manifest),owner=manifest['owner'],row_owner=None,until='23:59')
        fake=SimpleNamespace(ROOT=self.root,matching=Mock(side_effect=RuntimeError('seed failed')),run_session=Mock())
        with patch.dict('os.environ',MATCH_SESSION_ID=manifest['session']), self.assertRaises(RuntimeError):
            local.execute(fake,args,manifest['plan']['targets'])
        fake.run_session.assert_not_called()
        self.assertEqual(local.read(self.adapter.local_manifest)['state'],'failed')
        self.assertIn('seed failed',local.read(self.adapter.local_manifest.with_name('summary.json'))['error'])

    def test_funnel_reads_beyond_64kb_dedupes_resumed_rows_and_filters_other_runs(self):
        rows=[self.row('cpu',tier='tier0',diff_after=0,attempt_id='cpu'),self.row('result',outcome='integrated',attempt_id='result')]
        call=self.row('call','hr/old',tier='local-qwen14b',diff_before=4,diff_after=2,attempt_id='call')
        rows += [dict(call,session='foreign'),dict(call,owner='foreign'),call,call]
        rows += [self.row('policy','hr/old',limitations='x'*1000,attempt_id=str(i)) for i in range(100)]
        rows += [self.row('cpu','hr/old',tier='cpu-repair',diff_before=2,diff_after=1,attempt_id='repair'),self.row('park','hr/old',diff_after=1,limitations='abi-unverified helper',attempt_id='park'),self.row('result','hr/old',outcome='parked',attempt_id='parkresult')]
        self.write_rows(rows)
        result=local.funnel(self.root,self.manifest())
        self.assertEqual(result['totals']['integrations'],1)
        self.assertEqual(result['totals']['model_calls'],1)
        self.assertEqual(result['totals']['model_improvements'],1)
        self.assertEqual(result['totals']['repair_improvements'],1)
        self.assertEqual(result['closest'][0]['diff'],1)
        self.assertEqual(result['closest'][0]['provenance'],'repair')
        self.assertEqual(result['integrations_per_hour'],1)

    def test_exact_candidate_and_integration_failure_are_separate(self):
        self.write_rows([self.row('call',tier='local-qwen14b',diff_after=0,diff_before=2),self.row('result',outcome='rejected',limitations='build gates failed')])
        result=local.funnel(self.root,self.manifest())
        self.assertEqual(result['totals']['exact_candidates'],1)
        self.assertEqual(result['totals']['integrations'],0)
        self.assertEqual(result['totals']['failures'],1)
        self.assertIsNone(result['calls_per_integration'])

    def test_historical_funnels_survive_new_runs_and_restart(self):
        for session in ('first','second'):
            manifest=self.manifest()
            manifest['session']=session
            path=self.root/'work'/session/'run.json'
            local.save(path,manifest)
            local.refresh(self.root,path)
        restored=adapter_module.Cvs2Adapter(self.root)
        self.assertEqual({s['id'] for s in restored.local_history()},{'first','second'})

    def test_restart_never_signals_reused_or_unverifiable_pid(self):
        child=adapter_module.RestoredLocalChild(12345,self.root/'manifest.json')
        with patch.object(adapter_module.subprocess,'run',return_value=SimpleNamespace(returncode=0,stdout='unrelated program')), patch.object(adapter_module.os,'kill') as kill:
            self.assertEqual(child.poll(),0)
            with self.assertRaises(OSError): child.send_signal(2)
            kill.assert_not_called()

    def test_failed_launch_is_latched_across_restart(self):
        with patch.object(self.adapter,'local_run_status',return_value=dict(active=False,reason=None)), patch.object(adapter_module.subprocess,'Popen',side_effect=OSError('launch denied')):
            code,result=self.adapter.local_run_start(json.dumps(self.request).encode())
        self.assertEqual(code,400)
        restored=adapter_module.Cvs2Adapter(self.root)
        self.assertIn('launch denied',restored.local_run_status()['launch_error'])

    def test_elapsed_dispatch_cutoff_prevents_new_model_call(self):
        import time
        seed=self.root/'seed.c'
        seed.write_text('void f(void) {}')
        token=daemon.RUN_DEADLINE.set(time.time()-1)
        try:
            with patch.object(daemon,'bundle',return_value=('prompt',2)),patch.object(daemon,'system_prompt',return_value='system'):
                backend=Mock()
                score,_,_=daemon.attempt_loop('hr/fresh',backend,1,scratch=self.root/'attempt',draft=seed)
            backend.assert_not_called()
            self.assertEqual(score,2)
        finally:
            daemon.RUN_DEADLINE.reset(token)

    def test_pair_prepare_freezes_verified_bytes_without_inference(self):
        (self.root/'try/am/fresh.c').write_text('void fresh(void) {}')
        with patch.object(local.scratch_runs,'fingerprint',return_value=dict(inputs_sha256='source',source_revision='revision')), patch.object(daemon,'ollama_backend') as backend:
            frozen=bench.prepare(['hr/fresh'],self.root/'pair',root=self.root)
        backend.assert_not_called()
        self.assertEqual(frozen['limits']['proposed_max_calls'],4)
        self.assertNotIn('until',frozen['options'])
        self.assertNotIn('max_calls',frozen['options'])
        self.assertEqual(local.read(self.root/'pair/comparison.json')['recommendation'],'keep smart opt-in')
        self.assertEqual((self.root/'pair/seeds/hr/fresh.c').read_bytes(),(self.root/'try/am/fresh.c').read_bytes())

    def test_pair_execute_uses_r86_identity_and_discloses_no_integrations(self):
        (self.root/'try/am/fresh.c').write_text('void fresh(void) {}')
        fingerprint=dict(inputs_sha256='source',source_revision='revision')
        with patch.object(local.scratch_runs,'fingerprint',return_value=fingerprint):
            bench.prepare(['hr/fresh'],self.root/'pair',root=self.root)
            def attempt(target, backend, attempts, scratch, draft, log, progress):
                path=Path(scratch)/'0'/ 'fresh.c'
                path.parent.mkdir(parents=True)
                path.write_text('void fresh(void) {}')
                log(dict(score=0,best=2,rejected=None,tokens_in=10,tokens_out=5,wall_s=.1))
                daemon.CALL_BUDGET.get()['left']-=1
                return 0,path,dict(tokens_in=10,tokens_out=5,cost_usd=0)
            with patch.object(daemon,'attempt_loop',side_effect=attempt),patch.object(daemon,'matching') as queue:
                comparison=bench.execute(self.root/'pair',4,10,backend_factory=lambda: None)
        queue.assert_not_called()
        self.assertEqual(comparison['actual_calls'],2)
        self.assertIsNone(comparison['integrated_matches_per_hour'])
        self.assertEqual(comparison['totals']['a']['exact_model'],1)
        self.assertEqual(comparison['totals']['b']['exact_model'],1)
        self.assertIn('opt-in',comparison['recommendation'])
        self.assertEqual(comparison['options']['a']['max_calls'],2)
        self.assertNotIn('until',comparison['options']['a'])
        dispatch=comparison['dispatch']['a']
        self.assertEqual((dispatch['global_call_cap'],dispatch['arm_call_cap'],dispatch['seconds']),(4,2,10))
        self.assertEqual(dispatch,comparison['dispatch']['b'])
        from datetime import datetime
        self.assertEqual((datetime.fromisoformat(dispatch['deadline_utc'])-datetime.fromisoformat(dispatch['started_utc'])).total_seconds(),10)
        before={str(f.relative_to(self.root/'pair')):f.read_bytes() for f in (self.root/'pair').rglob('*') if f.is_file()}
        with patch.object(daemon,'ollama_backend') as backend,patch.object(daemon,'matching') as queue:
            derived=bench.derive_report(self.root/'pair')
        backend.assert_not_called()
        queue.assert_not_called()
        self.assertEqual(derived['actual_calls'],2)
        self.assertEqual(derived['dispatch']['a'],dispatch)
        after={str(f.relative_to(self.root/'pair')):f.read_bytes() for f in (self.root/'pair').rglob('*') if f.is_file()}
        self.assertEqual(before,after)
        with patch('sys.argv',['match_local_bench.py','report',str(self.root/'pair'),'--out',str(self.root/'pair/comparison.json')]), self.assertRaises(FileExistsError):
            bench.main()
        self.assertEqual(before,{str(f.relative_to(self.root/'pair')):f.read_bytes() for f in (self.root/'pair').rglob('*') if f.is_file()})


    def test_odd_call_allowance_records_allocation_without_spending_remainder(self):
        limits=bench.dispatch_limits(5,60,1000)
        self.assertEqual(limits['global_call_cap'],5)
        self.assertEqual(limits['arm_call_cap'],2)
        self.assertEqual(limits['allocated_global_call_cap'],4)

    def test_historical_pair_derives_cpu_progress_and_preserves_all_raw_files(self):
        from hashlib import sha256
        folder=self.root/'historical'
        names=['cs_2DACE0/CS_PauseMove01','pl_2BD270/pl_oricom_sd','pl00/pl00_sp53','pl1f/pl1f_sp50']
        seeds={}
        for index,target in enumerate(names):
            path=folder/'seeds'/str(index)
            path.parent.mkdir(parents=True,exist_ok=True)
            path.write_text('retained seed fixture')
            seeds[target]=dict(path=str(path.relative_to(folder)),sha256=sha256(path.read_bytes()).hexdigest())
        local.save(folder/'frozen.json',dict(seeds=seeds,frozen_inputs_sha256='frozen',source=dict(source_revision='rev',inputs_sha256='inputs')))
        for arm,count in (('baseline',2),('smart',1)):
            targets={}
            for target,initial in zip(names,[1,1,2,4]):
                calls=[dict(outcome='model-fail',diff_before=initial,diff_after=initial,limitations=None,draft_sha256=None,tokens_in=0,tokens_out=0,wall_s=1) for _ in range(count)]
                targets[target]=dict(seed=dict(status='verified',sha256=seeds[target]['sha256']),calls=calls,
                                     other=[dict(kind='cpu',tier='cpu-repair',outcome='fail',diff_after=1 if target=='pl00/pl00_sp53' else initial,wall_s=1)])
            local.save(folder/arm/'manifest.json',dict(session='paired-'+arm,source_revisions=['rev'],inputs_sha256=['inputs'],frozen_inputs_sha256='frozen',models=['qwen'],options=dict(max_calls=10,until='23:59'),selection='fixed fixture',targets=targets,elapsed_s=100))
        local.save(folder/'comparison.json',dict(limits=dict(max_calls=16,seconds=900)))
        before={str(f.relative_to(folder)):sha256(f.read_bytes()).hexdigest() for f in folder.rglob('*') if f.is_file()}
        with patch.object(daemon,'ollama_backend') as backend,patch.object(daemon,'attempt_loop') as attempts:
            report=bench.derive_report(folder)
        backend.assert_not_called()
        attempts.assert_not_called()
        self.assertEqual([report['totals'][a]['calls'] for a in ('a','b')],[8,4])
        for arm in ('a','b'):
            totals=report['totals'][arm]
            self.assertEqual((totals['exact_model'],totals['exact_cpu'],totals['model_improved_targets'],totals['cpu_improved_targets'],totals['improved_targets']),(0,0,0,1,1))
            entry=next(t for t in report['per_target'][arm] if t['target']=='pl00/pl00_sp53')
            self.assertEqual((entry['initial'],entry['model_best'],entry['best'],entry['progress_source']),(2,2,1,'cpu'))
            self.assertIsNone(report['dispatch'][arm]['arm_call_cap'])
            self.assertIsNone(report['dispatch'][arm]['deadline_utc'])
            self.assertIn('UNVERIFIED',report['dispatch'][arm]['status'])
        self.assertEqual(report['limits'],dict(max_calls=16,seconds=900))
        self.assertEqual(before,{str(f.relative_to(folder)):sha256(f.read_bytes()).hexdigest() for f in folder.rglob('*') if f.is_file()})
        missing=local.read(folder/'smart/manifest.json')
        missing['targets'].pop(names[0]);local.save(folder/'smart/manifest.json',missing)
        with self.assertRaisesRegex(ValueError,'Incomplete'):
            bench.derive_report(folder)

    def test_pair_refuses_modified_seed_before_any_dispatch(self):
        (self.root/'try/am/fresh.c').write_text('void fresh(void) {}')
        with patch.object(local.scratch_runs,'fingerprint',return_value=dict(inputs_sha256='source',source_revision='revision')):
            bench.prepare(['hr/fresh'],self.root/'pair',root=self.root)
            (self.root/'pair/seeds/hr/fresh.c').write_text('changed')
            with patch.object(daemon,'attempt_loop') as attempt,self.assertRaisesRegex(ValueError,'seed changed'):
                bench.execute(self.root/'pair',4,10)
        attempt.assert_not_called()
        self.assertEqual(local.read(self.root/'pair/comparison.json')['status'],'incomplete/blocked')


if __name__=='__main__':
    unittest.main()
