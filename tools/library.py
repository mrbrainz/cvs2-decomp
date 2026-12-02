#!/usr/bin/env python3
"""Game vs library classification: the one Python reader of config/library_tus.txt.

Every tool asks here; none keeps its own list (tools/test_library.py enforces it). The dashboard's Rust
core reads the same file (tools/dashboard-tauri/core/src/library.rs).

Usage: library.py [TU ...]   print each TU with game/library, or every library TU with no arguments."""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
FILE = 'config/library_tus.txt'


def load(root=ROOT):
    """(frozenset of library TU names, compiled function-name regex or None) from <root>/config/library_tus.txt.
    A missing file means no library code, as in the Rust core (an empty or partial checkout)."""
    tus, fns = set(), []
    try:
        text = (Path(root or ROOT) / FILE).read_text()
    except FileNotFoundError:
        return frozenset(), None
    for line in text.splitlines():
        line = line.split('#', 1)[0].strip()
        if line.startswith('fn '):
            fns.append(line[3:].strip())
        elif line:
            if not re.fullmatch(r'\w+', line):
                raise ValueError(f'{FILE}: not a TU name: {line!r}')
            tus.add(line)
    return frozenset(tus), re.compile('|'.join(f'(?:{f})' for f in fns)) if fns else None


TUS, FN = load()


def tus(root=ROOT):
    """Library TU names for the checkout at <root> (the repo when None or omitted): what match_progress and the dashboard's
    Rust core both read, so a fixture checkout classifies by its own file. A missing file means no library TUs,
    as in the Rust core. Cached per file mtime."""
    path = Path(root or ROOT) / FILE
    try:
        stamp = path.stat().st_mtime_ns
    except OSError:
        return frozenset()
    key = (str(path), stamp)
    if key not in _CACHE:
        _CACHE[key] = load(root or ROOT)[0]
    return _CACHE[key]


_CACHE = {}


def is_library_tu(tu):
    """True when src/<tu>.c is library code (stays asm, not game work)."""
    return tu in TUS


def is_library_fn(fn):
    """True when a function name is library code wherever it sits (mixed TUs such as svm, adns)."""
    return bool(FN and fn and FN.match(fn))


def is_library(tu, fn=None):
    """True when TU <tu> or function <fn> is library code."""
    return is_library_tu(tu) or is_library_fn(fn)


def is_library_target(target):
    """is_library for a queue target 'tu/fn'."""
    tu, _, fn = target.partition('/')
    return is_library(tu, fn)


if __name__ == '__main__':
    if sys.argv[1:]:
        for tu in sys.argv[1:]:
            print(tu, 'library' if is_library_tu(tu) else 'game')
    else:
        print('\n'.join(sorted(TUS)))
