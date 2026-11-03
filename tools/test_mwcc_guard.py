"""Offline tests for mwcc_guard: draft pre-check, stuck-wibo guard, bounded process-group kill."""
import os
import subprocess
import sys
import tempfile
import time
import unittest
from pathlib import Path

import mwcc_guard as g

ROOT = Path(__file__).resolve().parent.parent


class Precheck(unittest.TestCase):
    def test_missing_type_include_and_data_symbol(self):
        self.assertEqual(g.unresolved_names("void f(PLW *wk) {\n}\n"), ['PLW'])
        self.assertEqual(g.unresolved_names('#include "common.h"\n#include "plw.h"\nvoid f(PLW *wk) {\n}\n'), [])
        self.assertEqual(g.unresolved_names("void f(void) {\n    x = D_0012ABCD;\n}\n"), ['D_0012ABCD'])
        self.assertEqual(g.unresolved_names("extern int D_0012ABCD;\nvoid f(void) {\n    x = D_0012ABCD;\n}\n"), [])

    def test_context_resolves_and_implicit_calls_are_fine(self):
        tu = (ROOT / 'src/pl19.c').read_text()
        self.assertEqual(g.unresolved_names("void f(PLW *wk) {\n    unknown_fn(wk);\n}\n", tu), [])

    def test_message_and_bypass(self):
        self.assertIn('PLW', g.precheck_message("void f(PLW *wk) {\n}\n"))
        os.environ['MWCC_PRECHECK'] = '0'
        try:
            self.assertIsNone(g.precheck_message("void f(PLW *wk) {\n}\n"))
        finally:
            del os.environ['MWCC_PRECHECK']

    def test_cmpfn_rejects_without_starting_compiler(self):
        with tempfile.TemporaryDirectory() as d:
            draft = Path(d) / 'f.c'
            draft.write_text("void f(PLW *wk) {\n}\n")
            asm = Path(d) / 'f.s'
            asm.write_text('')
            r = subprocess.run([sys.executable, str(ROOT / 'tools/cmpfn.py'), str(asm), str(draft), '-c'],
                               cwd=ROOT, capture_output=True, text=True, stdin=subprocess.DEVNULL, timeout=60)
            self.assertEqual(r.returncode, 1)
            self.assertIn('undeclared name(s): PLW', r.stdout)


class StuckGuard(unittest.TestCase):
    ps = "  101 Ss   launchd\n  202 U    wibo-macos\n  303 UE   /x/tools/bin/wibo-macos\n  404 S    wibo-macos\n  505 U    other\n"

    def test_names_only_state_u_wibo(self):
        self.assertEqual([p for p, _ in g.stuck_wibo(self.ps)], [202, 303])
        self.assertIn('202, 303', g.stuck_message(self.ps))
        self.assertIsNone(g.stuck_message("  1 S wibo-macos\n"))

    def test_refuse_exits_with_message(self):
        with self.assertRaises(SystemExit) as caught:
            g.refuse_if_stuck(self.ps)
        self.assertEqual(caught.exception.code, 2)


class Bounded(unittest.TestCase):
    def test_timeout_kills_whole_group_even_if_sigterm_ignored(self):
        with tempfile.TemporaryDirectory() as d:
            pidfile = Path(d) / 'child.pid'
            script = (f"trap '' TERM; sh -c 'trap \"\" TERM; echo $$ > {pidfile}; sleep 60' & sleep 60")
            started = time.time()
            rc, out, timed_out = g.run_bounded(script, 0.5, grace=0.5, shell=True)
            self.assertTrue(timed_out)
            self.assertLess(time.time() - started, 10)
            time.sleep(0.2)
            pid = int(pidfile.read_text())
            with self.assertRaises(ProcessLookupError):
                os.kill(pid, 0)

    def test_normal_run_returns_output(self):
        rc, out, timed_out = g.run_bounded("echo hi; exit 3", 5, shell=True)
        self.assertEqual((rc, out.strip(), timed_out), (3, 'hi', False))


if __name__ == '__main__':
    unittest.main()
