#!/usr/bin/env python3
"""Bounded matching supervisor over tools/matching.py. See docs/parallel-matching.md.

One process is the integration coordinator. Each bounded wave claims distinct queue
targets, runs deterministic preflights, starts related batches in model workers
(claude -p / codex exec), refills idle slots, then recovers claims its own stopped
workers left unsubmitted, then integrates MATCH submissions serially through the
runner and commits each verified source path-limited. It never steals claims,
never kills anything but its own worker groups, and stops on usage/rate-limit
output, dirty matching inputs, repeated errors, a STOP file, --rounds, the
--duration/--until deadline, or --usage-stop via --usage-cmd.
"""
import argparse
import hashlib
import xplat
from datetime import datetime, timedelta
import json
import os
from pathlib import Path
import re
import shlex
import signal
import subprocess
import sys
import time
import uuid
import scratch_runs

ROOT = Path(__file__).resolve().parent.parent
MATCHING = os.environ.get('CVS2_MATCHING', str(ROOT / 'tools/matching.py'))
CODEX = '/Applications/ChatGPT.app/Contents/Resources/codex-cli/CodexCLI.app/Contents/MacOS/codex'
# CLI limit/auth messages only: bare 'rate limit', 'quota' or a decimal 429 also occur in worker
# text (code, comments), so 429 needs an HTTP/status context and quota an 'exceeded'.
USAGE = re.compile(r'usage limit|rate.?limit (?:reached|exceeded)|quota exceeded|exceeded (?:your )?(?:current )?quota|'
                   r'hit your limit|limit reached|too many requests|(?:http|status)\W{0,3}429\b|'
                   r'failed to authenticate|not logged in|session expired', re.I)
BUSY = 'lock busy'
MCP_NAME = 'cvs2-matching'
MCP_TOOLS = ('get_target_bundle', 'run', 'status', 'heartbeat')  # tools/match_mcp.py TOOLS


def claude_trailer(model):
    """Co-author for --claude-model: an alias (sonnet) or id (claude-opus-5-5) -> 'Claude Opus 5.5'."""
    m = re.fullmatch(r'(?:claude-)?([a-z]+)(?:-(\d+)-(\d+))?(?:-\d{8})?', model)
    if not m:
        return f'Claude ({model}) <noreply@anthropic.com>'
    version = f'{m.group(2)}.{m.group(3)}' if m.group(2) else '5.5'  # alias: current family
    return f'Claude {m.group(1).capitalize()} {version} <noreply@anthropic.com>'

# R184: identical for every worker in a run (cacheable prefix); per-TU family context follows, assignments last.
STATIC_PROMPT = (
    'You are one bounded matching worker for the CvS2 decomp with the fixed assignments listed at the end. '
    'Read docs/matching-worker.md only for operating instructions; do not load CONTEXT.md, HISTORY.md or the full '
    'matching manual. Use the cvs2-matching MCP tools (get_target_bundle, run, status, heartbeat) when they are '
    'available, otherwise the CLI commands in the guide. Process assignments sequentially, reusing relevant '
    'declarations and compiler observations. Never choose or claim more work. Each target has its own token, '
    'scratch directory and remaining scored-attempt limit, and the runner refuses runs past it. If an assignment '
    'has a manifest, the coordinator already ran its baseline: do not run it again; inspect the manifest/best draft '
    'and score further drafts with an absolute draft path. Without a manifest, run its baseline once first. Write '
    'candidate files only in that target\'s scratch directory. Stop each target at MATCH or its limit; stop the '
    'whole batch on infrastructure failure. Heartbeat every unfinished claim between targets. tried_hypotheses '
    'lists ideas earlier visits tried without reaching MATCH: do not repeat them. Finish with one line per target: '
    'RESULT <target> <MATCH|diff=N|blocked> <hypotheses tried; best draft/manifest path>.')



STOP_CODES = (  # R183: first matching prefix wins; distinct codes for the runs table and summary.json
    ('usage/rate limit', 'rate-limit'), ('rate limit status', 'rate-limit'), ('yield:', 'yield'), ('no claimable work (pool exhausted', 'pool-exhausted'), ('no claimable work', 'no-work'),
    ('weekly usage check failed', 'usage-check-failed'), ('weekly usage', 'weekly-usage'),
    ('usage check failed', 'usage-check-failed'), ('five-hour usage', 'five-hour-usage'),
    ('usage threshold', 'five-hour-usage'), ('every model at or over', 'five-hour-usage'), ('usage gate', 'five-hour-usage'),
    ('deadline reached', 'deadline'), ('STOP file', 'stop-file'), ('matching inputs dirty', 'inputs-dirty'),
    ('a worker changed matching inputs', 'inputs-dirty'), ('matching inputs changed during the run', 'inputs-dirty'), ('legacy Match row', 'row-claimed'),
    ('queue has pending work', 'queue-busy'))


# R185: stops after which pending MATCHes are still integrated (anything else releases them).
SAFE_STOPS = {'rounds-complete', 'yield', 'pool-exhausted', 'no-work', 'weekly-usage', 'five-hour-usage', 'deadline',
              'stop-file', 'rate-limit', 'usage-check-failed'}


def stop_code(reason):
    if not reason:
        return 'rounds-complete'
    return next((code for prefix, code in STOP_CODES if reason.startswith(prefix)), 'error')


def worker_usage(path):
    """Keep CLI counters separate: Codex's aggregate is not itemized billing."""
    text = path.read_text(errors='replace')
    for line in reversed(text.splitlines()):
        if line.startswith('{'):
            try:
                e = json.loads(line)
            except ValueError:
                continue
            if e.get('type') == 'result':
                return dict(claude_usage=e.get('usage'), claude_cost_usd=e.get('total_cost_usd'))
    m = re.search(r'tokens used\s*\n([\d,]+)', text)
    return dict(codex_reported_tokens=int(m[1].replace(',', ''))) if m else {}


def own_output(text):
    """R193: the worker's log minus stream-json `user` events (tool results). Files a worker reads,
    such as a compile-blocked preflight.log, quote failure phrases that are not the worker's own."""
    keep = []
    for line in text.splitlines():
        if line.startswith('{'):
            try:
                if json.loads(line).get('type') == 'user':
                    continue
            except (ValueError, AttributeError):
                pass
        keep.append(line)
    return '\n'.join(keep)


