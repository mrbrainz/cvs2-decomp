#!/usr/bin/env python3
"""R187: unattended matching run: the supervisor with --rounds 0 under caffeinate, restarted after crashes.

  python3 tools/match_autopilot.py --until 07:00 [--workers N] [--max-restarts 3] [-- SUPERVISOR ARGS...]

- Claims the CONTEXT.md "Match | Matching / automatch" row for the whole run (one commit) and releases it on
  exit (one commit), also on Ctrl-C/SIGTERM. The supervisor and matching.py accept the run through
  MATCH_ROW_OWNER. Refuses to start when the row is not free or the tree is dirty.
- Needs a bound for --rounds 0: --until, --duration, --usage-cmd or --weekly-cmd (passed to the supervisor).
- Each supervisor run ends with a digest (R188). Only a crash (digest stop_code 'crashed', or no digest at all)
  restarts it, at most --max-restarts times, after --restart-wait seconds. Deliberate stops (yield, pool,
  usage, deadline, STOP file, errors) end the autopilot.
- Before a restart it recovers only claims owned by the crashed run's workers (owner sup-RUN-...), through
  `matching.py recover` without --force: a claim whose heartbeat is still fresh (an orphaned worker finishing)
  is retried until --stale-wait, then left alone.
- Commits locally (supervisor batches); never pushes. Default workers: CPU cores / 2, clamped to 4-6.
"""
import argparse
from datetime import datetime, timezone
import json
import os
from pathlib import Path
import shutil
import signal
import subprocess
import sys
import time

import xplat

ROOT = Path(__file__).resolve().parent.parent
SUPERVISOR = os.environ.get('CVS2_SUPERVISOR', str(ROOT / 'tools/match_supervisor.py'))
MATCHING = os.environ.get('CVS2_MATCHING', str(ROOT / 'tools/matching.py'))
ROW = '| Match | Matching / automatch |'
BOUNDS = ('--until', '--duration', '--usage-cmd', '--weekly-cmd')


def log(msg):
    print(datetime.now().isoformat(timespec='seconds') + ' autopilot: ' + msg, flush=True)


