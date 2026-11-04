"""R150: cross-platform lock, path and process-group helpers. Windows branches run against fakes (UNVERIFIED on a real host)."""
import ast
import os
import signal
import subprocess
import sys
import tempfile
import time
import types
import unittest
from pathlib import Path
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parent))
import xplat

TOOLS = Path(__file__).resolve().parent
CLI = ['matching', 'match_db', 'match_daemon', 'match_ladder', 'match_ladder_integrate', 'scratch_runs', 'match_worker',
       'automatch', 'permute', 'match_supervisor', 'mwcc_guard', 'match_results', 'scratch_gc', 'scratch_context_cache']


class Source(unittest.TestCase):
    def test_no_cli_module_uses_posix_only_apis_directly(self):
        for name in CLI:
            tree = ast.parse((TOOLS / (name + '.py')).read_text())
            for node in ast.walk(tree):
                if isinstance(node, (ast.Import, ast.ImportFrom)):
                    mods = [a.name for a in node.names] if isinstance(node, ast.Import) else [node.module]
                    self.assertNotIn('fcntl', mods, name)
                if isinstance(node, ast.Attribute) and isinstance(node.value, ast.Name) and node.value.id == 'os':
                    self.assertNotIn(node.attr, ('killpg', 'getpgid', 'setsid', 'fork', 'getuid'), name)
                if isinstance(node, ast.keyword):
                    self.assertNotEqual(node.arg, 'start_new_session', name)
                if isinstance(node, ast.Attribute) and node.attr == 'SIGKILL' and isinstance(node.value, ast.Name) and node.value.id == 'signal':
                    self.fail(name + ' uses signal.SIGKILL (absent on Windows); use xplat.SIGKILL')


@unittest.skipIf(xplat.IS_WINDOWS, 'POSIX branch')
class PosixLocks(unittest.TestCase):
    def test_exclusive_busy_and_shared(self):
        with tempfile.TemporaryDirectory() as d:
            p = Path(d) / 'x.lock'
            with p.open('a+') as a, p.open('a+') as b, p.open('a+') as c:
                xplat.lock(a, block=False)
                with self.assertRaises(BlockingIOError):
                    xplat.lock(b, block=False)
                with self.assertRaises(BlockingIOError):
                    xplat.lock(c, shared=True, block=False)
            with p.open('a+') as a, p.open('a+') as b:  # released on close; shared locks coexist
                xplat.lock(a, shared=True, block=False)
                xplat.lock(b, shared=True, block=False)

    def test_blocking_lock_waits_for_holder(self):
        with tempfile.TemporaryDirectory() as d:
            p = Path(d) / 'x.lock'
            holder = subprocess.Popen([sys.executable, '-c', 'import sys,time;sys.path.insert(0,%r);import xplat;f=open(%r,"a+");xplat.lock(f);print("held",flush=True);time.sleep(0.6)' % (str(TOOLS), str(p))], stdout=subprocess.PIPE, text=True)
            self.assertEqual(holder.stdout.readline().strip(), 'held')
            t = time.monotonic()
            with p.open('a+') as f:
                xplat.lock(f)
            self.assertGreater(time.monotonic() - t, 0.2)
            holder.wait(); holder.stdout.close()


class WindowsLocks(unittest.TestCase):
    def fake(self, fail):
        calls = []

        def locking(fd, mode, n):
            calls.append((mode, n))
            if fail():
                raise PermissionError(13, 'locked')
        return types.SimpleNamespace(LK_NBLCK=2, locking=locking), calls

    def test_nonblocking_busy_becomes_blockingioerror(self):
        fake, calls = self.fake(lambda: True)
        with tempfile.TemporaryFile('a+') as f, mock.patch.object(xplat, 'msvcrt', fake):
            with self.assertRaises(BlockingIOError):
                xplat.lock(f, block=False, _windows=True)
        self.assertEqual(calls, [(2, 1)])

    def test_blocking_retries_until_free_and_shared_is_exclusive(self):
        state = iter([True, True, False])
        fake, calls = self.fake(lambda: next(state))
        with tempfile.TemporaryFile('a+') as f, mock.patch.object(xplat, 'msvcrt', fake), mock.patch.object(xplat.time, 'sleep'):
            xplat.lock(f, shared=True, _windows=True)
        self.assertEqual(len(calls), 3)


