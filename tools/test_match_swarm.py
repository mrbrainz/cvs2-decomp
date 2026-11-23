"""R230/R231: match_swarm.py claim / brief / prior / tokens (no compiler, no disc)."""
import json
from pathlib import Path
import sqlite3
import tempfile
import unittest
from unittest import mock

import match_swarm as ms


class Swarm(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name)
        (self.root / 'try/matching').mkdir(parents=True)
        self.db = sqlite3.connect(self.root / ms.DB)
        self.db.execute('create table targets (target text, status text, owner text, token text)')
        self.db.executemany('insert into targets values (?,?,?,?)', [
            ('tu/a', 'available', None, None), ('tu/b', 'blocked', 'swarm-old-w2', None),
            ('tu/c', 'submitted', None, None)])
        self.db.commit()
        self.run_dir = self.root / 'try/scratch/swarm_x'
        self.run_dir.mkdir(parents=True)
        (self.run_dir / 'groups.txt').write_text('1 tu/a tu/b\n# comment\n2 tu/c\n')

    def test_claim_recovers_blocked_and_retries_submitted(self):
        calls = []

        def fake(args, root):
            calls.append(args)
            return mock.Mock(returncode=0, stdout='ok', stderr='')
        lines = ms.claim(self.run_dir, 'r9', root=self.root, matching=fake, reason='why')
        self.assertEqual(calls, [
            ['claim', '--owner', 'swarm-r9-w1', '--target', 'tu/a', '--attempt-limit', '8'],
            ['recover', 'tu/b', '--expected-owner', 'swarm-old-w2', '--reason', 'why'],
            ['claim', '--owner', 'swarm-r9-w1', '--target', 'tu/b', '--attempt-limit', '8'],
            ['claim', '--owner', 'swarm-r9-w2', '--target', 'tu/c', '--attempt-limit', '8', '--retry-submitted']])
        self.assertEqual(len(lines), 3)

    def test_brief_lines_and_hints(self):
        for t, o, tok in (('tu/a', 'swarm-r9-w1', 'T1'), ('tu/b', 'swarm-r9-w1', 'T2'), ('tu/c', 'swarm-r9-w2', 'T3')):
            self.db.execute('update targets set owner=?, token=? where target=?', (o, tok, t))
        self.db.commit()
        (self.run_dir / 'notes.txt').write_text('tu/b|R226 tucmp 2: operand order\n')
        (self.run_dir / 'prior.txt').write_text("tu/a (2, '/x/a5.c')\ntu/b None\n")
        self.assertEqual(ms.brief(self.run_dir, 'r9', root=self.root), {'w1': 2, 'w2': 1})
        lines = (self.run_dir / 'w1/brief.txt').read_text().splitlines()
        self.assertEqual(lines[0], f'tu/a T1 {self.run_dir.resolve()}/w1/tu_a')
        self.assertIn("best earlier TU-context draft /x/a5.c (tucmp 2)", lines[1])
        self.assertTrue(lines[2].startswith('tu/b T2 '))
        self.assertEqual(lines[3], '  hint: R226 tucmp 2: operand order')
        self.assertTrue((self.run_dir / 'w2/tu_c').is_dir())

    def test_brief_refuses_unclaimed(self):
        with self.assertRaisesRegex(ValueError, 'not claimed'):
            ms.brief(self.run_dir, 'r9', root=self.root)

    def test_prior_keeps_lowest_score(self):
        for run, name in (('swarm_r1', 'a1.c'), ('swarm_r1', 'best.c'), ('swarm_r2', 'a3.c')):
            d = self.root / 'try/scratch' / run / 'w1/tu_a'
            d.mkdir(parents=True, exist_ok=True)
            (d / name).write_text('')
        scores = {'a1.c': 5, 'best.c': None, 'a3.c': 2}
        rows = ms.prior(['tu/a', 'tu/b'], 'try/scratch/swarm_r*', root=self.root,
                        score=lambda tu, fn, f, **kw: scores[Path(f).name])
        self.assertEqual(rows[0][1][0], 2)
        self.assertTrue(rows[0][1][1].endswith('swarm_r2/w1/tu_a/a3.c'))
        self.assertEqual(rows[1], ('tu/b', None))

    def test_prior_creates_scratch(self):
        scratch = self.root / 'try/scratch/swarm_new/tmp'
        ms.prior(['tu/a'], 'try/scratch/swarm_none*', root=self.root, scratch=scratch,
                 score=lambda tu, fn, f, **kw: 0)
        self.assertTrue(scratch.is_dir())

    def test_tokens_count_each_message_once(self):
        d = self.root / 'subagents'; d.mkdir()
        u = dict(cache_read_input_tokens=100, cache_creation_input_tokens=10, output_tokens=5, input_tokens=1)
        rows = [dict(message=dict(id='m1', usage=u)), dict(message=dict(id='m1', usage=u)),
                dict(message=dict(id='m2', usage=u)), dict(message=dict(role='user'))]
        (d / 'agent-abc.jsonl').write_text('\n'.join(json.dumps(r) for r in rows) + '\nnot json\n')
        res = ms.tokens(d)
        self.assertEqual(res['abc'], [2, 200, 20, 10, 2])
        self.assertEqual(res['total'], [2, 200, 20, 10, 2])
        self.assertEqual(ms.tokens(d, ['abc'])['abc'], res['abc'])

    def test_session_dir_slug(self):
        p = ms.session_dir('S', Path('/Users/x/Sites/Capcom vs SNK 2'))
        self.assertEqual(p.parts[-4:], ('projects', '-Users-x-Sites-Capcom-vs-SNK-2', 'S', 'subagents'))


