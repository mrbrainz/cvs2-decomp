"""R153: queue MATCHes (submitted, result MATCH) are integration candidates alongside ladder matches."""
import json
import sqlite3
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parent))
import match_db
import match_queue_integrate as qi


def task(status='submitted', result='MATCH'):
    return dict(status=status, result=result, history=[])


class Candidates(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.root = Path(self.tmp.name)
        (self.root / 'src').mkdir()
        self.src = lambda tu, body: (self.root / 'src' / (tu + '.c')).write_text(body)
        self.asm = lambda tu, fn: f'INCLUDE_ASM("asm/nonmatchings/{tu}", {fn});\n'
        self.store = self.root / 'try/matching'
        self.store.mkdir(parents=True)

    def tearDown(self):
        self.tmp.cleanup()

    def add(self, tasks):
        with match_db.tasks_state(self.store) as data:
            data['tasks'].update(tasks)

    def test_only_submitted_match_game_asm_counts(self):
        self.src('pl01', ''.join(self.asm('pl01', f) for f in ('good', 'wrong_status', 'near', 'parked', 'sceFoo')) + 'void done_c(void) {}\n')
        self.src('fl', self.asm('fl', 'lib_fn'))      # fl = library TU
        self.src('srd', self.asm('srd', 'sdk_tu'))    # queue SDK TU
        self.add({
            'pl01/good': task(), 'pl01/wrong_status': task('available'), 'pl01/near': task(result='diff=3'),
            'pl01/parked': task(), 'pl01/done_c': task(), 'fl/lib_fn': task(), 'pl01/sceFoo': task(), 'srd/sdk_tu': task(),
        })
        con = sqlite3.connect(self.store / 'matching.db')
        con.execute("UPDATE targets SET parked_reason='parked: x' WHERE target='pl01/parked'")
        con.commit()
        con.close()
        self.assertEqual(qi.candidates(self.root), ['pl01/good'])

    def test_refused_draft_leaves_the_count_until_it_or_the_source_changes(self):
        self.src('pl01', self.asm('pl01', 'good'))
        self.add({'pl01/good': dict(task(), draft_sha256='abc')})
        self.assertEqual(qi.candidates(self.root), ['pl01/good'])
        qi.record_failures(self.root, [dict(target='pl01/good', status='rejected', error='re-score is not MATCH')])
        self.assertEqual(qi.candidates(self.root), [])
        self.src('pl01', self.asm('pl01', 'good') + '/* edited */\n')  # TU source changed
        self.assertEqual(qi.candidates(self.root), ['pl01/good'])
        con = sqlite3.connect(self.store / 'matching.db')
        con.execute("UPDATE targets SET extra_json=json_set(extra_json,'$.draft_sha256','def') WHERE target='pl01/good'")
        con.commit()
        con.close()
        qi.record_failures(self.root, [dict(target='pl01/good', status='rejected', error='x')])
        self.assertEqual(qi.candidates(self.root), [])
        qi.record_failures(self.root, [dict(target='pl01/good', status='integrated')])  # integrated rows are left alone

    def test_no_store_means_no_candidates(self):
        self.assertEqual(qi.candidates(self.root / 'nowhere'), [])

    def test_integrate_queue_reports_integrated_and_failed(self):
        def flush(args, outs):
            self.assertTrue(args.commit)
            outs[0].update(status='integrated', commit='abc1234')
            outs[1].update(status='rejected', error='gate failed')
            return 1
        with mock.patch('match_daemon.flush_batch', side_effect=flush):
            result = qi.integrate_queue(['a/x', 'a/y'])
        self.assertEqual(result, dict(integrated=['a/x'], commit='abc1234', failed={'a/y': 'gate failed'}))

    def test_cli_writes_result_and_runs_ladder_then_queue(self):
        order = []
        out = self.root / 'result.json'
        ladder = dict(integrated=['l/one'], failed={'l/bad': 'no'}, commit='1111111')
        with mock.patch('match_ladder_integrate.states', return_value=[Path('db')]), \
                mock.patch('match_ladder_integrate.candidates', return_value={'l/one': {}}), \
                mock.patch('match_ladder_integrate.integrate', side_effect=lambda *a: order.append('ladder') or ladder), \
                mock.patch.object(qi, 'candidates', return_value=['q/two']), \
                mock.patch.object(qi, 'integrate_queue', side_effect=lambda t, **k: order.append('queue') or dict(integrated=t, commit='2222222', failed={})), \
                mock.patch.object(sys, 'argv', ['x', 'integrate', '--result', str(out), '--ladder-all']):
            self.assertEqual(qi.main(), 0)
        self.assertEqual(order, ['ladder', 'queue'])
        self.assertEqual(json.loads(out.read_text()), dict(integrated=['l/one', 'q/two'], failed={'l/bad': 'no'}, commit='2222222'))

    def test_cli_error_is_recorded(self):
        out = self.root / 'result.json'
        with mock.patch.object(qi, 'candidates', return_value=['q/two']), \
                mock.patch.object(qi, 'integrate_queue', side_effect=ValueError('finish or explicitly repair pending integration first')), \
                mock.patch.object(sys, 'argv', ['x', 'integrate', '--result', str(out)]):
            self.assertEqual(qi.main(), 1)
        self.assertIn('pending integration', json.loads(out.read_text())['error'])


if __name__ == '__main__':
    unittest.main()
