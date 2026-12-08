#!/usr/bin/env python3
"""Golden payloads from the Python dashboard for the Rust parity tests (R148).

  golden.py fixture DIR   build a small synthetic checkout in DIR (matching.db, src, config, ELF,
                          hand matches, git history) and print every read-route payload as JSON
  golden.py live ROOT     print the same routes for a real checkout
  golden.py live-routes ROOT          list the live routes and the frozen instant: {"now", "routes": [...]}
  golden.py live-route ROOT NOW ROUTE  one live route at instant NOW (the parity test interleaves Python and
                          Rust per route, so a checkout other sessions keep changing holds still per comparison)
  golden.py contract      print validator cases (valid and mutated documents) as JSON

The clock is frozen (modules' datetime/time are patched) and printed as "now" so the Rust side
can use the identical instant. Output: {"now": iso, "routes": {request target: payload|{"__status": n}}}.
"""
import json
import os
import struct
import subprocess
import sys
import time as real_time
from datetime import datetime, timezone
from pathlib import Path
from urllib.parse import parse_qs, urlsplit

TOOLS = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(TOOLS))
os.environ.setdefault('PYTHONDONTWRITEBYTECODE', '1')

FIXTURE_NOW = datetime(2026, 11, 4, 12, 0, 0, tzinfo=timezone.utc)


def freeze(now):
    import match_dashboard_cvs2 as cvs2
    import match_dashboard_cvs2_contract as cc
    import match_progress
    import match_runs

    class Frozen(datetime):
        @classmethod
        def now(cls, tz=None):
            return now.astimezone(tz) if tz else now.replace(tzinfo=None)

    class Clock:
        def __getattr__(self, name):
            return getattr(real_time, name)

        @staticmethod
        def time():
            return now.timestamp()

    for module in (match_progress, match_runs, cvs2, cc):
        module.datetime = Frozen
    cvs2.time = Clock()
    return cvs2


