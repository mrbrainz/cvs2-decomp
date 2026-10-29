#!/usr/bin/env python3
"""Real compiler isolation check. Cleans owned scratch unless --keep-scratch is set."""
import argparse
import concurrent.futures
from contextlib import contextmanager
import hashlib
import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parent.parent


@contextmanager
def fixture_directory(keep=False, parent='/private/tmp'):
    if keep:
        fixture = Path(tempfile.mkdtemp(prefix='cvs2-isolation-', dir=parent))
        print('Retained isolation fixture:', fixture)
        yield fixture
    else:
        with tempfile.TemporaryDirectory(prefix='cvs2-isolation-', dir=parent) as tmp:
            yield Path(tmp)


def snapshot():
    out = {}
    for name in ('src', 'include', 'config', 'asm', 'expected', 'build'):
        for path in (ROOT / name).rglob('*'):
            if path.is_file():
                out[str(path.relative_to(ROOT))] = hashlib.sha256(path.read_bytes()).hexdigest()
    return out


def run_worker(assignments, worker, run_parent, env=None, expect_failure=False):
    args = [str(ROOT / '.venv/bin/python'), str(ROOT / 'tools/match_worker.py'),
            str(assignments), worker, '--run-parent', str(run_parent)]
    # The worker bounds each compiler subprocess; let it finish before cleaning its files.
    result = subprocess.run(args, cwd=ROOT, env=env, capture_output=True,
                            text=True, stdin=subprocess.DEVNULL)
    diagnostics = (f'{worker} exit={result.returncode}\nstdout:\n{result.stdout}'
                   f'\nstderr:\n{result.stderr}')
    if (result.returncode != 0) != expect_failure:
        raise RuntimeError(diagnostics)
    try:
        manifest_path = Path(result.stdout.splitlines()[0])
        # Every worker artifact must remain inside this invocation's owned fixture.
        manifest_path.resolve().relative_to(run_parent.resolve())
        manifest = json.loads(manifest_path.read_text())
        Path(manifest['run_directory']).resolve().relative_to(run_parent.resolve())
    except (IndexError, OSError, ValueError, KeyError) as exc:
        raise RuntimeError('Invalid worker evidence\n' + diagnostics) from exc
    if result.stderr:
        print(result.stderr, file=sys.stderr, end='')
    print(result.stdout.strip())
    return manifest


def run_isolation(fixture):
    assignments = fixture / 'assignments.json'
    assignments.write_text(json.dumps({'worker-a': ['adns/ADNS_Initialize'],
                                       'worker-b': ['sceresetttyinit/ioctl']}))
    run_parent = fixture / 'workers'
    run_parent.mkdir()
    before = snapshot()

    def run(worker):
        manifest = run_worker(assignments, worker, run_parent)
        assert manifest['smoke'] == 'MATCH', manifest
        return manifest['run_directory']

    with concurrent.futures.ThreadPoolExecutor(2) as executor:
        directories = list(executor.map(run, ('worker-a', 'worker-b')))
    assert directories[0] != directories[1]
    after = snapshot()
    assert before == after, [p for p in before.keys() | after.keys() if before.get(p) != after.get(p)]
    print('PASS: two concurrent jobs; all protected file hashes unchanged:', len(before))

    # Force preprocessing to fail: no assigned candidate may run.
    bin_dir = fixture / 'bin'
    bin_dir.mkdir()
    clang = bin_dir / 'clang'
    clang.write_text('#!/bin/sh\nexit 1\n')
    clang.chmod(0o755)
    env = dict(os.environ, PATH=str(bin_dir) + os.pathsep + os.environ['PATH'])
    manifest = run_worker(assignments, 'worker-a', run_parent, env=env, expect_failure=True)
    assert manifest['smoke'] != 'MATCH' and manifest['candidates'] == [], manifest
    assert before == snapshot()
    print('PASS: broken context stops before candidate work')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--keep-scratch', action='store_true',
                        help='retain this invocation\'s fixture and all worker evidence')
    args = parser.parse_args()
    with fixture_directory(keep=args.keep_scratch) as fixture:
        run_isolation(fixture)


if __name__ == '__main__':
    main()
