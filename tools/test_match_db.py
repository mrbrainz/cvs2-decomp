#!/usr/bin/env python3
"""Tests for tools/match_db.py (R143): transitions, WAL concurrency, lossless idempotent migration."""
import json
import multiprocessing
import sys
import tempfile
import threading
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import match_db as mdb


def _claimer(args):
    db, name = args
    con = mdb.connect(db)
    got = []
    while True:
        try:
            got.append(mdb.claim(con, name)['target'])
        except ValueError:
            return got


class Base(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.root = Path(self.tmp.name)
        self.db = self.root / 'try/matching/matching.db'
        self.con = mdb.connect(self.db)

    def tearDown(self):
        self.con.close()
        self.tmp.cleanup()


class Transitions(Base):
    def test_live_ladder_step_sorts_first_and_clears(self):
        """R159: a target the ladder is stepping through leads the 'active' grid order; a killed run's marker clears."""
        recs = {t: {'target': t, 'best': None, 'best_score': 5, 'tiers': {'t0': {'score': 5}}, 'sent': [], 'gate': None, 'done': False}
                for t in ('a/one', 'b/two', 'c/three')}
        recs['c/three']['current'] = 't2'
        mdb.ladder_save(self.root / 'try/matching', recs)
        rows = mdb.pipeline_rows(self.root / 'try/matching', sort='active')[2]
        self.assertEqual(rows[0]['target'], 'c/three')
        mdb.ladder_clear_current(self.root / 'try/matching')
        self.assertIsNone(mdb.ladder_load(self.root / 'try/matching')['c/three']['current'])

    def test_r199_rescore_replaces_higher_diff_and_logs(self):
        mdb.add(self.con, ['tu/a', 'tu/b'])
        with mdb.tx(self.con):
            self.assertTrue(mdb.offer_draft(self.con, 'tu/a', 1, 'old draft'))
            self.assertFalse(mdb.offer_draft(self.con, 'tu/a', 3, 'seeded draft'))  # offer keeps the lower one
            self.assertTrue(mdb.rescore(self.con, 'tu/a', 3, source='test'))       # rescore does not
            self.assertFalse(mdb.rescore(self.con, 'tu/a', None))                  # no score: unchanged
            self.assertFalse(mdb.rescore(self.con, 'tu/b', 5))                     # no stored draft
        row = mdb.get(self.con, 'tu/a')
        self.assertEqual((row['best_diff'], row['best_draft_text'], row['best_draft_sha']), (3, 'old draft', mdb.sha('old draft')))
        ev = json.loads(row['history_json'])[-1]
        self.assertEqual((ev['event'], ev['diff'], ev['old'], ev['source']), ('rescore', 3, 1, 'test'))
        with mdb.tx(self.con):
            self.assertTrue(mdb.rescore(self.con, 'tu/a', 2, 'better text'))
        mdb.integrate(self.con, 'tu/a')
        with mdb.tx(self.con):
            self.assertFalse(mdb.rescore(self.con, 'tu/a', 7))                     # integrated: untouched
        self.assertIsNone(mdb.get(self.con, 'tu/a')['best_draft_text'])

    def test_wal_mode(self):
        self.assertEqual(self.con.execute('PRAGMA journal_mode').fetchone()[0], 'wal')

    def test_claim_heartbeat_submit_integrate(self):
        mdb.add(self.con, ['tu/a', 'tu/b'])
        c = mdb.claim(self.con, 'w1')
        self.assertEqual((c['target'], c['status']), ('tu/a', 'claimed'))
        with self.assertRaises(ValueError):
            mdb.heartbeat(self.con, 'tu/a', 'w1', 'badtoken')
        mdb.heartbeat(self.con, 'tu/a', 'w1', c['token'], pid=42)
        mdb.set_phase(self.con, 'tu/a', 'w1', c['token'], {'name': 'compile'})
        self.assertEqual(mdb.get(self.con, 'tu/a')['status'], 'running')
        self.assertTrue(mdb.submit(self.con, 'tu/a', 'w1', c['token'], 'diff=6', 'int a(){}'))
        t = mdb.get(self.con, 'tu/a')
        self.assertEqual((t['status'], t['best_diff'], t['owner']), ('submitted', 6, None))
        mdb.integrate(self.con, 'tu/a', 'abc123')
        t = mdb.get(self.con, 'tu/a')
        self.assertEqual((t['status'], t['commit_sha'], t['best_draft_text']), ('integrated', 'abc123', None))
        self.assertEqual([h['event'] for h in json.loads(t['history_json'])],
                         ['claimed', 'submitted', 'integrated'])

    def test_best_draft_only_improves(self):
        mdb.add(self.con, ['tu/a'])
        for result, text, kept in (('diff=8', 'v8', True), ('diff=12', 'v12', False), ('diff=3', 'v3', True),
                                   ('diff=3', 'v3b', False), ('compile', 'bad', False)):
            c = mdb.claim(self.con, 'w') if mdb.get(self.con, 'tu/a')['status'] == 'available' else None
            if c is None:
                mdb.reopen(self.con, 'tu/a')
                c = mdb.claim(self.con, 'w')
            self.assertEqual(mdb.submit(self.con, 'tu/a', 'w', c['token'], result, text), kept, result)
        t = mdb.get(self.con, 'tu/a')
        self.assertEqual((t['best_diff'], t['best_draft_text'], t['status']), (3, 'v3', 'blocked'))

    def test_park_reopen(self):
        mdb.add(self.con, ['tu/a'])
        mdb.park(self.con, 'tu/a', 'abi', 'fp1')
        self.assertEqual(len(mdb.query(self.con, unparked=True)), 0)
        self.assertEqual(len(mdb.query(self.con)), 1)
        mdb.reopen(self.con, 'tu/a', 'retry')
        t = mdb.get(self.con, 'tu/a')
        self.assertEqual((t['parked_reason'], t['status']), (None, 'available'))
        mdb.integrate(self.con, 'tu/a')
        with self.assertRaises(ValueError):
            mdb.reopen(self.con, 'tu/a')

    def test_recover_stale_and_failed_integration(self):
        mdb.add(self.con, ['tu/a'])
        c = mdb.claim(self.con, 'w')
        self.con.execute('UPDATE targets SET heartbeat_at=1 WHERE target=?', (c['target'],))
        self.assertEqual(mdb.recover(self.con, 60), ['tu/a'])
        mdb.integration_failed(self.con, 'tu/a', {'why': 'bytes differ'})
        self.assertIn('bytes', mdb.get(self.con, 'tu/a')['integration_failed_json'])

    def test_query_filters(self):
        mdb.add(self.con, ['x/a', 'x/b', 'y/c'])
        for t, d in (('x/a', 2), ('x/b', 9), ('y/c', 4)):
            c = mdb.claim(self.con, 'w', targets=[t])
            mdb.submit(self.con, t, 'w', c['token'], f'diff={d}', 'c')
        self.assertEqual([r['target'] for r in mdb.query(self.con, max_diff=4)], ['x/a', 'y/c'])
        self.assertEqual([r['target'] for r in mdb.query(self.con, tu='x', limit=1)], ['x/a'])
        self.assertEqual(len(mdb.query(self.con, status='available')), 0)

    def test_attempts_and_runs(self):
        rid = mdb.run_start(self.con, 'test', 'me', settings={'k': 1})
        mdb.log_attempt(self.con, run_id=rid, target='tu/a', tier='t0', diff_after='diff=1', extra_field=5)
        mdb.run_finish(self.con, rid, summary={'n': 1})
        s = mdb.stats(self.con)
        self.assertEqual((s['attempts'], s['runs']), (1, 1))
        self.assertEqual(self.con.execute('SELECT status FROM runs').fetchone()[0], 'done')


class Concurrency(Base):
    def test_concurrent_claims_never_duplicate(self):
        mdb.add(self.con, [f'tu/f{i:03d}' for i in range(60)])
        with multiprocessing.Pool(4) as pool:
            res = pool.map(_claimer, [(str(self.db), f'w{i}') for i in range(4)])
        flat = [t for r in res for t in r]
        self.assertEqual(len(flat), 60)
        self.assertEqual(len(set(flat)), 60)

    def test_reader_during_writes(self):
        mdb.add(self.con, [f'tu/f{i:03d}' for i in range(50)])
        errors, stop = [], threading.Event()

        def reader():
            ro = mdb.connect(self.db, readonly=True)
            while not stop.is_set():
                try:
                    ro.execute('SELECT status,COUNT(*) FROM targets GROUP BY status').fetchall()
                except Exception as e:  # noqa: BLE001
                    errors.append(e)
                    return

        th = threading.Thread(target=reader)
        th.start()
        for _ in range(50):
            c = mdb.claim(self.con, 'w')
            mdb.submit(self.con, c['target'], 'w', c['token'], 'diff=2', 'x')
        stop.set()
        th.join()
        self.assertEqual(errors, [])


class Migration(Base):
    def make_legacy(self):
        r = self.root
        (r / 'try/matching').mkdir(parents=True, exist_ok=True)
        (r / 'try/am').mkdir(parents=True)
        (r / 'try/ladder/codex1').mkdir(parents=True)
        (r / 'try/dashboard-local/abc').mkdir(parents=True)
        (r / 'src').mkdir()
        (r / 'try/am/fa.c').write_text('int fa(){return 1;}')
        (r / 'try/am/fb.c').write_text('int fb(){return 2;}')
        (r / 'src/tu.c').write_text('INCLUDE_ASM("asm/x", fa);\nint done_fn(void) { return 0; }\n')
        manifest = r / 'man.json'
        draft = r / 'qdraft.c'
        draft.write_text('int fq(){return 7;}')
        manifest.write_text(json.dumps({'candidates': [{'draft_path': str(draft)}]}))
        (r / 'try/matching/queue.json').write_text(json.dumps({'version': 1, 'tasks': {
            'tu/fq': {'status': 'submitted', 'history': [{'event': 'claimed'}], 'created': 'x', 'result': 'diff=5',
                      'manifest': str(manifest), 'heartbeat': '2026-11-01T00:00:00+00:00'},
            'tu/fa': {'status': 'available', 'history': [], 'created': 'x'},
            'tu/done_fn': {'status': 'submitted', 'history': [], 'created': 'x', 'result': 'MATCH'}}}))
        (r / 'try/matching/attempts.jsonl').write_text(
            json.dumps({'target': 'tu/fq', 'tier': 't0', 'tokens_in': 3, 'time': 't', 'evidence': 'e'}) + '\n' +
            json.dumps({'target': 'tu/fa', 'tier': 'claude', 'cost_usd': 0.5, 'time': 't2'}) + '\n')
        (r / 'try/am/results.txt').write_text('fa tu diff=9 4\nfb tu MATCH 4\nfz tu compile 4\n')
        (r / 'try/ladder/codex1/state.json').write_text(json.dumps({'tu/fa': {
            'target': 'tu/fa', 'best': str(r / 'try/am/fa.c'), 'best_score': 3,
            'tiers': {'t0': {'score': 9}, 't2': {'score': 3}}, 'sent': ['fp'], 'gate': None, 'done': True}}))
        (r / 'try/dashboard-local/abc/run.json').write_text(json.dumps(
            {'run_id': 'abc', 'status': 'done', 'settings': {'a': 1}}))

    @staticmethod
    def rows(con):  # ignore updated_at
        return [{k: r[k] for k in r.keys() if k != 'updated_at'}
                for r in con.execute('SELECT * FROM targets ORDER BY target')]

    def test_migrate_lossless_and_idempotent(self):
        self.make_legacy()
        rep = mdb.migrate(self.db, self.root)
        self.assertEqual(rep['attempts'], 2)
        con = mdb.connect(self.db)
        fq = mdb.get(con, 'tu/fq')
        self.assertEqual((fq['status'], fq['best_diff'], fq['best_draft_text']), ('submitted', 5, 'int fq(){return 7;}'))
        self.assertEqual(json.loads(fq['history_json']), [{'event': 'claimed'}])
        fa = mdb.get(con, 'tu/fa')
        self.assertEqual(fa['best_diff'], 3)  # lowest across ladder (3) and automatch (9)
        self.assertEqual(json.loads(fa['sent_fps_json']), ['fp'])
        self.assertEqual(set(json.loads(fa['tiers_json'])), {'t0', 't2'})
        self.assertEqual(mdb.get(con, 'tu/fb')['best_diff'], 0)
        self.assertEqual(mdb.get(con, 'tu/fa')['status'], 'available')  # still INCLUDE_ASM in src
        self.assertEqual(mdb.get(con, 'tu/done_fn')['status'], 'integrated')  # reconciled against src
        self.assertNotIn('tu/fz', [r['target'] for r in mdb.query(con, max_diff=100)])  # compile result: no score
        self.assertEqual(con.execute("SELECT status FROM runs WHERE run_id='abc'").fetchone()[0], 'done')
        snap = (self.rows(con), con.execute('SELECT COUNT(*) FROM attempts').fetchone()[0])
        rep2 = mdb.migrate(self.db, self.root)
        self.assertEqual(rep2['attempts'], 0)
        con2 = mdb.connect(self.db)
        again = (self.rows(con2), con2.execute('SELECT COUNT(*) FROM attempts').fetchone()[0])
        self.assertEqual(snap, again)

    def test_integrated_not_undone_by_remigrate(self):
        self.make_legacy()
        mdb.migrate(self.db, self.root)
        con = mdb.connect(self.db)
        self.assertEqual(mdb.get(con, 'tu/done_fn')['best_draft_text'], None)
        mdb.migrate(self.db, self.root)
        self.assertEqual(mdb.get(con, 'tu/done_fn')['status'], 'integrated')


class Views(Base):
    """R144 tool-facing views: the legacy data shapes backed by the store."""

    def test_tasks_state_roundtrip_matches_queue_semantics(self):
        with mdb.tasks_state(self.root / 'try/matching') as s:
            s['tasks']['tu/a'] = {'status': 'available', 'history': [], 'created': 'x'}
        with mdb.tasks_state(self.root / 'try/matching') as s:
            t = s['tasks']['tu/a']
            t.update(status='claimed', owner='w', token='t', heartbeat='2026-11-01T00:00:00+00:00', phase=None)
            t['history'].append({'event': 'claimed'})
        got = mdb.read_tasks(self.root / 'try/matching')['tu/a']
        self.assertEqual((got['status'], got['owner'], got['created'], got['phase']), ('claimed', 'w', 'x', None))
        self.assertNotIn('worker_pid', got)
        self.assertEqual(self.con.execute("SELECT queued FROM targets WHERE target='tu/a'").fetchone()[0], 1)

    def test_state_rolls_back_on_error_and_hides_unqueued_targets(self):
        mdb.add(self.con, ['q/a'])
        mdb.am_set(self.root / 'try/matching', [('f', 'x', 'diff=3', '4')])  # automatch-only target
        with self.assertRaises(RuntimeError):
            with mdb.tasks_state(self.root / 'try/matching') as s:
                s['tasks']['q/a']['status'] = 'blocked'
                raise RuntimeError
        tasks = mdb.read_tasks(self.root / 'try/matching')
        self.assertEqual(list(tasks), ['q/a'])
        self.assertEqual(tasks['q/a']['status'], 'available')

    def test_attempts_keep_shape_and_order(self):
        d = self.root / 'try/matching'
        mdb.append_attempt(d, {'target': 't/a', 'diff_after': 0, 'kind': 'cpu', 'cache_read': None, 'time': 't1',
                               'limitations': ['x'], 'session': 's'})
        mdb.append_attempt(d, {'target': 't/b', 'diff_after': 'MATCH', 'time': 't2'})
        rows = list(mdb.iter_attempts(d))
        self.assertEqual([r['target'] for r in rows], ['t/a', 't/b'])
        self.assertEqual((rows[0]['diff_after'], rows[1]['diff_after']), (0, 'MATCH'))  # int vs str preserved
        self.assertEqual((rows[0]['limitations'], rows[0]['session'], 'cache_read' in rows[0]), (['x'], 's', True))
        self.assertNotIn('kind', rows[1])
        self.assertEqual([r for _, r in mdb.attempts_since(d, 1)][0]['target'], 't/b')

    def test_ladder_and_register_views(self):
        d = self.root / 'try/matching'
        mdb.ladder_save(d, {'tu/f': {'target': 'tu/f', 'best': None, 'best_score': 4, 'tiers': {'t0': {'score': 4}},
                                      'sent': ['fp'], 'gate': None, 'done': False, 'current': None}})
        rec = mdb.ladder_load(d)['tu/f']
        self.assertEqual((rec['best_score'], rec['tiers'], rec['sent']), (4, {'t0': {'score': 4}}, ['fp']))
        self.assertEqual(mdb.get(self.con, 'tu/f')['best_diff'], 4)
        rec['integrated'] = {'commit': 'abc'}
        mdb.ladder_save(d, {'tu/f': rec})
        self.assertEqual(mdb.get(self.con, 'tu/f')['status'], 'integrated')
        mdb.am_set(d, [('g', 'tu', 'MATCH', '4'), ('g', 'tu', 'diff=2', '4')])
        self.assertEqual(mdb.am_rows(d), [['g', 'tu', 'diff=2', '4']])
        mdb.am_clear(d, ['tu/g'])
        self.assertEqual(mdb.am_rows(d), [])

    def test_migrate_refuses_after_cutover(self):
        self.make = Migration.make_legacy
        Migration.make_legacy(self)
        mdb.migrate(self.db, self.root, cutover=True)
        with self.assertRaises(ValueError):
            mdb.migrate(self.db, self.root)
        mdb.migrate(self.db, self.root, force=True)


class Drafts(Base):
    """R145: drafts outlive the work directories that produced them."""

    def test_submitted_draft_survives_manifest_deletion_and_is_purged_on_integration(self):
        d = self.root / 'try/matching'
        work = self.root / 'work'; work.mkdir()
        draft = work / 'f.c'; draft.write_text('int f(){return 1;}')
        man = work / 'm.json'; man.write_text(json.dumps({'candidates': [{'draft_path': str(draft)}]}))
        digest = mdb.sha('int f(){return 1;}')
        with mdb.tasks_state(d) as s:
            s['tasks']['tu/f'] = {'status': 'submitted', 'history': [], 'manifest': str(man), 'draft_sha256': digest,
                                  'result': 'diff=2'}
        import shutil; shutil.rmtree(work)
        task = mdb.read_tasks(d)['tu/f']
        path = mdb.task_draft(d, task)
        self.assertEqual(path.read_text(), 'int f(){return 1;}')
        self.assertEqual(path.parent, self.root / 'try/cache/drafts')
        with mdb.tasks_state(d) as s:
            s['tasks']['tu/f']['status'] = 'integrated'
        self.assertEqual(self.con.execute('SELECT COUNT(*) FROM drafts').fetchone()[0], 0)

    def test_backfill_repoints_seeds_and_ladder_drafts(self):
        d = self.root / 'try/matching'
        old = self.root / 'try/runs/x'; old.mkdir(parents=True)
        (old / 'seed.c').write_text('seed text'); (old / 'best.c').write_text('best text')
        with mdb.tasks_state(d) as s:
            s['tasks']['tu/a'] = {'status': 'available', 'history': [], 'seed': {'draft': str(old / 'seed.c'), 'score': 3}}
        mdb.ladder_save(d, {'tu/b': {'target': 'tu/b', 'best': str(old / 'best.c'), 'best_score': 2,
                                      'tiers': {'t3': {'score': 2, 'draft': str(old / 'best.c')}}, 'sent': []}})
        n = mdb.backfill_drafts(d)
        self.assertEqual((n['seeds'], n['ladder']), (1, 2))
        cache = str(self.root / 'try/cache/drafts')
        self.assertTrue(mdb.read_tasks(d)['tu/a']['seed']['draft'].startswith(cache))
        rec = mdb.ladder_load(d)['tu/b']
        self.assertTrue(rec['best'].startswith(cache) and rec['tiers']['t3']['draft'] == rec['best'])
        self.assertEqual(Path(rec['best']).read_text(), 'best text')


if __name__ == '__main__':
    unittest.main()