class RunRecord(unittest.TestCase):
    """R231: start/result/finish write one runs row whose show line matches the docs Runs table."""

    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name)
        (self.root / 'try/matching').mkdir(parents=True)
        (self.root / 'CONTEXT.md').write_text('| Match | Matching / automatch | src/*.c | orch 2026-11-23 | claimed |\n')
        self.run_dir = self.root / 'run'; self.run_dir.mkdir()
        (self.run_dir / 'groups.txt').write_text('1 tu/a tu/b\n2 tu/c\n')
        self.agents = self.root / 'subagents'; self.agents.mkdir()
        u = dict(cache_read_input_tokens=3_000_000, cache_creation_input_tokens=100_000, output_tokens=50_000)
        report = ('RESULT tu/a MATCH attempts_used=2 best=/x/a2.c prep: "void f();=>void f(s32);" tried: cast\n'
                  'RESULT tu/b diff=4 attempts_used=5 best=/x/a5.c tried: order\nLESSON x')
        rows = [dict(message=dict(id='m1', role='assistant', usage=u, content=[dict(type='text', text='RESULT tu/a diff=9')])),
                dict(message=dict(id='m2', role='assistant', usage=u, content=[
                    dict(type='tool_use', name='report', input=dict(text=report))]))]
        (self.agents / 'agent-w1.jsonl').write_text('\n'.join(json.dumps(r) for r in rows) + '\n')

    def test_start_result_finish_show(self):
        import match_db
        with mock.patch.dict('os.environ', {'MATCH_ROW_OWNER': ''}):
            rid = ms.start('r9-1', 'diff 1–20', root=self.root, run_dir=self.run_dir, window=10)
        self.assertEqual(rid, 'swarm-r9-1')
        with self.assertRaisesRegex(ValueError, 'already exists'):
            ms.start('r9-1', 'x', root=self.root)
        row = match_db.run_get(self.root / ms.STORE, rid)
        self.assertEqual((row['purpose'], row['owner'], row['status']), ('swarm', 'orch 2026-11-23', 'running'))
        self.assertEqual((row['settings']['workers'], row['settings']['targets']), (2, 3))
        self.assertEqual(row['settings']['groups'], {'1': ['tu/a', 'tu/b'], '2': ['tu/c']})
        self.assertEqual(row['settings']['tag'], 'r9-1')
        found = ms.result('r9-1', ['RESULT tu/c blocked attempts_used=0 best=none tried: -'], agents=['w1'],
                          folder=self.agents, root=self.root)
        self.assertEqual(found['tu/a']['result'], 'MATCH')  # the later report wins over the earlier diff=9 text
        self.assertEqual(found['tu/a']['prep'], ['void f();=>void f(s32);'])
        self.assertEqual((found['tu/b']['diff'], found['tu/b']['attempts']), (4, 5))
        self.assertEqual(found['tu/c']['result'], 'blocked')
        row = ms.finish('r9-1', 1, '10 → 9', root=self.root, prep_commits=1, scored_runs='≈20', window=14,
                        stop_reason='band used up', agents=['w1'], folder=self.agents)
        self.assertEqual((row['status'], row['stop_reason']), ('completed', 'band used up'))
        self.assertEqual(row['summary']['staged'], 1)
        self.assertEqual(ms.table_row(row)[13:],
                         'r9-1 | diff 1–20 | 2 × swarm-matcher | 3 | ≈20 | 1 integrated (+1 TU prep commit) | '
                         '6.00M / 0.20M, 0.10M | 10 → 14% | 10 → 9 |')

    def test_result_needs_start(self):
        with self.assertRaisesRegex(ValueError, 'run `start` first'):
            ms.result('nope', ['RESULT tu/a MATCH'], root=self.root)


if __name__ == '__main__':
    unittest.main()
