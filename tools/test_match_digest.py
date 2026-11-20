"""R188: match_digest builds the end-of-run digest from summary.json + kind=visit attempts rows."""
import json
from pathlib import Path
import tempfile
import unittest

import match_db
import match_digest as d


class Digest(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.queue = Path(self.tmp.name) / 'matching'
        self.queue.mkdir()
        self.run = self.queue / 'supervisor' / '20261120-010101-000001'
        self.run.mkdir(parents=True)
        con = match_db.connect(match_db.db_path(self.queue))
        with match_db.tx(con):
            for t in ('tu/a', 'tu/b', 'tu/c'):
                con.execute("INSERT INTO targets(target,tu,fn,status,updated_at) VALUES(?,?,?,'available','x')",
                            (t, 'tu', t.split('/')[1]))
            con.execute("UPDATE targets SET parked_reason='R182: visit 1 did not improve (best 30 -> 30)' WHERE target='tu/c'")
        con.close()
        rows = [('tu/a', 4, 0, 'match', 1000, 100, 800, 0.05), ('tu/b', 12, 9, 'improved', 3000, 300, 2000, 0.1),
                ('tu/c', 30, 30, 'parked', 2000, 200, 1000, 0.08), ('tu/x', 3, 0, 'match', 9, 9, 9, 0.0)]
        for i, (t, before, after, outcome, tin, tout, cache, cost) in enumerate(rows):
            match_db.append_attempt(self.queue, dict(kind='visit', target=t, model='claude', tokens_in=tin,
                                                     tokens_out=tout, cost_usd=cost, diff_before=before,
                                                     diff_after=after, outcome=outcome, cache_read=cache,
                                                     run_id=self.run.name if t != 'tu/x' else 'other-run'))

    def test_complete_run(self):
        (self.run / 'summary.json').write_text(json.dumps(dict(
            stop='yield: no MATCH in the last 15 model visits', stop_code='yield', accepted=['tu/a'],
            commits=['abcdef1234'], include_asm_before=1314, include_asm_after=1313, seconds=60)))
        out = d.write(self.run, self.queue)
        self.assertEqual((out['stop_code'], out['matches'], out['model_visits']), ('yield', 1, 3))  # other run excluded
        self.assertEqual(out['by_band']['1-5']['tokens_per_match'], 1100)
        self.assertIsNone(out['by_band']['6-20']['tokens_per_match'])
        self.assertEqual(out['cache_hit_rate'], round(3800 / 6000, 3))
        self.assertEqual(out['parked'], [{'target': 'tu/c', 'reason': 'R182: visit 1 did not improve (best 30 -> 30)'}])
        md = (self.run / 'digest.md').read_text()
        self.assertIn('Game INCLUDE_ASM: 1314 -> 1313', md)
        self.assertIn('| 1-5 | 1 | 1 | 1100 |', md)
        self.assertIn('- tu/c: R182', md)
        self.assertTrue((self.run / 'digest.json').is_file())

    def test_crashed_run_without_summary(self):
        out = d.write(self.run, self.queue)
        self.assertEqual(out['stop_code'], 'crashed')
        self.assertFalse(out['complete'])
        self.assertIn('without summary.json', (self.run / 'digest.md').read_text())
        self.assertEqual(out['model_visits'], 3)

    def test_old_summary_gets_stop_code_and_latest(self):
        (self.run / 'summary.json').write_text(json.dumps(dict(stop='STOP file present at /x')))
        self.assertEqual(d.build(self.run, self.queue)['stop_code'], 'stop-file')
        self.assertEqual(d.latest(self.queue / 'supervisor'), self.run)


if __name__ == '__main__':
    unittest.main()
