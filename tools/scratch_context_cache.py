#!/usr/bin/env python3
"""Content-addressed contexts; serialize mutable m2c sidecars, never link outputs."""
from contextlib import contextmanager
import fcntl
import hashlib
import json
import os
from pathlib import Path
import re
import subprocess
import uuid

import scratch_runs as runs


def tool_key(repo):
    """m2c source and interpreter identity, not an assumed release/version string."""
    repo=Path(repo); h=hashlib.sha256()
    for directory in ('m2c','m2c_pycparser'):
        for p in sorted((repo/'tools/m2c'/directory).rglob('*.py')):
            h.update(str(p.relative_to(repo)).encode()+b'\0'+p.read_bytes())
    py = repo / '.venv/bin/python'
    python = py if (py.is_file() and os.access(py, os.X_OK)) else Path(sys.executable)
    try:
        version=subprocess.check_output([str(python),'--version'],stderr=subprocess.STDOUT,timeout=10)
    except (OSError,subprocess.SubprocessError):
        raise RuntimeError('m2c interpreter identity unavailable')
    h.update(version)
    return h.hexdigest()


def key(context,tool,flags):
    return hashlib.sha256(json.dumps({'context_sha256':hashlib.sha256(context).hexdigest(),'tool':tool,'flags':flags},sort_keys=True).encode()).hexdigest()


@contextmanager
def context(cache_root,context_file,tool,flags,reference_file=None):
    """Preprocessed bytes capture header/prototype changes; flags/tool separate parsers.

    m2c writes ctx.h.m2c in place. Keep its own validity checks, serialize the
    entire subprocess and never expose that sidecar through a hard link.
    """
    cache_root=Path(cache_root)
    if any(p.is_symlink() for p in [cache_root,*cache_root.parents]):
        raise ValueError('cache path must not traverse symlinks')
    content=Path(context_file).read_bytes(); identity=key(content,tool,flags)
    folder=cache_root/identity; folder.mkdir(parents=True,exist_ok=True)
    if folder.is_symlink() or (folder/'cache.lock').is_symlink(): raise ValueError('symlink cache entry')
    with (folder/'cache.lock').open('a+') as lock:
        fcntl.flock(lock,fcntl.LOCK_EX)
        header=folder/'ctx.h'
        if header.is_symlink() or (folder/'ctx.h.m2c').is_symlink(): raise ValueError('symlink cache payload')
        if header.exists():
            if header.read_bytes()!=content: raise ValueError('corrupt immutable context cache')
        else:
            tmp=folder/('context-'+uuid.uuid4().hex+'.tmp'); tmp.write_bytes(content); tmp.chmod(0o444); tmp.replace(header)
        runs.atomic_json(folder/'cache.json',dict(schema='cvs2-context-cache-v1',key=identity,
            context_sha256=hashlib.sha256(content).hexdigest(),tool_sha256=tool,flags=flags))
        if reference_file:
            reference=dict(schema='cvs2-context-ref-v1',key=identity,context=str(header.resolve()))
            reference_file=Path(reference_file)
            history=reference_file.parent/'context-refs'
            history.mkdir(exist_ok=True)
            runs.atomic_json(history/(identity+'.json'),reference)
            runs.atomic_json(reference_file,reference)
        yield header


def size(cache_root):
    return sum(p.stat().st_blocks*512 for p in Path(cache_root).rglob('*') if p.is_file() and not p.is_symlink())
