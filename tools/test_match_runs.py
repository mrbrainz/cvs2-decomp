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
        import match_db
        summary = dict(status=status, updated='2026-10-30T10:05:00+00:00')
        if results is not None:
            summary['results'] = list(results)
        match_db.runs_upsert(self.root / 'try/matching', name, purpose='permuter-batch', pid=pid, status=status,
                             started_at='2026-10-30T10:00:00+00:00', settings=settings or {}, summary=summary)

    def test_permuter_runs_state_progress_and_results(self):  # R73
        self.permuter_run('20261030-100000_permuter-batch_aaaa', 'running', os.getpid(),
                          dict(total=5, time=300), ['f1 none', 'f2 MATCH', 'f3 diff=2'])
        self.permuter_run('20261030-090000_permuter-batch_bbbb', 'completed', 999999999)
        self.permuter_run('20261030-080000_permuter-batch_cccc', 'running', 999999999)
        runs = {x['run'][:15]: x for x in r.permuter_runs(self.root)}
        live = runs['20261030-100000']
        self.assertEqual((live['state'], live['total'], live['started'], live['finished'], live['matches']), ('active', 5, 3, 3, 1))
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


class SwarmLanes(unittest.TestCase):
    """R233: swarm claims grouped into worker lanes; queued claims are not workers."""

    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        task = lambda t, st, owner=None, beat=None, result=None: dict(target=t, status=st, owner=owner, heartbeat=beat,
                                                                       result=result, history=[])
        self.tasks = [task('a/cur', 'claimed', 'swarm-r9-w1', ago(30)), task('a/q', 'claimed', 'swarm-r9-w1', ago(900)),
                      task('a/done', 'submitted', 'swarm-r9-w1', None, 'MATCH'), task('b/blk', 'blocked', None, None, 'diff=40'),
                      task('c/live', 'running', 'swarm-x-1-w10', ago(500)), task('d/other', 'claimed', 'w2', ago(10))]
        self.rows = [dict(target='a/cur', owner='swarm-r9-w1', kind='summary', diff_after='diff=12'),
                     dict(target='a/cur', owner='swarm-r9-w1', kind='summary', diff_after='diff=7'),
                     dict(target='a/done', owner='swarm-r9-w1', kind='summary', diff_after='compile'),
                     dict(target='a/done', owner='swarm-r9-w1', kind='tucmp', diff_after=0)]

    def test_workers_keep_one_current_claim_per_swarm_worker(self):
        rows = r.workers(self.tasks, NOW)
        self.assertEqual(sorted(w['target'] for w in rows), ['a/cur', 'c/live', 'd/other'])

    def test_lanes_progress_and_score_source(self):
        import match_db
        match_db.runs_upsert(self.root / 'try/matching', 'swarm-r9', purpose='swarm', status='running',
                             settings=dict(tag='r9', band='1-20', groups={'1': ['a/cur', 'a/q', 'a/done'], '2': ['b/blk']}),
                             summary=dict(results={'b/blk': dict(result='blocked', diff=None, attempts=3)}))
        runs = r.swarm_runs(self.root, self.tasks, self.rows, NOW)
        self.assertEqual([x['run'] for x in runs], ['swarm-x-1', 'swarm-r9'])  # a live owner without a row comes first
        live, r9 = runs
        self.assertEqual((live['tag'], live['state'], [l['worker'] for l in live['lanes']]), ('x-1', 'unknown', ['w10']))
        self.assertEqual(live['lanes'][0]['current_state'], 'stale')
        self.assertEqual((r9['state'], r9['total'], r9['done'], r9['staged'], r9['integrated']), ('active', 4, 2, 1, 0))
        w1, w2 = r9['lanes']
        self.assertEqual((w1['current'], w1['current_state'], w1['heartbeat_age_s']), ('a/cur', 'active', 30))
        states = {t['target']: t for t in w1['targets']}
        self.assertEqual([states[k]['state'] for k in ('a/cur', 'a/q', 'a/done')], ['current', 'queued', 'done'])
        self.assertEqual((states['a/cur']['scores'], states['a/cur']['scores_source']), ([12, 7], 'run'))
        self.assertEqual((states['a/done']['result'], states['a/done']['scores'], states['a/done']['scores_source']),
                         ('MATCH', [0], 'tucmp'))
        self.assertEqual((w2['targets'][0]['result'], w2['targets'][0]['attempts']), ('blocked', 3))

    def test_finished_run(self):
        import match_db
        match_db.runs_upsert(self.root / 'try/matching', 'swarm-old', purpose='swarm', status='completed',
                             settings=dict(groups={'1': ['b/blk']}), summary=dict(integrated=5, staged=6))
        old = [x for x in r.swarm_runs(self.root, self.tasks, self.rows, NOW) if x['run'] == 'swarm-old'][0]
        self.assertEqual((old['state'], old['integrated'], old['staged'], old['tag']), ('stopped', 5, 6, 'old'))
        self.assertEqual(old['lanes'][0]['targets'][0]['result'], 'diff')


if __name__ == '__main__':
    unittest.main()
