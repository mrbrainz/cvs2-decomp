"""Offline fixtures for worker/run activity (R30): every state from recorded events only."""
import json
import os
from datetime import datetime, timedelta, timezone
from pathlib import Path
import tempfile
import time
import unittest

import match_dashboard
import match_runs as r

NOW = datetime(2026, 10, 28, 12, tzinfo=timezone.utc)
ago = lambda s: (NOW - timedelta(seconds=s)).isoformat()


class RunActivityTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        r._cache.clear()

    def permuter_run(self, name, status, pid, settings=None, results=None):
        d = self.root / 'try/runs' / name
        (d / 'targets/f1').mkdir(parents=True)
        (d / 'targets/f2').mkdir()
        (d / 'run.json').write_text(json.dumps(dict(status=status, pid=pid, created='2026-10-30T10:00:00+00:00',
                                                    updated='2026-10-30T10:05:00+00:00', settings=settings or {})))
        if results is not None:
            out = self.root / 'try/out.txt'
            out.write_text(''.join(l + '\n' for l in results))
        return d

    def test_permuter_runs_state_progress_and_results(self):  # R73
        self.permuter_run('20261030-100000_permuter-batch_aaaa', 'running', os.getpid(),
                          dict(total=5, out='try/out.txt', time=300), ['f1 none', 'f2 MATCH /x/source.c', 'f3 diff=2 /y.c'])
        self.permuter_run('20261030-090000_permuter-batch_bbbb', 'completed', 999999999)
        self.permuter_run('20261030-080000_permuter-batch_cccc', 'running', 999999999)
        runs = {x['run'][:15]: x for x in r.permuter_runs(self.root)}
        live = runs['20261030-100000']
        self.assertEqual((live['state'], live['total'], live['started'], live['finished'], live['matches']), ('active', 5, 2, 3, 1))
        self.assertEqual(live['results'][1], dict(target='f2', result='MATCH'))
        self.assertEqual(runs['20261030-090000']['state'], 'stopped')
        self.assertIsNone(runs['20261030-090000']['finished'])  # no summary file: unknown, not zero
        self.assertEqual((runs['20261030-080000']['state'], runs['20261030-080000']['status']), ('stopped', 'running'))  # process gone, no final record
        self.assertIn('permuter_runs', r.activity(self.root, [], [], NOW))

    def test_daemon_runs_skip_permuter_rows(self):  # R73: shown by permuter_runs instead
        rows = [dict(kind='cpu', tier='permuter', run_id='p1', session='s', target='a/f', time='2026-10-30T10:00:00+00:00', diff_after=2),
                dict(kind='cpu', tier='tier0', run_id='d1', session='t', target='a/g', time='2026-10-30T10:00:00+00:00', diff_after=3)]
        self.assertEqual([x['run'] for x in r.daemon_runs(rows)], ['t'])

    def test_phase_public_whitelist_and_unknown(self):
        base = dict(target='tu/f', status='claimed', history=[])
        self.assertIsNone(r.workers([base], NOW)[0]['phase'])
        task = dict(base, phase=dict(stage='tier0', token='secret', path='/tmp/private'))
        self.assertEqual(r.workers([task], NOW)[0]['phase'], dict(stage='tier0'))
        clean = match_dashboard.clean_task('tu/f', task)
        self.assertEqual(clean['phase'], dict(stage='tier0'))
        self.assertNotIn('secret', json.dumps(clean))

    def test_worker_states_never_infer_death(self):
        tasks = [dict(target='a/fresh', status='running', owner='w1', heartbeat=ago(30), result=None,
                      history=[dict(event='claimed', time=ago(600))]),
                 dict(target='a/stale', status='claimed', owner='w2', heartbeat=ago(3600), result=None,
                      history=[dict(event='claimed', time=ago(4000))]),
                 dict(target='a/none', status='claimed', owner=None, heartbeat=None, result=None, history=[]),
                 dict(target='a/gate', status='verified', owner='daemon', heartbeat=ago(5000), result='MATCH',
                      history=[dict(event='claimed', time=ago(90)), dict(event='submitted', time=ago(60))]),
                 dict(target='a/done', status='integrated', owner=None, heartbeat=None, result='MATCH', history=[])]
        w = {x['target']: x for x in r.workers(tasks, NOW)}
        self.assertEqual({k: v['state'] for k, v in w.items()},
                         {'a/fresh': 'active', 'a/stale': 'stale', 'a/none': 'unknown', 'a/gate': 'integrating'})
        self.assertEqual((w['a/fresh']['elapsed_s'], w['a/fresh']['heartbeat_age_s']), (600, 30))
        self.assertEqual((w['a/none']['elapsed_s'], w['a/none']['owner']), (None, None))
        self.assertEqual(w['a/gate']['last_event'], 'submitted')
        self.assertEqual(r.activity(self.root, [tasks[-1]], [], NOW)['state'], 'idle')

    def test_supervisor_runs_and_redaction(self):
        base = self.root / 'try/matching/supervisor'
        summary = base / '20261028-100000'
        summary.mkdir(parents=True)
        (summary / 'summary.json').write_text(json.dumps(dict(
            run='20261028-100000', seconds=170, accepted=['x/f'], stop='worker failure (/Users/me/log x/worker.log)',
            codex_reported_tokens=75, codex_usage_complete=True,
            targets=[dict(target='x/f', result='MATCH', model='codex', summary='rc 0',
                          best_draft='/private/tmp/secret.c', worker_log='/Users/me/w.log')],
            processes=[dict(model='codex', worker_model='gpt-x', log='/Users/me/w.log', rc=0)])))
        logged = base / '20261028-090000'
        logged.mkdir()
        (logged / 'supervisor.log').write_text('2026 matching claim\n2026 done: accepted []; stop: deadline reached (09:20); logs /Users/me/x\n')
        live = base / '20261028-110000'
        live.mkdir()
        (live / 'supervisor.log').write_text('2026 matching claim\n')
        old = base / '20261028-080000'
        old.mkdir()
        (old / 'supervisor.log').write_text('2026 matching claim\n')
        os.utime(old / 'supervisor.log', (time.time() - 3600,) * 2)
        (base / 'not-a-run').mkdir()
        runs = {x['run']: x for x in r.supervisor_runs(self.root)}
        self.assertEqual(list(runs), ['20261028-110000', '20261028-100000', '20261028-090000', '20261028-080000'])
        self.assertEqual({k: (v['state'], v['record']) for k, v in runs.items()},
                         {'20261028-110000': ('active', 'none'), '20261028-100000': ('stopped', 'summary'),
                          '20261028-090000': ('stopped', 'log'), '20261028-080000': ('unknown', 'none')})
        s = runs['20261028-100000']
        self.assertEqual((s['stop'], s['accepted'], s['models'], s['tokens']), ('worker failure ([path])', 1, ['gpt-x'], 75))
        self.assertEqual(runs['20261028-090000']['stop'], 'deadline reached (09:20)')
        raw = json.dumps(runs)
        for secret in ('/Users/', '/private/', 'secret.c', 'w.log'):
            self.assertNotIn(secret, raw)

    def test_daemon_runs_parking_and_gates(self):
        rows = [dict(kind='cpu', run_id='a' * 32, session='a' * 32, owner='daemon', target='t/f', tier='tier0', model='cpu',
                     time=ago(300), outcome='fail', diff_after=4),
                dict(kind='call', run_id='a' * 32, session='a' * 32, owner='daemon', target='t/f', tier='strong', model='claude-sonnet',
                     time=ago(200), outcome='model-fail', diff_after=2),
                dict(kind='park', run_id='a' * 32, session='a' * 32, owner='daemon', target='t/f', tier='parking', time=ago(100),
                     outcome='parked', limitations='no-progress /Users/me/draft.c'),
                dict(kind='park', run_id='b' * 32, session='b' * 32, owner='daemon', target='t/g', tier='parking', time=ago(90),
                     outcome='parked', limitations='attempt-limit'),
                dict(kind='summary', run_id='c' * 32, session='c' * 32, owner='daemon', target='t/g', tier='cheap', time=ago(10),
                     outcome='submitted', diff_after='MATCH'),
                dict(target='legacy/f', tier='cheap', outcome='submitted', time=ago(5))]
        runs = r.daemon_runs(rows)
        self.assertEqual([x['run'] for x in runs], ['c' * 32, 'b' * 32, 'a' * 32])
        # R55: without session ids, one owner's target runs within 10 min are one invocation.
        merged = r.daemon_runs([{k: v for k, v in x.items() if k != 'session'} for x in rows])
        self.assertEqual([(len(x['run_ids']), x['targets']) for x in merged], [(3, ['t/f', 't/g'])])
        a = runs[-1]
        self.assertEqual((a['tiers'], a['models'], a['last_outcome'], a['parked'], a['state'], a['stop']),
                         (['parking', 'strong', 'tier0'], ['claude-sonnet', 'cpu'], 'parked', 'no-progress [path]',
                          'unknown', None))
        self.assertEqual([p['target'] for p in r.parked(rows)], ['t/f'])  # t/g cleared by a later MATCH
        history = [dict(event='claimed', time='1'), dict(event='submitted', time='2'), dict(event='explicit recovery', time='2b'),
                   dict(event='claimed', time='3'), dict(event='hand-integrated', time='4', commit='abc')]
        # Latest claim cycle only: the earlier submission is not shown as this cycle's.
        self.assertEqual(r.gates(history), [dict(stage='claimed', time='3', commit=None),
                                            dict(stage='submitted', time=None, commit=None),
                                            dict(stage='verified', time=None, commit=None),
                                            dict(stage='integrated', time='4', commit='abc')])
        self.assertEqual(r.cycles(history), 2)
        self.assertEqual(r.gates([dict(event='hand-integrated', time='9', commit='c')])[-1]['time'], '9')  # no claim

    def test_dashboard_snapshot_is_read_only(self):
        queue = self.root / 'try/matching'
        queue.mkdir(parents=True)
        (queue / 'queue.json').write_text(json.dumps(dict(tasks={'t/f': dict(
            status='running', owner='w', token='claim-secret', heartbeat=datetime.now(timezone.utc).isoformat(),
            history=[dict(event='claimed', time=datetime.now(timezone.utc).isoformat(), token='claim-secret')])})))
        before = sorted(p.relative_to(self.root) for p in self.root.rglob('*'))
        queue_bytes = (queue / 'queue.json').read_bytes()
        snap = match_dashboard.snapshot(self.root)
        self.assertEqual((snap['activity']['state'], snap['activity']['workers'][0]['state']), ('active', 'active'))
        self.assertNotIn('claim-secret', json.dumps(snap))
        self.assertEqual(sorted(p.relative_to(self.root) for p in self.root.rglob('*')), before)
        self.assertEqual((queue / 'queue.json').read_bytes(), queue_bytes)


if __name__ == '__main__':
    unittest.main()