def default_workers():
    return max(4, min(6, (os.cpu_count() or 8) // 2))


def git(root, *args, check=True):
    return subprocess.run(['git', *args], cwd=root, capture_output=True, text=True, check=check)


def row_line(root):
    text = (Path(root) / 'CONTEXT.md').read_text()
    line = next((x for x in text.splitlines() if x.startswith(ROW)), None)
    if line is None:
        raise SystemExit('CONTEXT.md has no Matching / automatch row')
    return text, line


def set_row(root, owner, status, expect_status, message):
    """Rewrite the row's Owner/Status cells and commit CONTEXT.md alone."""
    text, line = row_line(root)
    cells = line.split('|')
    if cells[-2].strip() != expect_status:
        raise SystemExit(f'Matching / automatch row is {cells[-2].strip()!r} (owner {cells[-3].strip()!r}), '
                         f'expected {expect_status!r}')
    cells[-3], cells[-2] = f' {owner} ', f' {status} '
    (Path(root) / 'CONTEXT.md').write_text(text.replace(line, '|'.join(cells), 1))
    git(root, 'commit', '-q', '-m', message, '-m', 'Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>',
        '--', 'CONTEXT.md')


def claim_row(root, owner):
    set_row(root, owner, 'claimed', 'free', f'CONTEXT: claim Matching / automatch row ({owner})')


def release_row(root, owner):
    _, line = row_line(root)
    if line.split('|')[-3].strip() != owner:
        log(f'row no longer ours ({line.split("|")[-3].strip()!r}); not releasing')
        return False
    set_row(root, '–', 'free', 'claimed', f'CONTEXT: release Matching / automatch row ({owner})')
    return True


def newest_run(log_root, since):
    runs = [p for p in Path(log_root).glob('*') if p.is_dir() and p.stat().st_mtime >= since - 1]
    return max(runs, key=lambda p: p.name) if runs else None


def run_outcome(run_dir):
    """digest stop_code of a finished supervisor run; 'crashed' when it left no digest."""
    if run_dir is None:
        return 'crashed', None
    try:
        d = json.loads((run_dir / 'digest.json').read_text())
    except (OSError, ValueError):
        return 'crashed', None
    return d.get('stop_code') or 'crashed', d


def orphan_claims(status, run_id):
    prefix = f'sup-{run_id}-'
    return [(t, row['owner']) for t, row in status.items()
            if row.get('status') in ('claimed', 'running') and str(row.get('owner') or '').startswith(prefix)]


def mx(*args, env=None):
    return subprocess.run([sys.executable, MATCHING, *args], cwd=ROOT, stdin=subprocess.DEVNULL,
                          capture_output=True, text=True, env=env)


def recover_orphans(run_id, env, stale_after=300, stale_wait=900, poll=30):
    """Recover the crashed run's claims once their heartbeats are stale; never --force. Returns leftovers."""
    deadline = time.monotonic() + stale_wait
    while True:
        r = mx('status', env=env)
        if r.returncode:
            log('status failed: ' + r.stderr[-200:])
            return None
        left = []
        for target, owner in orphan_claims(json.loads(r.stdout), run_id):
            rr = mx('recover', target, '--expected-owner', owner, '--stale-after', str(stale_after),
                    '--reason', f'autopilot: supervisor run {run_id} crashed', env=env)
            if rr.returncode:
                left.append((target, owner))
            else:
                log(f'recovered {target} from {owner}')
        if not left or time.monotonic() >= deadline:
            if left:
                log(f'left {len(left)} claim(s) with fresh heartbeats: {[t for t, _ in left]}')
            return left
        time.sleep(poll)


def supervisor_cmd(a, extra):
    cmd = [sys.executable, SUPERVISOR, '--rounds', '0', '--workers', str(a.workers), '--log-root', str(a.log_root),
           *extra]
    if a.caffeinate and shutil.which('caffeinate'):
        cmd = ['caffeinate', '-i', *cmd]  # macOS: no idle sleep while the run lasts
    return cmd


def main(argv=None):
    argv = list(sys.argv[1:] if argv is None else argv)
    extra = argv[argv.index('--') + 1:] if '--' in argv else []
    own = argv[:argv.index('--')] if '--' in argv else argv
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--workers', type=int, default=default_workers())
    ap.add_argument('--max-restarts', type=int, default=3)
    ap.add_argument('--restart-wait', type=float, default=60)
    ap.add_argument('--stale-after', type=float, default=300, help='heartbeat age before an orphan claim is recovered')
    ap.add_argument('--stale-wait', type=float, default=900, help='how long to wait for orphan heartbeats to go stale')
    ap.add_argument('--log-root', type=Path, default=ROOT / 'try/matching/supervisor')
    ap.add_argument('--no-caffeinate', dest='caffeinate', action='store_false')
    ap.add_argument('--until'); ap.add_argument('--duration'); ap.add_argument('--usage-cmd'); ap.add_argument('--weekly-cmd')
    a = ap.parse_args(own)
    for flag in BOUNDS:
        value = getattr(a, flag[2:].replace('-', '_'))
        if value is not None:
            extra += [flag, value]
    if not any(f in extra for f in BOUNDS):
        ap.error('an unattended run needs a bound: --until, --duration, --usage-cmd or --weekly-cmd')
    # R194: only matching inputs block a start (other sessions may edit port/ or docs/), plus
    # CONTEXT.md, which claim_row commits by path and must not sweep someone's uncommitted edit.
    from match_supervisor import matching_input
    dirty = [line for line in git(ROOT, 'status', '--porcelain', '--untracked-files=normal').stdout.splitlines()
             if any(matching_input(p) or p.strip('"') == 'CONTEXT.md' for p in line[3:].split(' -> '))]
    if dirty:
        raise SystemExit('matching inputs or CONTEXT.md dirty; commit or stash first: ' + '; '.join(dirty))
    owner = f'autopilot {datetime.now(timezone.utc).strftime("%Y%m%d-%H%M%S")}'
    claim_row(ROOT, owner)
    log(f'claimed Matching / automatch row as {owner!r}; workers {a.workers}')
    env = dict(os.environ, MATCH_ROW_OWNER=owner)
    stop_file = Path(a.log_root) / 'STOP'
    state = {'stopping': False, 'made_stop': False}

    def on_signal(signum, frame):
        # Graceful: the supervisor (own process group, so terminal Ctrl-C does not reach it) sees the STOP
        # file, drains its workers and integrates; we keep waiting for it.
        if not state['stopping']:
            state['stopping'] = True
            log(f'signal {signum}: asking the supervisor to stop via {stop_file}')
            if not stop_file.exists():
                stop_file.parent.mkdir(parents=True, exist_ok=True)
                stop_file.write_text(f'autopilot {owner}: signal {signum}\n')
                state['made_stop'] = True
    signal.signal(signal.SIGTERM, on_signal)
    signal.signal(signal.SIGINT, on_signal)
    runs, result = [], 1
    try:
        for attempt in range(a.max_restarts + 1):
            if state['stopping']:
                break
            started = time.time()
            cmd = supervisor_cmd(a, extra)
            log(('restart %d: ' % attempt if attempt else '') + ' '.join(cmd[-8:]))
            proc = subprocess.Popen(cmd, cwd=ROOT, stdin=subprocess.DEVNULL, env=env, **xplat.group_kwargs())
            while True:
                try:
                    rc = proc.wait()
                    break
                except InterruptedError:
                    continue
            run = newest_run(a.log_root, started)
            code, digest = run_outcome(run)
            runs.append(dict(run=run.name if run else None, rc=rc, stop_code=code))
            log(f'supervisor exited rc {rc}, stop {code}' + (f' ({run / "digest.md"})' if run else ''))
            if code != 'crashed' or state['stopping']:
                result = 0 if rc == 0 else rc
                break
            if attempt == a.max_restarts:
                log(f'giving up after {a.max_restarts} restart(s)')
                break
            if run is not None and recover_orphans(run.name, env, a.stale_after, a.stale_wait) is None:
                break
            time.sleep(a.restart_wait)
    finally:
        if state['made_stop']:
            stop_file.unlink(missing_ok=True)  # ours only; a STOP file someone else made stays
        release_row(ROOT, owner)
        log(f'released row; runs: {json.dumps(runs)}; nothing pushed')
    return result


if __name__ == '__main__':
    sys.exit(main())