class Paths(unittest.TestCase):
    def test_posix_text(self):
        self.assertEqual(xplat.posix(Path('try') / 'runs' / 'a' / 'run.json'), 'try/runs/a/run.json')
        self.assertEqual(xplat.posix('try\\runs\\a'), 'try\\runs\\a' if os.name != 'nt' else 'try/runs/a')


class Processes(unittest.TestCase):
    def test_group_kwargs(self):
        with mock.patch.object(xplat, 'IS_WINDOWS', False):
            self.assertEqual(xplat.group_kwargs(), {'start_new_session': True})
        with mock.patch.object(xplat, 'IS_WINDOWS', True):
            self.assertEqual(xplat.group_kwargs(), {'creationflags': xplat.NEW_GROUP})
        self.assertEqual(xplat.NEW_GROUP, 0x200)

    def test_pid_alive_rejects_bad_ids_without_signalling(self):
        with mock.patch('os.kill') as kill:
            for bad in (0, -1, None, '1', 1.0, True):
                self.assertFalse(xplat.pid_alive(bad))
            kill.assert_not_called()

    @unittest.skipIf(xplat.IS_WINDOWS, 'POSIX branch')
    def test_pid_alive_posix(self):
        self.assertTrue(xplat.pid_alive(os.getpid()))
        p = subprocess.Popen([sys.executable, '-c', 'pass'])
        p.wait()
        self.assertFalse(xplat.pid_alive(p.pid))
        with mock.patch('os.kill', side_effect=PermissionError):
            self.assertTrue(xplat.pid_alive(4242))  # exists, just not ours

    @unittest.skipIf(xplat.IS_WINDOWS, 'POSIX branch')
    def test_killpg_ends_grandchildren_and_reports_gone(self):
        code = "import subprocess,time;subprocess.Popen(['sleep','30']);time.sleep(30)"
        p = subprocess.Popen([sys.executable, '-c', code], **xplat.group_kwargs())
        time.sleep(0.8)
        xplat.killpg(p.pid, xplat.SIGKILL)
        p.wait(10)
        deadline = time.monotonic() + 5
        while time.monotonic() < deadline:
            try:
                os.killpg(p.pid, 0)
            except ProcessLookupError:
                break
            time.sleep(0.05)
        else:
            self.fail('process group survived')
        with self.assertRaises(ProcessLookupError):
            xplat.killpg(p.pid, xplat.SIGKILL)

    def test_windows_killpg_uses_ctrl_break_then_taskkill(self):
        with mock.patch.object(xplat.signal, 'CTRL_BREAK_EVENT', 1, create=True), mock.patch('os.kill') as kill:
            xplat.killpg(77, signal.SIGINT, _windows=True)
            kill.assert_called_once_with(77, 1)
            kill.side_effect = OSError(87, 'bad')
            with self.assertRaises(ProcessLookupError):
                xplat.killpg(77, signal.SIGINT, _windows=True)
        with mock.patch('subprocess.run', return_value=types.SimpleNamespace(returncode=0)) as run:
            xplat.killpg(77, xplat.SIGKILL, _windows=True)
            self.assertEqual(run.call_args[0][0], ['taskkill', '/PID', '77', '/T', '/F'])
        with mock.patch('subprocess.run', return_value=types.SimpleNamespace(returncode=128)):
            with self.assertRaises(ProcessLookupError):
                xplat.killpg(77, xplat.SIGKILL, _windows=True)

    def test_sigkill_name_exists_everywhere(self):
        self.assertTrue(hasattr(signal, 'SIGKILL') and xplat.SIGKILL == signal.SIGKILL or not hasattr(signal, 'SIGKILL'))


if __name__ == '__main__':
    unittest.main()
