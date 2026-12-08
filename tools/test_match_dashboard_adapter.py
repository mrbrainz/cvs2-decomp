#!/usr/bin/env python3
"""R44: CVS2 adapter parity and the generic server/adapter boundary."""
import ast
import json
import time
from pathlib import Path
import tempfile
import threading
import unittest
import unittest.mock
from http.server import ThreadingHTTPServer
from urllib.error import HTTPError
from urllib.request import urlopen

import match_dashboard
import match_dashboard_cvs2 as cvs2

TOOLS = Path(__file__).resolve().parent
CLOCK = ('time', 'heartbeat_age', 'since', 'log_age_s')  # wall-clock derived, not parity


def stable(value):
    if isinstance(value, dict):
        return {k: stable(v) for k, v in value.items() if k not in CLOCK}
    if isinstance(value, list):
        return [stable(v) for v in value]
    return value


class PermuterRunsContractTest(unittest.TestCase):
    """R73: permute_batch runs map into the contract runs panel and validate."""

    def test_permuter_run_item_validates(self):
        import match_dashboard_contract as contract
        import match_dashboard_cvs2_contract as adapter
        activity = dict(daemon_runs=[], supervisor_runs=[], permuter_runs=[dict(
            run='20261030-183601_permuter-batch_x', kind='permuter', state='active', status='running',
            first='2026-10-30T18:36:01+00:00', last='2026-10-30T19:10:31+00:00', total=226, started=32,
            finished=29, matches=0, time_s=300, results=[dict(target='BossModeCk', result='none')])])
        p = adapter.runs_panel(activity)
        contract.panel(p, contract.RUN)
        self.assertEqual([(i['kind'], i['state']) for i in p['items']], [('permuter', 'active')])
        self.assertEqual(p['items'][0]['target_ids'], [])  # bare function names carry no TU: no invented ids


class AdapterTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name)
        queue = self.root / 'try/matching'
        queue.mkdir(parents=True)
        history = [dict(event='claimed', time='2026-10-28T10:00:00+00:00', owner='w'),
                   dict(event='integrated', time='2026-10-28T11:00:00+00:00', commit='abc1234')]
        (queue / 'queue.json').write_text(json.dumps(dict(tasks={
            'tu/done': dict(status='integrated', result='MATCH', commit='abc1234', history=history),
            'tu/near': dict(status='pending', result='diff=3', history=[]),
            'tu/bad': 'not an object'})))
        rows = [dict(time='2026-10-28T10:30:00+00:00', target='tu/done', tier='t1', model='m',
                     diff_after=0, kind='call', cost_usd=0.5, run_id='a' * 32),
                dict(time='2026-10-28T10:31:00+00:00', target='tu/done', tier='t1', diff_after=0,
                     kind='summary', run_id='a' * 32),
                dict(time='2026-10-28T10:32:00+00:00', target='tu/near', tier='cpu', model=None,
                     diff_after='diff=3', kind='cpu', cost_usd=None, run_id='a' * 32)]
        (queue / 'attempts.jsonl').write_text(''.join(json.dumps(r) + '\n' for r in rows))

    def test_adapter_matches_legacy_entry_points(self):
        adapter = cvs2.Cvs2Adapter(self.root)
        self.assertEqual(stable(adapter.snapshot()), stable(match_dashboard.snapshot(self.root)))
        self.assertEqual(stable(adapter.target_detail('tu/done')),
                         stable(match_dashboard.target_detail('tu/done', self.root)))
        snap = adapter.snapshot()
        self.assertEqual(snap['counts'], dict(integrated=1, pending=1))
        self.assertIn('1 malformed queue tasks skipped.', snap['warnings'])
        self.assertEqual({t['target']: t['best'] for t in snap['tasks']}, {'tu/done': 0, 'tu/near': 3})
        detail = adapter.target_detail('tu/near')
        self.assertEqual((detail['unknown_cost'], detail['best']), (1, 3))
        # Missing ELF/inventory degrades to an explicit state, not an exception.
        self.assertIsInstance(snap['warnings'], list)

    def test_adapter_validates_ids_and_queries(self):
        adapter = cvs2.Cvs2Adapter(self.root)
        for bad in ('../CONTEXT.md', 'tu', 'tu/f/g', '', None, 'tu/f\n'):
            self.assertIsNone(adapter.target_detail(bad))
        self.assertIsNone(adapter.target_detail('tu/absent'))
        self.assertEqual(adapter.status_query({}), dict(range_='all', run=None))
        self.assertEqual(adapter.status_query(dict(run=['legacy'])), dict(range_='all', run='legacy'))
        self.assertIsNone(adapter.status_query(dict(range=['forever'])))
        self.assertIsNone(adapter.status_query(dict(run=['../x'])))

    def test_server_has_no_project_knowledge(self):
        tree = ast.parse((TOOLS / 'match_dashboard.py').read_text())
        imported = {a.name for n in ast.walk(tree) if isinstance(n, ast.Import) for a in n.names}
        imported |= {n.module for n in ast.walk(tree) if isinstance(n, ast.ImportFrom)}
        self.assertFalse(imported & {'match_progress', 'match_runs', 'hand_matches', 'match_phase',
                                     'match_telemetry'})
        source = (TOOLS / 'match_dashboard.py').read_text()
        for cvs2_detail in ('try/matching', 'attempts.jsonl', 'queue.json', 'INCLUDE_ASM', 'src/'):
            self.assertNotIn(cvs2_detail, source)

    def test_server_serves_any_adapter(self):
        page = self.root / 'page.html'
        page.write_text('<p>other project</p>')

        class Fake:
            def __init__(self):
                self.page = page

            def status_query(self, query):
                return dict(scope=query.get('scope', ['all'])[0])

            def snapshot(self, scope):
                return dict(project='other', scope=scope)

            def target_detail(self, target):
                return dict(id=target) if target == 'opaque-1' else None

        server = ThreadingHTTPServer(('127.0.0.1', 0), match_dashboard.handler(self.root, Fake()))
        thread = threading.Thread(target=server.serve_forever, daemon=True)
        thread.start()
        base = f'http://127.0.0.1:{server.server_port}'
        try:
            with urlopen(base + '/api/status?scope=lib') as response:
                self.assertEqual(json.load(response), dict(project='other', scope='lib'))
            with urlopen(base + '/api/target?name=opaque-1') as response:
                self.assertEqual(json.load(response), dict(id='opaque-1'))
            with urlopen(base + '/') as response:
                self.assertEqual(response.read(), b'<p>other project</p>')
            with self.assertRaises(HTTPError) as caught:
                urlopen(base + '/api/target?name=tu/f')
            self.assertEqual(caught.exception.code, 404)
            caught.exception.close()
        finally:
            server.shutdown()
            server.server_close()
            thread.join()


