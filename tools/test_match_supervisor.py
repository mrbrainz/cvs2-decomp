#!/usr/bin/env python3
"""Fake-process tests for tools/match_supervisor.py (no compiler, model or real queue)."""
import shlex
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
elif a[0] == 'bands': print('available %d, model-eligible fake' % len(t)); s.setdefault('bands', []).append(a[a.index('--max-diff') + 1])
elif a[0] == 'claim':
    rows = list(t.items())
    s.setdefault('claim_max_diff', []).append(a[a.index('--max-diff') + 1] if '--max-diff' in a else None)
    s.setdefault('claim_flags', []).append([a[a.index(f) + 1] if f in a else None for f in ('--max-visits', '--attempt-limit')])
    if '--max-diff' in a:  # R181 band: 0 < best_diff <= N, nearest first
        n = int(a[a.index('--max-diff') + 1])
        rows = sorted((r for r in rows if 0 < (r[1].get('best_diff') or 0) <= n), key=lambda r: r[1]['best_diff'])
    if '--prefer-tu' in a:
        preferred = a[a.index('--prefer-tu') + 1]
        rows.sort(key=lambda row: row[0].split('/')[0] != preferred)
    for k, v in rows:
        only = [a[i+1] for i,x in enumerate(a) if x == '--target']
        if only and k not in only: continue
        if v['status'] == 'available':
            if '--supervisor' in a:
                key = (os.environ.get('FAKE_INPUTS', 'inputs'), a[a.index('--retry-reason') + 1])
                attempts = v.setdefault('supervisor_attempts', [])
                if any(tuple(x['key']) == key for x in attempts): continue
                v['previous_evidence'] = attempts[-1]['evidence'] if attempts else None
                evidence = a[a.index('--evidence') + 1]
                attempts.append({'key': key, 'evidence': evidence})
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
        s.setdefault('baselines', []).append(a[1])
        draft = p + '.' + v['token'] + '.c'; open(draft, 'w').write(result)
        m = draft + '.manifest.json'
        json.dump({'smoke': os.environ.get('FAKE_SMOKE', 'MATCH'), 'candidates': [{'draft_path': draft, 'comparison_result': result}]}, open(m, 'w'))
        v.setdefault('history', []).append({'event': 'run', 'manifest': m})
    v.update(status='submitted' if result != 'compile' else 'blocked', result=result, manifest=m)
    print(json.dumps({'manifest': m}))
elif a[0] == 'best-draft':  # R191: retained DB draft, durable unlike temp manifests
    text = t[a[1]].get('best_draft_text')
    if not text: sys.exit('STOP: no stored best draft for ' + a[1])
    out = a[a.index('--out') + 1]; os.makedirs(os.path.dirname(out), exist_ok=True); open(out, 'w').write(text)
    print(json.dumps({'target': a[1], 'path': out}))
elif a[0] == 'record-run':
    s.setdefault('run_records', []).append({'run': a[1], 'status': a[a.index('--status') + 1],
                                            'stop': a[a.index('--stop-reason') + 1]})
elif a[0] == 'visit':
    s.setdefault('visits', []).append({'target': a[1], 'run': a[a.index('--run') + 1],
        'hypotheses': a[a.index('--hypotheses') + 1], 'tokens_in': a[a.index('--tokens-in') + 1] if '--tokens-in' in a else None})
    print(json.dumps({'target': a[1], 'parked': None}))
elif a[0] == 'recover':
    t[a[1]].update(status='available', owner=None, token=None); s.setdefault('recovered', []).append(a[1])
    s.setdefault('reasons', []).append(a[a.index('--reason') + 1])
elif a[0] == 'integrate':
    if s.get('busy', 0): s['busy'] -= 1; save(); sys.exit('STOP: integration/context lock busy; retry later')
    t[a[1]]['status'] = 'verified'; s.setdefault('integrated', []).append(a[1])
elif a[0] == 'integrate-batch':
    if s.get('busy', 0): s['busy'] -= 1; save(); sys.exit('STOP: integration/context lock busy; retry later')
    targets = a[1:a.index('--owner')]; s.setdefault('batches', []).append(targets)
    bad = set(os.environ.get('FAKE_REJECT', '').split(','))
    ok = [x for x in targets if x not in bad and t[x].get('result') == 'MATCH']
    for x in ok: t[x]['status'] = 'verified'; s.setdefault('integrated', []).append(x)
    for x in targets:
        if x in bad: t[x]['status'] = 'rejected'
    print(json.dumps({'verified': ok, 'rejected': {x: 'fake gate failure' for x in targets if x in bad},
                      'skipped': {}, 'builds': 1, 'commit_paths': sorted({'src/%s.c' % x.split('/')[0] for x in ok})}))