MATCHING_INPUT_PREFIXES = ('src/', 'include/', 'config/', 'tools/', '.githooks/')
MATCHING_INPUT_FILES = ('configure.py', 'docs/matching-worker.md')


def matching_input(path):
    """R194: True for a repo path that matching, the ELF build or the runner reads."""
    path = path.strip().strip('"')
    return path in MATCHING_INPUT_FILES or path.startswith(MATCHING_INPUT_PREFIXES)


def failure_reason(text, rc):
    if why := limit_reason(text):
        return why
    text = own_output(text)
    # A process that cannot start must not be treated as a difficult C candidate.
    patterns = ('failed to initialize in-process', 'model is not supported', 'model not found',
                'does not exist or you do not have access', 'known-good compiler/decompiler smoke failed',
                'worker failed; inspect retained log', 'owner/token mismatch')
    if any(p in text.lower() for p in patterns):
        return 'worker infrastructure failure'
    return f'worker process failed rc {rc}' if rc else None


def write_json(path, value):
    path.parent.mkdir(parents=True, exist_ok=True)
    tmp = path.with_name(path.name + '.' + uuid.uuid4().hex + '.tmp')
    tmp.write_text(json.dumps(value, indent=2) + '\n')
    os.replace(tmp, path)


def stamp():
    return datetime.now().strftime('%Y%m%d-%H%M%S-%f')


def include_asm_count():
    """Game-code INCLUDE_ASM only (library/SDK TUs per config/library_tus.txt stay asm and are not counted)."""
    from library import is_library_tu
    return sum(p.read_text(errors='replace').count('INCLUDE_ASM(') for p in (ROOT / 'src').glob('*.c')
               if not is_library_tu(p.stem))


def hhmm(text):
    """argparse type for --until: 24-hour HH:MM (TD-049)."""
    m = re.fullmatch(r'(\d{1,2}):(\d{2})', text)
    if not m or int(m.group(1)) > 23 or int(m.group(2)) > 59:
        raise argparse.ArgumentTypeError(f'expected HH:MM (00:00-23:59), got {text!r}')
    return text


def deadline(duration, until):
    ends = []
    if duration:
        ends.append(time.time() + duration * 60)
    if until:
        h, m = map(int, until.split(':'))
        t = datetime.now().replace(hour=h, minute=m, second=0, microsecond=0)
        ends.append((t if t > datetime.now() else t + timedelta(days=1)).timestamp())
    return min(ends) if ends else None


def codex_percent(sessions):
    """Latest Codex five-hour used_percent from its rollout logs; 0 once that window has reset."""
    for f in sorted(sessions.glob('*/*/*/rollout-*.jsonl'), key=lambda f: f.stat().st_mtime, reverse=True)[:3]:
        for line in reversed(f.read_text(errors='replace').splitlines()):
            if '"rate_limits"' not in line:
                continue
            try:
                e = json.loads(line)
            except ValueError:
                continue
            stack = [e]
            while stack:  # rate_limits nesting differs between event types
                x = stack.pop()
                if isinstance(x, dict):
                    primary = (x.get('rate_limits') or {}).get('primary') if isinstance(x.get('rate_limits'), dict) else None
                    if primary and 'used_percent' in primary:
                        return 0.0 if primary.get('resets_at', 1e18) < time.time() else float(primary['used_percent'])
                    stack.extend(x.values())
                elif isinstance(x, list):
                    stack.extend(x)
    return None


def worker_cost(path):
    """total_cost_usd from a claude stream-json result event (0 when absent)."""
    for line in reversed(path.read_text(errors='replace').splitlines()):
        if '"total_cost_usd"' in line:
            try:
                return float(json.loads(line).get('total_cost_usd') or 0)
            except ValueError:
                return 0.0
    return 0.0


def limit_reason(text):
    """Why a worker log says to stop: claude stream-json events, else plain-text tail (codex)."""
    events = []
    for line in text.splitlines():
        if line.startswith('{'):
            try:
                events.append(json.loads(line))
            except ValueError:
                pass
    if events:
        for e in events:
            info = e.get('rate_limit_info') or {}
            # Deliberately conservative: every status but 'allowed' stops, including
            # 'allowed_warning' (near the limit) as well as 'rejected'; the plan limit is shared.
            if e.get('type') == 'rate_limit_event' and info.get('status', 'allowed') != 'allowed':
                return 'rate limit status %s (%s)' % (info.get('status'), info.get('rateLimitType'))
            if e.get('type') == 'result' and e.get('is_error') and USAGE.search(str(e.get('result', ''))):
                return 'usage/rate limit or auth failure'
        return None
    return 'usage/rate limit or auth failure' if USAGE.search(text[-4000:]) else None