class LocalRunTest(unittest.TestCase):
    def test_local_run_guards_and_child(self):
        import tempfile
        from pathlib import Path
        from unittest.mock import patch, Mock
        from match_dashboard_cvs2 import Cvs2Adapter
        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            (root / 'CONTEXT.md').write_text('| Match | Matching / automatch | files | – | free |\n')
            adapter = Cvs2Adapter(root)
            self.assertEqual(adapter.local_run_start(b'{}')[0], 403)
            adapter.local_enabled = True
            request = dict(token=adapter.local_token, set='near', count=1, attempts=1, until='23:59')
            child = Mock()
            child.poll.return_value = None
            with patch.object(adapter, 'local_run_status', return_value=dict(active=False, reason=None)), \
                 patch.object(adapter, 'local_targets', return_value=['hr/test']), \
                 patch('match_dashboard_cvs2.subprocess.Popen', return_value=child) as launch, \
                 patch('match_dashboard_cvs2.threading.Thread') as monitor:
                self.assertEqual(adapter.local_run_start(json.dumps(request).encode())[0], 200)
                args = launch.call_args.args[0]
                self.assertIn('local-qwen14b', args)
                self.assertNotIn('--commit', args)
                self.assertEqual(args[args.index('--retry-policy') + 1], 'progress')
                self.assertEqual(adapter.local_run_start(json.dumps(dict(request, policy='loop')).encode())[0], 400)
                self.assertEqual(adapter.local_run_stop(json.dumps(request).encode())[0], 200)
                child.send_signal.assert_called_once()
                adapter.local_run_stop(json.dumps(request).encode())
                child.send_signal.assert_called_once()
                monitor.call_args.kwargs['args'][2].close()

    def test_ladder_guards_grid_and_codex_confirmation(self):
        """R102: token required, CPU-only by default, Codex only with confirm=spend, row claim blocks."""
        import tempfile
        from pathlib import Path
        from unittest.mock import patch, Mock
        from match_dashboard_cvs2 import Cvs2Adapter
        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            context = root / 'CONTEXT.md'
            context.write_text('| Match | Matching / automatch | files | – | free |\n')
            import match_db
            match_db.ladder_save(root / 'try/matching', {'hr/f': {'target': 'hr/f', 'best': 'a.c', 'best_score': 0, 'sent': [], 'gate': None,
                                                  'done': True, 'tiers': {'t0': {'score': 5}, 't1': {'score': 0, 'improved': True}}}})
            adapter = Cvs2Adapter(root)
            self.assertEqual(adapter.ladder_start(b'{}')[0], 403)
            status = adapter.ladder_status()
            self.assertEqual(status['rows'][0]['cells']['t1'], 0)
            self.assertEqual(status['report']['tiers']['t1']['match'], 1)
            adapter.local_enabled = True
            request = dict(token=adapter.local_token, set='near', count=1)
            child = Mock()
            child.poll.return_value = None
            child.pid = 999999
            with patch.object(adapter, 'ladder_targets', return_value=['hr/test']), \
                 patch('match_dashboard_cvs2.subprocess.Popen', return_value=child) as launch:
                code, body = adapter.ladder_start(json.dumps(dict(request, codex=True, codex_calls=20)).encode())
                self.assertEqual((code, launch.called), (400, False))
                self.assertEqual(adapter.ladder_start(json.dumps(request).encode())[0], 200)
                args = launch.call_args.args[0]
                self.assertNotIn('--codex', args)
                self.assertEqual(args[args.index('--tiers') + 1], '0-3')
                self.assertEqual(adapter.ladder_start(json.dumps(request).encode())[0], 409)  # already active
                child.poll.return_value = 0
                self.assertEqual(adapter.ladder_start(json.dumps(dict(request, codex=True, codex_calls=20, confirm='spend')).encode())[0], 200)
                args = launch.call_args.args[0]
                self.assertIn('--llm', args)
                self.assertEqual(args[args.index('--llm-calls') + 1], '20')
                self.assertEqual(args[args.index('--tiers') + 1], '0-5')
                self.assertEqual(args[args.index('--llm-provider') + 1], 'codex')
                code, res = adapter.ladder_start(json.dumps(dict(request, codex=True, codex_calls=15, llm_provider='gemini', llm_model='gemini-2.5-pro', confirm='spend')).encode())
                self.assertEqual((code, res['llm_provider'], res['llm_model']), (200, 'gemini', 'gemini-2.5-pro'))
                args = launch.call_args.args[0]
                self.assertEqual(args[args.index('--llm-provider') + 1], 'gemini')
                self.assertEqual(args[args.index('--llm-model') + 1], 'gemini-2.5-pro')
                code, res = adapter.ladder_start(json.dumps(dict(request, codex=True, codex_calls=10, llm_provider='gemini', llm_model='claude-sonnet-5-5-low', confirm='spend')).encode())
                self.assertEqual((code, res['llm_provider'], res['llm_model']), (200, 'gemini', 'claude-sonnet-5-5-low'))
                args = launch.call_args.args[0]
                self.assertEqual(args[args.index('--llm-provider') + 1], 'gemini')
                self.assertEqual(args[args.index('--llm-model') + 1], 'claude-sonnet-5-5-low')
                self.assertEqual(adapter.ladder_start(json.dumps(dict(request, codex=True, llm_provider='invalid', confirm='spend')).encode())[0], 400)
                self.assertEqual(adapter.ladder_start(json.dumps(dict(request, codex=True, llm_model='bad model!', confirm='spend')).encode())[0], 400)
                self.assertEqual(adapter.ladder_start(json.dumps(dict(request, codex=True, codex_calls=500, confirm='spend')).encode())[0], 400)
                # Loop: needs the spend confirmation, then re-seeds rounds until the total budget is used.
                loop = dict(request, codex_calls=20, minutes=5, total_calls=50)
                self.assertEqual(adapter.ladder_loop_start(json.dumps(loop).encode())[0], 400)
                self.assertEqual(adapter.ladder_loop_start(json.dumps(dict(loop, minutes=0, confirm='spend')).encode())[0], 400)
                with patch.object(adapter, 'ladder_round_calls', return_value=30):
                    self.assertEqual(adapter.ladder_loop_start(json.dumps(dict(loop, confirm='spend')).encode())[0], 200)
                    for _ in range(200):
                        if not adapter.ladder_loop['active']:
                            break
                        time.sleep(0.01)
                self.assertEqual({k: adapter.ladder_loop[k] for k in ('active', 'rounds', 'used_calls', 'stopped')},
                                 dict(active=False, rounds=2, used_calls=60, stopped='Total Codex call budget used.'))
                args = launch.call_args.args[0]
                self.assertEqual(args[args.index('--llm-calls') + 1], '20')  # min(per round, 50 - 30 left)
                self.assertEqual(adapter.ladder_status()['loop']['rounds'], 2)
            context.write_text('| Match | Matching / automatch | files | somebody | claimed |\n')
            self.assertIn('somebody', adapter.ladder_status()['reason'])

    def test_ladder_loop_stops_on_provider_limit_and_waits_on_claim(self):
        import tempfile, threading
        from pathlib import Path
        from unittest.mock import patch
        from match_dashboard_cvs2 import Cvs2Adapter
        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            (root / 'CONTEXT.md').write_text('| Match | Matching / automatch | files | – | free |\n')
            adapter = Cvs2Adapter(root)
            adapter.ladder_folder = root / 'run'
            adapter.ladder_folder.mkdir()
            def write(blocked):
                import match_db
                match_db.ladder_save(root / 'try/matching', {'tu/f': {'target': 'tu/f', 'best': None, 'best_score': None, 'sent': [],
                                                                      'tiers': {'t4': {'blocked': blocked}}}})
            write("max-claude-calls")
            self.assertIsNone(adapter.ladder_round_limit())
            write("You've hit your limit - resets 5pm")
            self.assertIn('hit your limit', adapter.ladder_round_limit())
            child = type('C', (), {'poll': lambda self: 0, 'pid': 1})()
            adapter.ladder_child = child
            adapter.ladder_loop = dict(active=True, until=time.time() + 60, total_calls=50, used_calls=0, rounds=0, targets=0, seeded=0, stopped=None)
            with patch.object(adapter, 'ladder_round_calls', return_value=0), patch.object(adapter, 'ladder_round') as rnd:
                adapter.ladder_loop_run({}, threading.Event())
            self.assertFalse(rnd.called)
            self.assertTrue(adapter.ladder_loop['stopped'].startswith('Provider limit reached'))
            # A claimed row is retried, then given up on after the bounded wait.
            adapter.claim_poll_s = 0.01
            claimed = (409, {'error': 'Matching / automatch is claimed by someone'}, 0)
            adapter.claim_wait_s = 5
            with patch.object(adapter, 'ladder_round', side_effect=[claimed, claimed, (200, {'targets': []}, 0)]) as rnd:
                self.assertEqual(adapter.ladder_round_wait({}, 5, threading.Event())[0], 200)
                self.assertEqual(rnd.call_count, 3)
            adapter.claim_wait_s = 0
            with patch.object(adapter, 'ladder_round', return_value=claimed) as rnd:
                self.assertEqual(adapter.ladder_round_wait({}, 5, threading.Event())[0], 409)
                self.assertEqual(rnd.call_count, 1)

    def test_stale_code_names_modules_changed_after_load(self):
        import tempfile, types, os
        from pathlib import Path
        from unittest.mock import patch
        from match_dashboard_cvs2 import Cvs2Adapter
        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            (root / 'tools').mkdir()
            mod = root / 'tools/fake_mod.py'
            mod.write_text('x = 1\n')
            (root / 'CONTEXT.md').write_text('| Match | Matching / automatch | files | – | free |\n')
            with patch.dict('sys.modules', {'fake_mod': types.SimpleNamespace(__file__=str(mod))}):
                adapter = Cvs2Adapter(root)
                self.assertEqual(adapter.stale_code(), [])
                later = mod.stat().st_mtime + 10
                os.utime(mod, (later, later))
                self.assertEqual(adapter.stale_code(), ['fake_mod.py'])
                self.assertEqual(adapter.ladder_status()['stale_code'], ['fake_mod.py'])

    def test_ladder_status_reports_log_error(self):
        import tempfile
        from pathlib import Path
        from match_dashboard_cvs2 import Cvs2Adapter
        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            (root / 'CONTEXT.md').write_text('| Match | Matching / automatch | files | – | free |\n')
            adapter = Cvs2Adapter(root)
            import match_db
            match_db.ladder_save(root / 'try/matching', {'tu/f': {'target': 'tu/f', 'best_score': 4, 'tiers': {}, 'sent': []}})
            state_dir = root / 'run1'
            state_dir.mkdir(parents=True)
            adapter.ladder_folder = state_dir
            (state_dir / 'ladder.log').write_text('Starting run\nmatch_daemon.BackendError: gemini CLI not found on PATH\n')
            status = adapter.ladder_status()
            self.assertEqual(status['ladder_error'], 'match_daemon.BackendError: gemini CLI not found on PATH')

    def test_ladder_loop_round_never_seeds(self):
        """R160: every game function is already indexed, so a round just starts (an exhausted rank is reported as is)."""
        from unittest.mock import patch
        from match_dashboard_cvs2 import Cvs2Adapter, RANK_EXHAUSTED
        with tempfile.TemporaryDirectory() as tmp:
            adapter = Cvs2Adapter(Path(tmp))
            round_ = dict(token='t', set='rank', count=5, codex_calls=20)
            started = (200, dict(targets=['a/b']))
            with patch.object(adapter, 'ladder_start', return_value=started) as start:
                self.assertEqual(adapter.ladder_round(round_, 8), (200, started[1], 0))
            self.assertEqual(json.loads(start.call_args.args[0])['codex_calls'], 8)
            with patch.object(adapter, 'ladder_start', return_value=(400, dict(error=RANK_EXHAUSTED))):
                self.assertEqual(adapter.ladder_round(round_, 8), (400, dict(error=RANK_EXHAUSTED), 0))
            self.assertFalse(hasattr(adapter, 'local_run_seed'))

    def test_grid_gate_follows_ladder_integration_rejection(self):
        """A diff-0 draft that integration rejected (ladder record) is Needs hand-fix in the grid, not Ready to integrate."""
        import match_db
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            store = root / 'try/matching'
            con = match_db.connect(match_db.db_path(store))
            match_db.add(con, ['pl00/ok', 'pl00/bad'])
            con.close()
            rec = lambda **kw: dict(best='x.c', best_score=0, sent=[], gate=None, tiers={'t1': {'score': 0}}, **kw)
            match_db.ladder_save(store, {'pl00/ok': dict(rec(), target='pl00/ok'),
                                         'pl00/bad': dict(rec(integration_failed=dict(key='k', reason='Does not compile')), target='pl00/bad')})
            rows = {r['target']: r for r in cvs2.Cvs2Adapter(root).pipeline_targets({'status': ['all']})['rows']}
            self.assertEqual((rows['pl00/ok']['gate'], rows['pl00/bad']['gate']), ('ready', 'rejected'))

    def test_picked_targets_and_steps(self):
        """R163: ticked functions run in the order given, minus matched and library ones; steps map to --tiers in running order."""
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / 'src').mkdir()
            (root / 'src/alpha.c').write_text('INCLUDE_ASM("asm/nonmatchings/alpha", one);\nINCLUDE_ASM("asm/nonmatchings/alpha", two);\n')
            pick = lambda *t: cvs2.picked_targets(root, dict(targets=list(t)))
            self.assertEqual(pick('alpha/two', 'alpha/done', 'alpha/one', 'alpha/two'), ['alpha/two', 'alpha/one'])
            with unittest.mock.patch.object(cvs2, 'library_target', side_effect=lambda t: t == 'alpha/one'):
                self.assertEqual(pick('alpha/one', 'alpha/two'), ['alpha/two'])
            with self.assertRaisesRegex(ValueError, 'already matched'):
                pick('alpha/done')
            for bad in ([], None, ['../x/y'], [3], ['alpha/one'] * 301):
                with self.assertRaisesRegex(ValueError, 'Select 1–300'):
                    cvs2.picked_targets(root, dict(targets=bad))
        self.assertEqual([cvs2.ladder_steps({}, llm) for llm in (False, True)], ['0-3', '0-5'])
        self.assertEqual(cvs2.ladder_steps(dict(stages=['t2', 't_fix', 't0']), False), 't0,t_fix,t2')
        self.assertEqual(cvs2.ladder_steps(dict(stages=['t4', 't1']), True), 't1,t4,t5')
        for stages, llm in (([], False), (['t9'], False), ('t0', False), (['t4'], False), (['t0'], True), (['t5'], False)):
            with self.assertRaises(ValueError):
                cvs2.ladder_steps(dict(stages=stages), llm)

    def test_ladder_retry_set_picks_tried_misses_without_codex(self):
        """Retry with Codex: closest first, within the gate, still asm, never sent to Codex;
        never a free pass and never offered to local Qwen."""
        from match_dashboard_cvs2 import Cvs2Adapter
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / 'src').mkdir()
            (root / 'src/pl00.c').write_text(''.join(f'INCLUDE_ASM("asm/nonmatchings/pl00", {f});\n' for f in ('a', 'b', 'c', 'd', 'e', 'big')))
            (root / 'src/lobby.c').write_text('INCLUDE_ASM("asm/nonmatchings/lobby", f);\n')
            import match_db
            rec = lambda score, **t4: dict(best_score=score, tiers=dict(t0=dict(score=score), **({'t4': t4} if t4 else {})))
            records = {'pl00/a': rec(15), 'pl00/b': rec(9), 'pl00/c': rec(4, calls=1), 'pl00/d': rec(25),
                       'pl00/e': rec(3, skipped='gate'),
                       'pl00/big': rec(1, skipped='prompt too large: x (9000 > 8000 chars)'), 'lobby/f': rec(2), 'pl00/gone': rec(5)}
            match_db.ladder_save(root / 'try/matching', {t: dict(r, target=t, best='x.c', sent=[], gate=None, done=True) for t, r in records.items()})
            adapter = Cvs2Adapter(root)
            self.assertEqual(adapter.ladder_targets(dict(set='retry', count=10), 20), ['pl00/e', 'pl00/b', 'pl00/a'])  # not pl00/big: oversized prompts never retry
            self.assertEqual(adapter.ladder_targets(dict(set='retry', count=1), 20), ['pl00/e'])
            with self.assertRaisesRegex(ValueError, 'within diff 2'):
                adapter.ladder_targets(dict(set='retry', count=10), 2)
            (root / 'CONTEXT.md').write_text('| Match | Matching / automatch | files | – | free |\n')
            adapter.local_enabled = True
            code, body = adapter.ladder_start(json.dumps(dict(token=adapter.local_token, set='retry', count=1)).encode())
            self.assertEqual(code, 400)
            self.assertIn('free pass', body['error'])
            with self.assertRaisesRegex(ValueError, 'Auto-match only'):
                adapter.local_targets(dict(set='retry', count=1))

    def test_ladder_picker_skips_library_parked_and_tried(self):
        """Near misses: smallest diff first, within the Codex cut-off, never library code,
        parked functions or ones an earlier ladder run tried; the set is recorded."""
        import tempfile
        from pathlib import Path
        from unittest.mock import patch, Mock
        from match_dashboard_cvs2 import Cvs2Adapter, library_target
        self.assertTrue(library_target('lf/sceSifLoadElfPart'))
        self.assertTrue(library_target('lobby/To_TournamentExit'))
        self.assertTrue(library_target('pl00/_sceRpcX'))
        self.assertTrue(library_target('srd/srd_reset_obj'))
        self.assertTrue(library_target('send/anything'))
        self.assertFalse(library_target('pl16/pl16_sp34'))
        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            (root / 'CONTEXT.md').write_text('| Match | Matching / automatch | files | – | free |\n')
            q = root / 'try/matching'
            q.mkdir(parents=True)
            (root / 'src').mkdir()
            (root / 'src/pl01.c').write_text(''.join(
                f'INCLUDE_ASM("asm/nonmatchings/pl01", {fn});\n'
                for fn in ('far', 'four', 'two', 'one', 'parked', 'tried')))
            task = lambda d: {'status': 'submitted', 'result': f'diff={d}'}
            import match_db
            with match_db.tasks_state(q) as st:
                st['tasks'].update({
                    'pl01/far': dict(task(20), history=[]), 'pl01/four': dict(task(4), history=[]), 'pl01/two': dict(task(2), history=[]),
                    'pl01/one': dict(task(1), history=[]), 'lf/sceSifX': dict(task(1), history=[]), 'request/_sceRpcY': dict(task(1), history=[]),
                    'pl01/parked': dict(task(1), history=[]), 'pl01/tried': dict(task(1), history=[]),
                    'pl01/done': {'status': 'submitted', 'result': 'MATCH', 'history': []}})
            match_db.append_attempt(q, {'target': 'pl01/parked', 'outcome': 'parked'})
            match_db.ladder_save(q, {'pl01/tried': {'target': 'pl01/tried', 'best_score': 1, 'best': None, 'gate': None, 'sent': [], 'tiers': {'t0': {'score': 1}}}})
            adapter = Cvs2Adapter(root, local_run=True)
            self.assertEqual(adapter.ladder_targets({'set': 'near', 'count': 10}, 8), ['pl01/one', 'pl01/two', 'pl01/four'])
            self.assertEqual(adapter.ladder_targets({'set': 'near', 'count': 2}, 3), ['pl01/one', 'pl01/two'])
            child = Mock(); child.poll.return_value = None; child.pid = 999999
            with patch('match_dashboard_cvs2.subprocess.Popen', return_value=child):
                code, body = adapter.ladder_start(json.dumps({'token': adapter.local_token, 'set': 'near', 'count': 1}).encode())
            self.assertEqual(code, 200, body)
            settings = match_db.runs_list(q, purpose='pipeline-ladder')[0]['settings']
            self.assertEqual(settings['set'], 'near')
            with match_db.tasks_state(q) as st:
                st['tasks'].clear()
                st['tasks']['pl01/parked'] = dict(task(1), history=[])
            with self.assertRaisesRegex(ValueError, 'No new functions'):
                adapter.ladder_targets({'set': 'near', 'count': 5}, 8)

    def test_pickers_skip_stale_matched_queue_entries(self):
        from unittest.mock import patch
        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            (root / 'src').mkdir()
            source = root / 'src/pl01.c'
            source.write_text('void already_c(void) {}\n'
                              'INCLUDE_ASM("asm/nonmatchings/pl01", pending);\n')
            queue = root / 'try/matching'
            queue.mkdir(parents=True)
            (queue / 'queue.json').write_text(json.dumps({'tasks': {
                t: dict(status='submitted', result='diff=5') for t in
                ('pl01/already_c', 'pl01/pending', 'missing/no_source')}}))
            adapter = cvs2.Cvs2Adapter(root)
            for mode in ('near', 'rank', 'tu'):
                with self.subTest(mode=mode), patch('match_dashboard_cvs2.run', return_value=(
                        0, 'pl01/already_c leaf 9\nmissing/no_source leaf 8\npl01/pending leaf 2')):
                    data = dict(set=mode, tu='pl01', count=1)
                    self.assertEqual(adapter.local_targets(data), ['pl01/pending'])
                    self.assertEqual(adapter.ladder_targets(data, 6), ['pl01/pending'])
            # No stale cached source inventory after an external integration.
            source.write_text('void already_c(void) {}\nvoid pending(void) {}\n')
            with self.assertRaisesRegex(ValueError, 'No new functions'):
                adapter.ladder_targets(dict(set='near'), 6)

    def test_ollama_and_ownership(self):
        import tempfile
        import io
        from pathlib import Path
        from unittest.mock import patch
        from match_dashboard_cvs2 import Cvs2Adapter
        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            context = root / 'CONTEXT.md'
            context.write_text('| Match | Matching / automatch | files | – | free |\n')
            adapter = Cvs2Adapter(root, local_run=True)
            with patch('match_dashboard_cvs2.urlopen', side_effect=OSError()):
                self.assertIn('unavailable', adapter.local_run_status()['reason'])
            with patch('match_dashboard_cvs2.urlopen', side_effect=[io.BytesIO(b'{}'), io.BytesIO(b'{"models":[]}')]):
                self.assertIn('missing', adapter.local_run_status()['reason'])
            with patch('match_dashboard_cvs2.urlopen', side_effect=[io.BytesIO(b'{}'), io.BytesIO(b'{"models":[{"name":"qwen2.5-coder:14b"}]}')]):
                self.assertIsNone(adapter.local_run_status()['reason'])
            context.write_text('| Match | Matching / automatch | files | somebody | claimed |\n')
            with patch('match_dashboard_cvs2.urlopen', side_effect=OSError()):
                self.assertIn('somebody', adapter.local_run_status()['reason'])

    def test_selection_and_validation(self):
        from unittest.mock import patch
        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            (root / 'src').mkdir()
            (root / 'src/hr.c').write_text(''.join(
                f'INCLUDE_ASM("asm/nonmatchings/hr", {fn});\n'
                for fn in ('hr_scr', 'near', 'ranked')))
            (root / 'try/matching').mkdir(parents=True)
            (root / 'try/matching/queue.json').write_text(json.dumps(dict(tasks={
                'hr/blocked': dict(result='diff=1', status='blocked'),
                'hr/near': dict(result='diff=2', status='submitted'),
                'hr/hr_scr': dict(status='available'),
                'hr/ranked': dict(status='available'),
                'hr/match': dict(result='MATCH', status='submitted'),
                'hr/busy': dict(result='diff=1', status='running')})))
            adapter = cvs2.Cvs2Adapter(root)
            self.assertEqual(adapter.local_targets(dict(set='near', count=1)), ['hr/near'])
            self.assertEqual(adapter.local_targets(dict(set='tu', tu='hr')), ['hr/hr_scr'])
            with self.assertRaises(ValueError):
                adapter.local_targets(dict(set='tu', tu='../hr'))
            with patch('match_dashboard_cvs2.run', return_value=(0, 'tiny 12\nhr/ranked leaf 2')):
                self.assertEqual(adapter.local_targets(dict(set='rank')), ['hr/ranked'])

    def test_recover_only_stopped_run_claim(self):
        from unittest.mock import Mock, patch
        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            (root / 'try/matching').mkdir(parents=True)
            tasks = {'hr/own': dict(owner='this-run', status='claimed'),
                     'hr/foreign': dict(owner='other-run', status='running'),
                     'hr/verified': dict(owner='this-run', status='verified'),
                     'hr/live': dict(owner='this-run', status='running', worker_pid=123)}
            (root / 'try/matching/queue.json').write_text(json.dumps(dict(tasks=tasks)))
            adapter = cvs2.Cvs2Adapter(root)
            with patch('match_dashboard_cvs2.run') as recover, patch('os.kill'):
                child = Mock()
                adapter.local_wait(child, 'this-run')
                child.wait.assert_called_once()
                self.assertEqual(recover.call_count, 1)
                self.assertIn('hr/own', recover.call_args.args)
                self.assertIn('--force', recover.call_args.args)

    def test_local_http_origin_and_token(self):
        from urllib.request import Request
        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            (root / 'CONTEXT.md').write_text('| Match | Matching / automatch | files | – | free |\n')
            adapter = cvs2.Cvs2Adapter(root, local_run=True)
            server = ThreadingHTTPServer(('127.0.0.1', 0), match_dashboard.handler(root, adapter))
            thread = threading.Thread(target=server.serve_forever, daemon=True)
            thread.start()
            base = 'http://127.0.0.1:' + str(server.server_port)
            try:
                for headers in ({'Content-Type': 'application/json'},
                                {'Content-Type': 'application/json', 'Origin': 'https://foreign.invalid'},
                                {'Content-Type': 'application/json', 'Origin': base}):
                    for route in ('start', 'plan'):
                        with self.assertRaises(HTTPError) as error:
                            urlopen(Request(base + '/api/local-run/' + route, data=b'{}', headers=headers))
                        self.assertEqual(error.exception.code, 403)
                        error.exception.close()
                with urlopen(base + '/api/local-run/status') as response:
                    self.assertTrue(json.load(response)['enabled'])
            finally:
                server.shutdown()
                server.server_close()
                thread.join()

    def test_fake_ollama_http(self):
        from http.server import BaseHTTPRequestHandler
        from unittest.mock import patch
        class Ollama(BaseHTTPRequestHandler):
            def do_GET(self):
                self.send_response(200)
                self.end_headers()
                self.wfile.write(b'{"models":[{"name":"qwen2.5-coder:14b"}]}' if self.path == '/api/tags' else b'{"version":"fake"}')
            def log_message(self, *_):
                pass
        server = ThreadingHTTPServer(('127.0.0.1', 0), Ollama)
        thread = threading.Thread(target=server.serve_forever, daemon=True)
        thread.start()
        try:
            with tempfile.TemporaryDirectory() as folder:
                root = Path(folder)
                (root / 'CONTEXT.md').write_text('| Match | Matching / automatch | files | – | free |\n')
                adapter = cvs2.Cvs2Adapter(root, local_run=True)
                def fake_url(url, **kw):
                    self.assertTrue(url.startswith('http://127.0.0.1:11434/'))
                    return urlopen(url.replace(':11434/', ':' + str(server.server_port) + '/'), **kw)
                with patch('match_dashboard_cvs2.urlopen', side_effect=fake_url):
                    self.assertIsNone(adapter.local_run_status()['reason'])
        finally:
            server.shutdown()
            server.server_close()
            thread.join()

    def test_run_lock_survives_adapter_restart(self):
        with tempfile.TemporaryDirectory() as folder:
            first, second = cvs2.Cvs2Adapter(folder), cvs2.Cvs2Adapter(folder)
            lock = first.local_file_lock()
            try:
                with self.assertRaises(ValueError):
                    second.local_file_lock()
            finally:
                lock.close()
            second.local_file_lock().close()

    def test_short_run_completion_and_error_are_visible(self):
        from unittest.mock import Mock
        with tempfile.TemporaryDirectory() as folder:
            adapter = cvs2.Cvs2Adapter(folder)
            adapter.local_child = Mock()
            adapter.local_child.poll.return_value = 0
            adapter.local_log = Path(folder) / 'daemon.log'
            adapter.local_log.write_text(json.dumps(dict(target='hr/blocked', status='skipped', reason='blocked (diff=4)')) + '\n' +
                                         json.dumps(dict(stopped='exhausted')) + '\n')
            result = adapter.local_run_result()
            self.assertIn('0 model call(s)', result)
            self.assertIn('skipped', result)
            self.assertIn('blocked (diff=4)', result)
            adapter.local_log.write_text(json.dumps(dict(attempt=0, score=4)) + '\n' +
                                         json.dumps(dict(target='hr/near', status='blocked', error='worker validation failed')) + '\n')
            self.assertIn('1 model call(s)', adapter.local_run_result())
            adapter.local_child.poll.return_value = 1
            adapter.local_log.write_text('Traceback\nLocalModelError: Ollama failed\n')
            self.assertIn('Ollama failed', adapter.local_run_result())
            adapter.local_child.poll.return_value = None
            self.assertIsNone(adapter.local_run_result())


    def test_nonmatch_wording_preserves_real_errors(self):
        from unittest.mock import Mock
        with tempfile.TemporaryDirectory() as folder:
            adapter = cvs2.Cvs2Adapter(folder)
            adapter.local_child = Mock()
            adapter.local_child.poll.return_value = 0
            adapter.local_log = Path(folder) / 'daemon.log'
            row = dict(target='d/_d_utod', status='blocked', score=2,
                       error='matching.py run: STOP: worker failed; inspect retained log; no candidate accepted')
            adapter.local_log.write_text(json.dumps(row))
            result = adapter.local_run_result()
            self.assertIn('No exact match (best candidate diff=2)', result)
            self.assertNotIn('worker failed', result)
            row['error'] = 'Compiler unavailable'
            adapter.local_log.write_text(json.dumps(row))
            self.assertIn('Compiler unavailable', adapter.local_run_result())
            self.assertNotIn('No exact match', adapter.local_run_result())


    def test_launch_error_hides_previous_run_across_polls(self):
        import subprocess
        page = (TOOLS.parent / 'docs/matching-dashboard.html').read_text()
        script = page.rsplit('<script>', 1)[1].split('</script>', 1)[0]
        harness = r"""
const assert=require('node:assert/strict');
const nodes={};const node=id=>nodes[id]??=( {value:'1',checked:false,hidden:false,options:[]} );
node('localset').value='rank';node('localuntil').value='23:59';node('runstage').value='model';node('runbackend').value='qwen';
global.document={getElementById:node,addEventListener(){},querySelector:()=>({firstChild:{}})};
const idle=extra=>({enabled:true,token:'t',active:false,mode:null,reason:null,tiers:['t0','t1','t2','t3','t4','t5'],rows:[],report:null,settings:{},loop:null,
  pending_all:0,needs_fix:[],qwen:{active:false,result:'Last run: OLD TARGET',history:[],summary:null},...extra});
let tick,fail=false,current=idle();
global.setInterval=fn=>{tick=fn;};
global.fetch=async(url,options)=>url.endsWith('/plan')?{ok:true,json:async()=>({plan:{targets:['a/b'],tiers:'0-3'}})}
  :options?{ok:!fail,json:async()=>fail?{error:'No claimable targets'}:{targets:['a/b']}}:{ok:true,json:async()=>current};
""" + script + r"""
(async()=>{
const drain=()=>new Promise(resolve=>setImmediate(resolve));
await drain();assert.match(node('ladderreason').textContent,/OLD TARGET/);
fail=true;node('runform').onsubmit({preventDefault(){}});await drain();
assert.equal(node('ladderreason').textContent,'No claimable targets');
await tick();assert.equal(node('ladderreason').textContent,'No claimable targets');
fail=false;current=idle({active:true,mode:'qwen',qwen:{active:true,stopping:false}});node('runform').onsubmit({preventDefault(){}});await drain();
assert.match(node('ladderreason').textContent,/Started|running/);
await tick();assert.match(node('ladderreason').textContent,/running/);
current=idle({qwen:{active:false,result:'Last run: NEW TARGET',history:[],summary:null}});await tick();
assert.equal(node('ladderreason').textContent,'Last run: NEW TARGET');
// Integrate posts one call for every ready match; Stop posts once.
const sent=[];const base=global.fetch;global.fetch=async(url,options)=>{if(options)sent.push(url);return base(url,options);};
current=idle({pending_all:3});await tick();assert.equal(node('runintegrate').textContent,'Integrate matches (3)');assert.equal(node('runintegrate').disabled,false);
node('runintegrate').onclick();await drain();node('runstop').onclick();await drain();
assert.deepEqual(sent.filter(u=>/integrate|stop/.test(u)),['/api/pipeline/integrate','/api/pipeline/stop']);
})().catch(e=>{console.error(e);process.exitCode=1;});
"""
        subprocess.run(['node', '-e', harness], check=True, capture_output=True, text=True)

    def test_no_seed_controls_in_the_pipeline_launcher(self):
        page = (TOOLS.parent / 'docs/matching-dashboard.html').read_text()
        for control in ('localseed', 'localseedcount', 'localseedresult', 'pipeline/seed'):
            with self.subTest(control=control):
                self.assertNotIn(control, page)

    def test_gate_auto_fixer_drawer_present(self):
        page = (TOOLS.parent / 'docs/matching-dashboard.html').read_text()
        for control in ('gatefixer', 'gatescan', 'gaterepairall', 'gateclasses', 'gatefixerlist', "post('gatefix'"):
            with self.subTest(control=control):
                self.assertIn(control, page)

    def test_adapter_indexes_the_game_catalog_on_start(self):
        from unittest.mock import patch
        with tempfile.TemporaryDirectory() as folder:
            with patch('match_dashboard_cvs2.run', return_value=(0, '{"added": 0}')) as index:
                cvs2.Cvs2Adapter(Path(folder))
            self.assertIn(('python3', 'tools/matching.py', 'index-catalog'), [c.args[1:] for c in index.call_args_list])

    def test_now_six_claims_do_not_imply_six_running(self):
        import subprocess
        page = (TOOLS.parent / 'docs/matching-dashboard.html').read_text()
        code = 'function nowGroups' + page.split('function nowGroups', 1)[1].split("$('nowcards').onclick", 1)[0]
        harness = r"""
const assert=require('node:assert/strict');
const box={html:'',insertAdjacentHTML(position,html){this.html+=html;}};
const $=()=>box,document={activeElement:null},state={truncated:false};
const setHtml=(node,html)=>node.html=html,esc=String,phaseText=()=> 'Model attempt',dur=String;
const timeHTML=String,spark=()=>'',recordedSpend=()=>'$0',stateText={active:'recent heartbeat'};
""" + code + r"""
const claims=Array.from({length:6},(_,i)=>({target:'game/f'+i,state:'active',status:'claimed',phase:null,scores:[]}));
claims[5].phase={stage:'model'};
let n={workers:claims,last_run:null,candidates:[]};
assert.equal(nowGroups(n).reported.length,1);assert.equal(nowGroups(n).pending,5);
renderNow(n);assert.equal((box.html.match(/<article /g)||[]).length,1);
assert(box.html.includes('5 queue claim(s) without a fresh work-phase report'));
assert(box.html.includes('Local Qwen runs one target at a time'));
claims[5].state='stale';renderNow(n);
assert(box.html.includes('No fresh work phase reported'));
assert(!box.html.includes('<article '));
assert(box.html.includes('6 queue claim(s)'));
"""
        subprocess.run(['node', '-e', harness], check=True, capture_output=True, text=True)


