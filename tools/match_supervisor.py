#!/usr/bin/env python3
"""Bounded matching supervisor over tools/matching.py. See docs/parallel-matching.md.

One process is the integration coordinator. Each round it claims distinct queue
targets, starts one model worker process (claude -p / codex exec) per claim in
its own process group, waits (with a timeout), recovers claims its own stopped
workers left unsubmitted, then integrates MATCH submissions serially through the
runner and commits each verified source path-limited. It never steals claims,
never kills anything but its own worker groups, and stops on usage/rate-limit
output, dirty matching inputs, repeated errors, a STOP file or --rounds.
"""
import argparse
from datetime import datetime
import json
import os
from pathlib import Path
import re
import shlex
import signal
import subprocess
import sys
import time

ROOT = Path(__file__).resolve().parent.parent
MATCHING = os.environ.get('CVS2_MATCHING', str(ROOT / 'tools/matching.py'))
CODEX = '/Applications/ChatGPT.app/Contents/Resources/codex-cli/CodexCLI.app/Contents/MacOS/codex'
USAGE = re.compile(r'usage limit|rate.?limit|quota|hit your limit|limit reached|too many requests|\b429\b|failed to authenticate|not logged in|session expired', re.I)
BUSY = 'lock busy'
TRAILER = {'claude': 'Claude Sonnet 5.5 <noreply@anthropic.com>', 'codex': 'Codex GPT-6 <noreply@openai.com>'}

PROMPT = """You are one bounded matching worker for the CvS2 decomp (read CONTEXT.md "Hard rules" and \
docs/parallel-matching.md "Commands" only). Your claim is fixed:
  target {target}  owner {owner}  token {token}
Scratch directory (the only place you may write): {scratch}
1. Run: python3 tools/matching.py run {target} --owner {owner} --token {token}
   It prints a JSON line with manifest/log; the manifest lists draft_path and comparison_result.
2. If the result is not MATCH, copy the draft into your scratch directory, improve it (types, \
statement order, temporaries; see NOTES.md "Batch matching"), and re-score with
   python3 tools/matching.py run {target} --owner {owner} --token {token} --draft ABSOLUTE_SCRATCH_DRAFT.c
   Optionally inspect with MATCH_SCRATCH={scratch} python3 tools/tucmp.py TU FUNCTION DRAFT.c -v
3. Stop at MATCH, or after {attempts} scored attempts, leaving your best draft as the last run.
Never edit src/, include/, config/, asm/ or tools/; never run ninja, integrate, recover, seed or claim; \
never kill processes. Finish with one line: RESULT {target} <MATCH|diff=N|blocked> <short reason>."""


def stamp():
    return datetime.now().strftime('%Y%m%d-%H%M%S')


def include_asm_count():
    return sum(p.read_text(errors='replace').count('INCLUDE_ASM(') for p in (ROOT / 'src').glob('*.c'))