def build_fixture(root):
    import match_db
    import match_ladder
    queue = root / 'try/matching'
    queue.mkdir(parents=True)
    hist = lambda *e: [dict(zip(('event', 'time', 'owner', 'commit'), x)) for x in e]
    tasks = {
        'alpha/alpha_done': dict(status='integrated', result='MATCH', commit='abc1234', history=hist(
            ('claimed', '2026-11-04T09:00:00+00:00', 'w1', None), ('submitted', '2026-11-04T09:30:00+00:00', 'w1', None),
            ('integrated', '2026-11-04T10:00:00+00:00', None, 'abc1234'))),
        'alpha/alpha_near': dict(status='submitted', result='MATCH', history=[]),  # R153: a queue MATCH the Integrate button counts
        'alpha/alpha_live': dict(status='running', owner='w2', heartbeat='2026-11-04T11:59:30+00:00', result='diff=9',
                                 phase=dict(stage='model', tier='t4', model='m1', attempt=1, total=3),
                                 history=hist(('claimed', '2026-11-04T11:30:00+00:00', 'w2', None))),
        'beta/beta_fn': dict(status='blocked', result='diff=12', history=hist(
            ('claimed', '2026-11-03T10:00:00+00:00', 'w3', None), ('blocked', '2026-11-03T10:30:00+00:00', 'w3', None))),
        'fl_lib/fl_one': dict(status='available', history=[]),
        # R233: a swarm run (row swarm-r9) with a current, a queued (stale heartbeat) and a done target in lane w1, a
        # blocked target in lane w2, and a live swarm owner without a run row (swarm-live-w3)
        'alpha/sw_cur': dict(status='running', owner='swarm-r9-w1', heartbeat='2026-11-04T11:59:00+00:00', result='diff=7',
                             history=hist(('claimed', '2026-11-04T11:00:00+00:00', 'swarm-r9-w1', None))),
        'alpha/sw_queued': dict(status='claimed', owner='swarm-r9-w1', heartbeat='2026-11-04T11:00:00+00:00',
                                history=hist(('claimed', '2026-11-04T11:00:00+00:00', 'swarm-r9-w1', None))),
        'alpha/sw_done': dict(status='submitted', owner='swarm-r9-w1', result='MATCH', history=hist(
            ('claimed', '2026-11-04T11:00:00+00:00', 'swarm-r9-w1', None), ('submitted', '2026-11-04T11:30:00+00:00', 'swarm-r9-w1', None))),
        'beta/sw_blk': dict(status='blocked', result='diff=40', history=hist(('claimed', '2026-11-04T11:00:00+00:00', 'swarm-r9-w2', None))),
        'beta/sw_live2': dict(status='claimed', owner='swarm-live-w3', heartbeat='2026-11-04T11:58:00+00:00',
                              history=hist(('claimed', '2026-11-04T11:50:00+00:00', 'swarm-live-w3', None))),
    }
    (queue / 'queue.json').write_text(json.dumps(dict(version=1, tasks=tasks)))
    rid, rid2 = 'a' * 32, 'b' * 32
    rows = [
        dict(time='2026-11-04T09:10:00+00:00', target='alpha/alpha_done', tier='t4', model='m1', diff_after=0, kind='call',
             cost_usd=0.25, wall_s=12.5, tokens_in=100, tokens_out=50, run_id=rid, owner='w1', session='s1'),
        dict(time='2026-11-04T09:11:00+00:00', target='alpha/alpha_done', tier='t4', diff_after=0, kind='summary', run_id=rid, owner='w1'),
        dict(time='2026-11-04T09:12:00+00:00', target='alpha/alpha_near', tier='tier0', diff_after='diff=3', outcome='fail',
             kind='cpu', cost_usd=0, run_id=rid, owner='w1'),
        dict(time='2026-11-04T11:40:00+00:00', target='alpha/alpha_live', tier='t4', model='m2', diff_after='diff=9', kind='call',
             cost_usd=None, wall_s=30, run_id=rid2, owner='w2'),
        dict(time='2026-11-03T10:20:00+00:00', target='beta/beta_fn', tier='t4', model='m1', diff_after='diff=12', kind='call',
             cost_usd=0.1, run_id='c' * 32, owner='w3'),
        dict(time='2026-11-03T10:25:00+00:00', target='beta/beta_fn', tier='parking', kind='park', limitations='parked: needs /Users/me/x.c; later',
             run_id='c' * 32, owner='w3'),
        dict(time='2026-11-02T10:00:00+00:00', target='alpha/alpha_near', tier='twin-repair', outcome='model-fail', diff_after=5),
        dict(target='alpha/alpha_near', tier='x', outcome='odd'),
        dict(time='2026-11-04T11:10:00+00:00', target='alpha/sw_cur', kind='summary', outcome='submitted', diff_after='diff=12',
             run_id='d' * 32, owner='swarm-r9-w1'),
        dict(time='2026-11-04T11:20:00+00:00', target='alpha/sw_cur', kind='summary', outcome='blocked', diff_after='diff=7',
             run_id='e' * 32, owner='swarm-r9-w1'),
        dict(time='2026-11-04T11:25:00+00:00', target='alpha/sw_done', kind='summary', outcome='blocked', diff_after='compile',
             run_id='f' * 32, owner='swarm-r9-w1'),
        dict(time='2026-11-04T11:26:00+00:00', target='alpha/sw_done', kind='tucmp', diff_after='diff=3', run_id='1' * 32, owner='swarm-r9-w1'),
        dict(time='2026-11-04T11:28:00+00:00', target='alpha/sw_done', kind='tucmp', diff_after=0, run_id='2' * 32, owner='swarm-r9-w1'),
    ]
    (queue / 'attempts.jsonl').write_text(''.join(json.dumps(r) + '\n' for r in rows))
    match_db.migrate(db=queue / 'matching.db', root=root, reconcile=False)
    ladder = {
        'alpha/alpha_near': dict(target='alpha/alpha_near', best='/tmp/d0.c', best_score=0, gate=None, current=None, done=False, sent=[],
                                 tiers=dict(t0=dict(score=5, improved=False), t1=dict(skipped='no twin'), t2=dict(score=3, improved=True),
                                            t4=dict(score=3, calls=2, usage=dict(cost_usd=0.5)))),
        'alpha/alpha_live': dict(target='alpha/alpha_live', best='/tmp/d1.c', best_score=0, gate=None, current=None, done=False, sent=[],
                                 tiers=dict(t0=dict(score=0, improved=True))),
        'beta/beta_fn': dict(target='beta/beta_fn', best=None, best_score=0, gate='ready 1', current=None, done=False, sent=[],
                             tiers=dict(t0=dict(score=0, improved=True), t3=dict(blocked='max-codex-calls'))),
    }
    match_db.ladder_save(queue, ladder)
    match_db.runs_upsert(queue, 'pipeline-ladder-1', purpose='pipeline-ladder', status='done',
                         settings=dict(targets=['alpha/alpha_near', 'alpha/alpha_live', 'beta/beta_fn'], max_diff=8), finished_at='2026-11-04T10:30:00+00:00')
    match_db.runs_upsert(queue, 'permute-1', purpose='permuter-batch', status='completed',
                         summary=dict(results=['alpha_near none', 'beta_fn MATCH'], updated='2026-11-04T08:00:00+00:00', settings=dict(total=2, time=60)),
                         settings=dict(total=2, time=60))
    match_db.runs_upsert(queue, 'swarm-r9', purpose='swarm', owner='orch', status='running', started_at='2026-11-04T10:55:00+00:00',
                         settings=dict(run='r9', tag='r9', band='diff 1-20', model='sonnet', workers=2,
                                       groups={'1': ['alpha/sw_cur', 'alpha/sw_queued', 'alpha/sw_done'], '2': ['beta/sw_blk']}),
                         summary=dict(results={'beta/sw_blk': dict(result='blocked', diff=None, attempts=3, best=None, prep=[])}))
    # source, config, ELF
    (root / 'src').mkdir()
    (root / 'src/alpha.c').write_text('int alpha_done(void) { return 1; }\nINCLUDE_ASM("asm/nonmatchings/alpha", alpha_near);\n'
                                      'INCLUDE_ASM("asm/nonmatchings/alpha", alpha_live);\n')
    # beta is a mixed TU (D37): sceBetaLib is library by the fn line, so game code stays 1/1 in beta
    (root / 'src/beta.c').write_text('int beta_fn(void) { return 2; }\nINCLUDE_ASM("asm/nonmatchings/beta", sceBetaLib);\n')
    (root / 'src/fl_lib.c').write_text('INCLUDE_ASM("asm/nonmatchings/fl_lib", fl_one);\n')
    (root / 'src/crt0.c').write_text('INCLUDE_ASM("asm/nonmatchings/crt0", _start);\n')
    (root / 'config').mkdir()
    (root / 'config/cvs2.yaml').write_text(
        'segments:\n  - [0x100, c, alpha]  # 3 funcs\n  - [0x200, c, beta]  # 2 funcs\n  - [0x300, c, fl_lib]  # 1 funcs\n  - [0x400, bin, tail]\n')
    (root / 'config/library_tus.txt').write_text('# fixture library TUs\nfl_lib\ncrt0\nfn _?sce[A-Z_]\n')
    (root / 'config/symbol_addrs.txt').write_text('alpha_done = 0x100080;\nbeta_fn = 0x100999;\n')
    funcs = [(0x100080, 'alpha_done'), (0x100090, 'alpha_near'), (0x1000A0, 'alpha_live'), (0x100180, 'beta_fn'), (0x100190, 'sceBetaLib'), (0x100280, 'fl_one'),
             (0x2FFFFF + 0x100000, 'out_of_range')]
    elf = write_elf(root / 'build/SLUS_202.46.elf', funcs)
    # hand matches
    (root / 'docs').mkdir()
    rec = lambda fn, addr, status, scope, tu, note: dict(id=f'{fn}@{addr}', function=fn, address=addr, status=status, scope=scope, tu=tu,
                                                         note=note, evidence=[tu] if tu else [], date=None, commit=None, usage=None,
                                                         verification='legacy-unverified', provenance=dict(source='STATUS.md', line=1))
    (root / 'docs/hand-matches.json').write_text(json.dumps(dict(schema=1, records=[
        rec('alpha_done', '0x100080', 'matched', 'integrated', 'src/alpha.c', 'src/alpha.c'),
        rec('beta_fn', '0x100180', 'matched', 'integrated', 'src/beta.c', 'src/beta.c'),
        rec('alpha_near', '0x100090', 'close', 'scratch', 'src/alpha.c', 'try/x'),
    ])))
    (root / 'CONTEXT.md').write_text('| Backlog | Board | x | Owner | free |\n| Match | Matching / automatch | src/*.c | – | free |\n')
    for f in ('matching-roadmap', 'tech-debt', 'port-backlog', 'research-backlog'):
        (root / 'docs' / f'{f}.js').write_text(f'(window.BACKLOGS ||= {{}})["{f}"] = {{}};\n')
    (root / 'docs/backlogs.html').write_text('<html></html>')
    (root / 'docs/matching-dashboard.html').write_text('<html>page</html>')
    git(root, 'init', '-q', '-b', 'main')
    git(root, 'config', 'user.email', 't@t')
    git(root, 'config', 'user.name', 't')
    final_alpha = (root / 'src/alpha.c').read_text()
    final_beta = (root / 'src/beta.c').read_text()
    start_alpha = 'INCLUDE_ASM("asm/nonmatchings/alpha", alpha_done);\n' + final_alpha.split('\n', 1)[1]
    start_beta = 'INCLUDE_ASM("asm/nonmatchings/beta", beta_fn);\n'
    steps = [('2026-11-02T10:00:00+00:00', 'Match: first (2,000 game INCLUDE_ASM)', start_alpha, start_beta),
             ('2026-11-04T08:00:00+00:00', 'Match: second, +1 matched (2,000 -> 1,999 game INCLUDE_ASM)', start_alpha, final_beta),
             ('2026-11-04T10:00:00+00:00', 'Match: third, (1,998 game INCLUDE_ASM)', final_alpha, final_beta)]
    for i, (when, subject, alpha, beta) in enumerate(steps):
        (root / 'src/alpha.c').write_text(alpha)
        (root / 'src/beta.c').write_text(beta)
        git(root, 'add', '-A')
        git(root, 'commit', '-q', '-m', subject, env=dict(GIT_AUTHOR_DATE=when, GIT_COMMITTER_DATE=when))
    # R152: a rejected draft (needs_fix) keyed to the final source, and a stale rejection (pending again)
    import match_ladder_integrate as integration
    ladder['alpha/alpha_near']['integration_failed'] = dict(
        reason='Not a match in its source file (3 diff lines); see /Users/me/try/x.log', time='2026-11-04T10:00:00+00:00',
        key=integration.fingerprint(root, 'alpha/alpha_near', '/tmp/d0.c'))
    match_db.ladder_save(queue, ladder)
    return elf