class LadderIntegrationActionTests(unittest.TestCase):
    def test_token_pending_active_and_launch(self):
        from unittest.mock import Mock, patch
        from match_dashboard_cvs2 import Cvs2Adapter
        import match_ladder
        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            (root / 'CONTEXT.md').write_text('| Match | Matching / automatch | files | – | free |\n')
            (root / 'src').mkdir()
            (root / 'src/pl00.c').write_text('INCLUDE_ASM("asm/nonmatchings/pl00", f);\n')
            state = root / 'try/matching/matching.db'
            rec = match_ladder.new_record('pl00/f')
            rec.update(best_score=0, best='draft.c')
            match_ladder.save_state(state, {'pl00/f': rec})
            adapter = Cvs2Adapter(root, local_run=True)
            self.assertEqual(adapter.ladder_status()['pending'], 1)
            self.assertEqual(adapter.ladder_integrate(b'{}')[0], 403)
            body = json.dumps(dict(token=adapter.local_token)).encode()
            child = Mock(); child.poll.return_value = None
            with patch('match_dashboard_cvs2.subprocess.Popen', return_value=child) as launch:
                self.assertEqual(adapter.ladder_integrate(body)[0], 202)
                self.assertIn('integrate', launch.call_args.args[0])
                self.assertIn('--ladder-run', launch.call_args.args[0])  # R153: one command for ladder + queue MATCHes
                self.assertIn('tools/match_queue_integrate.py', launch.call_args.args[0])
                self.assertEqual(adapter.ladder_status()['reason'], 'Integrating matches.')
                self.assertEqual(adapter.ladder_integrate(body)[0], 409)
            child.poll.return_value = 0
            adapter.ladder_integration_result.write_text(json.dumps(dict(integrated=['pl00/f'], failed={}, commit='abc')))
            self.assertEqual(adapter.ladder_status()['integration_result']['commit'], 'abc')
            (root / 'src/pl00.c').write_text('void f(void) {}\n')
            self.assertEqual(adapter.ladder_status()['pending'], 0)
            self.assertEqual(adapter.ladder_integrate(body)[0], 400)
            other = match_ladder.new_record('pl00/g')
            other.update(best_score=0, best='g.c')
            adapter.ladder_target_set = {'pl00/f'}  # this run's targets; g belongs to an earlier run
            match_ladder.save_state(state, {'pl00/g': other})
            (root / 'src/pl00.c').write_text('void f(void) {}\nINCLUDE_ASM("asm/nonmatchings/pl00", g);\n')
            with patch('match_dashboard_cvs2.subprocess.Popen', return_value=child) as launch:
                status = adapter.ladder_status()
                self.assertEqual((status['pending'], status['pending_all']), (0, 1))
                code, result = adapter.ladder_integrate(json.dumps(dict(token=adapter.local_token, all=True)).encode())
                self.assertEqual((code, result['count']), (202, 1))
                self.assertIn('--ladder-all', launch.call_args.args[0])
                self.assertNotIn('--state', launch.call_args.args[0])


