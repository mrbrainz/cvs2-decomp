"""Offline fixtures for hand-match records (R35); never touches the real STATUS.md."""
import io
import json
from pathlib import Path
import tempfile
import threading
import unittest
from contextlib import redirect_stdout
from http.server import ThreadingHTTPServer
from unittest.mock import patch
from urllib.error import HTTPError
from urllib.request import urlopen

import hand_matches as h
import match_dashboard

LEGACY = '''# Function status
Legend: matched | close | functional | unknown.

| Function | Addr | Status | Notes |
|---|---|---|---|
| a_fn | 0x100000 | matched | src/a.c; NOTES "Hit detection model" |
| b_fn | 0x100010 | matched (scratch) | tools/flagtests only |
| c_fn | 0x100020 | close | try/c_close.c (gitignored): regs swapped |

| d_fn | 0x100030 | functional | src/a.c |
| e_fn | 0x100040 | weird | no evidence |
| a_fn | 0x200000 | matched | src/missing.c; same name, other address |
| g_fn | 0x100060 | matched | src/a.c; still asm |
'''


class HandMatchTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        (self.root / 'docs').mkdir()
        (self.root / 'src').mkdir()
        (self.root / 'src/a.c').write_text('void a_fn(void) {}\nint d_fn(int x) { return x; }\n'
                                          'INCLUDE_ASM("asm/nonmatchings/a", g_fn);\n')
        (self.root / 'STATUS.md').write_text(LEGACY)
        real = [h.ROOT / h.SOURCE, h.ROOT / h.VIEW]
        before = [p.read_bytes() if p.exists() else None for p in real]
        # Guard: fixtures must never rewrite the repository's records or view.
        self.addCleanup(lambda: self.assertEqual([p.read_bytes() if p.exists() else None for p in real], before))
        patcher = patch.object(h, 'ROOT', self.root)
        patcher.start()
        self.addCleanup(patcher.stop)

    def cli(self, *args):
        out = io.StringIO()
        with redirect_stdout(out):
            h.main(list(args))
        return out.getvalue()

    def test_migration_accounts_for_every_row_and_is_idempotent(self):
        records = h.parse(LEGACY)
        self.assertEqual(len(records), 7)
        legacy_rows = [l for l in LEGACY.splitlines() if l.startswith('| ') and not l.startswith('| Function')]
        self.assertIn('migrated 7 rows', self.cli('migrate'))
        view = (self.root / 'STATUS.md').read_text()
        source = (self.root / h.SOURCE).read_bytes()
        for row in legacy_rows[:-3] + legacy_rows[-2:]:  # e_fn's unknown status text is normalised
            self.assertIn(row, view.splitlines())
        self.assertIn('| e_fn | 0x100040 | unknown | no evidence |', view)
        self.assertIn('nothing to do', self.cli('migrate'))
        self.assertEqual((self.root / h.SOURCE).read_bytes(), source)
        self.cli('render')
        self.assertEqual((self.root / 'STATUS.md').read_text(), view)
        strip = lambda rs: [{k: v for k, v in r.items() if k != 'provenance'} for r in rs]
        self.assertEqual(strip(h.parse(view)), strip(json.loads(source)['records']))
        data = json.loads(source)
        by = {r['id']: r for r in data['records']}
        self.assertEqual((by['b_fn@0x100010']['status'], by['b_fn@0x100010']['scope']), ('matched', 'scratch'))
        self.assertEqual(by['c_fn@0x100020']['scope'], 'scratch')
        self.assertEqual(by['a_fn@0x100000']['evidence'], ['NOTES "Hit detection model"', 'src/a.c'])
        self.assertTrue(all(r['date'] is None and r['commit'] is None and r['usage'] is None
                            and r['verification'] == 'legacy-unverified' for r in data['records']))
        self.assertEqual(by['c_fn@0x100020']['provenance'], dict(source='STATUS.md', line=8))

    def test_duplicates_and_malformed_rows(self):
        with self.assertRaisesRegex(ValueError, 'duplicate a_fn@0x100000'):
            h.parse(LEGACY + '| a_fn | 0x100000 | matched | again |\n')
        with self.assertRaisesRegex(ValueError, 'bad address'):
            h.parse('| x | nope | matched | n |\n')
        records = h.parse(LEGACY + '| other | 0x100000 | matched | shares a_fn address |\n')
        self.assertTrue(any('address shared' in p for p in h.validate(dict(schema=1, records=records))))

    def test_set_check_and_report(self):
        self.cli('migrate')
        self.assertIn('updated c_fn@0x100020', self.cli('set', 'c_fn', '--address', '0x100020', '--status', 'matched',
                                                     '--tu', 'src/a.c', '--note', 'src/a.c; now in src',
                                                     '--commit', 'abc1234', '--verification', 'full-elf-verified'))
        self.assertIn('added n_fn@0x100070', self.cli('set', 'n_fn', '--address', '0x100070', '--status', 'close'))
        self.assertIn('OK: 8', self.cli('check'))
        data = h.load(self.root)
        c = next(r for r in data['records'] if r['function'] == 'c_fn')
        self.assertEqual((c['scope'], c['commit'], c['date'], c['provenance']['source']),
                         ('integrated', 'abc1234', None, 'hand_matches.py set'))
        with self.assertRaises(SystemExit):
            self.cli('set', 'x', '--address', '0x1', '--status', 'matched', '--note', 'a | b')
        (self.root / 'STATUS.md').write_text('hand edit\n')
        with self.assertRaises(SystemExit), redirect_stdout(io.StringIO()) as out:
            h.main(['check'])
        self.assertIn('stale', out.getvalue())
        queue = self.root / 'try/matching'
        queue.mkdir(parents=True)
        (queue / 'queue.json').write_text(json.dumps(dict(tasks={'a/a_fn': dict(status='integrated')})))
        report = h.report(data, self.root)
        self.assertEqual(report['src_conflicts'], [dict(id='c_fn@0x100020', tu='src/a.c', src='missing'),
                                                   dict(id='a_fn@0x200000', tu='src/missing.c', src='missing'),
                                                   dict(id='g_fn@0x100060', tu='src/a.c', src='include_asm')])
        self.assertEqual([o['id'] for o in report['queue_overlap']], ['a_fn@0x100000', 'a_fn@0x200000'])
        self.assertEqual(report['scratch'], ['b_fn@0x100010'])

    def test_dashboard_exposes_sanitized_records_only(self):
        self.cli('migrate')
        snap = match_dashboard.snapshot(self.root)
        hand = snap['hand_matches']
        self.assertEqual(len(hand['records']), 7)
        self.assertEqual(set(hand['records'][0]), set(h.FIELDS) | {'src'})
        self.assertNotIn('void a_fn', json.dumps(snap))  # no source text served
        self.assertEqual(snap['tasks'], [])  # annotations never become queue tasks
        server = ThreadingHTTPServer(('127.0.0.1', 0), match_dashboard.handler(self.root))
        threading.Thread(target=server.serve_forever, daemon=True).start()
        try:
            for path in ('/docs/hand-matches.json', '/STATUS.md', '/src/a.c'):
                with self.assertRaises(HTTPError) as caught:
                    urlopen(f'http://127.0.0.1:{server.server_port}{path}')
                caught.exception.close()
        finally:
            server.shutdown()
            server.server_close()
        (self.root / h.SOURCE).unlink()
        self.assertIsNone(match_dashboard.snapshot(self.root)['hand_matches'])


if __name__ == '__main__':
    unittest.main()