def git(root, *args, env=None):
    subprocess.run(['git', '-C', str(root), *args], check=True, capture_output=True, env={**os.environ, **(env or {})})


def write_elf(path, funcs):
    path.parent.mkdir(parents=True)
    names = b'\0'
    sym = b'\0' * 16
    for addr, name in funcs:
        sym += struct.pack('<IIIBBH', len(names), addr, 4, 0x12, 0, 1)
        names += name.encode() + b'\0'
    sym += struct.pack('<IIIBBH', len(names), 0x100100, 4, 0x11, 0, 1)  # an object symbol: ignored
    names += b'data_obj\0'
    off_sym, off_str = 64, 64 + len(sym)
    shoff = off_str + len(names)
    shoff += -shoff % 4
    hdr = bytearray(52)
    hdr[:7] = b'\x7fELF\x01\x01\x01'
    struct.pack_into('<I', hdr, 0x20, shoff)
    struct.pack_into('<HHH', hdr, 0x2e, 40, 3, 0)
    body = bytes(hdr) + b'\0' * (64 - 52) + sym + names
    body += b'\0' * (shoff - len(body))
    sh = lambda *f: struct.pack('<10I', *f)
    body += sh(*[0] * 10) + sh(0, 2, 0, 0, off_sym, len(sym), 2, 0, 4, 16) + sh(0, 3, 0, 0, off_str, len(names), 0, 0, 1, 0)
    path.write_bytes(body)


