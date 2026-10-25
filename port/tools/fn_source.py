#!/usr/bin/env python3
"""Extract matched C functions verbatim from read-only src/ files.

Usage: fn_source.py OUT PREAMBLE FILE:FUNC [FILE:FUNC ...]
PREAMBLE follows the includes (redirects/prototypes). Fails if a matched body disappears.
"""
import pathlib
import re
import sys

out, preamble = sys.argv[1], sys.argv[2]
parts = ['#include "common.h"\n#include "plw.h"\n', preamble.replace('\\n', '\n')]
for spec in sys.argv[3:]:
    path, func = spec.rsplit(':', 1)
    source = pathlib.Path(path).read_text()
    m = re.search(r'^[^\n;]*\b%s\([^)\n]*\) \{' % re.escape(func), source, re.M)
    if not m:
        sys.exit('%s: matched body for %s not found' % (path, func))
    depth, end = 1, m.end()
    while depth:
        depth += {'{': 1, '}': -1}.get(source[end], 0)
        end += 1
    parts.append('/* %s from %s */\n%s\n' % (func, path, source[m.start():end]))
pathlib.Path(out).write_text(''.join(parts))
