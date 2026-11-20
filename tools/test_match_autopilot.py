"""R187: match_autopilot restart/claim/stop behaviour with a fake supervisor and queue (temp git repo)."""
import json
import os
from pathlib import Path
import signal
import subprocess
import sys
import tempfile
import threading
import unittest

import match_autopilot as ap

FAKE_SUP = r'''
import json, os, sys, time
from pathlib import Path
a = sys.argv[1:]
root = Path(a[a.index('--log-root') + 1])
state = Path(os.environ['FAKE_STATE']); s = json.loads(state.read_text())
s.setdefault('calls', []).append({'argv': a, 'row_owner': os.environ.get('MATCH_ROW_OWNER')})
plan = s['plan'][min(len(s['calls']) - 1, len(s['plan']) - 1)]
state.write_text(json.dumps(s))
run = root / ('2026112%d-000000-%06d' % (len(s['calls']), os.getpid())); run.mkdir(parents=True)
if plan == 'wait-stop':
    while not (root / 'STOP').exists(): time.sleep(0.05)
    plan = 'stop-file'
if plan == 'crash':  # no digest; leaves one claim owned by this run's worker, one owned by someone else
    s = json.loads(state.read_text())
    s.setdefault('tasks', {})['tu/orphan%d' % len(s['calls'])] = {'status': 'running', 'owner': 'sup-%s-r1-w0-t0-claude' % run.name}
    state.write_text(json.dumps(s))
    sys.exit(1)
(run / 'digest.json').write_text(json.dumps({'stop_code': plan}))
sys.exit(0 if plan in ('yield', 'stop-file') else 1)
'''

FAKE_MX = r'''
import json, os, sys
a = sys.argv[1:]
state = os.environ['FAKE_STATE']; s = json.load(open(state))
if a[0] == 'status':
    print(json.dumps(s.get('tasks', {})))
elif a[0] == 'recover':
    s.setdefault('recovered', []).append([a[1], a[a.index('--expected-owner') + 1]])
    s['tasks'][a[1]]['status'] = 'available'
json.dump(s, open(state, 'w'))
'''

ROW_FREE = '| Match | Matching / automatch | src/*.c | – | free |\n'