class PipelineControllerTests(unittest.TestCase):
    """R146: one controller over matching.db for cpu / qwen / llm runs, plus store-backed panels."""

    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory(); self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name)
        (self.root / 'CONTEXT.md').write_text('| Match | Matching / automatch | files | – | free |\n')
        (self.root / 'src').mkdir()
        self.adapter = cvs2.Cvs2Adapter(self.root, local_run=True)
        self.body = lambda **kw: json.dumps(dict(token=self.adapter.local_token, **kw)).encode()

    def test_status_comes_from_the_store_and_reports_runs(self):
        import match_db
        q = self.root / 'try/matching'
        match_db.ladder_save(q, {'pl00/f': {'target': 'pl00/f', 'best': None, 'best_score': 3, 'sent': [], 'gate': None,
                                             'done': False, 'tiers': {'t0': {'score': 3}}}})
        match_db.runs_upsert(q, 'r1', purpose='pipeline-ladder', status='completed', settings={'targets': ['pl00/f']})
        s = self.adapter.pipeline_status()
        self.assertEqual((s['store'], s['active'], s['mode']), ('try/matching/matching.db', False, None))
        self.assertEqual([r['target'] for r in s['rows']], ['pl00/f'])
        self.assertEqual([r['run_id'] for r in s['runs']], ['r1'])
        self.assertEqual(s['tiers'], ['t0', 't1', 't2', 't3', 't4', 't5'])
        json.dumps(s, allow_nan=False)

    def test_token_modes_and_dispatch(self):
        from unittest.mock import patch
        self.assertEqual(self.adapter.pipeline_plan(b'{}')[0], 403)
        self.assertEqual(self.adapter.pipeline_plan(self.body(mode='bogus'))[0], 400)
        with patch.object(self.adapter, 'ladder_start', return_value=(200, {})) as ladder, \
             patch.object(self.adapter, 'local_run_start', return_value=(200, {})) as qwen:
            self.adapter.pipeline_start(self.body(mode='cpu'))
            self.assertEqual(json.loads(ladder.call_args.args[0])['llm'], False)
            self.adapter.pipeline_start(self.body(mode='llm', llm_provider='claude', confirm='spend'))
            sent = json.loads(ladder.call_args.args[0])
            self.assertEqual((sent['llm'], sent['llm_provider'], sent['confirm']), (True, 'claude', 'spend'))
            self.adapter.pipeline_start(self.body(mode='qwen', set='near'))
            self.assertEqual(qwen.call_count, 1)
            self.assertEqual(ladder.call_count, 2)
        self.assertEqual(self.adapter.pipeline_start(self.body(mode='nope'))[0], 400)

    def test_llm_needs_spend_confirmation_and_runs_are_recorded_in_the_store(self):
        import match_db
        from unittest.mock import Mock, patch
        # R238: ladder_finish runs child.wait() on a thread; a Mock wait() returns at once and the run is
        # recorded 'failed' before the 'running' check. Hold the fake child until the test releases it.
        release = threading.Event()
        child = Mock(); child.poll.return_value = None; child.pid = 999999
        child.wait.side_effect = lambda *a, **kw: (release.wait(10), 0)[1]
        self.addCleanup(release.set)
        with patch.object(self.adapter, 'ladder_targets', return_value=['hr/a']), \
             patch('match_dashboard_cvs2.subprocess.Popen', return_value=child) as launch:
            self.assertEqual(self.adapter.pipeline_start(self.body(mode='llm', set='near'))[0], 400)
            self.assertFalse(launch.called)
            code, res = self.adapter.pipeline_start(self.body(mode='cpu', set='near'))
            self.assertEqual(code, 200, res)
            self.assertNotIn('--state', launch.call_args.args[0])
            self.assertEqual(launch.call_args.args[0][launch.call_args.args[0].index('--tiers') + 1], '0-3')
        run = match_db.runs_list(self.root / 'try/matching', purpose='pipeline-ladder')[0]
        self.assertEqual((run['status'], run['settings']['targets'], run['settings']['mode']), ('running', ['hr/a'], 'cpu'))
        self.assertFalse(list((self.root / 'try').glob('ladder*')) + list((self.root / 'try').glob('dashboard-local*')))
        self.assertEqual(self.adapter.pipeline_status()['mode'], 'ladder')
        self.assertEqual(self.adapter.pipeline_start(self.body(mode='cpu', set='near'))[0], 409)
        release.set()  # the child exits 0: the finish thread records the run as completed
        deadline = time.time() + 5
        while match_db.runs_list(self.root / 'try/matching', purpose='pipeline-ladder')[0]['status'] == 'running' \
                and time.time() < deadline:
            time.sleep(0.01)
        self.assertEqual(match_db.runs_list(self.root / 'try/matching', purpose='pipeline-ladder')[0]['status'], 'completed')

    def test_http_routes(self):
        from urllib.request import Request
        server = ThreadingHTTPServer(('127.0.0.1', 0), match_dashboard.handler(self.root, self.adapter))
        thread = threading.Thread(target=server.serve_forever, daemon=True); thread.start()
        base = 'http://127.0.0.1:' + str(server.server_port)
        try:
            with urlopen(base + '/api/pipeline/status') as response:
                self.assertTrue(json.load(response)['enabled'])
            for route in ('plan', 'start', 'stop', 'integrate'):
                with self.assertRaises(HTTPError) as error:
                    urlopen(Request(base + '/api/pipeline/' + route, data=b'{}', headers={'Content-Type': 'application/json'}))
                self.assertEqual(error.exception.code, 403)  # same-origin Origin header required, like every write
                error.exception.close()
            req = Request(base + '/api/pipeline/plan', data=b'{}', headers={'Content-Type': 'application/json', 'Origin': base})
            with self.assertRaises(HTTPError) as error:
                urlopen(req)
            self.assertEqual(error.exception.code, 403)  # token missing
            error.exception.close()
        finally:
            server.shutdown(); server.server_close(); thread.join()


if __name__ == '__main__':
    unittest.main()
