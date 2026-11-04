#!/usr/bin/env python3
"""Run only assigned scratch candidates, with mandatory compiler/decompiler smoke.
See docs/parallel-matching.md. No apply, learning, TU mutation or ninja entry point.
"""
import argparse
import xplat
import json
import os
from pathlib import Path
import re
import subprocess
import tempfile
import scratch_runs

import automatch as am

ROOT = Path(__file__).resolve().parent.parent


def score_supplied_draft(fn, asm, code, path):
    """Retain the scored (possibly repaired) source at the manifest's draft path."""
    result, _, scored_code = am._score(fn, asm, code)
    if scored_code is not None:
        am.write_atomic(str(path), scored_code)
    return result


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('assignments', help='JSON: {"worker-a": ["tu/function"], "worker-b": [...]}')
    ap.add_argument('--draft', type=Path, help='compare this C draft; requires one assigned target')
    ap.add_argument('worker', help='unique worker/session identifier')
    ap.add_argument('--run-parent', type=Path, default=Path('/private/tmp'), help='physical parent for isolated runs')
    a = ap.parse_args()
    os.chdir(ROOT)
    assignments = json.loads(Path(a.assignments).read_text())
    assert a.worker in assignments, 'worker has no assignment'
    assert re.fullmatch(r'[A-Za-z0-9_-]+', a.worker), 'invalid worker identifier'
    draft_text = a.draft.resolve().read_text() if a.draft else None
    if a.draft:
        assert len(assignments[a.worker]) == 1, '--draft requires one target'
    targets = [t for ts in assignments.values() for t in ts]
    assert len(targets) == len(set(targets)), 'duplicate function assignment'
    functions = [t.split('/')[-1] for t in targets]
    assert len(functions) == len(set(functions)), 'functions must be distinct'
    for t in targets:
        assert re.fullmatch(r'\w+/\w+', t), f'invalid target: {t}'
        assert (ROOT / 'asm/nonmatchings' / (t + '.s')).is_file(), t
    with scratch_runs.operation('worker-' + a.worker, owner=a.worker, targets=assignments[a.worker], repo=ROOT, parent=a.run_parent.resolve(), kind='worker') as run:
        os.environ['MATCH_RUN_ROOT'] = str(run)
        os.environ['MATCH_CONTEXT_CACHE_ROOT'] = str(run / 'cache/context-store')
        os.environ['MATCH_SCRATCH'] = str(run / 'cache')
        os.environ['TMPDIR'] = str(run)
        tempfile.tempdir = str(run)
        am.OUT = str(run / 'targets' / 'smoke')
        am.WORK = str(run / 'cache')
        Path(am.OUT).mkdir(parents=True)
        # Bound each subprocess; terminate only its own process group on timeout.
        import signal

        def bounded_sh(cmd, **kw):
            with subprocess.Popen(cmd, shell=True, stdout=subprocess.PIPE, stderr=subprocess.PIPE,
                                  text=True, stdin=subprocess.DEVNULL, **xplat.group_kwargs(), **kw) as proc:
                try:
                    out, err = proc.communicate(timeout=120)
                except subprocess.TimeoutExpired:
                    xplat.killpg(proc.pid, xplat.SIGKILL)
                    proc.communicate()
                    raise RuntimeError('scratch subprocess timed out')
                return subprocess.CompletedProcess(cmd, proc.returncode, out, err)

        am.sh = bounded_sh
        am.CLOB = str(run / 'call_clobbers.json')  # never use another session's mutable map
        revision = subprocess.check_output(['git', 'rev-parse', 'HEAD'], text=True).strip()
        import hashlib
        input_diff = subprocess.check_output(['git', 'diff', 'HEAD', '--', 'src', 'include', 'config'])
        manifest = dict(input_diff_sha256=hashlib.sha256(input_diff).hexdigest(), worker=a.worker, source_revision=revision, run_directory=str(run),
                        assignments=assignments, compiler_flags='-c -O3,p -Iinclude',
                        smoke='pending', candidates=[])
        path = run / 'manifest.json'

        def save():
            path.write_text(json.dumps(manifest, indent=2) + '\n')

        print(path, flush=True)
        save()
        # Fixed original target with known C equivalent: validates context preprocessing,
        # m2c, fixups, MWCC, assembler and objdump before any candidate is attempted.
        try:
            smoke = am.try_one({}, 'ioctl', 'sceresetttyinit',
                               'asm/nonmatchings/sceresetttyinit/ioctl.s', False)
        except Exception as exc:
            manifest['smoke'] = 'error: ' + str(exc)
            save()
            raise SystemExit('STOP: known-good compiler/decompiler smoke failed: ' + str(exc))
        manifest['smoke'] = smoke
        save()
        if smoke != 'MATCH':
            raise SystemExit('STOP: known-good compiler/decompiler smoke failed: ' + smoke)
        decl = am.prototypes()
        for target in assignments[a.worker]:
            tu, fn = target.split('/')
            am.OUT = str(run / 'targets' / tu / fn)
            Path(am.OUT).mkdir(parents=True)
            row = dict(target=target, source_revision=revision, draft_path=str(Path(am.OUT) / (fn + '.c')),
                       compiler_flags=manifest['compiler_flags'], comparison_result='pending',
                       integration_status='not submitted')
            manifest['candidates'].append(row)
            save()
            try:
                if draft_text is not None:
                    row['comparison_result'] = score_supplied_draft(
                        fn, f'asm/nonmatchings/{target}.s', draft_text, row['draft_path'])
                else:
                    row['comparison_result'] = am.try_one(decl, fn, tu,
                                                          f'asm/nonmatchings/{target}.s', False)
            except Exception as exc:
                row['comparison_result'] = 'error: ' + str(exc)
                raise
            finally:
                save()
            for candidate in Path(am.OUT).glob('*.c'):
                scratch_runs.artifact(run, candidate, 'draft')
            print(target, row['comparison_result'], flush=True)

if __name__ == '__main__':
    main()
