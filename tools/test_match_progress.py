"""Offline fixtures for project/session progress (R31); no build, git write or model call."""
import json
import os
from pathlib import Path
import struct
import tempfile
import threading
import unittest
from datetime import datetime, timedelta, timezone
from http.server import ThreadingHTTPServer
from unittest.mock import patch
from urllib.error import HTTPError
from urllib.request import urlopen

import match_dashboard
import match_progress as p

NOW = datetime(2026, 10, 28, 12, tzinfo=timezone.utc)


def tiny_elf(path, values):
    """ELF32 LE with one SHT_SYMTAB: STT_FUNC at each value plus one STT_OBJECT."""
    syms = b'\0' * 16 + b''.join(struct.pack('<IIIBBH', 0, v, 4, 0x12, 0, 1) for v in values)
    syms += struct.pack('<IIIBBH', 0, 0x100010, 4, 0x11, 0, 1)  # object, not counted
    shoff = 0x34 + len(syms)
    header = bytearray(0x34)
    header[:4] = b'\x7fELF'
    struct.pack_into('<I', header, 0x20, shoff)
    struct.pack_into('<HH', header, 0x2e, 40, 2)
    sections = b'\0' * 40 + struct.pack('<IIIIIIIIII', 0, 2, 0, 0, 0x34, len(syms), 0, 0, 4, 16)
    path.write_bytes(bytes(header) + syms + sections)


class ProgressTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        for d in ('src', 'build', 'config', 'try/matching'):
            (self.root / d).mkdir(parents=True)
        (self.root / 'config/library_tus.txt').write_text('# fixture\nscecd\n')
        (self.root / 'src/a.c').write_text('INCLUDE_ASM("asm/nonmatchings/a", f1);\nvoid f2(void) {}\n')
        (self.root / 'src/b.c').write_text('INCLUDE_ASM("asm/nonmatchings/b", g1);\nINCLUDE_ASM("asm/nonmatchings/b", g2);\n'
                                          '// INCLUDE_ASM in a comment is not counted\n')
        p._cache.clear()

    def test_inventory_elf_fallback_and_cache(self):
        self.assertEqual(p.inventory(self.root)['functions'], None)
        (self.root / 'config/cvs2.yaml').write_text('      - [0x80, c, a]  # 2 funcs\n      - [0x90, c, b]  # 3 funcs\n')
        inv = p.inventory(self.root)
        self.assertEqual((inv['functions'], inv['include_asm'], inv['matched']), (5, 3, 2))
        self.assertIn('cvs2.yaml', inv['source'])
        (self.root / 'config/cvs2.yaml').write_text('      - [0x80, c, a]  # 2 funcs\n      - [0x90, c, scecd]  # 3 funcs\n')
        (self.root / 'src/scecd.c').write_text('INCLUDE_ASM("asm/nonmatchings/scecd", s1);\n')
        inv = p.inventory(self.root)
        self.assertEqual(inv['game'], dict(tus=1, functions=2, include_asm=1, matched=1, percent=50.0))
        self.assertEqual((inv['library']['functions'], inv['library']['include_asm']), (3, 1))
        self.assertEqual(inv['uncounted_tus'], ['b'])  # b.c has no per-TU count: disclosed
        (self.root / 'src/scecd.c').unlink()
        (self.root / 'config/cvs2.yaml').write_text('      - [0x80, c, a]  # 2 funcs\n      - [0x90, c, b]  # 3 funcs\n')
        tiny_elf(self.root / p.ELF, [0x100000, 0x100100, 0x36B07C, 0x36B080, 0xFFFFF])
        with patch.object(p, 'elf_functions', wraps=p.elf_functions) as scan:
            inv = p.inventory(self.root)
            p.inventory(self.root)  # unchanged mtime: cached, no rescan
        self.assertEqual(scan.call_count, 1)
        self.assertEqual((inv['functions'], inv['matched'], inv['percent']), (3, 0, 0.0))
        self.assertIn('STT_FUNC', inv['source'])
        (self.root / 'src/a.c').write_text('void f1(void) {}\nvoid f2(void) {}\n')
        os.utime(self.root / 'src/a.c', ns=(1, 1))
        self.assertEqual(p.inventory(self.root)['include_asm'], 2)

    def test_function_map_states_cache_and_unavailable(self):
        (self.root / 'config/cvs2.yaml').write_text('  - [0x80, c, a]  # 2 funcs\n  - [0x180, c, scecd]  # 1 funcs\n')
        (self.root / 'src/scecd.c').write_text('INCLUDE_ASM("asm/nonmatchings/scecd", lib);\n')
        symbols = [dict(address=0x100000, name='f1'), dict(address=0x100080, name='f2'),
                   dict(address=0x100100, name='lib')]
        tasks = [dict(target='a/f1', status='available', history=[]),
                 dict(target='a/f2', status='integrated', history=[dict(event='integrated', time=NOW.isoformat())])]
        with patch.object(p, 'function_symbols', return_value=symbols) as scan:
            result = p.function_map(tasks, self.root, NOW)
            self.assertEqual([f['state'] for f in result['functions']], ['queued', 'matched-today', 'asm'])
            self.assertTrue(result['functions'][2]['library'])
            self.assertEqual(result['reconciliation']['game'], dict(mapped=2, expected=2, asm=1, expected_asm=1))
            tasks[0]['status'] = 'running'
            self.assertEqual(p.function_map(tasks, self.root, NOW)['functions'][0]['state'], 'active')
            self.assertEqual(scan.call_count, 1)
            (self.root / 'src/a.c').write_text('void f1(void) {}\nvoid f2(void) {}\n')
            self.assertEqual(p.function_map(tasks, self.root, NOW)['functions'][0]['state'], 'matched')
            self.assertEqual(scan.call_count, 2)
        p._cache.clear()
        missing = p.function_map([], self.root, NOW)
        self.assertEqual(missing['functions'], [])
        self.assertIn('unavailable', missing['error'])

    def test_session_ranges_runs_and_dedupe(self):
        t = lambda **kw: (NOW - timedelta(**kw)).isoformat()
        rows = [dict(kind='cpu', run_id='a' * 32, target='x/f', time=t(minutes=30), wall_s=4, cost_usd=0, tokens_in=0, tokens_out=0),
                dict(kind='call', run_id='a' * 32, target='x/f', time=t(minutes=20), wall_s=10, cost_usd=None, tokens_in=None, tokens_out=None),
                dict(kind='summary', run_id='a' * 32, target='x/f', time=t(minutes=19), diff_after='MATCH', cost_usd=.5),
                dict(kind='call', run_id='b' * 32, target='y/f', time=t(days=2), wall_s=6, cost_usd=.1, tokens_in=1, tokens_out=1),
                dict(target='z/f', tier='claude', outcome='model-fail', wall_s=None)]  # legacy, untimed
        tasks = [dict(target='x/f', history=[dict(event='integrated', time=t(minutes=10)),
                                             dict(event='integrated', time=t(minutes=5))]),
                 dict(target='y/f', history=[dict(event='hand-integrated', time=t(days=3))])]
        series = [dict(time=t(minutes=1), commit='c3', include_asm=97), dict(time=t(hours=2), commit='c2', include_asm=99),
                  dict(time=t(days=9), commit='c1', include_asm=110)]
        everything = p.session(rows, tasks, series, now=NOW)
        self.assertEqual((everything['attempts'], everything['targets'], everything['untimed']), (4, 3, 1))
        self.assertEqual((everything['queue_committed'], everything['include_asm_delta']), (2, 13))
        self.assertEqual((everything['known_cost'], everything['cost_usd'], everything['unknown_wall']), (2, .1, 1))
        hour = p.session(rows, tasks, series, '1h', now=NOW)
        self.assertEqual((hour['attempts'], hour['queue_committed'], hour['include_asm_delta'], hour['commits']), (2, 1, 2, 1))
        self.assertEqual((hour['wall_s'], hour['median_wall_s'], hour['known_tokens']), (14, 7.0, 1))
        week = p.session(rows, tasks, series, '7d', now=NOW)
        self.assertEqual((week['attempts'], week['queue_committed'], week['include_asm_delta']), (3, 2, 13))
        by_run = [p.session(rows, tasks, series, run=r, now=NOW)['attempts'] for r in p.runs(rows)]
        self.assertEqual(sum(by_run), everything['attempts'])  # run filters partition the totals
        self.assertEqual(p.runs(rows), ['a' * 32, 'b' * 32, 'legacy'])
        self.assertIsNone(p.session(rows, tasks, [], '24h', now=NOW)['include_asm_delta'])

    def test_committed_patch_counts_game_separately_and_caches(self):
        from types import SimpleNamespace
        output = ('CHANGE:abc\t2026-10-28T11:00:00+00:00\n'
                  'diff --git a/src/a.c b/src/a.c\n-INCLUDE_ASM("a", f);\n'
                  'diff --git a/src/scecd.c b/src/scecd.c\n-INCLUDE_ASM("s", g);\n'
                  'CHANGE:def\t2026-10-28T10:00:00+00:00\n'
                  'diff --git a/src/b.c b/src/b.c\n+INCLUDE_ASM("b", h);\n')
        with patch.object(p.subprocess, 'run', return_value=SimpleNamespace(returncode=0, stdout=output)) as run:
            changes = p.match_changes(self.root, now=NOW)
            self.assertEqual([(r['game_delta'], r['total_delta']) for r in changes], [(1, 2), (-1, -1)])
            p.match_changes(self.root, now=NOW)
            self.assertEqual(run.call_count, 1)
        p._cache.clear()
        with patch.object(p.subprocess, 'run', return_value=SimpleNamespace(returncode=1)):
            self.assertIsNone(p.match_changes(self.root, now=NOW))

    def test_headline_hours_boundaries_unknown_spend_and_regression(self):
        changes = [dict(time=(NOW-timedelta(hours=h)).isoformat(), game_delta=n)
                   for h,n in [(0,1),(1,2),(12,4),(24,3),(25,99),(2,-1),(-1,20)]]
        rows = [dict(kind='call', time=NOW.isoformat(), cost_usd=None),
                dict(kind='cpu', time=NOW.isoformat(), cost_usd=0),
                dict(kind='summary', time=NOW.isoformat(), cost_usd=99),
                dict(kind='call', time=(NOW-timedelta(days=1)).isoformat(), cost_usd=8),
                dict(kind='call', time=None, cost_usd=4)]
        result = p.headlines(rows, [dict(status='running', owner='worker')], changes, now=NOW)
        self.assertEqual(result['pace'], 10)
        self.assertEqual(sum(h['matches'] for h in result['hours']), 10)
        self.assertEqual(result['hours'][0]['matches'], 3)
        self.assertEqual(result['hours'][-1]['matches'], 3)
        self.assertEqual(result['game_today'], 6)
        self.assertEqual((result['cost_usd'], result['known_cost'], result['unknown_cost']), (0,1,1))
        self.assertEqual((result['active'], result['owners']), (1,['worker']))
        missing = p.headlines([], [], None, now=NOW)
        self.assertIsNone(missing['cost_usd'])
        self.assertIsNone(missing['pace'])
        self.assertIsNone(missing['game_today'])
        self.assertEqual(p.headlines([], [], [], now=NOW)['pace'], 0)
        summer = p.headlines([], [], [], now=datetime(2026,7,1,12,tzinfo=timezone.utc))
        self.assertTrue(summer['today'].endswith('+01:00'))

    def test_dashboard_query_validation(self):
        (self.root / 'try/matching/attempts.jsonl').write_text(json.dumps(dict(kind='call', run_id='c' * 32)) + '\n')
        server = ThreadingHTTPServer(('127.0.0.1', 0), match_dashboard.handler(self.root))
        threading.Thread(target=server.serve_forever, daemon=True).start()
        base = f'http://127.0.0.1:{server.server_port}/api/status'
        try:
            with urlopen(base + '?range=24h&run=' + 'c' * 32) as response:
                data = json.load(response)
            self.assertEqual((data['progress']['session']['range'], data['progress']['session']['run']), ('24h', 'c' * 32))
            self.assertEqual(data['progress']['project']['include_asm'], 3)
            for query in ('?range=forever', '?run=../../etc', '?run=' + 'C' * 32):
                with self.assertRaises(HTTPError) as caught:
                    urlopen(base + query)
                self.assertEqual(caught.exception.code, 400)
                caught.exception.close()
        finally:
            server.shutdown()
            server.server_close()


if __name__ == '__main__':
    unittest.main()
