#!/usr/bin/env python3
"""Fake-process tests for tools/match_supervisor.py (no compiler, model or real queue)."""
import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile
import time
import unittest

TOOLS = Path(__file__).resolve().parent
FAKE = r'''
import fcntl, json, os, sys, uuid
p = os.environ['FAKE_QUEUE']; a = sys.argv[1:]
lock = open(p + '.lock', 'a'); fcntl.flock(lock, fcntl.LOCK_EX)  # like the real queue
s = json.load(open(p))
def save(): json.dump(s, open(p, 'w'))
t = s['tasks']
if a[0] == 'status': print(json.dumps(t[a[2]] if '--target' in a else t))
elif a[0] == 'seed': s['seeded'] = s.get('seeded', 0) + 1
elif a[0] == 'claim':
    for k, v in t.items():
        if v['status'] == 'available':
            v.update(status='claimed', owner=a[2], token=uuid.uuid4().hex)
            v.setdefault('history', []).append({'event': 'claimed', 'owner': a[2]}); save()
            print(json.dumps({'target': k, **v})); sys.exit(0)
    sys.exit('STOP: no available tasks')
elif a[0] == 'run':
    v = t[a[1]]; assert v['owner'] == a[3] and v['token'] == a[5]
    if '--draft' in a:  # draft file holds its own score; record a manifest like the runner
        draft = a[a.index('--draft') + 1]; result = open(draft).read().strip()
        m = draft + '.manifest.json'
        json.dump({'candidates': [{'draft_path': draft, 'comparison_result': result}]}, open(m, 'w'))
        v.setdefault('history', []).append({'event': 'run', 'manifest': m}); s.setdefault('runs', []).append(result)
    else:
        result = os.environ.get('FAKE_RESULT_' + a[1].split('/')[1], 'MATCH')
    v.update(status='submitted' if result != 'compile' else 'blocked', result=result)
elif a[0] == 'recover':
    t[a[1]].update(status='available', owner=None, token=None); s.setdefault('recovered', []).append(a[1])
    s.setdefault('reasons', []).append(a[a.index('--reason') + 1])
elif a[0] == 'integrate':
    if s.get('busy', 0): s['busy'] -= 1; save(); sys.exit('STOP: integration/context lock busy; retry later')
    t[a[1]]['status'] = 'verified'; s.setdefault('integrated', []).append(a[1])
elif a[0] == 'finish': t[a[1]]['status'] = 'integrated'
save()
'''

SCORED = r'''
import subprocess, sys
fake, target, owner, token, scratch, *results = sys.argv[1:]
for i, r in enumerate(results):
    d = f'{scratch}/d{i}.c'; open(d, 'w').write(r)
    subprocess.run([sys.executable, fake, 'run', target, '--owner', owner, '--token', token, '--draft', d])
'''


