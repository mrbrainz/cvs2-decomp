"""Offline telemetry and HTTP boundary checks; never open the real queue for writing."""
import json
import os
import re
import shutil
import subprocess
import time
from pathlib import Path
import tempfile
import threading
import unittest
from urllib.error import HTTPError
from urllib.request import Request, urlopen
from http.server import ThreadingHTTPServer

from match_dashboard import snapshot, handler, open_when_ready


class DashboardTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name)
        self.queue = self.root / 'try/matching'
        self.queue.mkdir(parents=True)

    def test_recent_matches_reconcile_and_candidates(self):
        from match_dashboard import recent_matches
        tasks = [dict(target='tu/f', status='integrated', result='MATCH', commit='abcdef123',
                      history=[dict(event='integrated', commit='abcdef123', time=None)]),
                 dict(target='tu/g', status='submitted', result='MATCH', history=[])]
        rows = [dict(target='tu/f', tier='cheap', model='example', outcome='model-match',
                     diff_after='MATCH', cost_usd=None, time='2026-10-28T01:00:00+00:00')]
        series = [dict(commit='abcdef1', time='2026-10-28T02:00:00+00:00')]
        result = recent_matches(tasks, rows, series)
        self.assertEqual(len(result), 2)
        self.assertTrue(result[0]['git_recorded'])
        self.assertEqual(result[0]['model'], 'example')
        self.assertIsNone(result[0]['cost_usd'])
        self.assertEqual(result[1]['state'], 'candidate MATCH')
        tasks[0]['history'] *= 2
        self.assertEqual(recent_matches(tasks, rows, series), result)

    @unittest.skipUnless(shutil.which('node'), 'node required')
    def test_new_commit_notice_poll_and_reload(self):
        page = (Path(__file__).resolve().parents[1] / 'docs/matching-dashboard.html').read_text()
        code = page.split('function matchNotice(previous, entries){', 1)[1].split('let matchSeen=', 1)[0]
        script = 'function matchNotice(previous, entries){' + code + """
const assert=require('assert');
const a=[{commit:'abc'},{commit:null}];
let n=matchNotice(null,a);assert.deepStrictEqual(n.fresh,[]);
n=matchNotice(n.seen,[...a,{commit:'def'},{commit:'def'}]);assert.deepStrictEqual(n.fresh,['def']);
n=matchNotice(n.seen,[...a,{commit:'def'}]);assert.deepStrictEqual(n.fresh,[]);
assert.deepStrictEqual(matchNotice(null,[...a,{commit:'def'}]).fresh,[]);
"""
        subprocess.run(['node', '-e', script], check=True, capture_output=True)

    @unittest.skipUnless(shutil.which('node'), 'node required')
    def test_function_map_bounded_draw_and_keyboard(self):
        page = (Path(__file__).resolve().parents[1] / 'docs/matching-dashboard.html').read_text()
        code = page.split('const mapColors=', 1)[1].split('function render(d)', 1)[0]
        harness = """
const assert=require('assert');let frames=[],fills=0,inspection=null;
const ctx={fillRect(){fills++},clearRect(){},strokeRect(){}};
const elements={};const $=id=>elements[id]??=(id==='functionmap'?{width:0,parentElement:{scrollTop:0,clientHeight:420},getBoundingClientRect:()=>({width:1200}),getContext:()=>ctx}: {value:'a',options:[],hidden:false,textContent:'',querySelector:()=>null,focus(){}});
const document={activeElement:null};const esc=x=>x;const setHtml=(el,s)=>el.html=s;
const requestAnimationFrame=fn=>(frames.push(fn),frames.length);const cancelAnimationFrame=()=>{};
const ResizeObserver=class{observe(){}};let pulse=null,reduced=false;const setInterval=fn=>pulse=fn;const matchMedia=()=>({matches:reduced});
const inspect=t=>inspection=t;
"""
        checks = """
const m={functions:Array.from({length:13909},(_,i)=>({address:0x100000+i*4,name:'f'+i,tu:'a',target:'a/f'+i,state:i===0?'active':'asm',library:false})),reconciliation:{},note:'fixture'};
renderMap(m);let prev=fills;assert(prev<=1026);let count=1;
while(frames.length){frames.shift()();assert(fills-prev<=1026);prev=fills;count++;}
assert(count<=14);assert.strictEqual(mapData.length,13909);
const draws=mapDraws;renderMap(m);assert.strictEqual(mapDraws,draws);assert.strictEqual(frames.length,0);
$('functionmap').onkeydown({key:'End',preventDefault(){}});assert.strictEqual(mapIndex,13908);
$('functionmap').onkeydown({key:'ArrowRight',preventDefault(){}});assert.strictEqual(mapIndex,13908);
$('functionmap').onkeydown({key:'Home',preventDefault(){}});assert.strictEqual(mapIndex,0);
$('functionmap').onkeydown({key:'Enter',preventDefault(){}});assert.strictEqual(inspection,'a/f0');
assert($('maplist').html.includes('data-map-index="13908"'));
const before=fills;pulse();assert.strictEqual(fills-before,1);reduced=true;pulse();assert.strictEqual(fills-before,1);
"""
        subprocess.run(['node', '-e', harness+'const mapColors='+code+checks], check=True, capture_output=True)

    def test_now_claim_scope_cost_and_idle_candidates(self):
        from match_dashboard import now_panel, clean_task
        tasks = [clean_task('tu/f', dict(status='claimed', history=[dict(event='claimed', time='2026-10-28T12:00:00+00:00')])),
                 dict(target='tu/skip', status='submitted', latest=1, result='diff=1'),
                 dict(target='tu/next', status='submitted', latest=2, result='diff=2')]
        rows = [dict(target='tu/f', kind='call', time='2026-10-28T11:00:00+00:00', diff_after=100, cost_usd=5),
                dict(target='tu/f', kind='call', time='2026-10-28T12:01:00+00:00', diff_after=8, cost_usd=None),
                dict(target='tu/f', kind='summary', time='2026-10-28T12:02:00+00:00', diff_after=8, cost_usd=5),
                dict(target='tu/skip', limitations='target-only paddub')]
        activity = dict(workers=[dict(target='tu/f', phase=dict(stage='tier0'))], daemon_runs=[])
        n = now_panel(tasks, rows, activity)
        self.assertEqual(n['workers'][0]['scores'], [8])
        self.assertEqual(n['workers'][0]['unknown_cost'], 1)
        self.assertEqual(n['workers'][0]['cost_usd'], 0)
        self.assertEqual(n['candidates'], [dict(target='tu/next', diff=2)])
        self.assertIsNone(n['last_run'])

    def test_multi_target_run_totals(self):
        # R55 (s93): one invocation, per-target run_ids; totals cover every target, and a
        # match's cost covers its whole target run, not only the final attempt.
        from match_dashboard import now_panel, recent_matches
        from match_runs import daemon_runs
        def row(t, target, rid, cost, diff, owner='daemon-s93', session=None, k='call'):
            return dict(time=f'2026-10-29T10:{t}+00:00', target=target, run_id=rid, owner=owner,
                        cost_usd=cost, diff_after=diff, kind=k, session=session)
        rows = [row('45:00', 'tu/a', 'a' * 32, 0.10, 9), row('47:00', 'tu/b', 'b' * 32, 0.034572, 2),
                row('48:00', 'tu/b', 'b' * 32, 0.023439, 0), row('48:01', 'tu/b', 'b' * 32, 0.058011, 'MATCH', k='summary'),
                row('50:00', 'tu/c', 'c' * 32, 0.077289, 7),
                row('59:59', 'tu/d', 'd' * 32, 1.0, 5, owner='daemon-other'),         # other owner: own run
                row('01:00', 'tu/e', 'e' * 32, 2.0, 5, owner='daemon', session='s1'),
                row('02:00', 'tu/f', 'f' * 32, None, 4, owner='daemon', session='s1')]
        rows[-2]['time'] = rows[-1]['time'] = '2026-10-29T12:00:00+00:00'
        legacy = next(r for r in daemon_runs(rows) if r['owner'] == 'daemon-s93')
        self.assertEqual(legacy['targets'], ['tu/a', 'tu/b', 'tu/c'])
        self.assertEqual(legacy['candidate_matches'], 1)
        self.assertAlmostEqual(legacy['cost_usd'], 0.2353, places=4)  # summary row not double counted
        session = next(r for r in daemon_runs(rows) if r['run'] == 's1')
        self.assertEqual((session['targets'], session['known_cost'], session['unknown_cost']), (['tu/e', 'tu/f'], 1, 1))
        gap = [row('00:00', 'tu/x', 'x' * 32, 1, 5), row('20:00', 'tu/y', 'y' * 32, 1, 5)]  # 20 min apart
        self.assertEqual(len(daemon_runs(gap)), 2)
        n = now_panel([], rows, dict(workers=[], daemon_runs=[legacy]))
        self.assertEqual((len(n['last_run']['targets']), n['last_run']['candidate_matches']), (3, 1))
        self.assertAlmostEqual(n['last_run']['cost_usd'], 0.2353, places=4)
        tasks = [dict(target='tu/b', status='integrated', commit='abc1234',
                      history=[dict(event='integrated', commit='abc1234', time='2026-10-29T11:00:00+00:00')])]
        m = recent_matches(tasks, rows, [])
        self.assertAlmostEqual(m[0]['cost_usd'], 0.058011, places=6)

    def test_empty_missing_state(self):
        s = snapshot(self.root)
        self.assertEqual(s['tasks'], [])
        self.assertEqual(len(s['warnings']), 3)
        self.assertIsNone(s['hand_matches'])
        self.assertFalse((self.queue / 'queue.lock').exists())

    def test_sanitized_readonly_and_lifecycle(self):
        tasks = {'tu/f': dict(status='submitted', result='MATCH', token='secret-claim',
                             history=[dict(event='recovered', previous={'token': 'nested-secret'},
                                           time='2026-10-28T00:00:00+00:00')])}
        path = self.queue / 'queue.json'
        path.write_text(json.dumps(dict(tasks=tasks)))
        before = path.read_bytes()
        s = snapshot(self.root)
        self.assertEqual(s['counts'], {'submitted': 1})
        self.assertNotIn('secret', json.dumps(s))
        self.assertEqual(path.read_bytes(), before)
        self.assertFalse((self.queue / 'queue.lock').exists())

    def test_partial_log_and_duplicate_summaries(self):
        rows = [dict(tier='cheap', outcome='model-match', diff_after='MATCH', cost_usd=None),
                dict(tier='cheap', outcome='submitted', diff_after='MATCH', cost_usd=5),
                dict(tier='tier0', outcome='match', diff_after=0, cost_usd=0),
                dict(tier='tier0', outcome='submitted', diff_after='MATCH', cost_usd=0)]
        (self.queue / 'attempts.jsonl').write_text('\n'.join(map(json.dumps, rows))+'\n{"partial":')
        s = snapshot(self.root)
        self.assertEqual(s['attempt_count'], 4)
        cheap = s['tiers']['cheap']
        self.assertEqual((cheap['attempts'], cheap['matches'], cheap['cost_usd'], cheap['unknown_cost'],
                          cheap['summaries']), (1, 1, 0, 1, 1))
        self.assertEqual(s['tiers']['tier0']['attempts'], 1)
        self.assertTrue(any('Partial final attempt record' in w for w in s['warnings']))  # R33: pending, not invalid

    def test_http_routes_never_serve_project_files(self):
        server = ThreadingHTTPServer(('127.0.0.1', 0), handler(self.root))
        thread = threading.Thread(target=server.serve_forever, daemon=True)
        thread.start()
        base = f'http://127.0.0.1:{server.server_port}'
        try:
            with urlopen(base+'/api/status') as response:
                self.assertEqual(json.load(response)['tasks'], [])
                self.assertEqual(response.headers['Cache-Control'], 'no-store')
            with urlopen(base+'/') as response:
                self.assertIn(b'Target pipeline', response.read())
            with urlopen(base + '/favicon.ico') as response:
                self.assertEqual(response.status, 204)
            for method in ('POST', 'PUT', 'DELETE'):
                with self.assertRaises(HTTPError) as caught:
                    urlopen(Request(base + '/stop', method=method))
                self.assertEqual(caught.exception.code, 501)
                caught.exception.close()
            for route in ('/try/matching/queue.json', '/src/adns.c', '/../CONTEXT.md'):
                with self.assertRaises(HTTPError) as caught:
                    urlopen(base+route)
                self.assertEqual(caught.exception.code, 404)
                caught.exception.close()
        finally:
            server.shutdown()
            server.server_close()
            thread.join()

    def test_backlog_board_routes_and_save(self):
        # TD-096: board files, base hashes and the only write route, on a temp copy of the backlogs.
        repo = Path(__file__).resolve().parents[1]
        (self.root / 'docs/archive').mkdir(parents=True)
        (self.root / 'tools').mkdir()
        shutil.copy(repo / 'tools/backlog.mjs', self.root / 'tools')
        names = ['backlogs.html'] + [f + '.js' for f in ('matching-roadmap', 'tech-debt', 'port-backlog', 'research-backlog')]
        for name in names + ['archive/' + n.replace('.js', '-done.js') for n in names[1:]]:
            shutil.copy(repo / 'docs' / name, self.root / 'docs' / name)
        port_file = self.root / 'docs/port-backlog.js'
        server = ThreadingHTTPServer(('127.0.0.1', 0), handler(self.root))
        thread = threading.Thread(target=server.serve_forever, daemon=True)
        thread.start()
        base = f'http://127.0.0.1:{server.server_port}'

        def post(body, origin=base, mime='application/json'):
            headers = {'Content-Type': mime, **({'Origin': origin} if origin else {})}
            try:
                with urlopen(Request(base + '/api/backlog', data=body, headers=headers, method='POST')) as response:
                    return response.status, json.load(response)
            except HTTPError as error:
                with error:
                    return error.code, None if error.headers.get_content_type() != 'application/json' else json.load(error)
        try:
            with urlopen(base + '/backlog/') as response:
                self.assertIn(b'<title>Backlogs</title>', response.read())
                self.assertIn("script-src 'self' 'unsafe-inline'", response.headers['Content-Security-Policy'])
            with urlopen(base + '/backlog/archive/tech-debt-done.js') as response:
                self.assertEqual(response.headers.get_content_type(), 'text/javascript')
            for route in ('/backlog/../CONTEXT.md', '/backlog/backlog-workflow.md', '/backlog/archive/x.js'):
                with self.assertRaises(HTTPError) as caught:
                    urlopen(base + route)
                self.assertEqual(caught.exception.code, 404)
                caught.exception.close()
            with urlopen(base + '/api/backlog') as response:
                hashes = json.load(response)
            self.assertEqual(set(hashes), {'matching', 'tech-debt', 'port', 'research'})

            # R237: an active ticket of the copied file, not a fixed id (P01 was archived)
            active = re.search(r'"id": "(P\d+)"', port_file.read_text()).group(1)
            edit = lambda b, **item: json.dumps(dict(backlog='port', base=b, op='upsert', item=dict(id=active, **item))).encode()
            before = port_file.read_bytes()
            self.assertEqual(post(edit('stale', title='x')), (409, dict(code='stale', error='port-backlog.js changed on disk; reload')))
            self.assertEqual(post(edit(hashes['port'], status='Nonsense'))[0], 400)
            self.assertEqual(post(edit(hashes['port'], title='x'), origin=None)[0], 403)
            self.assertEqual(post(edit(hashes['port'], title='x'), origin='http://evil.example')[0], 403)
            self.assertEqual(post(edit(hashes['port'], title='x'), mime='text/plain')[0], 400)
            self.assertEqual(port_file.read_bytes(), before)
            status, saved = post(edit(hashes['port'], title='Edited from the board'))
            self.assertEqual(status, 200)
            self.assertIn(b'Edited from the board', port_file.read_bytes())
            with urlopen(base + '/api/backlog') as response:
                self.assertEqual(json.load(response)['port'], saved['hash'])
            self.assertEqual(list((self.root / 'try/matching').iterdir()), [])
        finally:
            server.shutdown()
            server.server_close()
            thread.join()

    def test_backlog_sync_commit_and_push(self):
        # TD-099: temp git repo pushing to a local bare remote; only backlog files are committed.
        repo = Path(__file__).resolve().parents[1]
        (self.root / 'docs/archive').mkdir(parents=True)
        (self.root / 'tools').mkdir()
        shutil.copy(repo / 'tools/backlog.mjs', self.root / 'tools')
        names = [f + '.js' for f in ('matching-roadmap', 'tech-debt', 'port-backlog', 'research-backlog')]
        for name in names + ['archive/' + n.replace('.js', '-done.js') for n in names]:
            shutil.copy(repo / 'docs' / name, self.root / 'docs' / name)
        row = '| Backlog | Board and ticket data | docs/x.js | {} | {} |\n'
        (self.root / 'CONTEXT.md').write_text(row.format('–', 'free'))
        (self.root / 'other.txt').write_text('base\n')
        env = {**os.environ, 'GIT_AUTHOR_NAME': 't', 'GIT_AUTHOR_EMAIL': 't@t', 'GIT_COMMITTER_NAME': 't', 'GIT_COMMITTER_EMAIL': 't@t'}
        git = lambda *a, cwd=self.root: subprocess.run(['git', *a], cwd=cwd, env=env, check=True, capture_output=True, text=True).stdout.strip()
        remote = Path(self.tmp.name + '-remote.git')
        self.addCleanup(shutil.rmtree, remote, True)
        git('init', '-q', '--bare', str(remote), cwd=self.tmp.name)
        git('init', '-q', '-b', 'main')
        git('-c', 'core.hooksPath=/dev/null', 'add', '.')
        git('commit', '-qm', 'base')
        git('remote', 'add', 'origin', str(remote))
        git('push', '-qu', 'origin', 'main')
        os.environ.update({k: v for k, v in env.items() if k.startswith('GIT_')})
        self.addCleanup(lambda: [os.environ.pop(k, None) for k in env if k.startswith('GIT_')])
        from match_dashboard_cvs2 import Cvs2Adapter
        adapter = Cvs2Adapter(self.root)

        self.assertEqual(adapter.backlog_publish()[0], 400)  # nothing to commit or push
        port = self.root / 'docs/port-backlog.js'
        # R237: close whichever active ticket comes first (the live file may have no Ready ticket)
        port.write_text(re.sub(r'"status": "(?!Done")[^"]+"', '"status": "Done"', port.read_text(), count=1))
        (self.root / 'other.txt').write_text('unrelated edit\n')
        status = adapter.backlog_status()
        self.assertEqual((status['changed'], status['ahead'], status['owner']), (['docs/port-backlog.js'], 0, None))
        (self.root / 'CONTEXT.md').write_text(row.format('agent/s1 2026-10-29', 'claimed'))
        self.assertEqual(adapter.backlog_publish()[0], 409)
        (self.root / 'CONTEXT.md').write_text(row.format('–', 'free'))
        code, result = adapter.backlog_publish()
        self.assertEqual(code, 200, result)
        self.assertEqual(result['pushed'], 1)
        self.assertEqual(sorted(result['files']), ['docs/archive/port-backlog-done.js', 'docs/port-backlog.js'])
        self.assertEqual(git('rev-parse', 'HEAD'), git('--git-dir', str(remote), 'rev-parse', 'refs/heads/main'))
        self.assertEqual(git('status', '--porcelain'), 'M other.txt')  # unrelated edit left uncommitted
        self.assertEqual(adapter.backlog_sync()[0], 200)
        git('branch', '--unset-upstream')
        self.assertEqual(adapter.backlog_publish()[0], 400)

    def test_target_detail_and_http_boundary(self):
        manifest = self.queue / 'm.json'
        manifest.write_text('{"candidates": [{"draft_path": "SECRET-DRAFT"}]}')
        tasks = {'tu/f': dict(status='blocked', result='diff=5', token='claim-secret', manifest=str(manifest),
                              draft_sha256='ab' * 32,
                              history=[dict(event='claimed', time='2026-10-28T01:00:00+00:00', token='claim-secret'),
                                       dict(event='blocked', time='2026-10-28T02:00:00+00:00', log='/x/worker.log',
                                            reason='smoke failed; log /Users/me/Sites/x y/worker.log'),
                                       dict(event='explicit recovery', time='2026-10-28T03:00:00+00:00',
                                            reason='stale', previous={'token': 'nested-secret'})]),
                 'tu/g': dict(status='integrated', result='MATCH', commit='c0ffee1',
                              history=[dict(event='integrated', time='2026-10-28T05:00:00+00:00', commit='c0ffee1')])}
        (self.queue / 'queue.json').write_text(json.dumps(dict(tasks=tasks)))
        rows = [dict(kind='cpu', target='tu/f', tier='tier0', time='2026-10-28T01:01:00+00:00', diff_after=7, cost_usd=0),
                dict(kind='call', target='tu/f', tier='cheap', model='claude-haiku', time='2026-10-28T01:02:00+00:00',
                     diff_after=3, cost_usd=.01, evidence='/secret/path.json'),
                dict(kind='call', target='tu/f', tier='cheap', model='claude-haiku', time='2026-10-28T01:03:00+00:00',
                     diff_after=5, cost_usd=None),
                dict(kind='park', target='tu/f', tier='parking', time='2026-10-28T01:04:00+00:00',
                     outcome='parked', limitations='no-progress')]
        (self.queue / 'attempts.jsonl').write_text(''.join(json.dumps(r) + '\n' for r in rows))
        snap = snapshot(self.root)
        f = next(t for t in snap['tasks'] if t['target'] == 'tu/f')
        self.assertEqual((f['best'], f['latest'], f['score'], f['tiers'], f['attempts']), (3, 5, 5, ['cheap', 'tier0'], 3))
        server = ThreadingHTTPServer(('127.0.0.1', 0), handler(self.root))
        threading.Thread(target=server.serve_forever, daemon=True).start()
        base = f'http://127.0.0.1:{server.server_port}'
        try:
            with urlopen(base + '/api/target?name=tu/f') as response:
                raw = response.read().decode()
            d = json.loads(raw)
            self.assertEqual((d['best'], d['latest'], d['attempts'], d['known_cost'], d['unknown_cost']), (3, 5, 3, 2, 1))
            self.assertEqual([t['score'] for t in d['timeline']], [7, 3, 5, None])  # first to latest
            self.assertEqual([r['event'] for r in d['reasons']], ['blocked', 'explicit recovery', 'parked'])
            self.assertEqual(d['evidence']['manifest'], 'recorded, file present')
            self.assertEqual(d['reasons'][0]['reason'], 'smoke failed; log [path]')
            self.assertNotIn('/Users/', json.dumps(snapshot(self.root)))
            self.assertEqual((d['evidence']['worker_logs'], d['evidence']['attempt_evidence']), (1, 1))
            for secret in ('claim-secret', 'nested-secret', 'SECRET-DRAFT', '/secret/path.json', str(manifest), 'worker.log'):
                self.assertNotIn(secret, raw)
            with urlopen(base + '/api/target?name=tu/g') as response:
                g = json.load(response)
            self.assertEqual((g['commits'][0]['commit'], g['best'], g['timeline'], g['evidence']['manifest']),
                             ('c0ffee1', None, [], 'none recorded'))
            for path in ('/api/target?name=../../etc/passwd', '/api/target?name=try/matching/queue.json',
                         '/api/target?name=matching/queue.json', '/api/target?name=tu/none', '/api/target',
                         '/try/matching/queue.json', '/try/matching/m.json', '/tools/match_dashboard.py'):
                with self.assertRaises(HTTPError, msg=path) as caught:
                    urlopen(base + path)
                self.assertEqual(caught.exception.code, 404)
                caught.exception.close()
        finally:
            server.shutdown()
            server.server_close()

    def test_browser_readiness(self):
        server = ThreadingHTTPServer(('127.0.0.1', 0), handler(self.root))
        opened = []
        browser = threading.Thread(target=open_when_ready,
                                   args=(server, lambda url: opened.append(url) or True))
        browser.start()
        time.sleep(0.1)
        self.assertEqual(opened, [])
        serving = threading.Thread(target=server.serve_forever)
        serving.start()
        try:
            browser.join(3)
            self.assertFalse(browser.is_alive())
            self.assertEqual(opened, [f'http://127.0.0.1:{server.server_port}'])
        finally:
            server.shutdown()
            serving.join()
            server.server_close()

    def test_browser_timeout_and_open_failure(self):
        from contextlib import redirect_stdout
        from io import StringIO
        from unittest.mock import Mock, patch
        server = Mock(server_port=12345)
        opener = Mock()
        output = StringIO()
        with redirect_stdout(output):
            open_when_ready(server, opener, timeout=0)
        opener.assert_not_called()
        self.assertIn('timed out', output.getvalue())
        response = Mock()
        response.__enter__ = Mock(return_value=Mock(status=200))
        response.__exit__ = Mock(return_value=False)
        for failure in (Mock(return_value=False), Mock(side_effect=OSError('no browser'))):
            with patch('match_dashboard.urlopen', return_value=response), redirect_stdout(output):
                open_when_ready(server, failure)
            failure.assert_called_once_with('http://127.0.0.1:12345')
        self.assertIn('Open http://127.0.0.1:12345 manually', output.getvalue())

    def test_brief_lock_holder_is_not_taken_for_a_dead_dashboard(self):
        # TD-100: another launcher's --status check holds the ownership lock for a moment; a launcher
        # arriving then must wait for the lock, not conclude an owner exists and fail "not responding".
        import contextlib, fcntl, io, types
        from unittest.mock import patch
        import match_dashboard as md
        base = self.root / 'ctl'
        holder = open(str(base) + '.lock', 'a')
        fcntl.flock(holder, fcntl.LOCK_EX)
        threading.Timer(0.3, lambda: (fcntl.flock(holder, fcntl.LOCK_UN), holder.close())).start()
        args = types.SimpleNamespace(project_json=None, stop=False, status=True, open_browser=False, port=0)
        out = io.StringIO()
        with patch.object(md, 'control_path', return_value=base), contextlib.redirect_stdout(out):
            md.lifecycle(args)
        self.assertIn('stopped for this checkout', out.getvalue())

    def test_checkout_lifecycle(self):
        import sys
        import signal
        from match_dashboard import control_path, control_request
        source = Path(__file__).resolve().parents[1]
        roots = [self.root / name for name in ('First checkout with spaces', 'Other checkout')]
        processes = []
        for root in roots:
            (root / 'tools').mkdir(parents=True)
            (root / 'docs').mkdir()
            shutil.copy2(source / 'tools/match_dashboard.py', root / 'tools')
            shutil.copy2(source / 'tools/match_dashboard_cvs2.py', root / 'tools')
            shutil.copy2(source / 'tools/match_dashboard_cvs2_contract.py', root / 'tools')
            shutil.copy2(source / 'tools/match_dashboard_contract.py', root / 'tools')
            shutil.copy2(source / 'tools/match_dashboard_json.py', root / 'tools')
            shutil.copy2(source / 'tools/match_telemetry.py', root / 'tools')
            shutil.copy2(source / 'tools/hand_matches.py', root / 'tools')
            shutil.copy2(source / 'tools/match_progress.py', root / 'tools')
            shutil.copy2(source / 'tools/candidates.py', root / 'tools')
            shutil.copy2(source / 'tools/match_runs.py', root / 'tools')
            shutil.copy2(source / 'tools/match_phase.py', root / 'tools')
            for dependency in ('match_local.py', 'scratch_runs.py', 'atomic_write.py', 'match_db.py', 'xplat.py', 'match_queue_integrate.py'):
                shutil.copy2(source / 'tools' / dependency, root / 'tools')
            shutil.copy2(source / 'docs/matching-dashboard.html', root / 'docs')
            shutil.copy2(source / 'Matching Dashboard.command', root)
        def run(root, *args):
            return subprocess.run([sys.executable, str(root / 'tools/match_dashboard.py'), *args],
                                  cwd='/', capture_output=True, text=True, timeout=10)
        def start(root, port):
            # R237: the launcher is app only, so the lifecycle is tested on the Python dashboard itself
            process = subprocess.Popen([sys.executable, str(root / 'tools/match_dashboard.py'), '--open-browser',
                                        '--allow-local-run', '--port', str(port)],
                                       cwd='/', env=dict(os.environ, BROWSER='/usr/bin/true'),  # not false: a failure falls through to the default browser
                                       stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
            processes.append(process)
            deadline = time.monotonic() + 5
            while time.monotonic() < deadline:
                try:
                    status = control_request(control_path(root), 'status')
                    with urlopen(status['url'] + '/api/status', timeout=1):
                        return status
                except (OSError, ValueError):
                    time.sleep(0.05)
            self.fail('Server did not become ready')
        unrelated = ThreadingHTTPServer(('127.0.0.1', 0), handler(self.root))
        thread = threading.Thread(target=unrelated.serve_forever)
        thread.start()
        try:
            first = start(roots[0], unrelated.server_port)
            self.assertNotEqual(first['port'], unrelated.server_port)
            for _ in range(2):
                reopened = run(roots[0], '--port', str(unrelated.server_port))
                self.assertEqual(reopened.returncode, 0, reopened.stderr)
                self.assertIn(first['url'], reopened.stdout)
            second = start(roots[1], first['port'])
            self.assertNotEqual(first['port'], second['port'])
            self.assertIn(first['url'], run(roots[0], '--status').stdout)
            stopped = run(roots[0], '--stop')
            self.assertEqual(stopped.returncode, 0, stopped.stderr)
            processes[0].wait(5)
            self.assertIn('stopped', run(roots[0], '--status').stdout)
            self.assertEqual(run(roots[0], '--stop').returncode, 0)
            with urlopen(second['url'] + '/api/status'):
                pass
            with urlopen(f'http://127.0.0.1:{unrelated.server_port}/api/status'):
                pass
            relaunched = start(roots[0], first['port'])
            self.assertEqual(relaunched['port'], first['port'])
            processes[-1].send_signal(signal.SIGHUP)  # Terminal closing its foreground server.
            processes[-1].wait(5)
            self.assertIn('stopped', run(roots[0], '--status').stdout)
            start(roots[0], first['port'])
            processes[-1].kill()  # Stale socket after an ungraceful exit must be recoverable.
            processes[-1].wait(5)
            start(roots[0], first['port'])
        finally:
            for root in roots:
                run(root, '--stop')
            for process in processes:
                if process.poll() is None:
                    process.terminate()
                process.communicate(timeout=5)
            unrelated.shutdown()
            unrelated.server_close()
            thread.join()

    @unittest.skipUnless(shutil.which('node'), 'node required')
    def test_view_hash_storage_and_accessible_panels(self):
        page = (Path(__file__).resolve().parents[1] / 'docs/matching-dashboard.html').read_text()
        for key in ('overview', 'targets', 'runs', 'notes'):
            self.assertIn('aria-controls="view-' + key + '"', page)
            self.assertIn('aria-labelledby="tab-' + key + '"', page)
        script = page.split('<script>', 1)[1].split('</script>', 1)[0]
        subprocess.run(['node', '-e', 'new Function(' + json.dumps(script) + ')'], check=True, capture_output=True)
        resolve = script.split('function resolveView', 1)[1].split('let currentView', 1)[0]
        show = script.split('function showView', 1)[1].split("$('views').onclick", 1)[0]
        harness = """
const assert=require('assert'),viewNames=['overview','targets','runs','notes'];
const nodes={};for(const k of viewNames){nodes['tab-'+k]={setAttribute(n,v){this[n]=v;}};nodes['view-'+k]={};}
const $=id=>nodes[id];let currentView='overview',state=true,persisted=0,contractMode=false;
const persist=()=>persisted++,location={hash:'#overview'},history={replaceState(a,b,h){location.hash=h;}};
""" + 'function resolveView' + resolve + 'function showView' + show + """
assert.equal(resolveView('#runs','notes'),'runs');assert.equal(resolveView('','targets'),'targets');
assert.equal(resolveView('#bad','bad'),'overview');showView('runs');
assert.equal(location.hash,'#runs');assert.equal(nodes['tab-runs']['aria-selected'],'true');
assert.equal(nodes['tab-runs'].tabIndex,0);assert.equal(nodes['tab-notes'].tabIndex,-1);
assert.equal(nodes['view-runs'].hidden,false);assert.equal(nodes['view-overview'].hidden,true);
assert.equal(persisted,1);showView('notes',false);assert.equal(location.hash,'#runs');
"""
        subprocess.run(['node', '-e', harness], check=True, capture_output=True)

    def test_page_stable_refresh_contract(self):
        # Browser behaviour is checked manually (docs/matching-dashboard.md); this
        # guards the static contract that makes polling focus/scroll-stable.
        page = (Path(__file__).resolve().parents[1] / 'docs/matching-dashboard.html').read_text()
        script = page.split('<script>', 1)[1]
        self.assertNotIn("$('targets').innerHTML", script)
        self.assertNotIn("$('attempts').innerHTML", script)
        self.assertIn("sync($('targets')", script)
        self.assertIn("sync($('attempts')", script)
        self.assertIn('scroller.scrollTop=top', script)
        for key in ('ArrowDown', 'ArrowUp', 'Home', 'End', 'Enter'):
            self.assertIn(key, script)
        self.assertIn('try{localStorage.setItem', script)
        self.assertIn('try{return JSON.parse(localStorage.getItem', script)
        self.assertIn('aria-pressed', page)
        self.assertIn('Disconnected since', script)
        self.assertIn('Clear filters', script)
        if shutil.which('node'):
            ago = subprocess.run(['node', '-e', script.split('const ago=', 1)[0].split('const KEY')[0] +
                                  'const ago=' + script.split('const ago=', 1)[1].split(';\n', 1)[0] +
                                  ';console.log([5,125,7300,90000,null].map(ago).join("|"))'],
                                 capture_output=True, text=True, check=True).stdout.strip()
            self.assertEqual(ago, '5 s ago|2 min 5 s ago|2 h 1 min ago|1 d ago|—')

    @unittest.skipUnless(shutil.which('node'), 'node required')
    def test_theme_follow_override_and_relative_time(self):
        page = (Path(__file__).resolve().parents[1] / 'docs/matching-dashboard.html').read_text()
        script = page.split('<script>', 1)[1].split('</script>', 1)[0]
        theme = 'function applyTheme()' + script.split('function applyTheme()', 1)[1].split("$('theme').value", 1)[0]
        times = 'const timeHTML=' + script.split('const timeHTML=', 1)[1].split('const systemTheme=', 1)[0]
        harness = """
const assert=require('assert');let theme='system',draws=0,renders=0,state=null;
const document={documentElement:{dataset:{}},querySelectorAll:()=>[]};
const getComputedStyle=()=>({getPropertyValue:n=>n});const mapColors={},mapData=[1];let mapMarkerColor;
const drawMap=()=>draws++,render=()=>renders++, $=()=>({});
const esc=s=>String(s).replaceAll('"','&quot;'),when=t=>new Date(t).toISOString(),ago=s=>s<60?'just now':'older';
""" + theme + times + """
applyTheme();assert(!document.documentElement.dataset.theme);assert.equal(draws,1);
assert.equal(mapColors.active,mapColors.queued);assert.equal(mapColors.active,'--blue');
theme='dark';applyTheme();assert.equal(document.documentElement.dataset.theme,'dark');
theme='light';applyTheme();assert.equal(document.documentElement.dataset.theme,'light');
theme='system';applyTheme();assert(!document.documentElement.dataset.theme);
assert.equal(timeHTML(null),'—');assert.equal(timeHTML('bad'),'—');
const stamp=new Date().toISOString(),html=timeHTML(stamp);
assert(html.includes('datetime="'+stamp+'"'));assert(html.includes('title="'+stamp+'"'));assert(html.includes('just now'));
"""
        subprocess.run(['node', '-e', harness], check=True, capture_output=True)
        self.assertIn("if(theme==='system')applyTheme()", script)
        self.assertIn('JSON.stringify({theme,view:', script)
        self.assertIn('@media(prefers-color-scheme:light)', page)

    def test_theme_text_contrast(self):
        import re
        page = (Path(__file__).resolve().parents[1] / 'docs/matching-dashboard.html').read_text()
        def luminance(hex_):
            rgb = [int(hex_[i:i+2], 16)/255 for i in (1, 3, 5)]
            rgb = [v/12.92 if v <= .04045 else ((v+.055)/1.055)**2.4 for v in rgb]
            return sum(v*w for v, w in zip(rgb, (.2126, .7152, .0722)))
        for selector in (':root{', ':root[data-theme=light]{'):
            values = dict(re.findall(r'(--[\w-]+):(#\w{6})', page.split(selector, 1)[1].split('}', 1)[0]))
            for foreground in ('--text', '--muted', '--lime', '--blue', '--amber', '--grey', '--unknown'):
                for background in ('--bg', '--panel', '--control', '--hover', '--selected'):
                    levels = sorted((luminance(values[foreground]), luminance(values[background])))
                    self.assertGreaterEqual((levels[1]+.05)/(levels[0]+.05), 4.5, (selector, foreground, background))
            levels = sorted((luminance(values['--blue']), luminance(values['--on-accent'])))
            self.assertGreaterEqual((levels[1]+.05)/(levels[0]+.05), 4.5)

    def test_launcher(self):
        """R237: app only (user, 2026-11-04). Without a built app the launcher says how to build it or start the
        Python dashboard and exits 1; Python-only flags are pointed at tools/match_dashboard.py; it never starts Python."""
        root = self.root / 'Checkout with spaces'
        root.mkdir()
        launcher = root / 'Matching Dashboard.command'
        shutil.copy2(Path(__file__).resolve().parents[1] / launcher.name, launcher)
        self.assertTrue(os.access(launcher, os.X_OK))
        binaries = self.root / 'bin'
        binaries.mkdir()
        for tool in ('dirname', 'ls', 'head'):
            (binaries / tool).symlink_to(shutil.which(tool))
        python = binaries / 'python3'  # must never run
        python.write_text('#!/bin/sh\necho PYTHON-STARTED\n')
        python.chmod(0o755)
        env = dict(os.environ, PATH=str(binaries))
        def run(*args, cwd='/'):
            return subprocess.run([str(launcher), *args], cwd=cwd, env=env,
                                  text=True, capture_output=True, timeout=5, stdin=subprocess.DEVNULL)
        for cwd in ('/', str(self.root)):
            plain = run(cwd=cwd)
            self.assertEqual(plain.returncode, 1)
            self.assertIn('No dashboard app is built', plain.stderr)
            self.assertIn('cargo tauri build --bundles app', plain.stderr)
            self.assertNotIn('PYTHON-STARTED', plain.stdout + plain.stderr)
        flagged = run('--port', '0')
        self.assertEqual(flagged.returncode, 1)
        self.assertIn('python3 tools/match_dashboard.py --port 0', flagged.stderr)
        self.assertNotIn('PYTHON-STARTED', flagged.stdout + flagged.stderr)


class PlainLanguageTest(unittest.TestCase):
    def test_no_ticket_numbers_in_page_text(self):
        """Ticket ids belong in docs and commits; page text and UI strings never show them.
        Code comments are stripped first; anything left can reach the user."""
        import re
        page = (Path(__file__).resolve().parent.parent / 'docs/matching-dashboard.html').read_text()
        page = re.sub(r'<!--.*?-->|/\*.*?\*/', '', page, flags=re.S)
        page = re.sub(r'(?<![:\'"\\])//[^\n]*', '', page)
        self.assertEqual(re.findall(r'\b(?:R|TD-)\d{2,3}\b', page), [])

    def test_ladder_cell_states(self):
        """The page's own cell() renders each state: running, not reached, already matched,
        did not apply (focusable reason), match, improved and unchanged."""
        page = (Path(__file__).resolve().parent.parent / 'docs/matching-dashboard.html').read_text()
        cell = page[page.index('function cell(r,t,prev){'):page.index('\nconst STEP=')]
        js = """const esc=v=>String(v??'').replace(/[&<>"']/g,c=>'&#'+c.charCodeAt(0)+';');
""" + cell + """
const row=(v,extra={})=>({cells:{t2:v},notes:{},current:null,...extra});
console.log(JSON.stringify([
 cell(row(4,{current:'t2'}),'t2',6), cell(row(null),'t2',6), cell(row(4),'t2',0),
 cell(row('skip',{notes:{t2:'No matched twin to copy'}}),'t2',6), cell(row(0),'t2',6),
 cell(row(2),'t2',4), cell(row(4),'t2',4)]));"""
        out = json.loads(subprocess.run(['node', '-e', js], capture_output=True, text=True, check=True).stdout)
        running, empty, after, skip, match, better, same = out
        self.assertIn('Running', running)
        self.assertEqual(empty, '<td></td>')
        self.assertIn('Already matched', after)
        self.assertIn('tabindex="0"', skip)
        self.assertIn('data-tip="No matched twin to copy"', skip)
        self.assertIn('✓ Match', match)
        self.assertIn('4 → 2', better)
        self.assertIn('pill same', same)

    def test_ladder_summary_tiles(self):
        """Tiles and the per-step bar render from the status report; nothing for no run,
        no bar when no step matched, cap shown only when the run set one."""
        page = (Path(__file__).resolve().parent.parent / 'docs/matching-dashboard.html').read_text()
        fn = page[page.index('function ladderSummary(ls){'):page.index('\nfunction render(){')]
        step = page[page.index('const STEP='):page.index(';', page.index('const STEP='))]
        js = """const esc=v=>String(v??'');""" + step + ";" + fn + """
const tiers=['t0','t1','t2','t3','t4','t5'],z=()=>Object.fromEntries(tiers.map(t=>[t,{ran:0,improved:0,match:0}]));
const cpu={tiers,rows:[{best:4},{best:6}],settings:{},report:{matched:0,targets:2,codex_calls:0,gate:{},tiers:z()}};
const codexT=z();codexT.t4.match=3;codexT.t1.match=1;
const codex={tiers,rows:[{best:0},{best:2},{best:null}],settings:{codex_calls:20},report:{matched:4,targets:10,codex_calls:15,gate:{pass:9},tiers:codexT}};
console.log(JSON.stringify([ladderSummary({tiers,rows:[],report:null}),ladderSummary(cpu),ladderSummary(codex)]));"""
        empty, cpu, codex = json.loads(subprocess.run(['node', '-e', js], capture_output=True, text=True, check=True).stdout)
        self.assertEqual(empty, '')
        self.assertIn('0 / 2', cpu)
        self.assertIn('Not used', cpu)
        self.assertIn('diff 4', cpu)
        self.assertNotIn('lbar', cpu)
        self.assertIn('15 / 20', codex)
        self.assertIn('9 function(s) sent', codex)
        self.assertIn('diff 2', codex)
        self.assertIn('Matches by step: Twin copy 1, Codex 3', codex)
        self.assertNotIn('ladderreport', page)

    def test_ladder_provider_and_model_controls(self):
        """One backend dropdown (local Qwen plus the Codex, Claude and Gemini CLIs) and a model dropdown with custom input."""
        page = (Path(__file__).resolve().parent.parent / 'docs/matching-dashboard.html').read_text()
        for control in ('id="runbackend"', 'id="laddermodel"', 'id="laddercustommodel"',
                        '<option value="qwen">Local Qwen 14B</option>',
                        '<option value="codex">Codex CLI</option>',
                        '<option value="claude">Claude CLI</option>',
                        '<option value="gemini">Antigravity / Gemini CLI</option>'):
            self.assertIn(control, page)
        fn = page[page.index('function ladderSummary(ls){'):page.index('\nfunction render(){')]
        step = page[page.index('const STEP='):page.index(';', page.index('const STEP='))]
        js = """const esc=v=>String(v??'');""" + step + ";" + fn + """
const tiers=['t0','t1','t2','t3','t4','t5'],z=()=>Object.fromEntries(tiers.map(t=>[t,{ran:0,improved:0,match:0}]));
const t=z();t.t4.match=2;
console.log(JSON.stringify([
 ladderSummary({tiers,rows:[{best:0}],settings:{codex_calls:10,llm_provider:'claude'},report:{matched:2,targets:4,codex_calls:4,gate:{pass:3},tiers:t}}),
 ladderSummary({tiers,rows:[{best:0}],settings:{codex_calls:10,llm_provider:'gemini'},report:{matched:2,targets:4,codex_calls:4,gate:{pass:3},tiers:t}})
]));"""
        claude, gemini = json.loads(subprocess.run(['node', '-e', js], capture_output=True, text=True, check=True).stdout)
        self.assertIn('Claude calls', claude)
        self.assertIn('Matches by step: Claude 2', claude)
        self.assertIn('Gemini calls', gemini)
        self.assertIn('Matches by step: Gemini 2', gemini)

    def test_model_runs_need_the_spend_dialog(self):
        """CLI model runs start only from the spend dialog's OK; Cancel is the default focus; Qwen and the free pass
        start directly. The server still requires confirm=spend. The page uses only the pipeline routes."""
        page = (Path(__file__).resolve().parent.parent / 'docs/matching-dashboard.html').read_text()
        self.assertNotIn('ladderconfirm', page)
        self.assertIn('<button value="cancel" autofocus>Cancel</button>', page)
        self.assertIn("if($('spenddialog').returnValue==='ok')launch(true)", page)
        self.assertEqual(page.count('launch(true)'), 1)
        self.assertIn("{confirm:'spend'}", page)
        for old in ('/api/ladder', '/api/local-run', 'ladderdialog'):
            self.assertNotIn(old, page)
        for route in ('status', 'targets'):
            self.assertIn('/api/pipeline/' + route, page)
        self.assertIn("fetch('/api/pipeline/'+path", page)
        for route in ('plan', 'start', 'stop', 'integrate'):  # R160 removed Seed (catalog auto-indexed)
            self.assertIn(f"post('{route}'", page)
        advanced = page[page.index('<summary>Advanced</summary>'):page.index('</details></form>')]
        for field in ('ladderperm', 'laddergate', 'laddercalls', 'ladderminutes', 'laddertotal', 'localattempts', 'localuntil'):
            self.assertIn(field, advanced)

    def test_run_area_layout(self):
        """Pipeline tab: one launcher (targets, stages, backend, run/stop/integrate), then the queue landscape and
        the single target grid with the inspector; the old Auto-match, Qwen and radar panels are gone."""
        page = (Path(__file__).resolve().parent.parent / 'docs/matching-dashboard.html').read_text()
        view = page[page.index('id="view-targets"'):page.index('id="view-runs"')]
        order = [view.index(x) for x in ('id="pipelinerun"', 'id="localset"', 'id="runstage"', 'id="runstart"',
                                         'id="runintegrate"', 'id="pipegrid"', 'id="inspector"')]
        self.assertEqual(order, sorted(order))
        for field in ('id="localset"', 'id="localtu"', 'id="localcount"', 'id="runintegrate"', 'id="pipegrid"', 'id="runstart"'):
            self.assertEqual(page.count(field), 1)
        for option in ('Near misses', 'Value ranked', 'One TU', 'Compile-blocked', 'Free CPU pass', 'CPU + Model'):
            self.assertIn(option, view)
        for gone in ('ladderset', 'laddertu', 'laddercount', 'id="ladder"', 'id="localrun"', 'id="experimental"', 'id="runpicker"',
                     'ladderintegrate', 'ladderoutstanding', 'Target radar', 'id="laddergrid"'):
            self.assertNotIn(gone, page)

    def test_ladder_labels(self):
        page = (Path(__file__).resolve().parent.parent / 'docs/matching-dashboard.html').read_text()
        for label in ('Twin copy', 'Auto-fix', 'Shuffle', 'Re-fix', 'Ready to integrate', 'Run pipeline', 'Integration'):
            self.assertIn(label, page)

    def test_pipeline_grid_rows_and_gate(self):
        """The page's own grid renderer: stage cells per row, gate pill, empty state, and keyed row reuse."""
        page = (Path(__file__).resolve().parent.parent / 'docs/matching-dashboard.html').read_text()
        gate = page[page.index('const gateCell='):page.index('\nfunction drawRows(){')]
        cell = page[page.index('function cell(r,t,prev){'):page.index('\nconst STEP=')]
        js = """const esc=v=>String(v??'').replace(/[&<>"']/g,c=>'&#'+c.charCodeAt(0)+';');
""" + cell + "\n" + gate + """
const r=(g,extra={})=>({gate:g,cells:{t2:4},notes:{},commit:'abc1234',...extra});
console.log(JSON.stringify([gateCell(r('integrated')),gateCell(r('ready')),gateCell(r('rejected')),gateCell(r('waiting'))]));"""
        integrated, ready, rejected, waiting = json.loads(subprocess.run(['node', '-e', js], capture_output=True, text=True, check=True).stdout)
        self.assertIn('Integrated abc1234', integrated)
        self.assertIn('Ready to integrate', ready)
        self.assertIn('tabindex="0"', rejected)
        self.assertIn('Needs fix', rejected)
        self.assertIn('Not at the gate yet', waiting)


if __name__ == '__main__':
    unittest.main()