class Supervisor:
    def __init__(self, a):
        self.a = a
        self.models = a.models.split(',')
        self.run_id = stamp()
        self.logdir = Path(a.log_root or self.queue_dir() / 'supervisor') / self.run_id
        self.stop_reason = None
        self.errors = 0

    # -- runner access -------------------------------------------------
    def mx(self, *args):
        r = subprocess.run([sys.executable, MATCHING, *args], cwd=ROOT, stdin=subprocess.DEVNULL,
                           capture_output=True, text=True)
        self.log('matching ' + ' '.join(args[:2]) + ' -> rc %d %s' % (r.returncode, (r.stderr or '').strip()[-200:]))
        return r

    def queue_dir(self):
        common = subprocess.run(['git', 'rev-parse', '--git-common-dir'], cwd=ROOT, capture_output=True,
                                text=True).stdout.strip()
        return (ROOT / common).resolve().parent / 'try' / 'matching'

    def status(self):
        r = self.mx('status')
        if r.returncode:
            raise RuntimeError('status failed: ' + r.stderr)
        return json.loads(r.stdout)

    def log(self, msg):
        self.logdir.mkdir(parents=True, exist_ok=True)
        line = datetime.now().isoformat(timespec='seconds') + ' ' + msg
        with (self.logdir / 'supervisor.log').open('a') as f:
            f.write(line + '\n')
        print(line, flush=True)

    # -- gates ---------------------------------------------------------
    def inputs_dirty(self):
        out = subprocess.run(['git', 'status', '--porcelain', '--', 'src', 'include', 'config', 'tools/automatch.py',
                              'tools/match_worker.py', 'tools/cmpfn.py', 'tools/tucmp.py'],
                             cwd=ROOT, capture_output=True, text=True).stdout
        return out.strip()

    def legacy_claimed(self):
        line = next(x for x in (ROOT / 'CONTEXT.md').read_text().splitlines() if '| Match | Matching / automatch |' in x)
        return line.split('|')[-2].strip() != 'free'

    def preflight(self):
        if (self.logdir.parent / 'STOP').exists():
            return 'STOP file present at ' + str(self.logdir.parent / 'STOP')
        if self.legacy_claimed():
            return 'legacy Match row is claimed'
        if d := self.inputs_dirty():
            return 'matching inputs dirty: ' + d.replace('\n', '; ')
        busy = {t: r['status'] for t, r in self.status().items() if r['status'] in ('running', 'integrating', 'verified')}
        if busy:
            return 'queue has pending work owned elsewhere: ' + json.dumps(busy)
        return None

    # -- workers -------------------------------------------------------
    def command(self, model, prompt, scratch):
        if model == 'claude':
            return ['claude', '-p', prompt, '--model', self.a.claude_model, '--permission-mode', 'acceptEdits',
                    '--add-dir', str(scratch),
                    '--allowedTools', 'Read', 'Grep', 'Glob', 'Write', 'Edit',
                    'Bash(python3 tools/matching.py run:*)', 'Bash(python3 tools/matching.py status:*)',
                    'Bash(python3 tools/matching.py heartbeat:*)', 'Bash(MATCH_SCRATCH=*)', 'Bash(cp:*)',
                    # Edit(path) deny rules cover every file-writing tool, Write included.
                    '--disallowedTools', 'Edit(src/**)', 'Edit(include/**)', 'Edit(config/**)', 'Edit(tools/**)']
        if model == 'codex':
            return [os.environ.get('CVS2_CODEX', CODEX), 'exec', '-C', str(ROOT), '-s', 'workspace-write', prompt]
        if model.startswith('cmd:'):  # tests / custom: shell template with {target} {owner} {token} {scratch}
            return None
        raise ValueError('unknown model ' + model)

    def spawn(self, i, claim, rnd):
        model = self.models[i % len(self.models)]
        scratch = self.logdir / f'r{rnd}-w{i}'
        scratch.mkdir(parents=True, exist_ok=True)
        fields = dict(target=claim['target'], owner=claim['owner'], token=claim['token'],
                      scratch=scratch, attempts=self.a.attempts)
        cmd = self.command(model, PROMPT.format(**fields), scratch)
        if cmd is None:
            cmd = shlex.split(model[4:].format(**fields))
        log = (scratch / 'worker.log').open('w')
        proc = subprocess.Popen(cmd, cwd=ROOT, stdin=subprocess.DEVNULL, stdout=log, stderr=subprocess.STDOUT,
                                start_new_session=True)
        self.log(f'spawned {model.split(":")[0]} pid {proc.pid} for {claim["target"]} as {claim["owner"]}')
        return dict(proc=proc, log=log, path=scratch / 'worker.log', model=model.split(':')[0], **claim,
                    start=time.monotonic())

    def wait(self, workers):
        pending = list(workers)
        while pending:
            for w in list(pending):
                rc = w['proc'].poll()
                if rc is None and time.monotonic() - w['start'] > self.a.worker_timeout:
                    self.log(f'timeout: stopping own process group {w["proc"].pid} ({w["target"]})')
                    try:
                        os.killpg(w['proc'].pid, signal.SIGTERM)
                        w['proc'].wait(30)
                    except subprocess.TimeoutExpired:
                        os.killpg(w['proc'].pid, signal.SIGKILL)
                        w['proc'].wait()
                    except ProcessLookupError:
                        pass
                    rc = w['proc'].returncode
                    w['timeout'] = True
                if rc is not None:
                    w['log'].close()
                    w['rc'] = rc
                    text = w['path'].read_text(errors='replace')
                    if USAGE.search(text[-4000:]):
                        self.stop_reason = self.stop_reason or f'usage/rate limit or auth failure reported by {w["model"]} worker ({w["path"]})'
                    self.log(f'worker {w["target"]} exited rc {rc}')
                    pending.remove(w)
            if pending:
                time.sleep(self.a.poll)

    def best_run(self, target, owner):
        """Best (rank, result, draft) among this owner's scored runs; rank 0 = MATCH, None if none usable."""
        r = self.mx('status', '--target', target)
        if r.returncode:
            return None
        history = json.loads(r.stdout).get('history', [])
        starts = [i for i, h in enumerate(history) if h.get('event') == 'claimed' and h.get('owner') == owner]
        best = None
        for h in history[starts[-1] + 1:] if starts else []:
            try:
                row = json.loads(Path(h['manifest']).read_text())['candidates'][0]
            except (KeyError, IndexError, OSError, ValueError):
                continue
            result, draft = row.get('comparison_result', ''), Path(row.get('draft_path', ''))
            m = re.fullmatch(r'MATCH|diff=(\d+)', result)
            if m and draft.is_file():
                rank = int(m.group(1)) if m.group(1) else 0
                if best is None or rank < best[0]:
                    best = (rank, result, draft)
        return best

    def settle(self, workers):
        """Release claims our stopped workers left unsubmitted; return submitted MATCH targets."""
        status = self.status()
        for w in workers:
            row = status.get(w['target'], {})
            if row.get('owner') != w['owner'] or row.get('result') == 'MATCH':
                continue
            # The queue keeps the last scored run; re-score the owner's best one so it is not lost.
            best = self.best_run(w['target'], w['owner'])
            if best and best[1] != row.get('result'):
                self.log(f'{w["target"]}: last run {row.get("result")}, re-scoring best {best[1]} {best[2]}')
                self.mx('run', w['target'], '--owner', w['owner'], '--token', w['token'], '--draft', str(best[2]))
            w['best'] = best
        status = self.status()
        ready = []
        for w in workers:
            row = status.get(w['target'], {})
            if row.get('owner') != w['owner']:
                continue
            if row['status'] == 'submitted' and row.get('result') == 'MATCH':
                ready.append(w)
            elif row['status'] in ('claimed', 'blocked', 'running', 'submitted'):
                why = 'timed out' if w.get('timeout') else f'exited rc {w["rc"]}'
                best = w.get('best')
                note = f'best {best[1]} draft {best[2]}' if best else f'last result {row.get("result")}, no scored draft'
                self.mx('recover', w['target'], '--expected-owner', w['owner'], '--reason',
                        f'supervisor {self.run_id}: worker process {w["proc"].pid} {why}; {note}; '
                        f'retained log {w["path"]}')
        return ready

    # -- integration ---------------------------------------------------
    def integrate(self, w):
        owner = 'sup-' + self.run_id + '-integrator'
        for attempt in range(self.a.busy_retries + 1):
            r = self.mx('integrate', w['target'], '--owner', owner)
            if r.returncode == 0:
                break
            if BUSY in r.stderr and attempt < self.a.busy_retries:
                time.sleep(self.a.busy_wait * (attempt + 1))
                continue
            self.log(f'integration of {w["target"]} failed: {r.stderr.strip()[-300:]}')
            self.errors += 1
            return False
        tu, fn = w['target'].split('/')
        return self.commit(w, tu, fn)

    def commit(self, w, tu, fn):
        src = f'src/{tu}.c'
        # The commit is path-limited; only other changed matching inputs need a human.
        changed = subprocess.run(['git', 'diff', '--name-only', '--', 'src', 'include', 'config'], cwd=ROOT,
                                 capture_output=True, text=True).stdout.split()
        if changed != [src]:
            self.stop_reason = f'verified {w["target"]} but unexpected changes {changed}; left for manual review'
            return False
        after = include_asm_count()
        msg = (f'Match: {fn}, +1 matched ({after + 1} -> {after} INCLUDE_ASM)\n\n'
               f'Supervisor {self.run_id}, worker {w["owner"]}; full-byte/coverage verified by tools/matching.py.\n\n'
               f'Co-Authored-By: {TRAILER.get(w["model"], TRAILER["claude"])}')
        for args in (['tools/check_commit.sh'], ['git', 'commit', '-q', '-m', msg, '--', src]):
            r = subprocess.run(args, cwd=ROOT, capture_output=True, text=True)
            if r.returncode:
                self.stop_reason = f'{args[0]} failed for {w["target"]}: {(r.stdout + r.stderr)[-300:]}'
                return False
        head = subprocess.run(['git', 'rev-parse', 'HEAD'], cwd=ROOT, capture_output=True, text=True).stdout.strip()
        r = self.mx('finish', w['target'], '--commit', head)
        if r.returncode:
            self.stop_reason = f'finish failed for {w["target"]} at {head}: {r.stderr.strip()}'
            return False
        self.log(f'integrated {w["target"]} in {head[:7]}')
        self.accepted.append(w['target'])
        return True

    # -- rounds --------------------------------------------------------
    def round(self, rnd):
        avail = sum(r['status'] == 'available' for r in self.status().values())
        if avail < self.a.workers:
            self.mx('seed', '--limit', str(max(self.a.workers * 3, 10)))
        workers = []
        for i in range(self.a.workers):
            owner = f'sup-{self.run_id}-r{rnd}-w{i}-{self.models[i % len(self.models)].split(":")[0]}'
            r = self.mx('claim', '--owner', owner)
            if r.returncode:
                break
            workers.append(self.spawn(i, json.loads(r.stdout), rnd))
        if not workers:
            self.stop_reason = 'no claimable work'
            return
        self.wait(workers)
        if d := self.inputs_dirty():
            self.stop_reason = 'a worker changed matching inputs; nothing integrated: ' + d.replace('\n', '; ')
            return
        for w in self.settle(workers):
            if self.stop_reason and 'usage' not in self.stop_reason:
                break
            self.integrate(w)
        if self.errors >= self.a.max_errors:
            self.stop_reason = self.stop_reason or f'{self.errors} integration errors'

    def main(self):
        self.accepted = []
        self.log(f'supervisor {self.run_id}: workers {self.a.workers} models {self.models} rounds {self.a.rounds}')
        for rnd in range(1, self.a.rounds + 1):
            if why := self.preflight():
                self.stop_reason = why
                break
            if self.a.dry_run:
                self.log(f'dry run: would claim {self.a.workers} targets; example command:')
                self.log(' '.join(shlex.quote(x) for x in (self.command(self.models[0], '<prompt>', self.logdir) or [self.models[0]])))
                break
            self.round(rnd)
            if self.stop_reason:
                break
        self.log(f'done: accepted {self.accepted}; stop: {self.stop_reason or "rounds complete"}; logs {self.logdir}')
        return 0 if not self.stop_reason or self.stop_reason == 'no claimable work' or self.a.dry_run else 1


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--workers', type=int, default=3)
    ap.add_argument('--models', default='claude', help='comma list cycled per worker: claude, codex, or cmd:TEMPLATE')
    ap.add_argument('--claude-model', default='sonnet')
    ap.add_argument('--rounds', type=int, default=1)
    ap.add_argument('--attempts', type=int, default=6, help='scored runs per worker (prompt instruction)')
    ap.add_argument('--worker-timeout', type=float, default=1800)
    ap.add_argument('--poll', type=float, default=5)
    ap.add_argument('--busy-retries', type=int, default=3)
    ap.add_argument('--busy-wait', type=float, default=30)
    ap.add_argument('--max-errors', type=int, default=3)
    ap.add_argument('--log-root', help='default: try/matching/supervisor (STOP file lives there)')
    ap.add_argument('--dry-run', action='store_true')
    return Supervisor(ap.parse_args(argv)).main()


if __name__ == '__main__':
    sys.exit(main())