# ---- route evaluation -------------------------------------------------------------------------


def evaluate(adapter, targets):
    out = {}
    for target in targets:
        parts = urlsplit(target)
        query, path = parse_qs(parts.query), parts.path
        status, payload = 200, None
        if path == '/api/status':
            args = adapter.status_query(query)
            status, payload = (400, None) if args is None else (200, adapter.snapshot(**args))
        elif path == '/api/target':
            payload = adapter.target_detail(query.get('name', [''])[0])
            status = 200 if payload is not None else 404
        elif path == '/api/v1/snapshot':
            payload = adapter.contract_snapshot()
        elif path == '/api/v1/targets':
            payload = adapter.contract_detail(query.get('id', [''])[0])
            status = 200 if payload is not None else 404
        elif path == '/api/pipeline/targets':
            payload = adapter.pipeline_targets(query)
            status = 200 if payload is not None else 400
        elif path == '/api/pipeline/status':
            payload = adapter.pipeline_status()
        elif path == '/api/backlog':
            payload = adapter.backlog_hashes()
        else:
            raise SystemExit('unknown route ' + target)
        out[target] = json.loads(json.dumps(payload, allow_nan=False)) if status == 200 else {'__status': status}
    return out


def routes_for(adapter):
    tasks = sorted(t['target'] for t in adapter.snapshot()['tasks'])
    detail_targets = tasks[:6] + ['nosuch/target', '../x']
    routes = ['/api/status', '/api/status?range=24h', '/api/status?range=7d&run=legacy', '/api/status?range=forever',
              '/api/v1/snapshot', '/api/pipeline/status', '/api/backlog',
              '/api/pipeline/targets', '/api/pipeline/targets?status=all&sort=near', '/api/pipeline/targets?q=a&sort=name',
              '/api/pipeline/targets?stage=t0&status=all', '/api/pipeline/targets?stage=t4&status=all', '/api/pipeline/targets?status=bogus',
              '/api/pipeline/targets?status=candidate', '/api/pipeline/targets?max_diff=3&status=all', '/api/pipeline/targets?max_diff=-1',
              *('/api/pipeline/targets?status=all&blocker=' + b for b in ('compile', 'diff', 'parked', 'unchanged', 'rejected', 'bogus')), '/api/pipeline/targets?tu=alpha&status=all']
    for t in detail_targets:
        routes += [f'/api/target?name={t}', f'/api/v1/targets?id=cvs2:{t}']
    return routes


