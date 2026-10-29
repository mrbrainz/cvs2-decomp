"""Atomic text writes for shared files (TD-011): a crash mid-write leaves the old file, never a truncated one."""
import os
import tempfile


def write_atomic(path, text):
    """Write `text` to `path` via a temp file in the same directory and os.replace."""
    path = os.fspath(path)
    fd, tmp = tempfile.mkstemp(dir=os.path.dirname(path) or ".", prefix=os.path.basename(path) + ".", suffix=".tmp")
    try:
        with os.fdopen(fd, "w") as f:
            f.write(text)
        if os.path.exists(path):
            os.chmod(tmp, os.stat(path).st_mode & 0o7777)
        os.replace(tmp, path)
    except BaseException:
        if os.path.exists(tmp):
            os.unlink(tmp)
        raise
