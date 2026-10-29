#!/usr/bin/env python3
"""R45: both adapters emit validated contract 1.0 records through one interface."""
import ast
import json
import subprocess
from pathlib import Path
import tempfile
import threading
import unittest
from http.server import ThreadingHTTPServer
from urllib.error import HTTPError
from urllib.parse import quote
from urllib.request import urlopen

import match_dashboard
from match_dashboard_contract import ContractError, validate
from match_dashboard_cvs2 import Cvs2Adapter
from match_dashboard_json import JsonAdapter
import test_match_dashboard_adapter

TOOLS = Path(__file__).resolve().parent
FIXTURE = TOOLS.parent / 'docs/matching-dashboard.second-project.json'
TICK2 = 'ls:obj/kernel/sched.o#tick-2'


def quantities(value):
    if isinstance(value, dict):
        if set(value) >= {'state', 'value'} and value['state'] in ('available', 'unknown', 'unavailable', 'unsupported'):
            yield value
        for v in value.values():
            yield from quantities(v)
    elif isinstance(value, list):
        for v in value:
            yield from quantities(v)


class PortableTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name)
        test_match_dashboard_adapter.AdapterTests.setUp(self)  # CVS2 queue/attempt fixture under self.root
        self.data = json.loads(FIXTURE.read_text())

    def export(self, data, name='export.json'):
        path = self.root / name
        path.write_text(json.dumps(data))
        return JsonAdapter(path)

    def test_both_adapters_same_interface(self):
        for adapter, target in ((Cvs2Adapter(self.root), 'cvs2:tu/done'), (JsonAdapter(FIXTURE), TICK2)):
            snap = adapter.contract_snapshot()
            self.assertEqual(snap['errors'], {}, adapter.name)
            self.assertEqual(validate(snap['document'])['errors'], {})  # served output re-validates
            detail = adapter.contract_detail(target)
            self.assertEqual((detail['errors'], detail['document']['target_id']), ({}, target))
            self.assertEqual([t['id'] for t in detail['document']['panels']['targets']['items']], [target])
            self.assertIsNone(adapter.contract_detail('missing:target'))
        cvs2 = Cvs2Adapter(self.root).contract_snapshot()['document']
        self.assertEqual({t['id']: t['workflow']['state'] for t in cvs2['panels']['targets']['items']},
                         {'cvs2:tu/done': 'integrated', 'cvs2:tu/near': 'queued'})
        progress = cvs2['panels']['progress']
        self.assertIn(progress['state'], ('available', 'unavailable'))  # no ELF in the temp root
        attempts = cvs2['panels']['attempts']['items']
        self.assertEqual(len({a['id'] for a in attempts}), 3)
        near = next(a for a in attempts if a['target_id'] == 'cvs2:tu/near')
        self.assertEqual(near['cost']['amount']['state'], 'unknown')  # unknown cost is not free

    def test_second_project_differs_from_cvs2(self):
        doc = JsonAdapter(FIXTURE).contract_snapshot()['document']
        self.assertEqual(doc['project']['timezone'], 'Asia/Tokyo')
        self.assertNotIn('runs', doc['capabilities'])  # undeclared, not unsupported
        self.assertEqual(doc['capabilities']['workers'], 'unsupported')
        self.assertEqual(doc['capabilities']['events'], 'unknown')
        units = {m['unit'] for s in doc['panels']['progress']['items'] for m in s['metrics']}
        self.assertIn('bytes', units)
        self.assertEqual({s['id'] for s in doc['panels']['progress']['items']}, {'kernel', 'overlay-menu', 'unused-sound'})
        targets = doc['panels']['targets']['items']
        self.assertFalse(any('address' in t for t in targets))
        self.assertEqual({s['kind'] for t in targets for s in t.get('scores', [])}, {'similarity', 'byte_diff', 'custom'})
        self.assertEqual(sorted(t['name'] for t in targets), ['draw', 'tick', 'tick'])  # duplicate names, distinct IDs
        self.assertIn(None, {t['source_unit'] for t in targets})
        zero = [q for q in quantities(doc) if q['state'] == 'available' and q['value'] == 0]
        unknown = [q for q in quantities(doc) if q['state'] != 'available']
        self.assertTrue(zero and unknown and all(q['value'] is None and q.get('reason') for q in unknown))
        text = FIXTURE.read_text()
        for cvs2_term in ('INCLUDE_ASM', 'SLUS', 'cvs2', 'diff=', 'try/matching'):
            self.assertNotIn(cvs2_term, text)

    def test_malformed_exports_fail_bounded(self):
        cases = {'duplicate JSON key': '{"snapshot": {}, "snapshot": {}}',
                 'nonstandard JSON constant': '{"snapshot": NaN}',
                 'invalid JSON': '{"snapshot": ',
                 'export needs': '{"snapshot": {}, "secret": 1}',
                 '"details" must map': '{"snapshot": {}, "details": []}'}
        for expected, payload in cases.items():
            path = self.root / 'bad.json'
            path.write_text(payload)
            with self.assertRaises(ContractError) as caught:
                JsonAdapter(path).contract_snapshot()
            self.assertIn(expected, str(caught.exception))
            self.assertLess(len(str(caught.exception)), 300)
        wrong = json.loads(json.dumps(self.data))
        wrong['snapshot']['contract_version'] = '1.1'
        with self.assertRaisesRegex(ContractError, 'unsupported contract_version'):
            self.export(wrong).contract_snapshot()
        broken = json.loads(json.dumps(self.data))  # one bad score isolates only its panel
        broken['snapshot']['panels']['targets']['items'][1]['scores'][0]['unit'] = 'lines'
        result = self.export(broken).contract_snapshot()
        self.assertEqual(list(result['errors']), ['targets'])
        self.assertIn('progress', result['document']['panels'])
        mismatch = json.loads(json.dumps(self.data))
        mismatch['details'][TICK2]['project']['id'] = 'someone-else'
        with self.assertRaisesRegex(ContractError, 'project differs'):
            self.export(mismatch).contract_detail(TICK2)
        swapped = json.loads(json.dumps(self.data))
        swapped['details']['ls:other'] = swapped['details'][TICK2]
        with self.assertRaisesRegex(ContractError, 'requested target'):
            self.export(swapped).contract_detail('ls:other')
        with self.assertRaisesRegex(ContractError, 'unreadable'):
            JsonAdapter(self.root / 'absent.json').contract_snapshot()

    def test_cross_project_isolation_and_reload(self):
        other = json.loads(json.dumps(self.data))
        other['snapshot']['project']['id'] = other['details'][TICK2]['project']['id'] = 'other-shrine'
        other['details'][TICK2]['panels']['attempts']['items'] = []
        first, second = self.export(self.data, 'a.json'), self.export(other, 'b.json')
        self.assertEqual(len(first.contract_detail(TICK2)['document']['panels']['attempts']['items']), 1)
        self.assertEqual(len(second.contract_detail(TICK2)['document']['panels']['attempts']['items']), 0)
        self.assertEqual(first.contract_snapshot()['document']['project']['id'], 'lantern-shrine')
        self.assertIsNone(Cvs2Adapter(self.root).contract_detail(TICK2))  # foreign IDs never resolve
        self.assertIsNone(Cvs2Adapter(self.root).contract_detail('cvs2:../CONTEXT.md'))
        changed = json.loads(json.dumps(self.data))
        changed['snapshot']['project']['name'] = 'Renamed (invented)'
        (self.root / 'a.json').write_text(json.dumps(changed) + '\n')  # size change forces reread
        self.assertEqual(first.contract_snapshot()['document']['project']['name'], 'Renamed (invented)')

    def test_generic_modules_never_import_cvs2_parsers(self):
        for module in ('match_dashboard_json.py', 'match_dashboard_contract.py'):
            tree = ast.parse((TOOLS / module).read_text())
            names = {a.name for n in ast.walk(tree) if isinstance(n, ast.Import) for a in n.names}
            names |= {n.module for n in ast.walk(tree) if isinstance(n, ast.ImportFrom)}
            self.assertFalse({n for n in names if n and n.startswith(('match_dashboard_cvs2', 'match_progress',
                              'match_runs', 'match_telemetry', 'hand_matches'))}, module)

    def test_http_serves_json_project(self):
        broken = self.root / 'broken.json'
        broken.write_text('{"snapshot": NaN}')
        for adapter, ok in ((JsonAdapter(FIXTURE), True), (JsonAdapter(broken), False)):
            server = ThreadingHTTPServer(('127.0.0.1', 0), match_dashboard.handler(self.root, adapter))
            thread = threading.Thread(target=server.serve_forever, daemon=True)
            thread.start()
            base = f'http://127.0.0.1:{server.server_port}'
            try:
                if ok:
                    with urlopen(base + '/api/v1/snapshot') as response:
                        self.assertEqual(json.load(response)['document']['project']['id'], 'lantern-shrine')
                    with urlopen(base + '/api/v1/targets?id=' + quote(TICK2, safe='')) as response:
                        self.assertEqual(json.load(response)['document']['target_id'], TICK2)
                    with urlopen(base + '/') as response:  # same page, contract mode (R46)
                        self.assertIn(b'id="contractview"', response.read())
                    for route in ('/api/status', '/api/target?name=tu/f', '/api/v1/targets?id=',
                                  '/api/v1/targets?id=' + 'x' * 1001):
                        with self.assertRaises(HTTPError) as caught:
                            urlopen(base + route)
                        self.assertEqual(caught.exception.code, 404, route)
                        caught.exception.close()
                else:
                    with self.assertRaises(HTTPError) as caught:
                        urlopen(base + '/api/v1/snapshot')
                    body = json.loads(caught.exception.read())
                    caught.exception.close()
                    self.assertEqual(caught.exception.code, 503)
                    self.assertEqual(body['error'], 'ContractError')
                    self.assertNotIn(str(self.root), body['message'])
            finally:
                server.shutdown()
                server.server_close()
                thread.join()


    def test_page_contract_mode_offline(self):
        page = (TOOLS.parent / 'docs/matching-dashboard.html').read_text()
        script = page.split('<script>', 1)[1].split('</script>', 1)[0]
        # Regression: contract state must exist before the first showView() call reads it.
        self.assertLess(script.index('let contractMode='), script.index('showView(currentView);'))
        header = page.split('<header>', 1)[1].split('</header>', 1)[0]
        for term in ('CVS2', 'CAPCOM', 'SNK', 'queue', 'INCLUDE_ASM'):
            self.assertNotIn(term, header)  # CVS2 branding is set by the legacy renderer only
        self.assertNotIn('CVS2', page.split('<title>', 1)[1].split('</title>', 1)[0])
        helpers = script.split('const PANELS=', 1)[1].split('function enterContract', 1)[0]
        harness = """
const assert=require('assert'),KEY='k',esc=v=>String(v??'—'),timeHTML=t=>t;let cproject=null,cdoc,cerrors={},cgood={};
const PANELS=""" + helpers + """
const panel=(state,items)=>({state,items,reason:state==='available'?undefined:'why',provenance:{}});
cdoc={panels:{progress:panel('available',[]),workers:panel('unsupported',null),runs:panel('unavailable',null),events:panel('unknown',null)}};
cerrors={targets:'bad score',attempts:'bad id'};cgood={targets:panel('available',[{id:'x'}])};
assert.equal(cpanel('progress').note,null);
assert.match(cpanel('workers').note,/^Not provided by this project: why/);
assert.match(cpanel('runs').note,/^Supported, but currently unavailable/);
assert.match(cpanel('events').note,/^Not established/);
assert.equal(cpanel('evidence').note,'Not declared by this project.');
assert.match(cpanel('targets').note,/last good copy \\(stale\\)/);assert.equal(cpanel('targets').p.items[0].id,'x');
assert.match(cpanel('attempts').note,/No earlier copy/);assert.equal(cpanel('attempts').p,null);
assert.equal(qty({state:'available',value:0},'bytes'),'0 bytes');
assert.equal(qty({state:'unknown',value:null,reason:'r'},'bytes'),'unknown (r)');
const s=(kind,unit,direction,value)=>scoreText({kind,unit,direction,value:{state:'available',value}});
assert.equal(s('similarity','percent','higher',97.5),'Similarity: 97.5% · higher is better');
assert.equal(s('line_diff','lines','lower',0),'Line diff: 0 lines · lower is better');
assert.equal(s('custom','instructions','none',3),'Custom score: 3 instructions · no preferred direction');
assert.equal(srcClass('implemented'),'matched');assert.equal(flowClass('integrated'),'matched');assert.equal(flowClass('working'),'working');
assert.equal(flowClass('parked'),'near');assert.equal(srcClass('assembly'),'asm');
"""
        subprocess.run(['node', '-e', harness], check=True, capture_output=True, text=True)

    def test_scratch_project_with_only_generic_files(self):
        """R47 gate: a fresh project launches with three tools and the page; no CVS2 code or data."""
        import os, shutil, sys, time
        root = self.root / 'fresh project'
        (root / 'tools').mkdir(parents=True)
        (root / 'docs').mkdir()
        (root / 'data').mkdir()
        for name in ('match_dashboard.py', 'match_dashboard_contract.py', 'match_dashboard_json.py'):
            shutil.copy2(TOOLS / name, root / 'tools')
        shutil.copy2(TOOLS.parent / 'docs/matching-dashboard.html', root / 'docs')
        shutil.copy2(FIXTURE, root / 'data/export.json')
        tool = [sys.executable, str(root / 'tools/match_dashboard.py')]
        run = lambda *a: subprocess.run([*tool, *a], cwd=root, capture_output=True, text=True, timeout=10)
        self.assertEqual(json.loads(run('--snapshot', '--project-json', 'data/export.json').stdout)['errors'], {})
        missing = run('--snapshot')
        self.assertEqual(missing.returncode, 1)
        self.assertIn('pass --project-json FILE', missing.stderr)
        self.assertNotIn('Traceback', missing.stderr)
        server = subprocess.Popen([*tool, '--project-json', 'data/export.json', '--port', '0'], cwd=root,
                                  env=dict(os.environ, BROWSER='/usr/bin/true'), stdout=subprocess.PIPE,
                                  stderr=subprocess.PIPE, text=True)
        try:
            url, deadline = None, time.monotonic() + 30  # generous: the full suite runs servers in parallel
            while time.monotonic() < deadline and server.poll() is None:
                out = run('--project-json', 'data/export.json', '--status').stdout
                if 'http://' in out:
                    url = out.strip().rsplit(' ', 1)[-1]
                    break
                time.sleep(0.05)
            self.assertTrue(url, 'scratch dashboard did not start: ' + ('' if server.poll() is None else server.communicate()[1][-300:]))
            with urlopen(url + '/api/v1/snapshot') as response:
                self.assertEqual(json.load(response)['document']['project']['id'], 'lantern-shrine')
            with urlopen(url + '/') as response:
                self.assertIn(b'id="contractview"', response.read())
            for route in ('/api/status', '/data/export.json', '/tools/match_dashboard.py'):
                with self.assertRaises(HTTPError) as caught:
                    urlopen(url + route)
                self.assertEqual(caught.exception.code, 404)
                caught.exception.close()
            self.assertIn('stopped', run('--status').stdout)  # the CVS2-default identity is separate
            self.assertEqual(run('--project-json', 'data/export.json', '--stop').returncode, 0)
            server.wait(timeout=10)
        finally:
            if server.poll() is None:
                server.kill()
            server.communicate()

if __name__ == '__main__':
    unittest.main()