class Autopilot(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        d = Path(self.tmp.name)
        self.repo = d / 'repo'; self.repo.mkdir()
        (self.repo / 'CONTEXT.md').write_text('# ctx\n' + ROW_FREE)
        env = dict(GIT_AUTHOR_NAME='t', GIT_AUTHOR_EMAIL='t@t', GIT_COMMITTER_NAME='t', GIT_COMMITTER_EMAIL='t@t')
        self.old_env = dict(os.environ); os.environ.update(env)
        self.addCleanup(lambda: (os.environ.clear(), os.environ.update(self.old_env)))
        subprocess.run(['git', 'init', '-q'], cwd=self.repo, check=True)
        subprocess.run(['git', 'add', 'CONTEXT.md'], cwd=self.repo, check=True)
        subprocess.run(['git', 'commit', '-qm', 'base'], cwd=self.repo, check=True)
        (d / 'sup.py').write_text(FAKE_SUP); (d / 'mx.py').write_text(FAKE_MX)
        self.state = d / 'state.json'
        os.environ['FAKE_STATE'] = str(self.state)
        self.logs = d / 'logs'
        for name, value in (('ROOT', self.repo), ('SUPERVISOR', str(d / 'sup.py')), ('MATCHING', str(d / 'mx.py'))):
            old = getattr(ap, name); setattr(ap, name, value)
            self.addCleanup(setattr, ap, name, old)
        self.addCleanup(signal.signal, signal.SIGTERM, signal.getsignal(signal.SIGTERM))
        self.addCleanup(signal.signal, signal.SIGINT, signal.getsignal(signal.SIGINT))

    def run_ap(self, plan, *args, tasks=None):
        self.state.write_text(json.dumps({'plan': plan, 'tasks': tasks or {}}))
        rc = ap.main(['--log-root', str(self.logs), '--no-caffeinate', '--restart-wait', '0', '--stale-wait', '0',
                      '--until', '07:00', *args])
        return rc, json.loads(self.state.read_text())

    def log(self):
        return subprocess.run(['git', 'log', '--format=%s'], cwd=self.repo, capture_output=True, text=True).stdout

    def test_crash_restarts_recovers_orphans_and_releases_row(self):
        rc, s = self.run_ap(['crash', 'yield'], tasks={'tu/f': {'status': 'running', 'owner': 'sup-SOMEONE-ELSE-w0'}})
        self.assertEqual(rc, 0)
        self.assertEqual(len(s['calls']), 2)
        self.assertEqual([r[0] for r in s['recovered']], ['tu/orphan1'])  # never another run's claim
        self.assertEqual(s['tasks']['tu/f']['status'], 'running')
        owner = s['calls'][0]['row_owner']
        self.assertTrue(owner.startswith('autopilot '))
        argv = s['calls'][0]['argv']
        self.assertEqual(argv[argv.index('--rounds') + 1], '0')
        self.assertIn('--until', argv)
        self.assertEqual((self.repo / 'CONTEXT.md').read_text().splitlines()[-1], ROW_FREE.strip())
        subjects = self.log().splitlines()
        self.assertTrue(subjects[0].startswith('CONTEXT: release') and subjects[1].startswith('CONTEXT: claim'))

    def test_orphans_of_the_crashed_run_only(self):
        status = {'a/f': {'status': 'running', 'owner': 'sup-RUN1-r1-w0-t0-claude'},
                  'b/g': {'status': 'claimed', 'owner': 'sup-OTHER-r1-w0-t0-claude'},
                  'c/h': {'status': 'submitted', 'owner': 'sup-RUN1-r1-w1-t0-claude'}}
        self.assertEqual(ap.orphan_claims(status, 'RUN1'), [('a/f', 'sup-RUN1-r1-w0-t0-claude')])

    def test_gives_up_after_max_restarts(self):
        rc, s = self.run_ap(['crash'], '--max-restarts', '2')
        self.assertEqual(len(s['calls']), 3)
        self.assertNotEqual(rc, 0)
        self.assertIn('free', (self.repo / 'CONTEXT.md').read_text())

    def test_deliberate_stop_is_not_restarted(self):
        rc, s = self.run_ap(['inputs-dirty', 'yield'])
        self.assertEqual(len(s['calls']), 1)
        self.assertEqual(rc, 1)

    def test_needs_bound_and_free_row(self):
        self.state.write_text(json.dumps({'plan': ['yield']}))
        with self.assertRaises(SystemExit):
            ap.main(['--log-root', str(self.logs), '--no-caffeinate'])
        (self.repo / 'CONTEXT.md').write_text('# ctx\n| Match | Matching / automatch | src/*.c | someone | claimed |\n')
        subprocess.run(['git', 'commit', '-qam', 'taken'], cwd=self.repo, check=True)
        with self.assertRaises(SystemExit):
            ap.main(['--log-root', str(self.logs), '--no-caffeinate', '--until', '07:00'])
        self.assertNotIn('calls', json.loads(self.state.read_text()))

    def test_dirty_tree_refused(self):
        (self.repo / 'src').mkdir(exist_ok=True)
        (self.repo / 'src' / 'stray.c').write_text('x')
        with self.assertRaises(SystemExit):
            self.run_ap(['yield'])
        self.assertNotIn('claim', self.log())

    def test_r194_other_sessions_port_docs_edits_do_not_block_start(self):
        (self.repo / 'port').mkdir(exist_ok=True)
        (self.repo / 'port' / 'probe.cpp').write_text('other session')
        (self.repo / 'stray.txt').write_text('x')
        rc, s = self.run_ap(['yield'])
        self.assertEqual(rc, 0)
        self.assertEqual(len(s['calls']), 1)

    def test_r194_dirty_context_refused(self):
        p = self.repo / 'CONTEXT.md'
        p.write_text(p.read_text() + '\nother session edit\n')
        with self.assertRaises(SystemExit):
            self.run_ap(['yield'])
        self.assertNotIn('claim', self.log())

    def test_sigterm_stops_gracefully_via_stop_file(self):
        timer = threading.Timer(1.0, os.kill, (os.getpid(), signal.SIGTERM))
        timer.start()
        try:
            rc, s = self.run_ap(['wait-stop', 'yield'])
        finally:
            timer.cancel()
        self.assertEqual(rc, 0)
        self.assertEqual(len(s['calls']), 1)  # stopped, not restarted
        self.assertFalse((self.logs / 'STOP').exists())  # ours, removed
        self.assertIn('free', (self.repo / 'CONTEXT.md').read_text())

    def test_default_workers_clamped(self):
        self.assertTrue(4 <= ap.default_workers() <= 6)


if __name__ == '__main__':
    unittest.main()