elif a[0] == 'finish': t[a[1]]['status'] = 'integrated'
save()
if a[0] == 'run' and os.environ.get('FAKE_RUN_RC'): sys.exit(int(os.environ['FAKE_RUN_RC']))
'''

SCORED = r'''
import subprocess, sys
fake, target, owner, token, scratch, *results = sys.argv[1:]
for i, r in enumerate(results):
    d = f'{scratch}/d{i}.c'; open(d, 'w').write(r)
    subprocess.run([sys.executable, fake, 'run', target, '--owner', owner, '--token', token, '--draft', d])
'''

# cmd: model strings are shlex-split; the repo venv path contains spaces.
PY = shlex.quote(sys.executable)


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
        # best_diff 5: inside the default R181 model band
        self.q.write_text(json.dumps({'tasks': {f'tu/f{i}': {'status': 'available', 'best_diff': 5} for i in range(n)}, **extra}))

    def sup(self, worker, *args, commit=True):
        a = ['--workers', '2', '--poll', '0.05', '--busy-wait', '0.01', '--log-root', str(self.dir / 'logs'),
             '--batch-size', '1', '--batches-per-round', '1', '--no-preflight', '--models', 'cmd:' + worker, *args]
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
        def fake_commit_batch(self_, ws, paths):
            self.batch_paths.append(paths)
            for w in ws: fake_commit(self_, w, *w['target'].split('/'))
            return True
        self.batch_paths = []
        if commit:
            self.m.Supervisor.commit_batch = fake_commit_batch
        self.dirty = ''
        try:
            rc = self.m.main(a)
        finally:
            self.m.Supervisor.__init__ = orig
        return rc, parsed, json.loads(self.q.read_text())

    def run_cmd(self):
        return f'{PY} {self.dir / "fake.py"} run {{target}} --owner {{owner}} --token {{token}}'

    def test_round_claims_distinct_and_integrates_match(self):
        self.queue(3)
        rc, s, q = self.sup(self.run_cmd())
        self.assertEqual(rc, 0)
        self.assertEqual(sorted(t for t, _ in self.commits), ['tu/f0', 'tu/f1'])
        owners = {q['tasks'][t]['owner'] for t in ('tu/f0', 'tu/f1')}
        self.assertEqual(len(owners), 2)
        self.assertEqual(q['tasks']['tu/f2']['status'], 'available')

    def test_unsafe_stop_releases_pending_matches(self):
        self.queue(2)
        orig = self.m.Supervisor.settle
        def settle_then_break(self_, ws):
            ready = orig(self_, ws); self_.stop_reason = 'integration errors'; return ready
        self.m.Supervisor.settle = settle_then_break
        try:
            rc, s, q = self.sup(self.run_cmd())
        finally:
            self.m.Supervisor.settle = orig
        self.assertEqual(self.commits, [])
        self.assertEqual(sorted(q.get('recovered', [])), ['tu/f0', 'tu/f1'])
        self.assertNotIn('batches', q)
        self.assertNotIn('submitted', [t['status'] for t in q['tasks'].values()])

    def test_r185_one_batch_per_flush_and_min_batch(self):
        self.queue(6)
        rc, s, q = self.sup(self.run_cmd(), '--rounds', '3', '--min-batch', '4')
        # 2 MATCHes per round: flush after round 2 (4 waiting), the last 2 at run end.
        self.assertEqual([len(b) for b in q['batches']], [4, 2])
        self.assertEqual(len(self.commits), 6)
        self.assertEqual(self.batch_paths[0], ['src/tu.c'])

    def test_r185_commit_batch_real_git(self):
        repo = self.dir / 'repo'
        (repo / 'src').mkdir(parents=True); (repo / 'tools').mkdir()
        (repo / 'tools/check_commit.sh').write_text('#!/bin/sh\nexit 0\n'); (repo / 'tools/check_commit.sh').chmod(0o755)
        (repo / 'src/tu.c').write_text('INCLUDE_ASM("x", f0);\nINCLUDE_ASM("x", f1);\n')
        run = lambda *a: subprocess.run(['git', *a], cwd=repo, check=True, capture_output=True, text=True).stdout
        run('init', '-q'); run('-c', 'user.email=t@t', '-c', 'user.name=t', 'add', '.')
        run('-c', 'user.email=t@t', '-c', 'user.name=t', 'commit', '-qm', 'base')
        (repo / 'src/tu.c').write_text('void f0(void) {}\nvoid f1(void) {}\n')
        s = self.m.Supervisor.__new__(self.m.Supervisor)
        s.a = self.m.argparse.Namespace(claude_model='sonnet', codex_model='x')
        s.run_id, s.accepted, s.commits, s.stop_reason, s.log = 'RUN', [], [], None, lambda m: None
        finished = []
        s.mx = lambda *a: finished.append(a) or subprocess.CompletedProcess(a, 0, '', '')
        orig_root = self.m.ROOT
        self.m.ROOT = repo
        try:
            env = dict(os.environ, GIT_AUTHOR_NAME='t', GIT_AUTHOR_EMAIL='t@t', GIT_COMMITTER_NAME='t', GIT_COMMITTER_EMAIL='t@t')
            old = dict(os.environ); os.environ.update(env)
            ok = s.commit_batch([{'target': 'tu/f0', 'model': 'claude'}, {'target': 'tu/f1', 'model': 'claude'}], ['src/tu.c'])
        finally:
            self.m.ROOT = orig_root; os.environ.clear(); os.environ.update(old)
        self.assertTrue(ok, s.stop_reason)
        msg = run('log', '-1', '--format=%B')
        self.assertTrue(msg.startswith('Match: 2 via supervisor batch, +2 matched (0 game INCLUDE_ASM)'))
        self.assertIn('2 -> 0 game INCLUDE_ASM: f0, f1.', msg)
        self.assertIn('Co-Authored-By: Claude Sonnet 5.5', msg)
        self.assertEqual([a[0] for a in finished], ['finish', 'finish'])
        self.assertEqual(s.accepted, ['tu/f0', 'tu/f1'])

    def test_r188_digest_written_on_normal_and_crash_exit(self):
        self.queue(2)
        rc, s, q = self.sup(self.run_cmd())
        md = (s.logdir / 'digest.md').read_text()
        self.assertIn('- Stop: `rounds-complete`', md)
        self.assertIn('Integrated: 2', md)
        summary = json.loads((s.logdir / 'summary.json').read_text())
        self.assertEqual(summary['include_asm_before'], summary['include_asm_after'])  # fake commits change no src
        orig = self.m.Supervisor._main
        def boom(self_):
            raise RuntimeError('crash')
        self.m.Supervisor._main = boom
        try:
            with self.assertRaises(RuntimeError):
                self.sup(self.run_cmd())
        finally:
            self.m.Supervisor._main = orig
        crashed = sorted((self.dir / 'logs').glob('*/digest.json'))[-1]
        self.assertEqual(json.loads(crashed.read_text())['stop_code'], 'crashed')

    def test_r187_row_holder_may_run_supervisor(self):
        repo = self.dir / 'ctx'; repo.mkdir()
        (repo / 'CONTEXT.md').write_text('| Match | Matching / automatch | x | autopilot 1 | claimed |\n')
        s = self.m.Supervisor.__new__(self.m.Supervisor)
        old_root, old_env = self.m.ROOT, os.environ.get('MATCH_ROW_OWNER')
        self.m.ROOT = repo
        try:
            os.environ.pop('MATCH_ROW_OWNER', None)
            self.assertTrue(s.legacy_claimed())
            os.environ['MATCH_ROW_OWNER'] = 'autopilot 1'
            self.assertFalse(s.legacy_claimed())
            os.environ['MATCH_ROW_OWNER'] = 'autopilot 2'
            self.assertTrue(s.legacy_claimed())
        finally:
            self.m.ROOT = old_root
            if old_env is None: os.environ.pop('MATCH_ROW_OWNER', None)
            else: os.environ['MATCH_ROW_OWNER'] = old_env

    def test_r185_rejected_candidate_does_not_block_the_rest(self):
        self.queue(2)
        os.environ['FAKE_REJECT'] = 'tu/f1'
        try:
            rc, s, q = self.sup(self.run_cmd())
        finally:
            del os.environ['FAKE_REJECT']
        self.assertEqual([t for t, _ in self.commits], ['tu/f0'])
        self.assertEqual(q['tasks']['tu/f1']['status'], 'rejected')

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
        rc, s, q = self.sup(f'{PY} -c "import time; time.sleep(60)"', '--worker-timeout', '0.5')
        self.assertEqual(sorted(q['recovered']), ['tu/f0', 'tu/f1'])
        self.assertEqual(self.commits, [])

    def test_usage_limit_stops_after_round(self):
        self.queue(4)
        rc, s, q = self.sup(f'{PY} -c "print(\'You have hit your usage limit\')"', '--rounds', '3')
        self.assertEqual(rc, 1)
        self.assertIn('usage', s.stop_reason)
        self.assertEqual(sum(v['status'] == 'available' for v in q['tasks'].values()), 4)

    def test_busy_lock_backs_off_then_integrates(self):
        self.queue(1, busy=2)
        rc, s, q = self.sup(self.run_cmd(), '--workers', '1')
        self.assertEqual(q['integrated'], ['tu/f0'])

    def test_auth_failure_stops(self):
        self.queue(2)
        rc, s, q = self.sup(f'{PY} -c "print(\'Failed to authenticate: OAuth session expired\')"', '--rounds', '2')
        self.assertIn('auth', s.stop_reason)

    def scored(self, *results):
        # Worker scoring drafts in order; each draft file's text is its fake score.
        (self.dir / 'scored.py').write_text(SCORED)
        return (f'{PY} {self.dir / "scored.py"} {self.dir / "fake.py"} {{target}} {{owner}} {{token}} '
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
        slow = self.run_cmd().replace(PY, f'{PY} {self.dir / "slow.py"}', 1)
        rc, s, q = self.sup(slow, '--rounds', '0', '--duration', '0.02', '--min-round', '0')
        self.assertIn('deadline', s.stop_reason)
        self.assertGreaterEqual(len(self.commits), 2)
        self.assertLess(len(self.commits), 6)

    def test_deadline_cuts_worker_timeout(self):
        self.queue(1)
        rc, s, q = self.sup(f'{PY} -c "import time; time.sleep(60)"', '--workers', '1',
                            '--duration', '0.01', '--min-round', '0')
        self.assertEqual(q['recovered'], ['tu/f0'])

    def test_until_must_be_hh_mm(self):
        # TD-049: a bad --until is an argument error, not a crash inside deadline()
        for bad in ('25:00', '7pm', '12:60', '1230'):
            with self.assertRaises(self.m.argparse.ArgumentTypeError):
                self.m.hhmm(bad)
        self.assertEqual(self.m.hhmm('07:30'), '07:30')
        self.assertIsNotNone(self.m.deadline(None, self.m.hhmm('23:59')))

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
        rc, s, q = self.sup(f'{PY} {self.dir / "ev.py"}', '--rounds', '3')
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

    def test_r183_yield_window_stops_and_records_run(self):
        self.queue(8)
        rc, s, q = self.sup(self.scored('diff=4'), '--rounds', '5', '--yield-window', '3')
        self.assertEqual(rc, 0)
        self.assertEqual(s.stop_reason, 'yield: no MATCH in the last 3 model visits')
        self.assertEqual(len(s.model_visits), 4)            # two rounds of two workers, then the check fires
        summary = json.loads((s.logdir / 'summary.json').read_text())
        self.assertEqual((summary['stop_code'], summary['model_visits'], summary['model_visit_matches']), ('yield', 4, 0))
        self.assertEqual(q['run_records'][-1]['stop'], 'yield: yield: no MATCH in the last 3 model visits')
        self.assertEqual(q['run_records'][-1]['status'], 'completed')

    def test_r183_match_resets_yield_window(self):
        self.queue(4)
        rc, s, q = self.sup(self.run_cmd(), '--rounds', '2', '--yield-window', '2')  # every visit matches
        self.assertNotIn('yield', s.stop_reason or '')

    def test_r183_pool_exhausted_is_distinct(self):
        self.q.write_text(json.dumps({'tasks': {'tu/far': {'status': 'available', 'best_diff': 90}}}))
        rc, s, q = self.sup(self.run_cmd(), '--rounds', '3')
        self.assertEqual(rc, 0)
        self.assertTrue(s.stop_reason.startswith('no claimable work (pool exhausted'))
        self.assertEqual(json.loads((s.logdir / 'summary.json').read_text())['stop_code'], 'pool-exhausted')
        self.assertTrue(q['run_records'][-1]['stop'].startswith('pool-exhausted: '))

    def test_r183_weekly_usage_threshold_and_bad_reading(self):
        self.queue(2)
        rc, s, q = self.sup(self.run_cmd(), '--weekly-cmd', 'echo 90', '--weekly-stop', '85')
        self.assertEqual((rc, s.stop_reason), (0, 'weekly usage 90% >= 85%'))
        self.assertEqual(self.commits, [])
        rc, s, q = self.sup(self.run_cmd(), '--weekly-cmd', 'echo nothing')
        self.assertEqual(rc, 1)
        self.assertTrue(s.stop_reason.startswith('weekly usage check failed'))
        self.assertEqual(q['run_records'][-1]['status'], 'failed')
        rc, s, q = self.sup(self.run_cmd(), '--weekly-cmd', 'echo 10')
        self.assertEqual(len(self.commits), 2)

    def test_r183_weekly_cmd_bounds_unlimited_rounds(self):
        self.queue(2)
        rc, s, q = self.sup(self.run_cmd(), '--rounds', '0', '--weekly-cmd', 'echo 99')
        self.assertEqual(s.stop_reason, 'weekly usage 99% >= 85%')

    def test_r183_stop_codes(self):
        c = self.m.stop_code
        self.assertEqual(c(None), 'rounds-complete')
        self.assertEqual(c('no claimable work'), 'no-work')
        self.assertEqual(c('five-hour usage 91% >= 85%'), 'five-hour-usage')
        self.assertEqual(c('STOP file present at /x'), 'stop-file')
        self.assertEqual(c('usage/rate limit or auth failure reported by claude worker (/x)'), 'rate-limit')
        self.assertEqual(c('something odd'), 'error')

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

    def test_r181_band_routing_default_and_overrides(self):
        self.q.write_text(json.dumps({'tasks': {'tu/far': {'status': 'available', 'best_diff': 90},
                                                'tu/none': {'status': 'available'},
                                                'tu/near': {'status': 'available', 'best_diff': 3},
                                                'tu/mid': {'status': 'available', 'best_diff': 40}}}))
        rc, s, q = self.sup(self.run_cmd(), '--batches-per-round', '2')
        self.assertEqual(sorted(x['target'] for x in s.completed), ['tu/mid', 'tu/near'])
        self.assertEqual(set(q['claim_max_diff']), {'60'})
        self.assertNotIn('seeded', q)  # empty band never seeds no-draft work
        self.assertEqual(q['tasks']['tu/far']['status'], 'available')
        rc, s, q = self.sup(self.run_cmd(), '--max-diff', '10', '--any-diff')
        self.assertIsNone(q['claim_max_diff'][-1])
        rc, s, q = self.sup(self.run_cmd(), '--target', 'tu/far')
        self.assertIsNone(q['claim_max_diff'][-1])

    def test_r182_claims_carry_budget_and_visits_are_closed(self):
        self.queue(2)
        self.q.write_text(json.dumps({**json.loads(self.q.read_text()), 'tasks': {
            'tu/f0': {'status': 'available', 'best_diff': 5, 'hypotheses': ['swapped decl order']},
            'tu/f1': {'status': 'available', 'best_diff': 5}}}))
        worker = self.dir / 'w.py'
        worker.write_text('import sys\nprint("RESULT " + sys.argv[1] + " diff=4 tried casts; reordered temps")\n'
                          'print(\'{"type": "result", "usage": {"input_tokens": 100, "cache_read_input_tokens": 900, '
                          '"output_tokens": 50}, "total_cost_usd": 0.02}\')\n')
        rc, s, q = self.sup(f'{PY} {worker} {{target}}', '--max-visits', '2', '--attempts', '3')
        self.assertEqual(q['claim_flags'][0], ['2', '4'])
        visits = {v['target']: v for v in q['visits']}
        self.assertEqual(sorted(visits), ['tu/f0', 'tu/f1'])
        self.assertEqual(visits['tu/f0']['hypotheses'], 'diff=4 tried casts; reordered temps')
        self.assertEqual(visits['tu/f0']['tokens_in'], '1000')
        prompt_logs = list((s.logdir).glob('r1-w*/assignments.json'))
        rows = [r for p in prompt_logs for r in json.loads(p.read_text())]
        self.assertEqual([r.get('tried_hypotheses') for r in rows if r['target'] == 'tu/f0'], [['swapped decl order']])

    def test_r181_dry_run_prints_band_plan(self):
        self.queue(2)
        rc, s, q = self.sup(self.run_cmd(), '--dry-run', '--max-diff', '25')
        self.assertEqual(rc, 0)
        self.assertEqual(q['bands'], ['25'])
        self.assertIn('band plan: available 2', (s.logdir / 'supervisor.log').read_text())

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
        rc, s, q = self.sup(f'{PY} {self.dir / "stopper.py"}', '--workers', '1')
        self.assertLess(time.time() - t0, 30)
        self.assertIn('STOP', s.stop_reason)
        self.assertEqual(q['recovered'], ['tu/f0'])

    def test_inputs_dirty_covers_matching_inputs_only_and_git_failure(self):
        # R194: runner code, hooks, C/config inputs and worker rules stop a run; other
        # sessions' Port/Docs/CONTEXT edits in the shared checkout do not.
        from unittest.mock import patch
        repo = self.dir / 'repo'
        repo.mkdir()
        subprocess.run(['git', 'init', '-q', str(repo)], check=True)
        inputs = ['tools/matching.py', 'tools/check_commit.sh', '.githooks/pre-commit', 'src/tu.c',
                  'include/plw.h', 'config/c_data.txt', 'configure.py', 'docs/matching-worker.md']
        others = ['CONTEXT.md', 'port/shims/example.c', 'docs/port-backlog.js', 'port/recomp/probe.cpp']
        for name in inputs + others:
            p = repo / name
            p.parent.mkdir(parents=True, exist_ok=True)
            p.write_text('original')
        subprocess.run(['git', 'add', '--', *inputs, *others], cwd=repo, check=True)
        subprocess.run(['git', '-c', 'user.name=Test', '-c', 'user.email=test@example.com',
                        'commit', '-qm', 'fixture'], cwd=repo, check=True)
        s = self.m.Supervisor.__new__(self.m.Supervisor)
        with patch.object(self.m, 'ROOT', repo):
            self.assertEqual(s.inputs_dirty(), '')
            for name in inputs:
                p = repo / name
                p.write_text('worker change')
                self.assertIn(name, s.inputs_dirty())
                p.write_text('original')
            for name in others:
                (repo / name).write_text('other session')
            (repo / 'unexpected.txt').write_text('new')
            self.assertEqual(s.inputs_dirty(), '')
            (repo / 'src' / 'new.c').write_text('new')
            self.assertIn('src/new.c', s.inputs_dirty())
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

    def test_r184_claude_worker_is_mcp_only_and_capped(self):
        s = self.m.Supervisor.__new__(self.m.Supervisor)
        s.a = self.m.argparse.Namespace(claude_model='sonnet', worker_max_turns=40, worker_budget_usd=1.5)
        s.logdir = self.dir / 'run'
        scratch = s.logdir / 'r1-w0'
        cmd = s.command('claude', 'p', scratch)
        self.assertNotIn('Bash', cmd[cmd.index('--tools') + 1].split(','))
        self.assertFalse([c for c in cmd if c.startswith('Bash(')])
        self.assertIn('Bash', cmd[cmd.index('--disallowedTools'):])
        allowed = cmd[cmd.index('--allowedTools') + 1:cmd.index('--disallowedTools')]
        self.assertEqual(sorted(a for a in allowed if a.startswith('mcp__')),
                         sorted('mcp__cvs2-matching__' + t for t in ('get_target_bundle', 'run', 'status', 'heartbeat')))
        self.assertIn('--strict-mcp-config', cmd)
        mcp = json.loads(cmd[cmd.index('--mcp-config') + 1])['mcpServers']['cvs2-matching']
        self.assertEqual(mcp['args'][-2:], ['--scratch-root', str(s.logdir.resolve())])
        self.assertEqual(cmd[cmd.index('--add-dir') + 1], str(s.logdir.resolve()))  # shared, not per worker
        self.assertEqual((cmd[cmd.index('--max-turns') + 1], cmd[cmd.index('--max-budget-usd') + 1]), ('40', '1.5'))
        s.a.worker_budget_usd = 0
        self.assertNotIn('--max-budget-usd', s.command('claude', 'p', scratch))

    def test_r184_mcp_tool_names_match_server(self):
        import match_mcp
        self.assertEqual(sorted(self.m.MCP_TOOLS), sorted(t['name'] for t in match_mcp.TOOLS))

    def test_r184_prompt_prefix_identical_and_assignment_last(self):
        self.queue(2)
        rc, s, q = self.sup(self.run_cmd())
        prompts = sorted(s.logdir.glob('r1-w*/prompt.txt'))
        self.assertEqual(len(prompts), 2)
        texts = [p.read_text() for p in prompts]
        for t in texts:
            self.assertTrue(t.startswith(self.m.STATIC_PROMPT + '\n\nASSIGNMENTS (JSON):\n'))
        self.assertNotEqual(texts[0], texts[1])                     # assignments differ, prefix does not
        metrics = [json.loads(p.with_name('prompt-metrics.json').read_text()) for p in prompts]
        self.assertEqual(len({m['static_prefix_sha256'] for m in metrics}), 1)

    def test_codex_worker_model_and_effort_are_explicit(self):
        s = self.m.Supervisor.__new__(self.m.Supervisor)
        s.a = self.m.argparse.Namespace(codex_model='gpt-6-luna', codex_effort='high')
        cmd = s.command('codex', 'p', Path('/tmp/x'))
        self.assertEqual(cmd[cmd.index('-m') + 1], 'gpt-6-luna')
        self.assertIn('model_reasoning_effort="high"', cmd)
        self.assertEqual(cmd[cmd.index('-s') + 1], 'workspace-write')

    def test_failed_startup_stops_after_first_wave(self):
        self.queue(8)
        rc, s, q = self.sup(f'{PY} -c "print(\'failed to initialize in-process app-server client\')"',
                            '--rounds', '5', '--batches-per-round', '4')
        self.assertEqual(rc, 1)
        self.assertIn('infrastructure', s.stop_reason)
        self.assertEqual(len(s.processes), 2)
        self.assertEqual(len(q['recovered']), 8)
        self.assertEqual(sum(v['status'] == 'available' for v in q['tasks'].values()), 8)

    def test_no_repeat_assignments_across_rounds_and_restarts(self):
        self.queue(3)
        worker = self.scored('diff=4')
        rc, s, q = self.sup(worker, '--rounds', '5')
        self.assertEqual(len(q['runs']), 3)
        self.assertEqual(len(s.completed), 3)
        for v in q['tasks'].values(): self.assertEqual(len(v['supervisor_attempts']), 1)
        rc, s, q = self.sup(worker, '--rounds', '5')
        self.assertEqual(len(q['runs']), 3)
        rc, s, q = self.sup(worker, '--retry-reason', 'new expression order')
        self.assertEqual(len(q['runs']), 5)
        for row in s.completed: self.assertTrue(Path(row['best_draft']).is_file())
        for v in q['tasks'].values():
            for a in v['supervisor_attempts']:
                self.assertTrue(Path(a['evidence']).is_file())

    def test_preflight_match_needs_no_model(self):
        self.queue(3)
        rc, s, q = self.sup('does-not-exist', '--preflight', '--batch-size', '3')
        self.assertEqual(rc, 0)
        self.assertEqual(len(self.commits), 3)
        self.assertEqual(s.processes, [])
        self.assertEqual(len(q['baselines']), 3)
        report = json.loads((s.logdir / 'summary.json').read_text())
        self.assertEqual(len(report['accepted']), 3)
        self.assertEqual(report['codex_reported_tokens'], 0)

    def test_preflight_infrastructure_failure_stops_without_launching_model(self):
        self.queue(5)
        os.environ['FAKE_SMOKE'], os.environ['FAKE_RUN_RC'] = 'error', '1'
        try:
            rc, s, q = self.sup('does-not-exist', '--preflight', '--batch-size', '3', '--rounds', '4')
        finally:
            del os.environ['FAKE_SMOKE'], os.environ['FAKE_RUN_RC']
        self.assertEqual(rc, 1)
        self.assertIn('preflight failed', s.stop_reason)
        self.assertEqual(s.processes, [])
        self.assertEqual(len(q['baselines']), 1)

    def test_candidate_compile_failure_with_good_smoke_reaches_worker(self):
        self.queue(1)
        os.environ['FAKE_RESULT_f0'], os.environ['FAKE_RUN_RC'] = 'compile', '1'
        try:
            rc, s, q = self.sup(f'{PY} -c "print(\'RESULT tu/f0 blocked candidate needs a hand draft\')"',
                                '--preflight', '--workers', '1')
        finally:
            del os.environ['FAKE_RESULT_f0'], os.environ['FAKE_RUN_RC']
        self.assertEqual(rc, 0)
        self.assertEqual(len(s.processes), 1)
        self.assertEqual(q['recovered'], ['tu/f0'])

    def test_preflight_rescores_stored_best_draft_when_manifests_are_gone(self):
        # R191: no usable run manifest in history (temp folders cleaned), but matching.db keeps the
        # best draft. Preflight must re-score that draft, not a fresh m2c baseline, and hand it on.
        self.queue(1)
        q0 = json.loads(self.q.read_text()); q0['tasks']['tu/f0']['best_draft_text'] = 'diff=2'
        self.q.write_text(json.dumps(q0))
        rc, s, q = self.sup(f'{PY} -c "print(\'RESULT tu/f0 diff=2 tried nothing\')"', '--preflight', '--workers', '1')
        self.assertEqual(rc, 0)
        self.assertEqual(q['runs'], ['diff=2'])
        self.assertNotIn('baselines', q)
        assignments = json.loads(next(s.logdir.glob('r*-w*/assignments.json')).read_text())
        self.assertTrue(assignments[0]['best_draft'].endswith('stored_best.c'))

    def test_r193_tool_result_quoting_failure_phrase_is_not_infrastructure(self):
        quoted = json.dumps({'type': 'user', 'message': {'content': [{'type': 'tool_result',
                 'content': '2\tSTOP: worker failed; inspect retained log; no candidate accepted'}]}})
        result = json.dumps({'type': 'result', 'is_error': False, 'result': 'RESULT tu/f0 blocked compile'})
        self.assertIsNone(self.m.failure_reason(quoted + '\n' + result + '\n', 0))
        own = json.dumps({'type': 'assistant', 'message': {'content': [{'type': 'text',
              'text': 'STOP: worker failed; inspect retained log'}]}})
        self.assertEqual(self.m.failure_reason(own + '\n', 0), 'worker infrastructure failure')
        self.assertEqual(self.m.failure_reason('Error: model not found\n', 1), 'worker infrastructure failure')

    def test_missing_worker_executable_releases_claims_and_stops(self):
        self.queue(3)
        rc, s, q = self.sup('does-not-exist', '--rounds', '4')
        self.assertEqual(rc, 1)
        self.assertIn('startup failed', s.stop_reason)
        self.assertEqual(len(q['recovered']), 2)
        self.assertTrue(all(v['status'] == 'available' for v in q['tasks'].values()))

    def test_related_batch_shares_one_model_process_and_keeps_claims_distinct(self):
        self.queue(3)
        # Deterministic passes fail to match; the fake batch worker supplies the successful drafts.
        for i in range(3): os.environ[f'FAKE_RESULT_f{i}'] = 'diff=4'
        script = self.dir / 'batch.py'
        script.write_text('import json, pathlib, subprocess, sys\n'
                          'for c in json.load(open(sys.argv[1])):\n'
                          ' d=pathlib.Path(c["scratch"])/"match.c"; d.write_text("MATCH")\n'
                          ' subprocess.run([sys.executable, sys.argv[2], "run", c["target"], "--owner", '
                          'c["owner"], "--token", c["token"], "--draft", str(d)], check=True)\n')
        try:
            rc, s, q = self.sup(f'{PY} {script} {{assignments}} {self.dir / "fake.py"}',
                                '--preflight', '--batch-size', '3', '--workers', '1')
        finally:
            for i in range(3): del os.environ[f'FAKE_RESULT_f{i}']
        self.assertEqual(len(s.processes), 1)
        self.assertEqual(len(s.processes[0]['targets']), 3)
        self.assertEqual(len(q['baselines']), 3)
        self.assertEqual(q['runs'], ['MATCH'] * 3)
        self.assertEqual(len(self.commits), 3)
        assignments = json.loads(next(s.logdir.glob('r*-w*/assignments.json')).read_text())
        self.assertTrue(all(c['remaining_attempts'] == 3 for c in assignments))  # R182 default: preflight + 3
        self.assertEqual(len({c['token'] for c in assignments}), 3)

    def test_idle_slot_refills_before_slow_worker_exits(self):
        self.queue(4)
        events = self.dir / 'events'
        script = self.dir / 'timed.py'
        script.write_text('import json, subprocess, sys, time\n'
                          'target=sys.argv[3]\n'
                          f'events={str(events)!r}\n'
                          'with open(events,"a") as f: f.write(target+" start\\n")\n'
                          'time.sleep(1.2 if target=="tu/f1" else 0.1)\n'
                          'subprocess.run([sys.executable, *sys.argv[1:]],check=True)\n'
                          'with open(events,"a") as f: f.write(target+" end\\n")\n')
        rc, s, q = self.sup(self.run_cmd().replace(PY, f'{PY} {script}', 1),
                            '--batches-per-round', '2')
        lines = events.read_text().splitlines()
        self.assertLess(lines.index('tu/f2 start'), lines.index('tu/f1 end'))
        self.assertEqual(len(self.commits), 4)
        self.assertEqual(len(s.processes), 4)

    def test_integration_waits_for_all_readers(self):
        self.queue(4)
        marker = self.dir / 'running'
        script = self.dir / 'reader.py'
        script.write_text('import pathlib, subprocess, sys, time\n'
                          f'marker=pathlib.Path({str(marker)!r})\n'
                          'marker.mkdir(exist_ok=True)\n'
                          'p=marker/sys.argv[3].replace("/","_"); p.write_text("reading")\n'
                          'time.sleep(0.2)\n'
                          'subprocess.run([sys.executable,*sys.argv[1:]],check=True)\n'
                          'p.unlink()\n')
        original = self.m.Supervisor.flush
        def integrate(self_, why='batch'):
            self.assertEqual(list(marker.glob('*')), [], 'integration overlapped a reader')
            return original(self_, why)
        self.m.Supervisor.flush = integrate
        try:
            rc, s, q = self.sup(self.run_cmd().replace(PY, f'{PY} {script}', 1),
                                '--batches-per-round', '2')
        finally:
            self.m.Supervisor.flush = original
        self.assertEqual(len(self.commits), 4)

    def test_targeted_retry_does_not_retry_other_parked_work(self):
        self.queue(3)
        worker = self.scored('diff=4')
        self.sup(worker, '--rounds', '3')
        rc, s, q = self.sup(worker, '--target', 'tu/f1', '--retry-reason', 'unsigned return')
        self.assertEqual([r['target'] for r in s.completed], ['tu/f1'])
        self.assertEqual(len(q['tasks']['tu/f0']['supervisor_attempts']), 1)
        self.assertEqual(len(q['tasks']['tu/f1']['supervisor_attempts']), 2)

    def test_usage_counters_remain_separate(self):
        log = self.dir / 'usage.log'
        log.write_text('tokens used\n28,117\n')
        self.assertEqual(self.m.worker_usage(log), {'codex_reported_tokens': 28117})
        log.write_text(json.dumps({'type': 'result', 'usage': {'input_tokens': 42}, 'total_cost_usd': 1.2}))
        self.assertEqual(self.m.worker_usage(log), {'claude_usage': {'input_tokens': 42}, 'claude_cost_usd': 1.2})


if __name__ == '__main__':
    unittest.main()