def run(root, now):
    cvs2 = freeze(now)
    adapter = cvs2.Cvs2Adapter(root)
    return dict(now=now.isoformat(), routes=evaluate(adapter, routes_for(adapter)))


def contract_cases():
    import copy
    from match_dashboard_contract import ContractError, loads, validate
    from match_dashboard_json import JsonAdapter
    base = json.loads((TOOLS.parent / 'docs/matching-dashboard.second-project.json').read_text())
    snap = base['snapshot']
    cases = [('valid', snap)] + [(f'detail:{k}', v) for k, v in base.get('details', {}).items()]

    def mutated(name, path, value, delete=False):
        d = copy.deepcopy(snap)
        cur = d
        for p in path[:-1]:
            cur = cur[p]
        if delete:
            del cur[path[-1]]
        else:
            cur[path[-1]] = value
        cases.append((name, d))

    panels = snap['panels']
    for name, panel in panels.items():
        mutated(f'panel-state:{name}', ['panels', name, 'state'], 'bogus')
        mutated(f'panel-items:{name}', ['panels', name, 'items'], 'x')
        mutated(f'panel-extra:{name}', ['panels', name, 'extra'], 1)
        mutated(f'cap-mismatch:{name}', ['capabilities', name], 'unknown' if snap['capabilities'].get(name) != 'unknown' else 'available')
    mutated('version', ['contract_version'], '2.0')
    mutated('bad-tz', ['project', 'timezone'], 'Mars/Phobos')
    mutated('bad-stamp', ['generated_at'], '2026-13-45')
    mutated('naive-stamp', ['generated_at'], '2026-11-04T12:00:00')
    mutated('kind', ['kind'], 'target_detail')
    mutated('cap-unknown', ['capabilities', 'nonsense'], 'available')
    mutated('missing-panels', ['panels'], None, delete=True)
    mutated('project-link', ['project', 'links'], [{'label': 'x', 'url': 'ftp://h/'}])
    mutated('project-link-creds', ['project', 'links'], [{'label': 'x', 'url': 'https://u:p@h/'}])
    out = []
    for name, doc in cases:
        try:
            expected = {'ok': validate(doc)}
        except ContractError as e:
            expected = {'error': str(e)}
        out.append(dict(name=name, document=doc, expected=expected))
    # strict JSON cases
    strict = []
    for text in ['{"a":1,"a":2}', '{"a":NaN}', '[Infinity]', '{"a":1}', '', '{"a":', '[1,2] x']:
        try:
            from match_dashboard_json import strict as s
            strict.append(dict(text=text, ok=s(text)))
        except ContractError as e:
            strict.append(dict(text=text, error=str(e).split(':')[0]))
    export = JsonAdapter(TOOLS.parent / 'docs/matching-dashboard.second-project.json')
    adapter = dict(snapshot=export.contract_snapshot(),
                   details={k: export.contract_detail(k) for k in base.get('details', {})}, missing=export.contract_detail('missing:x'))
    return dict(cases=out, strict=strict, adapter=adapter)


if __name__ == '__main__':
    mode = sys.argv[1]
    if mode == 'fixture':
        root = Path(sys.argv[2])
        build_fixture(root)
        print(json.dumps(run(root, FIXTURE_NOW)))
    elif mode == 'live':
        print(json.dumps(run(Path(sys.argv[2]).resolve(), datetime.now(timezone.utc))))
    elif mode == 'live-routes':
        now = datetime.now(timezone.utc)
        adapter = freeze(now).Cvs2Adapter(Path(sys.argv[2]).resolve())
        print(json.dumps(dict(now=now.isoformat(), routes=routes_for(adapter))))
    elif mode == 'live-route':
        now = datetime.fromisoformat(sys.argv[3])
        adapter = freeze(now).Cvs2Adapter(Path(sys.argv[2]).resolve())
        print(json.dumps(dict(now=now.isoformat(), routes=evaluate(adapter, [sys.argv[4]]))))
    elif mode == 'contract':
        print(json.dumps(contract_cases()))
    else:
        raise SystemExit(__doc__)
