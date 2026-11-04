"""Cross-platform process and lock helpers for the matching CLI tools (R150).

POSIX is the tested platform. The Windows branches use msvcrt / CREATE_NEW_PROCESS_GROUP / taskkill /
ctypes and are UNVERIFIED (no Windows host here); `tools/test_xplat.py` exercises both branches with
the platform switched, where that is possible without a Windows kernel.

    with open(path, 'a+') as f:
        xplat.lock(f)                       # blocking exclusive
        xplat.lock(f, block=False)          # BlockingIOError when someone else holds it
        xplat.lock(f, shared=True, block=False)   # Windows has no shared byte-range lock: exclusive there
    subprocess.Popen(cmd, **xplat.group_kwargs())
    xplat.killpg(proc.pid, signal.SIGKILL)  # ProcessLookupError if the group is gone
    xplat.pid_alive(pid)                    # never signals the process
"""
import os
import signal
import subprocess
import time
from pathlib import Path

IS_WINDOWS = os.name == 'nt'
try:
    import fcntl
except ImportError:  # Windows
    fcntl = None
try:
    import msvcrt
except ImportError:  # POSIX
    msvcrt = None

# signal.SIGKILL does not exist on Windows; callers use this name for "force".
SIGKILL = getattr(signal, 'SIGKILL', signal.SIGTERM)
NEW_GROUP = getattr(subprocess, 'CREATE_NEW_PROCESS_GROUP', 0x00000200)


def lock(f, shared=False, block=True, _windows=None):
    """Lock the open file `f` until it is closed. BlockingIOError if `block` is False and it is busy."""
    windows = IS_WINDOWS if _windows is None else _windows
    if not windows:
        mode = fcntl.LOCK_SH if shared else fcntl.LOCK_EX
        fcntl.flock(f, mode | (0 if block else fcntl.LOCK_NB))
        return
    # msvcrt locks a byte range from the current position; one byte at offset 0 is the whole-file lock.
    while True:
        f.seek(0)
        try:
            msvcrt.locking(f.fileno(), msvcrt.LK_NBLCK, 1)
            return
        except OSError as error:
            if not block:
                raise BlockingIOError(*error.args) from None
            time.sleep(0.05)


def group_kwargs():
    """Popen keywords that put the child in its own process group / session."""
    return {'creationflags': NEW_GROUP} if IS_WINDOWS else {'start_new_session': True}


def killpg(pid, sig=signal.SIGTERM, _windows=None):
    """Signal a child's whole process group. Raises ProcessLookupError when it no longer exists."""
    windows = IS_WINDOWS if _windows is None else _windows
    if not windows:
        os.killpg(pid, sig)
        return
    if sig == getattr(signal, 'SIGINT', 2):
        try:
            os.kill(pid, signal.CTRL_BREAK_EVENT)  # reaches the CREATE_NEW_PROCESS_GROUP leader
        except OSError as error:
            raise ProcessLookupError(*error.args) from None
        return
    done = subprocess.run(['taskkill', '/PID', str(pid), '/T', '/F'], capture_output=True, stdin=subprocess.DEVNULL)
    if done.returncode:
        raise ProcessLookupError(pid)


def pid_alive(pid, _windows=None):
    """True while `pid` exists. Unlike os.kill(pid, 0) this is safe on Windows, where any os.kill terminates."""
    if type(pid) is not int or pid <= 0:
        return False
    windows = IS_WINDOWS if _windows is None else _windows
    if not windows:
        try:
            os.kill(pid, 0)
        except ProcessLookupError:
            return False
        except PermissionError:
            return True
        return True
    import ctypes
    kernel = ctypes.windll.kernel32
    handle = kernel.OpenProcess(0x1000, False, pid)  # PROCESS_QUERY_LIMITED_INFORMATION
    if not handle:
        return False
    try:
        code = ctypes.c_ulong()
        return bool(kernel.GetExitCodeProcess(handle, ctypes.byref(code))) and code.value == 259  # STILL_ACTIVE
    finally:
        kernel.CloseHandle(handle)


def posix(path):
    """Repo-relative path text with forward slashes (what manifests, git and queue keys use)."""
    return Path(path).as_posix()
