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
        snap = (con.execute('SELECT * FROM targets ORDER BY target').fetchall(),
                con.execute('SELECT COUNT(*) FROM attempts').fetchone()[0])
        snap = ([tuple(r) for r in snap[0]], snap[1])
        rep2 = mdb.migrate(self.db, self.root)
        self.assertEqual(rep2['attempts'], 0)
        con2 = mdb.connect(self.db)
        again = ([tuple(r) for r in con2.execute('SELECT * FROM targets ORDER BY target').fetchall()],
                 con2.execute('SELECT COUNT(*) FROM attempts').fetchone()[0])
        strip = lambda rows: [r[:-2] + r[-1:] for r in rows]  # ignore updated_at
        self.assertEqual((strip(snap[0]), snap[1]), (strip(again[0]), again[1]))

    def test_integrated_not_undone_by_remigrate(self):
        self.make_legacy()
        mdb.migrate(self.db, self.root)
        con = mdb.connect(self.db)
        self.assertEqual(mdb.get(con, 'tu/done_fn')['best_draft_text'], None)
        mdb.migrate(self.db, self.root)
        self.assertEqual(mdb.get(con, 'tu/done_fn')['status'], 'integrated')


if __name__ == '__main__':
    unittest.main()