class Test(unittest.TestCase):
    def setUp(self):
        self.dir = Path(tempfile.mkdtemp(prefix='suptest-'))
        (self.dir / 'fake.py').write_text(FAKE)
        self.q = self.dir / 'q.json'
        os.environ['FAKE_QUEUE'] = str(self.q)
        os.environ['CVS2_MATCHING'] = str(self.dir / 'fake.py')
        sys.path.insert(0, str(TOOLS))
        import importlib, match_supervisor
        self.m = importlib.reload(match_supervisor)

    def queue(self, n, **extra):
        self.q.write_text(json.dumps({'tasks': {f'tu/f{i}': {'status': 'available'} for i in range(n)}, **extra}))

    def sup(self, worker, *args, commit=True):
        a = ['--workers', '2', '--poll', '0.05', '--busy-wait', '0.01', '--log-root', str(self.dir / 'logs'),
             '--models', 'cmd:' + worker, *args]
        ap_args = self.m.argparse.ArgumentParser()
        s = self.m.Supervisor.__new__(self.m.Supervisor)
        parsed = None
        orig = self.m.Supervisor.__init__
        def capture(self_, a_):
            nonlocal parsed; parsed = self_; orig(self_, a_)
        self.m.Supervisor.__init__ = capture
        self.m.Supervisor.legacy_claimed = lambda self_: False
        self.m.Supervisor.inputs_dirty = lambda self_: self.dirty
        self.commits = []
        def fake_commit(self_, w, tu, fn):
            self.commits.append((w['target'], w['model'])); self_.accepted.append(w['target'])
            self_.mx('finish', w['target'], '--commit', 'fake'); return True
        if commit:
            self.m.Supervisor.commit = fake_commit
        self.dirty = ''
        try:
            rc = self.m.main(a)
        finally:
            self.m.Supervisor.__init__ = orig
        return rc, parsed, json.loads(self.q.read_text())

    def run_cmd(self):
        return f'{sys.executable} {self.dir / "fake.py"} run {{target}} --owner {{owner}} --token {{token}}'

    def test_round_claims_distinct_and_integrates_match(self):
        self.queue(3)
        rc, s, q = self.sup(self.run_cmd())
        self.assertEqual(rc, 0)
        self.assertEqual(sorted(t for t, _ in self.commits), ['tu/f0', 'tu/f1'])
        owners = {q['tasks'][t]['owner'] for t in ('tu/f0', 'tu/f1')}
        self.assertEqual(len(owners), 2)
        self.assertEqual(q['tasks']['tu/f2']['status'], 'available')

    def test_stop_during_integration_recovers_rest(self):
        self.queue(2)
        orig = self.m.Supervisor.integrate
        def first_then_stop(self_, w):
            orig(self_, w); self_.stop_reason = 'integration errors'
        self.m.Supervisor.integrate = first_then_stop
        try:
            rc, s, q = self.sup(self.run_cmd())
        finally:
            self.m.Supervisor.integrate = orig
        self.assertEqual(len(self.commits), 1)
        self.assertEqual(len(q.get('recovered', [])), 1)
        self.assertNotIn('submitted', [t['status'] for t in q['tasks'].values()])

    def test_cmd_template_scratch_with_spaces(self):
        s = self.m.Supervisor.__new__(self.m.Supervisor)
        s.a = self.m.argparse.Namespace(attempts=1, worker_timeout=60)
        s.active, s.deadline, s.log = ['cmd:echo {scratch}'], None, lambda msg: None
        s.logdir = self.dir / 'with space'
        w = s.spawn(0, {'target': 'tu/f', 'owner': 'o', 'token': 't'}, 1)
        self.assertEqual(w['proc'].args, ['echo', str(self.dir / 'with space' / 'r1-w0')])
        w['proc'].wait(); w['log'].close()

    def test_claude_trailer_from_model(self):
        self.assertEqual(self.m.claude_trailer('sonnet'), 'Claude Sonnet 5.5 <noreply@anthropic.com>')
        self.assertEqual(self.m.claude_trailer('claude-opus-5-5'), 'Claude Opus 5.5 <noreply@anthropic.com>')
        self.assertEqual(self.m.claude_trailer('claude-haiku-5-5'), 'Claude Haiku 5.5 <noreply@anthropic.com>')

    def test_diff_is_recovered_not_integrated(self):
        self.queue(2)
        os.environ['FAKE_RESULT_f1'] = 'diff=3'
        try:
            rc, s, q = self.sup(self.run_cmd())
        finally:
            del os.environ['FAKE_RESULT_f1']
        self.assertEqual([t for t, _ in self.commits], ['tu/f0'])
        self.assertEqual(q['recovered'], ['tu/f1'])

    def test_timeout_kills_own_group_and_recovers(self):
        self.queue(2)
        rc, s, q = self.sup(f'{sys.executable} -c "import time; time.sleep(60)"', '--worker-timeout', '0.5')
        self.assertEqual(sorted(q['recovered']), ['tu/f0', 'tu/f1'])
        self.assertEqual(self.commits, [])

    def test_usage_limit_stops_after_round(self):
        self.queue(4)
        rc, s, q = self.sup(f'{sys.executable} -c "print(\'You have hit your usage limit\')"', '--rounds', '3')
        self.assertEqual(rc, 1)
        self.assertIn('usage', s.stop_reason)
        self.assertEqual(sum(v['status'] == 'available' for v in q['tasks'].values()), 4)

    def test_busy_lock_backs_off_then_integrates(self):
        self.queue(1, busy=2)
        rc, s, q = self.sup(self.run_cmd(), '--workers', '1')
        self.assertEqual(q['integrated'], ['tu/f0'])

    def test_auth_failure_stops(self):
        self.queue(2)
        rc, s, q = self.sup(f'{sys.executable} -c "print(\'Failed to authenticate: OAuth session expired\')"', '--rounds', '2')
        self.assertIn('auth', s.stop_reason)

    def scored(self, *results):
        # Worker scoring drafts in order; each draft file's text is its fake score.
        (self.dir / 'scored.py').write_text(SCORED)
        return (f'{sys.executable} {self.dir / "scored.py"} {self.dir / "fake.py"} {{target}} {{owner}} {{token}} '
                '{scratch} ' + ' '.join(results))

    def test_best_diff_rescored_and_reported(self):
        self.queue(1)
        rc, s, q = self.sup(self.scored('diff=4', 'diff=9', 'compile'), '--workers', '1')
        self.assertEqual(q['runs'], ['diff=4', 'diff=9', 'compile', 'diff=4'])
        self.assertIn('best diff=4 draft', q['reasons'][0])
        self.assertEqual(self.commits, [])

    def test_lost_match_rescored_and_integrated(self):
        self.queue(1)
        rc, s, q = self.sup(self.scored('diff=2', 'MATCH', 'diff=5'), '--workers', '1')
        self.assertEqual(q['runs'][-1], 'MATCH')
        self.assertEqual([t for t, _ in self.commits], ['tu/f0'])

    def test_deadline_stops_further_rounds(self):
        self.queue(6)
        (self.dir / 'slow.py').write_text('import subprocess, sys, time\ntime.sleep(0.5)\n'
                                          'subprocess.run([sys.executable, *sys.argv[1:]])')
        slow = f'{sys.executable} {self.dir / "slow.py"} ' + self.run_cmd().split(' ', 1)[1]
        rc, s, q = self.sup(slow, '--rounds', '0', '--duration', '0.02', '--min-round', '0')
        self.assertIn('deadline', s.stop_reason)
        self.assertGreaterEqual(len(self.commits), 2)
        self.assertLess(len(self.commits), 6)

    def test_deadline_cuts_worker_timeout(self):
        self.queue(1)
        rc, s, q = self.sup(f'{sys.executable} -c "import time; time.sleep(60)"', '--workers', '1',
                            '--duration', '0.01', '--min-round', '0')
        self.assertEqual(q['recovered'], ['tu/f0'])

    def test_unbounded_rounds_refused(self):
        self.queue(1)
        rc, s, q = self.sup(self.run_cmd(), '--rounds', '0')
        self.assertEqual(rc, 1)
        self.assertEqual(q['tasks']['tu/f0']['status'], 'available')
        rc, s, q = self.sup(self.run_cmd(), '--rounds', '0', '--claude-pct-per-usd', '1')
        self.assertEqual(rc, 1)  # no --claude-start-pct: usage unknown

    def test_stream_rate_limit_status_stops(self):
        self.queue(4)
        event = json.dumps({'type': 'rate_limit_event', 'rate_limit_info': {'status': 'allowed_warning',
                                                                           'rateLimitType': 'five_hour'}})
        (self.dir / 'ev.py').write_text(f'print({event!r})')
        rc, s, q = self.sup(f'{sys.executable} {self.dir / "ev.py"}', '--rounds', '3')
        self.assertIn('allowed_warning', s.stop_reason)

    def test_stream_allowed_and_429_text_do_not_stop(self):
        self.assertIsNone(self.m.limit_reason(
            '{"type":"rate_limit_event","rate_limit_info":{"status":"allowed"}}\n'
            '{"type":"assistant","message":"see line 429, rate limit helper"}\n'))

    def test_plain_text_limit_lines(self):
        for text in ['quota table at 0x429 (rate limit helper)', 'fixed 429 diff lines', 'rate limiting loop']:
            self.assertIsNone(self.m.limit_reason(text), text)
        for text in ['ERROR: You have hit your usage limit', 'stream error: status 429 Too Many Requests',
                     'Rate limit reached for requests', 'You exceeded your current quota']:
            self.assertTrue(self.m.limit_reason(text), text)

    def test_usage_cmd_threshold(self):
        self.queue(2)
        rc, s, q = self.sup(self.run_cmd(), '--usage-cmd', 'echo 91%', '--usage-stop', '85')
        self.assertIn('91%', s.stop_reason)
        self.assertEqual(self.commits, [])
        rc, s, q = self.sup(self.run_cmd(), '--usage-cmd', 'echo 40', '--usage-stop', '85')
        self.assertEqual(len(self.commits), 2)

    def test_usage_cmd_failure_stops(self):
        self.queue(1)
        rc, s, q = self.sup(self.run_cmd(), '--usage-cmd', 'false')
        self.assertIn('usage check failed', s.stop_reason)

    def gate(self, **kw):
        s = self.m.Supervisor.__new__(self.m.Supervisor)
        s.a = self.m.argparse.Namespace(**{'usage_stop': 70, 'codex_sessions': str(self.dir / 'codex'),
                                           'claude_start_pct': None, 'claude_pct_per_usd': None,
                                           'rounds': 1, 'usage_cmd': None, 'workers': 2, **kw})
        s.deadline, s.claude_workers = None, 0
        s.models, s.claude_cost, s.log = ['claude', 'codex'], 0.0, lambda msg: None
        return s

    def rollout(self, pct, resets):
        d = self.dir / 'codex/2026/10/27'; d.mkdir(parents=True, exist_ok=True)
        e = {'type': 'event_msg', 'payload': {'type': 'token_count', 'rate_limits': {
            'primary': {'used_percent': pct, 'window_minutes': 300, 'resets_at': resets}}}}
        (d / 'rollout-x.jsonl').write_text('{"type":"other"}\n' + json.dumps(e) + '\n')

    def test_codex_over_limit_gets_no_workers(self):
        self.rollout(98.0, time.time() + 3600)
        s = self.gate()
        self.assertIsNone(s.gate_models())
        self.assertEqual(s.active, ['claude'])

    def test_unknown_usage_drops_model_when_unbounded(self):
        self.rollout(10.0, time.time() + 3600)
        s = self.gate(rounds=0)
        self.assertIsNone(s.gate_models())
        self.assertEqual(s.active, ['codex'])
        s = self.gate(rounds=1)
        s.gate_models()
        self.assertEqual(s.active, ['claude', 'codex'])

    def test_codex_window_reset_counts_as_zero(self):
        self.rollout(98.0, time.time() - 60)
        s = self.gate()
        s.gate_models()
        self.assertEqual(s.active, ['claude', 'codex'])

    def test_claude_estimate_and_all_models_over_stops(self):
        self.rollout(98.0, time.time() + 3600)
        s = self.gate(claude_start_pct=60, claude_pct_per_usd=2.0)
        self.assertIsNone(s.gate_models())
        s.claude_cost = 5.0  # 60 + 5 * 2 = 70
        self.assertIn('every model', s.gate_models())

    def test_claude_reserve_for_running_round(self):
        self.rollout(98.0, time.time() + 3600)
        s = self.gate(claude_start_pct=60, claude_pct_per_usd=2.0)
        s.claude_cost, s.claude_workers = 2.0, 2  # 60 + (2 + 2 workers * 1.0) * 2 = 68
        self.assertIsNone(s.gate_models())
        s.claude_cost = 2.5  # 60 + (2.5 + 2 * 1.25) * 2 = 70
        self.assertIn('every model', s.gate_models())

    def test_worker_cost_reads_result_event(self):
        log = self.dir / 'w.log'
        log.write_text('{"type":"assistant"}\n{"type":"result","total_cost_usd":1.25}\n')
        self.assertEqual(self.m.worker_cost(log), 1.25)

    def test_pending_queue_work_blocks_round(self):
        self.q.write_text(json.dumps({'tasks': {'tu/x': {'status': 'verified'}, 'tu/f0': {'status': 'available'}}}))
        rc, s, q = self.sup(self.run_cmd())
        self.assertIn('pending work', s.stop_reason)
        self.assertEqual(q['tasks']['tu/f0']['status'], 'available')

    def test_dry_run_spawns_nothing(self):
        self.queue(2)
        rc, s, q = self.sup(self.run_cmd(), '--dry-run')
        self.assertEqual(rc, 0)
        self.assertTrue(all(v['status'] == 'available' for v in q['tasks'].values()))

    def test_stop_file(self):
        self.queue(2)
        (self.dir / 'logs').mkdir()
        (self.dir / 'logs' / 'STOP').write_text('')
        rc, s, q = self.sup(self.run_cmd())
        self.assertIn('STOP', s.stop_reason)

    def test_stop_file_mid_round_ends_workers(self):
        self.queue(1)
        stop = self.dir / 'logs' / 'STOP'
        t0 = time.time()
        (self.dir / 'stopper.py').write_text(f'import pathlib, time\npathlib.Path({str(stop)!r}).write_text("")\ntime.sleep(60)\n')
        rc, s, q = self.sup(f'{sys.executable} {self.dir / "stopper.py"}', '--workers', '1')
        self.assertLess(time.time() - t0, 30)
        self.assertIn('STOP', s.stop_reason)
        self.assertEqual(q['recovered'], ['tu/f0'])

    def test_inputs_dirty_covers_whole_tree_and_git_failure(self):
        from unittest.mock import patch
        repo = self.dir / 'repo'
        repo.mkdir()
        subprocess.run(['git', 'init', '-q', str(repo)], check=True)
        paths = ['tools/matching.py', 'tools/check_commit.sh', '.githooks/pre-commit',
                 'CONTEXT.md', 'port/shims/example.c']
        for name in paths:
            p = repo / name
            p.parent.mkdir(parents=True, exist_ok=True)
            p.write_text('original')
        subprocess.run(['git', 'add', '--', *paths], cwd=repo, check=True)
        subprocess.run(['git', '-c', 'user.name=Test', '-c', 'user.email=test@example.com',
                        'commit', '-qm', 'fixture'], cwd=repo, check=True)
        s = self.m.Supervisor.__new__(self.m.Supervisor)
        with patch.object(self.m, 'ROOT', repo):
            self.assertEqual(s.inputs_dirty(), '')
            for name in paths:
                p = repo / name
                p.write_text('worker change')
                self.assertIn(name, s.inputs_dirty())
                p.write_text('original')
            (repo / 'unexpected.txt').write_text('new')
            self.assertIn('unexpected.txt', s.inputs_dirty())
        with patch.object(self.m, 'ROOT', self.dir):
            self.assertIn('git status failed', s.inputs_dirty())

    def test_claude_command_blocks_shared_writes(self):
        s = self.m.Supervisor.__new__(self.m.Supervisor)
        s.a = self.m.argparse.Namespace(claude_model='sonnet')
        cmd = s.command('claude', 'p', Path('/tmp/x'))
        self.assertIn('Edit(src/**)', cmd)
        self.assertNotIn('Bash(ninja:*)', cmd)
        self.assertNotIn('Bash(MATCH_SCRATCH=*)', cmd)
        self.assertNotIn('Bash(cp:*)', cmd)
        self.assertNotIn('Write', cmd)
        self.assertNotIn('Edit', cmd)
        self.assertIn('Edit(/' + str(Path('/tmp/x').resolve()) + '/**)', cmd)
        self.assertEqual(cmd[cmd.index('--permission-mode') + 1], 'dontAsk')
        self.assertEqual(cmd[cmd.index('--setting-sources') + 1], '')


if __name__ == '__main__':
    unittest.main()
