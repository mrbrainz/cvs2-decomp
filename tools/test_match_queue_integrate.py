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


class GateTest(unittest.TestCase):
    def test_r186_stage_rejects_gated_draft_before_tucmp(self):
        import tempfile, match_queue_integrate as mqi
        with tempfile.TemporaryDirectory() as d:
            draft = Path(d) / 'f.c'; draft.write_text('void zzz_not_a_target(void) { asm("nop"); }\n')
            with unittest.mock.patch.object(mqi.subprocess, 'run', side_effect=AssertionError('tucmp ran')):
                v = mqi.verify_target('pls22/zzz_not_a_target', draft)
        self.assertEqual(v['result'], 'gate')
        self.assertEqual(v['gate'], ['asm: inline assembly'])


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
        self.src('flupdate', self.asm('flupdate', 'lib_fn'))  # flupdate = library TU
        self.src('srd', self.asm('srd', 'sdk_tu'))    # queue SDK TU
        self.add({
            'pl01/good': task(), 'pl01/wrong_status': task('available'), 'pl01/near': task(result='diff=3'),
            'pl01/parked': task(), 'pl01/done_c': task(), 'flupdate/lib_fn': task(), 'pl01/sceFoo': task(), 'srd/sdk_tu': task(),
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

    def test_old_switch_refusal_retries_only_submitted_matches(self):
        self.src('pl01', self.asm('pl01', 'good') + self.asm('pl01', 'done'))
        self.add({'pl01/good': dict(task(), draft_sha256='abc'),
                  'pl01/done': dict(task('integrated'), draft_sha256='def')})
        reason = 'switch-table migration requires a dedicated legacy coordinator; no changes made'
        qi.record_failures(self.root, [dict(target='pl01/good', status='rejected', error=reason),
                                       dict(target='pl01/done', status='rejected', error=reason)])
        self.assertEqual(qi.candidates(self.root), ['pl01/good'])

    def test_no_store_means_no_candidates(self):
        self.assertEqual(qi.candidates(self.root / 'nowhere'), [])

    def test_explicit_sdk_inclusion_is_limited_to_submitted_matches(self):
        self.src('adns', self.asm('adns', 'ADNS_Initialize') + self.asm('adns', 'ADNS_Other'))
        self.add({'adns/ADNS_Initialize': task(), 'adns/ADNS_Other': task(result='diff=2')})
        self.assertEqual(qi.candidates(self.root), [])
        self.assertEqual(qi.candidates(self.root, include_sdk={'adns/ADNS_Initialize', 'adns/ADNS_Other'}),
                         ['adns/ADNS_Initialize'])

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

    def test_resolve_draft_explicit_try_am_and_db(self):
        self.src('tu', self.asm('tu', 'f1') + self.asm('tu', 'f2') + self.asm('tu', 'f3'))
        # 1. Explicit draft
        draft1 = self.root / 'd1.c'
        draft1.write_text('void f1(void){}')
        self.assertEqual(qi.resolve_draft('tu/f1', str(draft1), root=self.root), draft1)

        # 2. try/am/<fn>.c
        (self.root / 'try/am').mkdir(parents=True, exist_ok=True)
        am_file = self.root / 'try/am/f2.c'
        am_file.write_text('void f2(void){}')
        self.assertEqual(qi.resolve_draft('tu/f2', root=self.root), am_file)

        # 3. matching.db best draft text
        with match_db.tasks_state(self.store) as data:
            data['tasks']['tu/f3'] = {'status': 'available', 'history': []}
        con = sqlite3.connect(self.store / 'matching.db')
        con.execute("UPDATE targets SET best_draft_text='void f3(void){}' WHERE target='tu/f3'")
        con.commit()
        con.close()
        mat = qi.resolve_draft('tu/f3', root=self.root)
        self.assertTrue(mat.is_file())
        self.assertEqual(mat.read_text(), 'void f3(void){}')

    def test_r230_stage_strips_identical_tu_typedef(self):
        """sort E32: a sibling landed the typedef first; stage scores and stores the draft without the copy."""
        self.src('tu', 'typedef s32 E32[4];\n' + self.asm('tu', 'f'))
        with match_db.tasks_state(self.store) as data:
            data['tasks']['tu/f'] = {'status': 'available', 'history': []}
        draft = self.root / 'f.c'
        draft.write_text('typedef s32 E32[4];\nvoid f(void) { E32 e; e[0] = 1; }\n')
        seen = []

        def fake_run(cmd, **kw):
            seen.append(Path(cmd[-1]).read_text())
            return mock.Mock(stdout='tu/f: MATCH\n', stderr='', returncode=0)
        with mock.patch.object(qi.subprocess, 'run', side_effect=fake_run):
            v = qi.verify_target('tu/f', draft, root=self.root)
        self.assertEqual(v['result'], 'MATCH')
        self.assertEqual(seen, ['void f(void) { E32 e; e[0] = 1; }\n'])
        self.assertEqual(Path(v['draft']).read_text(), seen[0])
        self.assertIn('typedef', draft.read_text())  # the worker's file is untouched

    def test_stage_keeps_decl_the_tu_makes_after_fn(self):
        """D25 run 4 (vms): the TU's identical extern follows FN's INCLUDE_ASM, so the draft keeps its copy."""
        self.src('tu', self.asm('tu', 'f') + 'extern s32 later_sym;\n')
        with match_db.tasks_state(self.store) as data:
            data['tasks']['tu/f'] = {'status': 'available', 'history': []}
        draft = self.root / 'f.c'
        draft.write_text('extern s32 later_sym;\nvoid f(void) { later_sym = 1; }\n')
        seen = []

        def fake_run(cmd, **kw):
            seen.append(Path(cmd[-1]).read_text())
            return mock.Mock(stdout='tu/f: MATCH\n', stderr='', returncode=0)
        with mock.patch.object(qi.subprocess, 'run', side_effect=fake_run):
            v = qi.verify_target('tu/f', draft, root=self.root)
        self.assertEqual(v['result'], 'MATCH')
        self.assertEqual(seen, [draft.read_text()])

    def test_stage_parallel_and_record_match(self):
        self.src('tu', self.asm('tu', 'match_fn') + self.asm('tu', 'diff_fn') + self.asm('tu', 'bad_fn'))
        d_match = self.root / 'm.c'
        d_match.write_text('void match_fn(void){}')
        d_diff = self.root / 'd.c'
        d_diff.write_text('void diff_fn(void){}')
        d_bad = self.root / 'b.c'
        d_bad.write_text('void bad_fn(void){}')

        def fake_verify(target, draft, root=self.root):
            if 'match' in target:
                return dict(target=target, draft=str(draft), result='MATCH', diff=0, error=None)
            elif 'diff' in target:
                return dict(target=target, draft=str(draft), result='diff=2', diff=2, error=None)
            else:
                return dict(target=target, draft=str(draft), result='compile', diff=None, error='syntax error')

        with mock.patch.object(qi, 'verify_target', side_effect=fake_verify):
            summary = qi.stage_targets(
                [f'tu/match_fn={d_match}', f'tu/diff_fn={d_diff}', f'tu/bad_fn={d_bad}'],
                jobs=2, flush=False, root=self.root
            )

        self.assertEqual(summary['staged'], ['tu/match_fn'])
        self.assertEqual(len(summary['near_misses']), 1)
        self.assertEqual(summary['near_misses'][0]['target'], 'tu/diff_fn')
        self.assertEqual(summary['near_misses'][0]['diff'], 2)
        self.assertEqual(len(summary['compile_failures']), 1)
        self.assertEqual(summary['compile_failures'][0]['target'], 'tu/bad_fn')
        self.assertEqual(summary['waiting_candidates'], 1)

        # Confirm matching.db has pl01/match_fn recorded as submitted MATCH
        with match_db.tasks_state(self.store) as data:
            task = data['tasks']['tu/match_fn']
            self.assertEqual(task['status'], 'submitted')
            self.assertEqual(task['result'], 'MATCH')
            self.assertIsNotNone(task['draft_sha256'])
            # Verify materialization
            cached = match_db.task_draft(self.store, task)
            self.assertEqual(cached.read_text(), 'void match_fn(void){}')

        # Candidates function detects it
        self.assertEqual(qi.candidates(self.root), ['tu/match_fn'])

    def test_r211_stage_unparks_a_verified_match(self):
        self.src('tu', self.asm('tu', 'match_fn'))
        d = self.root / 'm.c'
        d.write_text('void match_fn(void){}')
        con = match_db.connect(match_db.db_path(self.store))
        with match_db.tx(con):
            con.execute("INSERT OR IGNORE INTO targets(target, tu, fn, status, history_json, updated_at, queued)"
                        " VALUES ('tu/match_fn', 'tu', 'match_fn', 'available', '[]', 'x', 1)")
            con.execute("UPDATE targets SET parked_reason='R182: visit 2 did not improve' WHERE target='tu/match_fn'")
        con.close()
        with mock.patch.object(qi, 'verify_target', side_effect=lambda t, dr, root=self.root:
                               dict(target=t, draft=str(dr), result='MATCH', diff=0, error=None)):
            summary = qi.stage_targets([f'tu/match_fn={d}'], jobs=1, flush=False, root=self.root)
        self.assertEqual(summary['unparked'], ['tu/match_fn'])
        self.assertEqual(qi.candidates(self.root), ['tu/match_fn'])

    def test_stage_flush_threshold(self):
        self.src('tu', self.asm('tu', 'm1') + self.asm('tu', 'm2'))
        d = self.root / 'code.c'
        d.write_text('void fn(void){}')

        with mock.patch.object(qi, 'verify_target', return_value=dict(target='tu/m1', draft=str(d), result='MATCH', diff=0, error=None)), \
             mock.patch.object(qi, 'integrate_queue', return_value=dict(integrated=['tu/m1'], commit='comm123', failed={})) as mock_int:

            # min-batch = 2, only 1 match -> should NOT flush
            s1 = qi.stage_targets(['tu/m1'], default_draft=str(d), flush=True, min_batch=2, root=self.root)
            self.assertEqual(s1['waiting_candidates'], 1)
            self.assertEqual(s1['integrated'], [])
            mock_int.assert_not_called()

            # min-batch = 1, flush=True -> should flush
            s2 = qi.stage_targets(['tu/m2'], default_draft=str(d), flush=True, min_batch=1, root=self.root)
            mock_int.assert_called_once()
            self.assertEqual(s2['integrated'], ['tu/m1'])
            self.assertEqual(s2['integration_commit'], 'comm123')

    def test_stage_cli(self):
        self.src('tu', self.asm('tu', 'f1'))
        d = self.root / 'f1.c'
        d.write_text('void f1(void){}')
        with mock.patch.object(qi, 'ROOT', self.root), \
             mock.patch.object(qi, 'verify_target', return_value=dict(target='tu/f1', draft=str(d), result='MATCH', diff=0, error=None)), \
             mock.patch.object(sys, 'argv', ['x', 'stage', f'tu/f1={d}']), \
             mock.patch('sys.stdout.write'):
            self.assertEqual(qi.main(), 0)
        self.assertEqual(qi.candidates(self.root), ['tu/f1'])


if __name__ == '__main__':
    unittest.main()