class Supervisor:
    def __init__(self, a):
        self.a = a
        self.models = a.models.split(',')
        self.active = list(self.models)  # models still under --usage-stop this round
        self.claude_cost, self.claude_workers = 0.0, 0  # finished claude workers, for the reserve
        self.run_id = stamp()
        self.logdir = Path(a.log_root or self.queue_dir() / 'supervisor') / self.run_id
        self.stop_reason = None
        self.errors = 0
        self.deadline = deadline(a.duration, a.until)
        self.started = time.monotonic()
        self.completed, self.processes = [], []
        self.accepted = []
        self.commits = []  # R188: integration commits of this run
        self.pending = []  # R185: submitted MATCHes waiting for one batched integration
        self.model_visits = []  # R183: True per model-worked target visit that reached MATCH
        self.pool_empty = False

    # -- runner access -------------------------------------------------
    def band_routing(self):
        """R181: models only get 0 < best diff <= --max-diff unless exact --target or --any-diff is given."""
        return not self.a.target and not self.a.any_diff

    def mx(self, *args):
        r = subprocess.run([sys.executable, MATCHING, *args], cwd=ROOT, stdin=subprocess.DEVNULL,
                           capture_output=True, text=True, env=dict(os.environ, MATCH_RUN_ROOT=str(self.logdir), MATCH_SCRATCH=str(self.logdir / 'cache')))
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
        # R194: only paths that feed matching, the build or the runner count (C inputs, headers,
        # config, runner code, hooks, worker rules), so Port/Docs sessions can share the checkout.
        r = subprocess.run(['git', 'status', '--porcelain', '--untracked-files=normal'],
                           cwd=ROOT, capture_output=True, text=True)
        if r.returncode:
            return 'git status failed: ' + (r.stderr.strip() or str(r.returncode))
        return '\n'.join(line for line in r.stdout.splitlines()
                         if any(matching_input(p) for p in line[3:].strip('"').split(' -> ')))

    def legacy_claimed(self):
        line = next((x for x in (ROOT / 'CONTEXT.md').read_text().splitlines()
                     if '| Match | Matching / automatch |' in x), None)
        if line is None:
            raise ValueError('CONTEXT.md has no "| Match | Matching / automatch |" ownership row')
        # R187: the row's own holder (tools/match_autopilot.py) runs the supervisor through MATCH_ROW_OWNER.
        return line.split('|')[-2].strip() != 'free' and line.split('|')[-3].strip() != os.environ.get('MATCH_ROW_OWNER')

    def usage_percent(self, cmd=None):
        r = subprocess.run(cmd or self.a.usage_cmd, shell=True, cwd=ROOT, stdin=subprocess.DEVNULL,
                           capture_output=True, text=True, timeout=60)
        m = re.search(r'\d+(\.\d+)?', r.stdout)
        if r.returncode or not m:
            raise RuntimeError('usage command gave no percentage: ' + (r.stdout + r.stderr)[-200:])
        return float(m.group())

    def model_percent(self, model):
        """Five-hour usage percent for a model, or None when unknown."""
        if model == 'codex':
            return codex_percent(Path(self.a.codex_sessions).expanduser())
        if model == 'claude' and self.a.claude_start_pct is not None and self.a.claude_pct_per_usd:
            # Cost lands only at worker exit: reserve this round's workers at the average so far.
            n = self.claude_workers
            reserve = self.a.workers * self.claude_cost / n if n else 0.0
            return self.a.claude_start_pct + (self.claude_cost + reserve) * self.a.claude_pct_per_usd
        return None

    def unbounded(self):
        """True when nothing but per-model usage would end the run."""
        return not (self.a.rounds or self.deadline or self.a.usage_cmd or getattr(self.a, 'weekly_cmd', None))

    def weekly_over(self):
        """R183: None while under --weekly-stop; else the stop reason. A bad reading stops the run."""
        if not getattr(self.a, 'weekly_cmd', None):
            return None
        try:
            pct = self.usage_percent(self.a.weekly_cmd)
        except (RuntimeError, subprocess.TimeoutExpired) as exc:
            return 'weekly usage check failed, stopping to be safe: %s' % exc
        self.log('weekly usage %.0f%% (stop at %.0f%%)' % (pct, self.a.weekly_stop))
        return 'weekly usage %.0f%% >= %.0f%%' % (pct, self.a.weekly_stop) if pct >= self.a.weekly_stop else None

    def yield_low(self):
        """R183: stop reason when the last --yield-window model visits produced no MATCH."""
        n = self.a.yield_window
        if n and len(self.model_visits) >= n and not any(self.model_visits[-n:]):
            return f'yield: no MATCH in the last {n} model visits'
        return None

    def gate_models(self):
        """Drop models at or over --usage-stop; return a stop reason when none remain."""
        active = []
        for model in self.models:
            pct = self.model_percent(model.split(':')[0])
            if pct is None:
                if self.unbounded():
                    # Usage is this run's only limit: unknown counts as over.
                    self.log('%s five-hour usage unknown; dropped (no other limit)' % model)
                else:
                    active.append(model)
                continue
            self.log('%s five-hour usage %.0f%% (stop at %.0f%%)' % (model, pct, self.a.usage_stop))
            if pct < self.a.usage_stop:
                active.append(model)
        self.active = active
        if not active:
            return 'every model at or over %.0f%% five-hour usage' % self.a.usage_stop
        return None

    def preflight(self):
        if self.deadline and self.deadline - time.time() < self.a.min_round:
            return 'deadline reached (%s)' % datetime.fromtimestamp(self.deadline).strftime('%H:%M')
        if self.a.usage_cmd:
            try:
                pct = self.usage_percent()
            except (RuntimeError, subprocess.TimeoutExpired) as exc:
                return 'usage check failed, stopping to be safe: %s' % exc
            self.log('five-hour usage %.0f%% (stop at %.0f%%)' % (pct, self.a.usage_stop))
            if pct >= self.a.usage_stop:
                return 'five-hour usage %.0f%% >= %.0f%%' % (pct, self.a.usage_stop)
        if why := self.weekly_over():
            return why
        if why := self.gate_models():
            return why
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
            # R184: no Bash. Scoring/heartbeat only through the cvs2-matching MCP server (claim-checked, drafts
            # confined to this run's folder); reads are read-only tools; writes only in this worker's scratch.
            run_root = getattr(self, 'logdir', scratch.parent).resolve()
            mcp = {'mcpServers': {MCP_NAME: {'command': sys.executable,
                                             'args': [str(ROOT / 'tools/match_mcp.py'), '--scratch-root', str(run_root)]}}}
            cmd = ['claude', '-p', prompt, '--model', self.a.claude_model, '--permission-mode', 'dontAsk',
                   '--setting-sources', '', '--tools', 'Read,Grep,Glob,Write,Edit',
                   '--mcp-config', json.dumps(mcp), '--strict-mcp-config',
                   # stream-json carries rate_limit_event status (five_hour allowed/...) for the usage stop.
                   '--output-format', 'stream-json', '--verbose',
                   # the shared run folder, not the worker's own, keeps the system prompt identical across workers
                   '--add-dir', str(run_root), '--exclude-dynamic-system-prompt-sections',
                   '--max-turns', str(getattr(self.a, 'worker_max_turns', 60))]
            if getattr(self.a, 'worker_budget_usd', 0):
                cmd += ['--max-budget-usd', '%g' % self.a.worker_budget_usd]
            return cmd + ['--allowedTools', 'Read', 'Grep', 'Glob',
                          # Edit(path) governs Write too; // anchors at the filesystem root.
                          'Edit(/' + str(scratch.resolve()) + '/**)',
                          *(f'mcp__{MCP_NAME}__{t}' for t in MCP_TOOLS),
                          # Edit(path) deny rules cover every file-writing tool, Write included.
                          '--disallowedTools', 'Bash', 'Edit(src/**)', 'Edit(include/**)', 'Edit(config/**)',
                          'Edit(tools/**)']
        if model == 'codex':
            return [os.environ.get('CVS2_CODEX', CODEX), 'exec', '-C', str(ROOT), '-s', 'workspace-write',
                    '-m', self.a.codex_model, '-c', 'model_reasoning_effort=' + json.dumps(self.a.codex_effort), prompt]
        if model.startswith('cmd:'):  # tests / custom: shell template with {target} {owner} {token} {scratch}
            return None
        raise ValueError('unknown model ' + model)

    def spawn(self, i, claim, rnd, assignments=None):
        model = self.active[i % len(self.active)]
        scratch = self.logdir / f'r{rnd}-w{i}'
        scratch.mkdir(parents=True, exist_ok=True)
        fields = dict(target=claim['target'], owner=claim['owner'], token=claim['token'],
                      scratch=scratch, attempts=self.a.attempts)
        assignments = assignments or [claim]
        fields['assignments'] = str(scratch / 'assignments.json')
        assignment_rows = [{**{k: c.get(k) for k in ('target', 'owner', 'token', 'scratch',
                           'remaining_attempts', 'manifest', 'best_draft', 'previous_evidence',
                           'retry_reason')}, **({'tried_hypotheses': c['hypotheses']} if c.get('hypotheses') else {})}
                           for c in assignments]
        write_json(Path(fields['assignments']), assignment_rows)
        # R184: static instructions first (byte-identical across the run), then per-TU family context, then
        # the assignment block, so workers share the longest possible cached prefix.
        parts = [STATIC_PROMPT]
        metrics = dict(prompt_mode='assignments', assignment_count=len(assignments))
        if getattr(self.a, 'family_prompts', False):
            from match_family import context
            try:
                evidence, metrics = context(assignments)
            except (OSError, ValueError, TypeError, KeyError) as exc:
                metrics['context_unavailable'] = str(exc)
                self.log('family context unavailable; retaining assignment prompt: ' + str(exc))
            else:
                parts.append(evidence)
        parts.append('ASSIGNMENTS (JSON):\n' + json.dumps(assignment_rows, indent=2))
        prompt = '\n\n'.join(parts)
        metrics['static_prefix_sha256'] = hashlib.sha256(STATIC_PROMPT.encode()).hexdigest()
        metrics['prompt_chars'] = len(prompt)
        write_json(scratch / 'prompt-metrics.json', metrics)
        (scratch / 'prompt.txt').write_text(prompt)
        cmd = self.command(model, prompt, scratch)
        if cmd is None:
            # split first: substituted paths (scratch under the repo root) may contain spaces
            cmd = [arg.format(**fields) for arg in shlex.split(model[4:])]
        log = (scratch / 'worker.log').open('w')
        try:
            proc = subprocess.Popen(cmd, cwd=ROOT, stdin=subprocess.DEVNULL, stdout=log, stderr=subprocess.STDOUT,
                                    **xplat.group_kwargs())
        except OSError:
            log.close()
            raise
        self.log(f'spawned {model.split(":")[0]} pid {proc.pid} for {claim["target"]} as {claim["owner"]}')
        limit = self.a.worker_timeout
        if self.deadline:
            limit = max(min(limit, self.deadline - time.time()), 1)
        return {**claim, 'proc': proc, 'log': log, 'path': scratch / 'worker.log', 'model': model.split(':')[0],
                'prompt_metrics': metrics, 'assignments': assignments, 'start': time.monotonic(), 'limit': limit}

    def wait(self, workers, refill=None, queued=None):
        pending = list(workers)
        last_heartbeat = time.monotonic()
        stop, stopped = self.logdir.parent / 'STOP', False
        while pending:
            if not stopped and stop.exists():
                # Manual stop mid-round: end workers through the timeout path below.
                stopped = True
                self.stop_reason = self.stop_reason or 'STOP file present at ' + str(stop)
                self.log('STOP file seen during round; stopping workers')
                for w in pending:
                    w['limit'] = 0
            for w in list(pending):
                rc = w['proc'].poll()
                if rc is None and time.monotonic() - w['start'] > w['limit']:
                    self.log(f'timeout: stopping own process group {w["proc"].pid} ({w["target"]})')
                    try:
                        xplat.killpg(w['proc'].pid, signal.SIGTERM)
                        w['proc'].wait(30)
                    except subprocess.TimeoutExpired:
                        try:
                            xplat.killpg(w['proc'].pid, xplat.SIGKILL)
                        except ProcessLookupError:  # group exited between SIGTERM and SIGKILL
                            pass
                        w['proc'].wait()
                    except ProcessLookupError:
                        pass
                    rc = w['proc'].returncode
                    w['timeout'] = True
                if rc is not None:
                    w['log'].close()
                    w['rc'] = rc
                    if w['model'] == 'claude':
                        self.claude_cost += worker_cost(w['path'])
                        self.claude_workers += 1
                    text = w['path'].read_text(errors='replace')
                    if why := failure_reason(text, 0 if w.get('timeout') else rc):
                        self.stop_reason = self.stop_reason or f'{why} reported by {w["model"]} worker ({w["path"]})'
                    w['usage'] = worker_usage(w['path'])
                    self.processes.append(dict(targets=[c['target'] for c in w.get('assignments', [w])],
                                               model=w['model'], worker_model=(self.a.codex_model if w['model'] == 'codex'
                                                   else self.a.claude_model if w['model'] == 'claude' else 'custom'),
                                               log=str(w['path']), rc=rc, prompt_metrics=w.get('prompt_metrics', {}),
                                               seconds=round(time.monotonic() - w['start'], 3), **w['usage']))
                    self.log(f'worker {w["target"]} exited rc {rc}')
                    pending.remove(w)
            # Observe every completion/error before replenishing; never integrate while readers run.
            if refill and not self.stop_reason:
                while len(pending) < self.a.workers:
                    w = refill()
                    if w is None:
                        break
                    workers.append(w)
                    pending.append(w)
            if time.monotonic() - last_heartbeat >= 30:
                claims = [c for w in pending for c in w.get('assignments', [w])]
                claims += [c for _, batch in queued or [] for c in batch]
                for c in claims:
                    r = self.mx('heartbeat', c['target'], '--owner', c['owner'], '--token', c['token'])
                    if r.returncode:
                        self.stop_reason = self.stop_reason or 'batch heartbeat rejected; inspect queue ownership'
                last_heartbeat = time.monotonic()
            if pending:
                time.sleep(self.a.poll)

    def best_run(self, target, owner=None):
        """Best (rank, result, draft) among this owner's scored runs; rank 0 = MATCH, None if none usable."""
        r = self.mx('status', '--target', target)
        if r.returncode:
            return None
        history = json.loads(r.stdout).get('history', [])
        starts = [i for i, h in enumerate(history) if h.get('event') == 'claimed' and h.get('owner') == owner]
        best = None
        for h in (history[starts[-1] + 1:] if starts else ([] if owner else history)):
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
                self.mx('recover', w['target'], '--expected-owner', w['owner'],
                        *(['--force'] if w.get('proc') is None or w['proc'].poll() is not None else []), '--reason',
                        f'supervisor {self.run_id}: worker {why}; {note}; '
                        f'retained log {w["path"]}')
        for w in workers:
            best = w.get('best') or self.best_run(w['target'], w['owner'])
            text = w['path'].read_text(errors='replace') if w['path'].exists() else ''
            lines = [line for line in text.splitlines() if line.startswith('RESULT ' + w['target'] + ' ')]
            # Claude stream JSON carries RESULT inside the result message.
            if not lines:
                lines = re.findall(r'RESULT ' + re.escape(w['target']) + r' [^\n\\"]+', text)
            evidence = dict(target=w['target'], result=best[1] if best else status.get(w['target'], {}).get('result'),
                            best_draft=str(best[2]) if best else None, worker_log=str(w['path']),
                            summary=lines[-1][-1600:] if lines else f'worker exited rc {w["rc"]}',
                            model=w['model'], preflight=w.get('preflight', False))
            if w.get('evidence'):
                write_json(Path(w['evidence']), evidence)
            visit = self.close_visit(w, lines[-1][len('RESULT ' + w['target']):].strip() if lines else '')
            if visit:
                evidence['visit'] = visit
            self.completed.append(evidence)
        return ready

    def close_visit(self, w, hypotheses):
        """R182: record best diff after, hypotheses and this target's token share; the queue parks no-progress."""
        usage, share = w.get('usage') or {}, max(w.get('shared_by') or 1, 1)
        args = ['visit', w['target'], '--run', self.run_id, '--hypotheses', hypotheses[:400],
                '--max-visits', str(self.a.max_visits), '--model', w.get('model') or 'preflight']
        cu = usage.get('claude_usage') or {}
        if cu:
            tin = sum(cu.get(k) or 0 for k in ('input_tokens', 'cache_read_input_tokens', 'cache_creation_input_tokens'))
            args += ['--tokens-in', str(tin // share), '--tokens-out', str((cu.get('output_tokens') or 0) // share),
                     '--cache-read', str((cu.get('cache_read_input_tokens') or 0) // share)]
        elif usage.get('codex_reported_tokens') is not None:
            args += ['--tokens-in', str(usage['codex_reported_tokens'] // share)]  # Codex: aggregate only
        if usage.get('claude_cost_usd') is not None:
            args += ['--cost', '%.6f' % (usage['claude_cost_usd'] / share)]
        r = self.mx(*args)
        try:
            return json.loads(r.stdout) if r.returncode == 0 else None
        except ValueError:
            return None

    # -- integration (R185: batched) ----------------------------------
    def release(self, ws, why):
        """Leave no submitted MATCH orphaned: release each with its draft for a later run."""
        for w in ws:
            self.mx('recover', w['target'], '--expected-owner', w['owner'], '--reason',
                    f'supervisor {self.run_id}: {why}; MATCH draft in log {w["path"]}')

    def flush(self, why='batch'):
        """R185: integrate every pending MATCH with one integrate-batch (one gate build unless one fails)."""
        ws, self.pending = self.pending, []
        if not ws:
            return
        tus = {w['target']: (ROOT / 'src' / (w['target'].split('/')[0] + '.c')) for w in ws}
        if len(ws) > 1:
            try:
                import automatch as am
                am._DATA.clear()
                tables = any(am._fn_tables(tus[w['target']].read_text(), w['target'].split('/')[1]) for w in ws)
            except (OSError, ImportError, AttributeError):
                tables = False
            if tables:  # switch-table candidates integrate as singletons (matching.py rule)
                for w in ws:
                    self.pending = [w]
                    self.flush(why)
                return
        self.log(f'integrating {len(ws)} MATCH(es) as one batch ({why})')
        owner = 'sup-' + self.run_id + '-integrator'
        targets = [w['target'] for w in ws]
        for attempt in range(self.a.busy_retries + 1):
            r = self.mx('integrate-batch', *targets, '--owner', owner)
            if r.returncode == 0:
                break
            if BUSY in r.stderr and attempt < self.a.busy_retries:
                time.sleep(self.a.busy_wait * (attempt + 1))
                continue
            self.log(f'batch integration failed: {r.stderr.strip()[-300:]}')
            self.errors += 1
            self.release(ws, 'batch integration failed')
            return
        try:
            out = json.loads(r.stdout.split('\nCommit')[0])
        except ValueError:
            self.stop_reason = 'integrate-batch printed no result; inspect the queue (verified tasks may be pending)'
            return
        verified = [w for w in ws if w['target'] in out.get('verified', [])]
        for t, why in {**out.get('rejected', {}), **out.get('skipped', {})}.items():
            self.log(f'{t}: not integrated: {str(why)[-200:]}')
        self.release([w for w in ws if w['target'] in out.get('skipped', {})], 'skipped by integrate-batch')
        self.errors += len(out.get('rejected', {}))
        if verified:
            self.commit_batch(verified, out.get('commit_paths') or [])

    def commit_batch(self, ws, paths):
        tus = sorted({f'src/{w["target"].split("/")[0]}.c' for w in ws} | set(paths))
        # The commit is path-limited; any other changed matching input needs a human.
        changed = subprocess.run(['git', 'diff', '--name-only', '--', 'src', 'include', 'config'], cwd=ROOT,
                                 capture_output=True, text=True).stdout.split()
        if not set(changed) <= set(tus):
            self.stop_reason = f'verified {[w["target"] for w in ws]} but unexpected changes {changed}; left for manual review'
            return False
        after = include_asm_count()
        before = after + len(ws)
        models = sorted({w['model'] for w in ws})
        trailers = '\n'.join(dict.fromkeys(
            f'Co-Authored-By: {("Codex " + self.a.codex_model + " <noreply@openai.com>") if m == "codex" else claude_trailer(self.a.claude_model)}'
            for m in models))
        msg = (f'Match: {len(ws)} via supervisor batch, +{len(ws)} matched ({after} game INCLUDE_ASM)\n\n'
               f'{before} -> {after} game INCLUDE_ASM: ' + ', '.join(w['target'].split('/')[1] for w in ws)
               + f'.\nSupervisor {self.run_id}; integrate-batch verified (TU re-score, byte-identical ninja, coverage).\n\n'
               + trailers)
        for args in (['tools/check_commit.sh'], ['git', 'commit', '-q', '-m', msg, '--', *tus]):
            r = subprocess.run(args, cwd=ROOT, capture_output=True, text=True)
            if r.returncode:
                self.stop_reason = f'{args[0]} failed for {[w["target"] for w in ws]}: {(r.stdout + r.stderr)[-300:]}'
                return False
        head = subprocess.run(['git', 'rev-parse', 'HEAD'], cwd=ROOT, capture_output=True, text=True).stdout.strip()
        for w in ws:
            r = self.mx('finish', w['target'], '--commit', head)
            if r.returncode:
                self.stop_reason = f'finish failed for {w["target"]} at {head}: {r.stderr.strip()}'
                return False
            self.accepted.append(w['target'])
        self.commits.append(head)
        self.log(f'integrated {len(ws)} in {head[:7]}')
        return True

    # -- rounds --------------------------------------------------------
    def prepare(self, claim, model):
        """Zero-model baseline and prior best; all writes still go through the queue runner."""
        claim.update(proc=None, rc=0, model=model.split(':')[0], preflight=True,
                     path=Path(claim['scratch']) / 'preflight.log')
        if not self.a.preflight:
            return True
        best = self.best_run(claim['target'])
        args = ['run', claim['target'], '--owner', claim['owner'], '--token', claim['token']]
        if best:
            args += ['--draft', str(best[2])]
        else:
            # R191: old run manifests sit in cleaned-up temp folders; re-score the DB's retained best
            # draft instead of falling back to fresh m2c (which left workers with no draft at all).
            stored = Path(claim['scratch']) / 'stored_best.c'
            if self.mx('best-draft', claim['target'], '--out', str(stored)).returncode == 0 and stored.is_file():
                args += ['--draft', str(stored)]
        r = self.mx(*args)
        claim['path'].parent.mkdir(parents=True, exist_ok=True)
        claim['path'].write_text(r.stdout + r.stderr)
        claim['rc'] = r.returncode
        row = self.status().get(claim['target'], {})
        try:
            manifest = json.loads(r.stdout).get('manifest')
        except ValueError:
            manifest = None
        if r.returncode:
            try:
                smoke = json.loads(Path(manifest).read_text())['smoke']
            except (TypeError, OSError, ValueError, KeyError):
                smoke = None
            if smoke != 'MATCH':
                self.stop_reason = 'deterministic preflight failed; inspect ' + str(claim['path'])
                return False
        claim.update(prepared=True, manifest=manifest,
                     remaining_attempts=self.a.attempts - 1)
        best = self.best_run(claim['target'], claim['owner'])
        claim['best_draft'] = str(best[2]) if best else None
        return row.get('result') != 'MATCH' and self.a.attempts > 1

    def round(self, rnd):
        workers, completed = [], []
        if self.a.target:
            r = self.mx('seed', *self.a.target)
            if r.returncode:
                self.stop_reason = 'explicit target seed failed: ' + r.stderr[-300:]
                return
        next_batch, exhausted = 0, False
        def prepare_batch():
            nonlocal next_batch, exhausted
            if exhausted or self.stop_reason or next_batch >= self.a.workers * self.a.batches_per_round:
                return None
            if self.deadline and self.deadline - time.time() < self.a.min_round:
                return None
            if (self.logdir.parent / 'STOP').exists():
                self.stop_reason = 'STOP file present'
                return None
            if d := self.inputs_dirty():
                self.stop_reason = 'matching inputs dirty: ' + d.replace('\n', '; ')
                return None
            if self.a.usage_cmd:
                try:
                    if self.usage_percent() >= self.a.usage_stop:
                        exhausted = True
                        return None
                except (RuntimeError, subprocess.TimeoutExpired) as exc:
                    self.stop_reason = 'usage check failed, stopping to be safe: ' + str(exc)
                    return None
            if why := self.weekly_over():
                # Drain this wave; failed readings stop at once, thresholds end at the next preflight.
                if 'failed' in why:
                    self.stop_reason = why
                exhausted = True
                return None
            if why := self.gate_models():
                # Drain this wave before applying accepted candidates and ending at the next gate.
                exhausted = True
                return None
            i = next_batch
            next_batch += 1
            model = self.active[i % len(self.active)]
            batch, preferred = [], None
            for j in range(self.a.batch_size):
                if self.stop_reason or (self.deadline and self.deadline - time.time() < self.a.min_round):
                    break
                if (self.logdir.parent / 'STOP').exists():
                    self.stop_reason = 'STOP file present'
                    break
                scratch = self.logdir / f'r{rnd}-w{i}' / f't{j}'
                owner = f'sup-{self.run_id}-r{rnd}-w{i}-t{j}-{model.split(":")[0]}'
                args = ['claim', '--owner', owner, '--supervisor', '--evidence', str(scratch / 'evidence.json'),
                        '--retry-reason', self.a.retry_reason, '--supervisor-run', self.run_id]
                if preferred:
                    args += ['--prefer-tu', preferred]
                if self.band_routing():
                    args += ['--max-diff', str(self.a.max_diff)]
                # R182: visit cap per target; the runner refuses runs past attempts (+1 kept for settle's re-score).
                args += ['--max-visits', str(self.a.max_visits), '--attempt-limit', str(self.a.attempts + 1)]
                for target in self.a.target or []:
                    args += ['--target', target]
                r = self.mx(*args)
                # R181: seeding only adds no-draft targets, which the model band never takes.
                if r.returncode and 'no available' in r.stderr and not self.a.target and not self.band_routing():
                    seeded = self.mx('seed', '--limit', str(max(self.a.workers * self.a.batch_size * 3, 10)))
                    if seeded.returncode:
                        self.stop_reason = 'queue seed failed: ' + seeded.stderr[-300:]
                        break
                    r = self.mx(*args)
                if r.returncode:
                    if 'no available' not in r.stderr:
                        self.stop_reason = 'queue claim failed: ' + r.stderr[-300:]
                    else:
                        self.pool_empty = True
                    exhausted = True
                    break
                claim = json.loads(r.stdout)
                claim.update(scratch=str(scratch), evidence=str(scratch / 'evidence.json'),
                             retry_reason=self.a.retry_reason)
                preferred = claim['target'].split('/')[0]
                scratch.mkdir(parents=True, exist_ok=True)
                if self.prepare(claim, model):
                    batch.append(claim)
                else:
                    completed.append(claim)
            if not batch:
                return None
            if self.stop_reason:
                # Prepared claims must be released even when a later preflight failed.
                completed.extend(batch)
                return None
            return i, batch

        # Prepare the bounded wave before starting model processes. Slow compiler/decompiler
        # preflights must not block process polling, STOP handling or idle-slot replenishment.
        prepared = []
        while next_batch < self.a.workers * self.a.batches_per_round and not exhausted and not self.stop_reason:
            batch = prepare_batch()
            if batch:
                prepared.append(batch)
            elif self.deadline and self.deadline - time.time() < self.a.min_round:
                break

        def refill():
            if not prepared or self.stop_reason:
                return None
            if self.deadline and self.deadline - time.time() < self.a.min_round:
                return None
            if (self.logdir.parent / 'STOP').exists():
                self.stop_reason = 'STOP file present'
                return None
            if why := self.gate_models():
                self.stop_reason = 'usage gate: ' + why
                return None
            if self.a.usage_cmd:
                try:
                    if self.usage_percent() >= self.a.usage_stop:
                        self.stop_reason = 'usage threshold reached before worker launch'
                        return None
                except (RuntimeError, subprocess.TimeoutExpired) as exc:
                    self.stop_reason = 'usage check failed: ' + str(exc)
                    return None
            if why := self.weekly_over():
                self.stop_reason = why + ' before worker launch'
                return None
            i, batch = prepared.pop(0)
            try:
                return self.spawn(i, batch[0], rnd, batch)
            except OSError as exc:
                self.stop_reason = 'worker startup failed: ' + str(exc)
                for claim in batch:
                    claim['path'].write_text(self.stop_reason)
                    claim['rc'] = 1
                completed.extend(batch)
                return None

        while len(workers) < self.a.workers:
            w = refill()
            if w is None:
                break
            workers.append(w)
        if workers:
            self.wait(workers, refill, prepared)
        for _, batch in prepared:
            completed.extend(batch)
        if not workers and not completed:
            self.stop_reason = self.stop_reason or ('no claimable work' + (
                ' (pool exhausted: no eligible unparked target in the model band)'
                if self.pool_empty and self.band_routing() else ''))
            return
        for w in workers:
            for claim in w['assignments']:
                completed.append({**claim, **{k: w[k] for k in ('proc', 'path', 'rc', 'model')},
                                  'preflight': False, 'timeout': w.get('timeout', False),
                                  'usage': w.get('usage', {}), 'shared_by': len(w['assignments'])})
        if d := self.inputs_dirty():
            self.stop_reason = 'matching inputs changed during the run; nothing integrated: ' + d.replace('\n', '; ')
            return
        ready = self.settle(completed)
        self.pending += ready
        if self.stop_reason and stop_code(self.stop_reason) not in SAFE_STOPS:
            self.release(self.pending, f'stopped before integration ({self.stop_reason})')
            self.pending = []
        elif len(self.pending) >= self.a.min_batch:
            self.flush(f'{len(self.pending)} >= --min-batch {self.a.min_batch}')
        if self.errors >= self.a.max_errors:
            self.stop_reason = self.stop_reason or f'{self.errors} integration errors'
        matched = {w['target'] for w in ready}
        self.model_visits += [c['target'] in matched for c in completed if c.get('proc') is not None]
        if why := self.yield_low():
            self.stop_reason = self.stop_reason or why

    def digest(self):
        """R188: digest.md/json on every exit path (crashes included: counts then come from matching.db)."""
        try:
            import match_digest
            d = match_digest.write(self.logdir, self.queue_dir())
            self.log(f'digest: {self.logdir / "digest.md"} ({d["stop_code"]}, {len(d["accepted"])} integrated)')
        except Exception as exc:  # never mask the run's own result
            self.log(f'digest failed: {type(exc).__name__}: {exc}')

    def main(self):
        scratch_runs.initialize(self.logdir, 'matching-supervisor', repo=ROOT)
        try:
            result = self._main()
        except BaseException as exc:
            scratch_runs.finish(self.logdir, 'interrupted' if isinstance(exc, KeyboardInterrupt) else 'failed', {'error_type': type(exc).__name__})
            self.digest()
            raise
        self.digest()
        scratch_runs.finish(self.logdir, 'failed' if result else 'completed', {'exit_code': result})
        return result

    def _main(self):
        self.accepted = []
        self.include_before = include_asm_count()
        until = datetime.fromtimestamp(self.deadline).strftime('%H:%M') if self.deadline else 'none'
        self.log(f'supervisor {self.run_id}: workers {self.a.workers} models {self.models} rounds '
                 f'{self.a.rounds or "unlimited"} deadline {until} routing '
                 + (f'0 < diff <= {self.a.max_diff}' if self.band_routing() else 'off'))
        if self.unbounded() and not ('codex' in self.models
                                     or (self.a.claude_pct_per_usd and self.a.claude_start_pct is not None)):
            self.log('refusing --rounds 0 without --duration, --until or --usage-cmd')
            return 1
        rnd = 0
        while not self.a.rounds or rnd < self.a.rounds:
            rnd += 1
            if why := self.preflight():
                self.stop_reason = why
                break
            if self.a.dry_run:
                if self.band_routing():
                    r = self.mx('bands', '--max-diff', str(self.a.max_diff),
                                '--limit', str(self.a.workers * self.a.batch_size * max(self.a.batches_per_round, 1)))
                    for line in (r.stdout or '').splitlines():
                        self.log('band plan: ' + line)
                self.log(f'dry run: would claim {self.a.workers} targets; example command:')
                self.log(' '.join(shlex.quote(x) for x in (self.command(self.models[0], '<prompt>', self.logdir) or [self.models[0]])))
                break
            self.round(rnd)
            if self.stop_reason:
                break
        if self.pending:
            if self.stop_reason and stop_code(self.stop_reason) not in SAFE_STOPS:
                self.release(self.pending, f'stopped before integration ({self.stop_reason})')
                self.pending = []
            else:
                self.flush('run end')
        elapsed = time.monotonic() - self.started
        tokens = sum(p.get('codex_reported_tokens', 0) for p in self.processes)
        usage_complete = all('codex_reported_tokens' in p for p in self.processes if p['model'] == 'codex')
        write_json(self.logdir / 'summary.json', dict(
            run=self.run_id, seconds=round(elapsed, 3), accepted=self.accepted,
            targets=self.completed, processes=self.processes, stop=self.stop_reason,
            stop_code=stop_code(self.stop_reason), model_visits=len(self.model_visits),
            commits=self.commits, include_asm_before=self.include_before, include_asm_after=include_asm_count(),
            model_visit_matches=sum(self.model_visits),
            codex_reported_tokens=tokens, codex_usage_complete=usage_complete,
            codex_tokens_per_accepted_match=(tokens / len(self.accepted) if self.accepted and
                self.processes and usage_complete and all(p['model'] == 'codex' for p in self.processes) else None),
            accepted_per_hour=len(self.accepted) * 3600 / elapsed if elapsed else 0))
        self.log(f'done: accepted {self.accepted}; stop: {self.stop_reason or "rounds complete"}; logs {self.logdir}')
        ok = (not self.stop_reason or self.stop_reason.startswith('no claimable work') or self.a.dry_run
              or stop_code(self.stop_reason) in ('yield', 'weekly-usage', 'five-hour-usage', 'deadline'))
        if not self.a.dry_run:
            # R183: one runs row per supervisor run with a distinct stop code (matching.db `runs`).
            self.mx('record-run', self.run_id, '--purpose', 'supervisor', '--status', 'completed' if ok else 'failed',
                    '--stop-reason', '%s: %s' % (stop_code(self.stop_reason), self.stop_reason or 'rounds complete'),
                    '--summary', str(self.logdir / 'summary.json'))
        return 0 if ok else 1


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--workers', type=int, default=2)
    ap.add_argument('--models', default='claude', help='comma list cycled per worker: claude, codex, or cmd:TEMPLATE')
    ap.add_argument('--claude-model', default='sonnet')
    ap.add_argument('--codex-model', default='gpt-6-luna', help='worker model; never inherits the coordinator model')
    ap.add_argument('--codex-effort', default='high', choices=['low', 'medium', 'high', 'xhigh', 'max'])
    ap.add_argument('--family-prompts', action='store_true',
                    help='opt-in prepared same-TU asm/C context with exact shared declaration prefix; no extra scoring')
    ap.add_argument('--batch-size', type=int, default=3, help='fixed assignments per model process, preferring the same TU')
    ap.add_argument('--batches-per-round', type=int, default=2, help='bounded waves; refill idle slots before serial integration')
    ap.add_argument('--retry-reason', default='', help='new hypothesis for one retry per unchanged target; persisted in queue')
    ap.add_argument('--target', action='append', help='work only on this exact TU/function (repeatable); skips band routing')
    ap.add_argument('--max-diff', type=int, default=60,
                    help='R181 band routing: models only get unparked targets with 0 < best diff <= N, nearest first; '
                         'no-draft targets wait for CPU tiers')
    ap.add_argument('--any-diff', action='store_true', help='disable band routing (claim in plain queue order)')
    ap.add_argument('--no-preflight', dest='preflight', action='store_false', help='skip deterministic baseline; requires --batch-size 1')
    ap.add_argument('--preflight', dest='preflight', action='store_true', default=True, help=argparse.SUPPRESS)
    ap.add_argument('--rounds', type=int, default=1, help='0 = until --duration/--until/--usage-stop')
    ap.add_argument('--duration', type=float, help='minutes; no round starts after, workers cut to fit')
    ap.add_argument('--until', type=hhmm, help='HH:MM local; same as --duration, next occurrence')
    ap.add_argument('--min-round', type=float, default=600, help='seconds left needed to start a round')
    ap.add_argument('--usage-cmd', help='shell command printing five-hour usage percent, checked per round')
    ap.add_argument('--weekly-cmd', help='R183: shell command printing weekly usage percent; checked like --usage-cmd')
    ap.add_argument('--weekly-stop', type=float, default=85, help='R183: no new work at or over this weekly percent')
    ap.add_argument('--yield-window', type=int, default=15,
                    help='R183: stop after this many model visits in a row without a MATCH (0 = off; ~3 runs per visit)')
    ap.add_argument('--usage-stop', type=float, default=85,
                    help='per-model five-hour percent: a model at or over it gets no workers; also --usage-cmd')
    ap.add_argument('--codex-sessions', default='~/.codex/sessions', help='Codex rollout logs (rate_limits)')
    ap.add_argument('--claude-start-pct', type=float, help='Claude five-hour percent at start (app usage card)')
    ap.add_argument('--claude-pct-per-usd', type=float,
                    help='calibrated percent per USD of worker total_cost_usd; with --claude-start-pct')
    ap.add_argument('--attempts', type=int, default=4,
                    help='scored runs per target visit, including deterministic preflight (R182: preflight + 3 model runs; '
                         'the runner enforces it, +1 for the supervisor re-score)')
    ap.add_argument('--max-visits', type=int, default=3,
                    help='R182: supervised visits per target; a revisit also needs a lower best diff or changed inputs, '
                         'and a new --retry-reason earns one more. Visits that do not improve park the target.')
    ap.add_argument('--worker-timeout', type=float, default=1800)
    ap.add_argument('--worker-max-turns', type=int, default=60, help='R184: claude -p --max-turns per worker process')
    ap.add_argument('--worker-budget-usd', type=float, default=3.0,
                    help='R184: claude -p --max-budget-usd per worker process (0 = no cap)')
    ap.add_argument('--poll', type=float, default=5)
    ap.add_argument('--busy-retries', type=int, default=3)
    ap.add_argument('--busy-wait', type=float, default=30)
    ap.add_argument('--max-errors', type=int, default=3)
    ap.add_argument('--min-batch', type=int, default=4,
                    help='R185: integrate once this many MATCHes wait (one gate build per batch); always at run end')
    ap.add_argument('--log-root', help='default: try/matching/supervisor (STOP file lives there)')
    ap.add_argument('--dry-run', action='store_true')
    a = ap.parse_args(argv)
    if min(a.workers, a.batch_size, a.batches_per_round, a.attempts) < 1:
        ap.error('workers, batch-size, batches-per-round and attempts must be positive')
    if not a.preflight and a.batch_size != 1:
        ap.error('--no-preflight requires --batch-size 1')
    return Supervisor(a).main()


if __name__ == '__main__':
    sys.exit(main())
