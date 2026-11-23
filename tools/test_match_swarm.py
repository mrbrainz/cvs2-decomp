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


if __name__ == '__main__':
    unittest.main()
