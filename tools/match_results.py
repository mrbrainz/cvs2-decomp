"""Locked append and atomic replacement for the shared automatch result register."""
from contextlib import contextmanager
import fcntl
import os
from pathlib import Path
import tempfile


ROOT = Path(__file__).resolve().parent.parent
DB_DIR = ROOT / 'try/matching'


def default_register(path):
    """R144: the project's try/am/results.txt lives in matching.db; other paths stay plain files."""
    try:
        return Path(path).resolve() == (ROOT / 'try/am/results.txt').resolve()
    except OSError:
        return False


def read_lines(path):
    """Register rows as 'fn tu result [n]' strings (DB for the default register, else the file)."""
    if default_register(path):
        import match_db
        return [' '.join(map(str, r)) for r in match_db.am_rows(DB_DIR)]
    path = Path(path)
    return path.read_text().splitlines() if path.exists() else []


def _db_rewrite(transform):
    import match_db
    old = match_db.am_rows(DB_DIR)
    old_lines = [' '.join(map(str, r)) for r in old]
    new_lines = [l for l in transform(list(old_lines)) if l.strip()]
    changed = [l.split() for l in new_lines if l not in set(old_lines)]
    kept = {(l.split()[1], l.split()[0]) for l in new_lines}
    gone = [f'{r[1]}/{r[0]}' for r in old if (r[1], r[0]) not in kept]
    match_db.am_clear(DB_DIR, gone)
    match_db.am_set(DB_DIR, changed)


@contextmanager
def results_lock(path):
    # Stable inode: never replace/unlink this lock along with the data file.
    with Path(str(path) + '.lock').open('a') as lock:
        fcntl.flock(lock, fcntl.LOCK_EX)
        yield


def rewrite_results(path, transform):
    if default_register(path):
        return _db_rewrite(transform)
    path = Path(path)
    with results_lock(path):
        rows = path.read_text().splitlines() if path.exists() else []
        text = '\n'.join(transform(rows)) + '\n'
        tmp = None
        try:
            with tempfile.NamedTemporaryFile(mode='w', dir=path.parent, delete=False) as f:
                tmp = f.name
                f.write(text)
                f.flush()
                os.fsync(f.fileno())
            os.replace(tmp, path)
        finally:
            if tmp and os.path.exists(tmp):
                os.unlink(tmp)


def record_result(path, line, replace=False):
    if default_register(path):
        import match_db
        match_db.am_set(DB_DIR, [line.split()])
        return
    if replace:
        fn = line.split()[0]
        def updated(rows):
            return [r for r in rows if not r.split() or r.split()[0] != fn] + [line.rstrip('\n')]
        rewrite_results(path, updated)
    else:
        # Keep ordinary sweeps O(1) per result instead of rewriting the register.
        with results_lock(path), open(path, 'a') as f:
            f.write(line.rstrip('\n') + '\n')
