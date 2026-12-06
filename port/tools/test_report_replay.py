#!/usr/bin/env python3
"""P208: report_replay.py against a stand-in executable (the real one: player_test.sh cases 14-15)."""
import contextlib
import io
import os
import pathlib
import sys
import tempfile
import unittest

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import report_replay as rr

REPORT = '''Capcom vs. SNK 2 native report
kind: trap
message: unreachable: executed
frame: 700
build: abc
settings:
  PORT_FORCE_FAIL=trap@700
  PORT_GPU=1
  PORT_SAVE_DIR=/gone
'''
# writes a report of the kind and frame in FAKE_KIND / FAKE_FRAME, and what it was given
FAKE = '''#!/bin/sh
env | grep '^PORT_' | sort > given.txt
ls "$PORT_SAVE_DIR" > saves.txt
[ -n "$FAKE_KIND" ] || exit 1
mkdir -p "$PORT_SAVE_DIR/reports/x-$FAKE_KIND"
printf 'kind: %s\\nmessage: m\\nframe: %s\\nbuild: abc\\nsettings:\\n' "$FAKE_KIND" "$FAKE_FRAME" > "$PORT_SAVE_DIR/reports/x-$FAKE_KIND/report.txt"
'''


class ReportReplay(unittest.TestCase):
    def setUp(self):
        t = tempfile.TemporaryDirectory()
        self.addCleanup(t.cleanup)
        self.t = pathlib.Path(t.name).resolve()
        self.rep = self.t / 'save/reports/r-trap'
        (self.rep / 'saves').mkdir(parents=True)
        (self.rep / 'report.txt').write_text(REPORT)
        (self.rep / 'pad.txt').write_text('596:8:2')
        (self.rep / 'saves/system.sav').write_bytes(b'x')
        (self.t / 'd.iso').write_bytes(b'')
        self.bin = self.t / 'game'
        self.bin.write_text(FAKE)
        self.bin.chmod(0o755)

    def run_tool(self, kind='', frame='', *more):
        os.environ.update(FAKE_KIND=kind, FAKE_FRAME=frame, PORT_STRAY='1')
        out = io.StringIO()
        try:
            with contextlib.redirect_stdout(out):
                rc = rr.main([str(self.rep), '--bin', str(self.bin), '--disc', str(self.t / 'd.iso'), '--out', str(self.t / 'o'), *more])
        finally:
            for k in ('FAKE_KIND', 'FAKE_FRAME', 'PORT_STRAY'):
                del os.environ[k]
        return rc, out.getvalue()

    def test_same(self):
        rc, text = self.run_tool('trap', '700', '--runs', '2')
        self.assertEqual((rc, text.count('SAME FAILURE')), (0, 2), text)
        given = (self.t / 'o/run1/given.txt').read_text().splitlines()
        self.assertIn('PORT_FORCE_FAIL=trap@700', given)
        self.assertIn('PORT_GPU=1', given)
        self.assertIn('PORT_BOOT_FRAMES=1300', given)
        self.assertNotIn('PORT_STRAY=1', given)
        self.assertEqual((self.t / 'o/run1/saves.txt').read_text(), 'system.sav\n')

    def test_differs(self):
        self.assertEqual(self.run_tool('trap', '701')[0], 1)
        self.assertEqual(self.run_tool('freeze', '700')[0], 1)
        rc, text = self.run_tool()
        self.assertEqual(rc, 1)
        self.assertIn('DID NOT FAIL', text)

    def test_unusable(self):
        (self.rep / 'saves/plugins.json').write_text('{"format":1,"enabled":["pro"]}')
        rc, text = self.run_tool('trap', '700')
        self.assertEqual(rc, 2)
        self.assertIn('pass --plugins', text)
        (self.t / 'save/plugins').mkdir()
        self.assertEqual(self.run_tool('trap', '700')[0], 0)
        self.assertIn(f'PORT_PLUGIN_DIR={self.t}/save/plugins', (self.t / 'o/run1/given.txt').read_text())
        (self.rep / 'pad.txt').unlink()
        self.assertEqual(self.run_tool('trap', '700')[0], 2)

    def test_out_never_holds_the_report(self):
        with self.assertRaises(SystemExit), contextlib.redirect_stderr(io.StringIO()):
            rr.main([str(self.rep), '--out', str(self.t / 'save')])
        self.assertTrue((self.rep / 'report.txt').exists())


if __name__ == '__main__':
    unittest.main()
