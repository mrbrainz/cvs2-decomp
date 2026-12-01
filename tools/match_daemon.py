#!/usr/bin/env python3
"""Headless matching loop: models return C only; this script compiles and scores (roadmap R05+).

One attempt = bundle (asm + current draft + diff) -> backend -> C file in scratch ->
cmpfn score. Repeat up to --attempts, keeping the best draft. Models never run tools,
so the only tokens spent are the bundle and the reply.

  match_daemon.py try TU/FN --backend stub [--attempts 3] [--scratch DIR]
  match_daemon.py run [--target TU/FN] --backend claude-haiku --owner daemon [--row-owner NAME] [--commit]
  match_daemon.py run (--targets FILE | --run ID) [--max-targets N] [--until HH:MM] [--max-usd X] ...

run (R08) is unattended: queue claim -> tier 0 (R09: automatch variants, then permute_batch on
near misses >= 95% similar; CPU only, logged as tier="tier0", cost 0; a MATCH skips the model) ->
attempt_loop -> matching.py run --draft ->
on MATCH matching.py integrate (rescore, ninja + check.py + coverage gates, source
restored on failure) -> git commit src/TU.c only -> matching.py finish. integrate
only ever writes the target TU, so headers and other files cannot change.
"""
import argparse
import xplat
from contextvars import ContextVar, copy_context
import threading
import uuid
from datetime import datetime
import hashlib
import json
import os
from pathlib import Path
import re
import subprocess
import sys
import tempfile
import scratch_runs
import time

PHASE = ContextVar("match_phase", default=None)
RUN_DEADLINE = ContextVar('run_deadline', default=None)
# R88: opt-in progress retry policy (local backends only); baseline stays the default.
RETRY_POLICY = ContextVar('retry_policy', default='baseline')
EDIT_LINES = ContextVar('edit_lines', default=None)  # R93: max changed lines vs the best draft; None = off
RETRY_TEMPERATURE = ContextVar('retry_temperature', default=None)  # R94: local sampling temperature after attempt 0
CALL_TEMPERATURE = ContextVar('call_temperature', default=None)  # per-call override read by ollama_backend
CALL_BUDGET = ContextVar('call_budget', default=None)  # {'left': n} shared by the whole run
POLICY_VERSION = 'progress-v1'
REPAIR_VERSION = 'directed-v1'
LOCAL_BACKENDS = ('local-qwen14b', 'local-qwen32b')

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'tools'))
from match_bundle import bundle, default_draft, PROMPT_CONTEXT, BundleTooLarge, BUNDLE_VERSION  # noqa: E402
# Rich-context prompt budget in characters; CVS2_PROMPT_BUDGET overrides for experiments.
RICH_BUDGET = int(os.environ.get('CVS2_PROMPT_BUDGET') or 8000)

# Stable across calls so backends can cache it. Lessons (R12) are appended here.
SYSTEM = """You match C to PS2 EE assembly compiled by Metrowerks MWCC 2.4.1 with -O3,p.
Reply with ONE complete C file in a ```c block and nothing else. Keep the #includes and
extern declarations; change only what is needed for byte-identical output. Preserve behaviour.
Do not invent struct fields: use existing types or raw offsets with casts."""
LESSONS = ROOT / 'docs/matching/lessons.md'
LESSONS_MAX_BYTES = 1000  # conservative bound below the R12 1k-token budget

C_BLOCK = re.compile(r'```(?:c|C)?\n(.*?)```', re.S)


LESSONS_END = '<!-- daemon prompt ends'  # R236: lessons.md text below this marker is reference only


def prompt_lessons(text):
    """The curated head of lessons.md the daemon sends; the reference lessons after LESSONS_END stay out."""
    return text.split(LESSONS_END, 1)[0].strip()


def system_prompt():
    lessons = prompt_lessons(LESSONS.read_text()) if LESSONS.is_file() else ''
    if len(lessons.encode('utf-8')) > LESSONS_MAX_BYTES:
        raise ValueError('matching lessons exceed the 1000-byte prompt budget; curate before dispatch')
    return SYSTEM + ('\n\n' + lessons if lessons else '')


INLINE_ASM = re.compile(r'\b(?:__asm__|__asm|asm)\b\s*(?:volatile\s*)?[({]|INCLUDE_ASM|INCLUDE_RODATA|\.set\s+noreorder')


EDIT_NOTE = """
## Edit mode

Return the current draft above with a minimal, localized change aimed at the differing
instructions: a type, cast, temporary, statement order or expression form. Change at most
{n} lines and keep every other line identical. Replies changing more lines are discarded."""


def changed_lines(old, new):
    """R93: lines added or removed between two drafts, ignoring blanks, comments, #includes and indentation."""
    import difflib
    def norm(text):
        text = re.sub(r'/\*.*?\*/|//[^\n]*', ' ', text, flags=re.S)
        return [l.strip() for l in text.splitlines() if l.strip() and not l.strip().startswith('#include')]
    a, b = norm(old), norm(new)
    return sum(max(i2 - i1, j2 - j1) for op, i1, i2, j1, j2 in
               difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes() if op != 'equal')


def extract_c(reply):
    """(C text, None) or (None, reason): replies must be one C block with no inline asm."""
    m = C_BLOCK.search(reply or '')
    if not m:
        return None, 'no ```c block'
    if INLINE_ASM.search(m.group(1)):
        return None, 'inline asm'
    return m.group(1).strip() + '\n', None


def with_includes(code, tu):
    """Replies often drop the #includes; cmpfn compiles the draft standalone, so restore the
    TU's includes plus common.h + plw.h (what integration's _apply_one adds) first."""
    if re.search(r'^\s*#\s*include\b', code, re.M):
        return code
    src = ROOT / 'src' / f'{tu}.c'
    incs = re.findall(r'^#include .*$', src.read_text(), re.M) if src.is_file() else []
    for h in ('#include "common.h"', '#include "plw.h"'):
        if h not in incs:
            incs.append(h)
    return '\n'.join(incs) + '\n\n' + code


def stub_backend(prompt, system):
    """Echo the current draft back: exercises plumbing without spending tokens."""
    m = re.search(r'## Current C draft\n\n(.*?)\n*(?:\n\n## |\Z)', prompt, re.S)
    return '```c\n' + (m.group(1) if m else 'void f(void) {}') + '\n```', {'tokens_in': 0, 'tokens_out': 0, 'cost_usd': 0.0, 'cache_read': 0}


def claude_backend(model, effort='low', max_usd=None):
    """Headless Claude Code: no tools, no settings/MCP/CLAUDE.md, no saved session."""
    def call(prompt, system):
        r = subprocess.run(['claude', '-p', '--model', model, '--system-prompt', system, '--tools', '',
                            '--setting-sources', '', '--strict-mcp-config', '--no-session-persistence',
                            '--effort', effort, '--output-format', 'json']
                           + (['--max-budget-usd', str(max_usd)] if max_usd is not None else []), input=prompt, capture_output=True, text=True,
                           timeout=600, cwd=tempfile.gettempdir())  # cwd outside repo: no CLAUDE.md
        try:
            out = json.loads(r.stdout)
        except ValueError:
            raise BackendError(f'claude CLI exit {r.returncode}: {(r.stderr or r.stdout).strip()[-300:] or "no output"}') from None
        if out.get('is_error') or (r.returncode and not out.get('result')):
            raise BackendError(f'claude CLI error ({out.get("terminal_reason") or out.get("subtype") or "is_error"}): '
                               f'{str(out.get("result") or r.stderr).strip()[-300:]}')
        u = out.get('usage', {})
        return out.get('result', ''), {
            'tokens_in': (u.get('input_tokens') or 0) + (u.get('cache_read_input_tokens') or 0)
                         + (u.get('cache_creation_input_tokens') or 0) if u.get('input_tokens') is not None else None,
            'tokens_out': u.get('output_tokens'), 'cost_usd': out.get('total_cost_usd'),
            'cache_read': u.get('cache_read_input_tokens'),
            # R74: the CLI's modelUsage keys name the model that actually ran
            'model': ','.join(sorted(out.get('modelUsage') or {})) or model}
    return call


def codex_backend(model=None, effort='low', capture=None, timeout=600, config=None):
    """Headless Codex: read-only sandbox, ephemeral, run outside the repo. System text is
    prefixed to the prompt (codex has its own ~16k-token base prompt, mostly cached).
    ChatGPT-plan auth reports no dollar cost, so cost_usd is None."""
    def call(prompt, system):
        args = ['codex', 'exec', '--json', '--ephemeral', '--skip-git-repo-check', '-s', 'read-only',
                '-c', f'model_reasoning_effort={effort}'] + (['-m', model] if model else [])
        for key, value in (config or {}).items():
            args += ['-c', key + '=' + json.dumps(value)]
        args += ['-']
        r = subprocess.run(args, input=system + '\n\n' + prompt, capture_output=True, text=True,
                           timeout=timeout, cwd=tempfile.gettempdir())
        if capture is not None:
            capture(r, args)  # Optional scratch evidence sink; production defaults unchanged.
        text, u, failure = '', {}, None
        for line in r.stdout.splitlines():
            try:
                ev = json.loads(line)
            except ValueError:
                continue
            if ev.get('type') == 'item.completed' and ev['item'].get('type') == 'agent_message':
                text = ev['item']['text']
            elif ev.get('type') == 'turn.completed':
                u = ev.get('usage', {})
            elif ev.get('type') in ('error', 'turn.failed'):
                err = ev.get('error')
                failure = (err.get('message') if isinstance(err, dict) else err) or ev.get('message') or ev['type']
        if not text and (failure or r.returncode):
            raise BackendError(f'codex CLI {"error" if failure else "exit " + str(r.returncode)}: '
                               f'{str(failure or r.stderr or r.stdout).strip()[-300:] or "no output"}')
        return text, {'tokens_in': u.get('input_tokens'), 'cache_read': u.get('cached_input_tokens'),
                      'tokens_out': ((u.get('output_tokens') or 0) + (u.get('reasoning_output_tokens') or 0)
                                     if u.get('output_tokens') is not None else None),
                      'cost_usd': None, 'model': model or 'codex-default'}
    return call


def gemini_backend(model=None, timeout=600):
    """Headless Gemini CLI (`agy -p` or `gemini -p`): run outside the repo with system + prompt on stdin."""
    import shutil
    agy_bin = shutil.which('agy') or next((p for p in ('/opt/homebrew/bin/agy', '/Applications/Gemini.app/Contents/Helpers/agy') if Path(p).is_file()), None)
    gemini_bin = shutil.which('gemini') or next((p for p in ('/opt/homebrew/bin/gemini',) if Path(p).is_file()), None)
    cli_bin = agy_bin or gemini_bin
    is_agy = bool(agy_bin)

    def call(prompt, system):
        if not cli_bin:
            raise BackendError('Neither agy nor gemini CLI found on PATH; install antigravity-cli with brew')
        if is_agy:
            args = [cli_bin, '--input-format', 'text', '--output-format', 'json', '--disable-slash-commands']
            agy_model = {
                'gemini-2.5-pro': 'gemini-4-argon-low',
                'gemini-pro': 'gemini-4-argon-low',
                'pro': 'gemini-4-argon-low',
                'gemini-2.5-flash': 'gemini-3.8-flash-low',
                'gemini-flash': 'gemini-3.8-flash-low',
                'flash': 'gemini-3.8-flash-low',
                'claude-sonnet-5-5': 'claude-sonnet-5-5-low',
                'claude-opus-5-5': 'claude-opus-5-5-low',
                'gpt-oss-120b': 'gpt-oss-120b-medium',
            }.get(model, model)
            if agy_model and agy_model not in ('default', 'gemini'):
                args += ['--model', agy_model]
        else:
            args = [cli_bin, '-p', '', '--output-format', 'json', '--skip-trust'] + (['-m', model] if model and model not in ('default', 'gemini') else [])
        try:
            r = subprocess.run(args, input=system + '\n\n' + prompt, capture_output=True, text=True,
                               timeout=timeout, cwd=tempfile.gettempdir())
        except FileNotFoundError:
            raise BackendError(f'gemini CLI not found on PATH ({Path(cli_bin).name})') from None
        out = None
        try:
            out = json.loads(r.stdout) if r.stdout.strip().startswith('{') else None
        except ValueError:
            out = None
        if isinstance(out, dict):
            err = out.get('error')
            if err or out.get('is_error') or out.get('status') == 'ERROR':
                msg = err.get('message') if isinstance(err, dict) else err or out.get('result') or r.stderr
                raise BackendError(f'{Path(cli_bin).name} CLI error: {str(msg).strip()[-300:]}')
            text = out.get('response') if 'response' in out else out.get('result') if 'result' in out else out.get('text', '')
            u = out.get('usage') or {}
            models = (out.get('stats') or {}).get('models') if isinstance(out.get('stats'), dict) else None
            if isinstance(models, dict) and models:
                tokens = [m.get('tokens') or {} for m in models.values() if isinstance(m, dict)]
                inp = sum(t.get('prompt') or t.get('input') or 0 for t in tokens) if tokens else None
                out_tok = sum((t.get('candidates') or t.get('output') or 0) + (t.get('thoughts') or 0) for t in tokens) if tokens else None
                cached = sum(t.get('cached') or 0 for t in tokens) if tokens else None
                used_model = ','.join(sorted(models))
            elif u:
                inp = u.get('input_tokens')
                out_tok = (u.get('output_tokens') or 0) + (u.get('thinking_tokens') or 0)
                cached = u.get('cache_read_tokens') or u.get('cache_read_input_tokens')
                used_model = out.get('model') or model or 'gemini-default'
            else:
                inp, out_tok, cached = None, None, None
                used_model = out.get('model') or model or 'gemini-default'
            if not text and r.returncode:
                raise BackendError(f'{Path(cli_bin).name} CLI exit {r.returncode}: {(r.stderr or r.stdout).strip()[-300:] or "no output"}')
            return text or '', {'tokens_in': inp, 'cache_read': cached, 'tokens_out': out_tok,
                                'cost_usd': out.get('total_cost_usd'), 'model': used_model}
        if r.returncode or not r.stdout.strip():
            raise BackendError(f'{Path(cli_bin).name} CLI exit {r.returncode}: {(r.stderr or r.stdout).strip()[-300:] or "no output"}')
        return r.stdout, {'tokens_in': None, 'cache_read': None, 'tokens_out': None,
                          'cost_usd': None, 'model': model or 'gemini-default'}
    return call


class BackendError(Exception):
    """R76: the model CLI/API failed (auth, unknown model, quota). Not a draft: stop the run.
    Deliberately not a RuntimeError, which the sweep treats as a per-target skip."""


class LocalModelError(RuntimeError):
    """The local model server is unreachable or replied with an error; the run stops."""


def ollama_backend(model, temperature=0.2, num_ctx=16384, max_tokens=2048, timeout=900):
    """R81: local Ollama (native /api/chat). Loopback only, cost 0, no cloud fallback.
    OLLAMA_HOST may override the port; any non-loopback host is refused."""
    import urllib.error
    import urllib.parse
    import urllib.request

    def call(prompt, system):
        host = os.environ.get('OLLAMA_HOST', '127.0.0.1:11434')
        url = urllib.parse.urlsplit(host if '://' in host else 'http://' + host)
        if url.hostname not in ('127.0.0.1', 'localhost', '::1'):
            raise LocalModelError(f'OLLAMA_HOST {host!r} is not loopback; refusing a non-local model server')
        body = json.dumps(dict(model=model, stream=False,
                               options=dict(temperature=CALL_TEMPERATURE.get() if CALL_TEMPERATURE.get() is not None else temperature, num_ctx=num_ctx, num_predict=max_tokens),
                               messages=[dict(role='system', content=system), dict(role='user', content=prompt)]))
        req = urllib.request.Request(f'http://{url.hostname}:{url.port or 11434}/api/chat', body.encode(),
                                     {'Content-Type': 'application/json'})
        try:
            with urllib.request.urlopen(req, timeout=timeout) as r:
                out = json.load(r)
        except urllib.error.HTTPError as e:
            raise LocalModelError(f'Ollama HTTP {e.code}: {e.read()[:200].decode(errors="replace")}') from e
        except (urllib.error.URLError, OSError, ValueError) as e:
            raise LocalModelError(f'Ollama unreachable at {url.hostname}:{url.port or 11434} ({e}); '
                                  'start it with `ollama serve`') from e
        if out.get('error') or not isinstance(out.get('message'), dict):
            raise LocalModelError(f'Ollama error: {out.get("error") or "no message in reply"}')
        return out['message'].get('content') or '', {
            'tokens_in': out.get('prompt_eval_count'), 'tokens_out': out.get('eval_count'),
            'cost_usd': 0.0, 'cache_read': None, 'model': out.get('model') or model}
    return call


BACKENDS = {'stub': stub_backend, 'codex': codex_backend(), 'claude-haiku': claude_backend('haiku'),
            'claude-sonnet': claude_backend('sonnet'), 'claude-opus': claude_backend('opus'),
            'gemini': gemini_backend(), 'gemini-pro': gemini_backend('gemini-2.5-pro'),
            'gemini-flash': gemini_backend('gemini-2.5-flash'),
            # R74 pinned backends: model and effort fixed, not taken from CLI config
            'codex-sol-low': codex_backend('gpt-6.1-sol', 'low'),
            'codex-terra-low': codex_backend('gpt-6.1-terra', 'low'),
            'codex-luna-low': codex_backend('gpt-6-luna', 'low'),
            'claude-opus-5-5-low': claude_backend('claude-opus-5-5', 'low'),
            'claude-sonnet-5-5-low': claude_backend('claude-sonnet-5-5', 'low'),
            # R81 local models (Ollama); pull them first, e.g. `ollama pull qwen2.5-coder:14b`
            'local-qwen14b': ollama_backend('qwen2.5-coder:14b'),
            'local-qwen32b': ollama_backend('qwen2.5-coder:32b')}


# Explicit vendor identities; stub cannot authorize a paid fallback.
BACKEND_VENDORS = {'stub': 'stub', 'codex': 'openai',
                   'claude-haiku': 'anthropic', 'claude-sonnet': 'anthropic',
                   'claude-opus': 'anthropic',
                   'gemini': 'google', 'gemini-pro': 'google', 'gemini-flash': 'google',
                   'codex-sol-low': 'openai', 'codex-terra-low': 'openai',
                   'codex-luna-low': 'openai',
                   'claude-opus-5-5-low': 'anthropic', 'claude-sonnet-5-5-low': 'anthropic',
                   'local-qwen14b': 'local', 'local-qwen32b': 'local'}


class OpenAICapBlocked(Exception):
    """No model call was made because the run's OpenAI cap blocks dispatch."""


class OpenAIBudget:
    """Per-run, per-call accounting. Serialize OpenAI calls, including pool workers.
    This is a dispatch threshold, not a reservation or a hard billing ceiling.
    A backend must explicitly promise reported dollar costs before dispatch.
    """
    def __init__(self, limit):
        import threading
        self.limit, self.spent, self.reason = limit, 0.0, None
        self.lock = threading.Lock()

    def wrap(self, name):
        backend = BACKENDS[name]
        if BACKEND_VENDORS[name] != 'openai':
            return backend

        def call(prompt, system):
            import math
            with self.lock:
                if self.spent is None or not getattr(backend, 'reports_cost_usd', False):
                    self.reason = 'openai-cost-unknown'
                elif self.spent >= self.limit:
                    self.reason = 'max-openai-usd'
                if self.reason:
                    raise OpenAICapBlocked(self.reason)
                # If dispatch raises, billing is unknown; never retry under this cap.
                self.spent, before = None, self.spent
                reply, usage = backend(prompt, system)
                cost = usage.get('cost_usd')
                if (isinstance(cost, (int, float)) and not isinstance(cost, bool)
                        and math.isfinite(cost) and cost >= 0):
                    self.spent = before + cost
                else:
                    self.reason = 'openai-cost-unknown'
                    usage = dict(usage, cost_usd=None)
                return reply, usage
        return call


def configured_backend(name, budget=None):
    return budget.wrap(name) if budget is not None else BACKENDS[name]


def call_recorder(target, owner, tier, model, log=None):
    """Log one `call` record per scored model call; cap-stop rows go to `log` only."""
    import matching as m
    def record(row):
        if 'stopped' not in row:
            m.log_attempt(m.Queue(m.default_queue()), kind='call', target=target, owner=owner,
                          tier=tier, model=model, tokens_in=row.get('tokens_in'),
                          cache_read=row.get('cache_read'), tokens_out=row.get('tokens_out'), cost_usd=row.get('cost_usd'),
                          wall_s=row['wall_s'], diff_before=row['best'], diff_after=row['score'],
                          outcome='model-match' if row['score'] == 0 else 'model-fail',
                          limitations=row.get('rejected'), evidence=row.get('prompt_evidence_path'))
            if row.get('decision'):
                log_policy(target, owner, row['decision'], row['reason'], 'candidate=' + row['candidate'])
        if log:
            log(dict(row, tier=tier, model=model))
    record.phase = dict(tier=tier, model=model)
    return record


def cross_vendor_attempts(target, primary, retry, attempts, draft, owner, log=None, budget=None):
    """Opt-in serial route: primary budget, then exactly one alternate call on miss.
    Separate scratch directories retain every primary candidate and its best draft.
    """
    import matching as m
    def recorder(tier, backend):
        return call_recorder(target, owner, tier, backend, log)
    score, best, usage = attempt_loop(target, configured_backend(primary, budget), attempts, draft=draft,
                                      log=recorder('cross-primary', primary))
    tier, model = 'cross-primary', primary
    if score != 0 and attempts > 0:
        score, best, extra = attempt_loop(target, configured_backend(retry, budget), 1, draft=best,
                                          log=recorder('cross-retry', retry))
        usage = {k: None if usage[k] is None or extra[k] is None else usage[k] + extra[k]
                 for k in usage}
        tier, model = 'cross-retry', retry
    return score, best, usage, tier, model


# R13: relative scheduling weights, not dollar estimates. The pool is drained
# before integration so shared source never changes under a model/scoring worker.
BACKEND_POLICY = {'stub': {'concurrency': 4, 'cost_weight': 0},
                  'claude-haiku': {'concurrency': 2, 'cost_weight': 1},
                  'codex': {'concurrency': 1, 'cost_weight': 2},
                  'claude-sonnet': {'concurrency': 1, 'cost_weight': 5},
                  'claude-opus': {'concurrency': 1, 'cost_weight': 10},
                  'gemini': {'concurrency': 1, 'cost_weight': 2},
                  'gemini-pro': {'concurrency': 1, 'cost_weight': 4},
                  'gemini-flash': {'concurrency': 2, 'cost_weight': 1},
                  'codex-sol-low': {'concurrency': 1, 'cost_weight': 2},
                  'codex-terra-low': {'concurrency': 1, 'cost_weight': 2},
                  'codex-luna-low': {'concurrency': 1, 'cost_weight': 2},
                  'claude-sonnet-5-5-low': {'concurrency': 1, 'cost_weight': 5},
                  'claude-opus-5-5-low': {'concurrency': 1, 'cost_weight': 10},
                  'local-qwen14b': {'concurrency': 1, 'cost_weight': 0},  # one GPU model at a time
                  'local-qwen32b': {'concurrency': 1, 'cost_weight': 0}}


# R10 policy: opt-in, bounded, no automatic escalation to a stronger backend.
# R09 sample: scores 1,1,2,2,3,6,8,13,17,None. Eight lines keeps the
# seven small misses; target-only paddub is parked separately (five remain).
TIER_POLICY = {'cheap': {'backend': 'claude-haiku', 'max_diff': 8,
                         'attempts': 3, 'max_usd_per_call': 0.10},
               'strong': {'backend': 'claude-sonnet', 'max_diff': 4, 'attempts': 4,
                          'max_usd_per_call': 0.50, 'no_progress': 4}}


def cheap_skip_reason(target, score, draft):
    """R53: why the cheap tier did not call a model, for logs, handoff and attempt record."""
    limit = TIER_POLICY['cheap']['max_diff']
    if draft is None:
        return 'no draft'
    if score is None:
        return 'draft does not compile'
    if score == 0:
        return 'already MATCH'
    if score > limit:
        return f'diff {score} > limit {limit}'
    return 'target-only paddub'


def cheap_eligible(target, score, draft):
    if draft is None or score is None or not 0 < score <= TIER_POLICY['cheap']['max_diff']:
        return False
    from match_bundle import cause, diff
    return cause(diff(target, draft, 40)[1]) != 'target-only paddub'


def model_tier(target, score, draft, owner, attempts, log=None, tier='cheap', progress=None):
    """Run one configured model tier; cheap eligibility is checked before calls."""
    zero = {'tokens_in': 0, 'tokens_out': 0, 'cost_usd': 0.0}
    if tier == 'cheap' and not cheap_eligible(target, score, draft):
        return score, draft, zero, 'cheap-skipped'
    policy = TIER_POLICY[tier]
    record = call_recorder(target, owner, tier, policy['backend'], log)
    result = attempt_loop(target, claude_backend(policy['backend'].removeprefix('claude-'),
                                                max_usd=policy['max_usd_per_call']),
                          min(max(0, attempts), policy['attempts']), draft=draft, log=record,
                          progress=progress)
    return (*result, tier)


def parked_targets(path):
    """Latest parking state per target, derived from the existing append-only log."""
    parked = {}
    import match_db
    for row in match_db.iter_attempts(path):  # R144: matching.db (attempts.jsonl only before migrate)
        target = row.get('target')
        if row.get('outcome') == 'parked':
            parked[target] = row
        elif row.get('diff_after') in (0, 'MATCH'):
            parked.pop(target, None)
    return parked


def strong_route(target, score, draft, owner, attempts, log=None):
    """R11: cheap first, then bounded strong escalation. Returns result + park reason.
    No-progress is consecutive and shared across both tiers; improvement resets it."""
    zero = {'tokens_in': 0, 'tokens_out': 0, 'cost_usd': 0.0}
    if not cheap_eligible(target, score, draft):
        reason = 'no-draft' if score is None or draft is None else 'cheap-ineligible'
        return score, draft, zero, 'cheap-skipped', reason
    progress = {'streak': 0, 'limit': TIER_POLICY['strong']['no_progress']}
    score, draft, usage, tier = model_tier(target, score, draft, owner, attempts, log, progress=progress)
    if score == 0:
        return score, draft, usage, tier, None
    policy = TIER_POLICY['strong']
    if progress['streak'] >= progress['limit']:
        reason = 'no-progress'
    elif score is None or score > policy['max_diff']:
        reason = 'strong-diff-threshold'
    elif attempts <= 0:
        reason = 'attempt-limit'
    else:
        score, draft, extra, tier = model_tier(target, score, draft, owner, policy['attempts'], log,
                                              tier='strong', progress=progress)
        for k in usage:
            usage[k] = None if usage[k] is None or extra[k] is None else usage[k] + extra[k]
        reason = None if score == 0 else ('no-progress' if progress['streak'] >= progress['limit'] else 'attempt-limit')
    return score, draft, usage, tier, reason


def park_target(target, owner, score, draft, reason):
    import matching as m
    m.log_attempt(m.Queue(m.default_queue()), kind='park', target=target, owner=owner, tier='parking',
                  outcome='parked', diff_after=score, evidence=str(draft) if draft else None,
                  limitations=reason, cost_usd=0)


def tier_report(path):
    """Candidate match rates, not integration rates (shared with the dashboard).
    Only call/cpu records are attempts; submission summaries repeat their scores."""
    from match_telemetry import aggregate, efficiency_report, read_rows
    rows = read_rows(path)[0]
    tiers, coverage = aggregate(rows)
    return dict(tiers, _coverage=coverage, _efficiency=efficiency_report(rows)) if tiers else {}


def attempt_loop(target, backend, attempts=3, scratch=None, draft=None, log=None, progress=None):
    if scratch is not None:
        return _attempt_loop(target, backend, attempts, scratch, draft, log, progress)
    with scratch_runs.scope('model-attempts', target, ROOT) as run:
        folder = run / 'targets' / target / 'attempts'
        folder.mkdir(parents=True)
        result = _attempt_loop(target, backend, attempts, folder, draft, log, progress)
        for path in folder.rglob('*.c'):
            scratch_runs.artifact(run, path, 'draft')
        with scratch_runs.locked(run) as data:
            data['result'] = dict(score=result[0], best_draft=str(result[1]) if result[1] else None, usage=result[2])
        return result


def _attempt_loop(target, backend, attempts=3, scratch=None, draft=None, log=None, progress=None):
    """Best (score, draft path, usage) after up to `attempts` model calls. score 0 = MATCH."""
    scratch = Path(scratch)
    scratch.mkdir(parents=True, exist_ok=True)
    fn = target.split('/')[1]
    current = Path(draft) if draft else default_draft(target)
    prompt_evidence = {}
    def make_bundle(path, with_score=False, reserve=0):
        if PROMPT_CONTEXT.get() == 'baseline':
            return bundle(target, path, with_score=True) if with_score else bundle(target, path)
        try:
            return bundle(target, path, with_score=with_score, max_chars=RICH_BUDGET-reserve, evidence=prompt_evidence)
        finally:
            (scratch / 'bundle-evidence.json').write_text(json.dumps(prompt_evidence, indent=2) + '\n')
    prompt, best_score = make_bundle(current, with_score=True)
    best = current
    usage = {'tokens_in': 0, 'tokens_out': 0, 'cost_usd': 0.0}
    pending_error = None
    policy = RETRY_POLICY.get()
    seen = {candidate_key(current.read_text())} if current is not None and current.is_file() else set()
    hypothesis_used, stop = False, 'attempt-cap'
    deadline = progress.get('deadline') if progress is not None else None
    for i in range(attempts):
        if best_score == 0 or (progress is not None and progress.get('streak', 0) >= progress.get('limit', 1 << 30)):
            stop = 'match' if best_score == 0 else 'no-progress'
            break
        budget = CALL_BUDGET.get()
        if budget is not None and budget['left'] <= 0:  # the global cap outranks per-target caps
            stop = 'global-call-cap'
            break
        run_deadline = RUN_DEADLINE.get()
        if run_deadline is not None and time.time() >= run_deadline:
            stop = 'global-time-cap'
            break
        if deadline is not None and time.time() >= deadline:
            stop = 'target-time-cap'
            break
        if pending_error is not None:
            stop = 'bundle-too-large'
            if log:
                log(dict(stopped=str(pending_error)))
            break
        if PHASE.get():
            PHASE.get()(dict(stage='model', attempt=i + 1, total=attempts,
                             **getattr(log, 'phase', dict(tier='unknown', model='unknown'))))
        edit_lines = EDIT_LINES.get()
        if edit_lines is not None and EDIT_NOTE.format(n=edit_lines) not in prompt:
            prompt += EDIT_NOTE.format(n=edit_lines)
        if PROMPT_CONTEXT.get() == 'rich' and len(prompt) > RICH_BUDGET + (len(EDIT_NOTE) + 8 if edit_lines is not None else 0):
            stop = 'bundle-too-large'
            if log:
                log(dict(stopped=f'{target}: complete retry feedback exceeds {RICH_BUDGET}-character context budget'))
            break
        sent_evidence = dict(prompt_evidence)
        evidence_path = None
        if sent_evidence:
            folder = scratch / str(i)
            folder.mkdir(exist_ok=True)
            evidence_path = folder / 'prompt-evidence.json'
            evidence_path.write_text(json.dumps(sent_evidence, indent=2) + '\n')
        t0 = time.time()
        system = system_prompt()
        if budget is not None:
            budget['left'] -= 1
        temp = CALL_TEMPERATURE.set(RETRY_TEMPERATURE.get() if i > 0 else None)
        try:
            reply, u = backend(prompt, system)
        except OpenAICapBlocked as e:
            if log:
                log(dict(stopped=str(e)))
            break
        except BaseException as error:
            if RUN_ACCOUNTING.get() is not None:
                RUN_ACCOUNTING.get().call({})
            if isinstance(error, BackendError) and log:
                log(dict(attempt=i, score=None, best=best_score, backend_error=str(error)[-300:], wall_s=round(time.time() - t0, 1)))
            raise
        finally:
            CALL_TEMPERATURE.reset(temp)
        if RUN_ACCOUNTING.get() is not None:
            RUN_ACCOUNTING.get().call(u)
        for k in usage:
            usage[k] = None if usage[k] is None or u.get(k) is None else usage[k] + u[k]
        u = {k: v for k, v in u.items() if k not in ('attempt', 'score', 'best', 'wall_s')}
        path = scratch / f'{i}' / f'{fn}.c'  # cmpfn names the function after the file
        path.parent.mkdir(exist_ok=True)
        code, rejected = extract_c(reply)
        edit_size = None
        if code and edit_lines is not None and best is not None and Path(best).is_file():
            edit_size = changed_lines(Path(best).read_text(), code)
            if edit_size > edit_lines:  # R93: discard rewrites before spending a compile
                code, rejected = None, f'edit too large ({edit_size} lines > {edit_lines})'
            elif edit_size == 0:  # R94: the draft came back unchanged; no compile needed
                code, rejected = None, 'no change (draft returned unchanged)'
        if code:
            code = with_includes(code, target.split('/')[0])
        path.write_text(code if code else reply or '')
        if code:
            try:
                prompt, score = make_bundle(path, with_score=True)
            except BundleTooLarge as error:
                # Scoring completed: retain/log the candidate even if it cannot be
                # used as the next prompt. Never lose a final-attempt MATCH to a prompt cap.
                score, pending_error = error.score, error
        else:
            score = None
        decision = {}
        if policy == 'progress':
            key = candidate_key(code or reply or '')
            retry, why = retry_decision(score, best_score, rejected, key in seen, hypothesis_used)
            seen.add(key)
            hypothesis_used = hypothesis_used or why.startswith('repair-hypothesis')
            decision = dict(decision='retry' if retry else 'stop', reason=why, candidate=key[:16])
        if log:
            log(dict(attempt=i, score=score, best=best_score, rejected=rejected, **decision,
                     **({'edit_lines': edit_size} if edit_size is not None else {}),
                     wall_s=round(time.time() - t0, 1),
                     **({"prompt_evidence": sent_evidence, "prompt_evidence_path": str(evidence_path)} if sent_evidence else {}), **u))
        improved = score is not None and (best_score is None or score < best_score)
        if progress is not None:
            progress['streak'] = 0 if improved else progress.get('streak', 0) + 1
        if improved:
            best, best_score = path, score
        if decision.get('decision') == 'stop':
            stop = decision['reason']
            break
        if not improved and best is not None and i + 1 < attempts:
            pending_error = None
            # Feed back the best draft, plus what the last try did, so the retry differs.
            note = retry_note(target, path, score, best_score, rejected, focus=i + 1 if edit_lines is not None else None, best=best)
            try:
                prompt = make_bundle(best, reserve=len(note)) + note
            except BundleTooLarge as error:
                stop = 'bundle-too-large'
                if log:
                    log(dict(stopped=str(error)))
                break
    if progress is not None:
        progress['stop'] = stop
    return best_score, best, usage


def candidate_key(text):
    """Comment/whitespace-insensitive identity of a candidate; equal scores are not equal C."""
    text = re.sub(r'/\*.*?\*/|//[^\n]*', ' ', text, flags=re.S)
    return hashlib.sha256(' '.join(text.split()).encode()).hexdigest()


def retry_decision(score, best_before, rejected, duplicate, hypothesis_used):
    """R88 (retry?, reason). Retry only on strict retained-best improvement, or once on a
    concrete repair hypothesis backed by evidence (rejection reason or compiler output)."""
    if score == 0:
        return False, 'match'
    if duplicate:
        return False, 'duplicate-candidate'
    if score is not None and (best_before is None or score < best_before):
        return True, 'improved'
    if rejected or score is None:
        if hypothesis_used:
            return False, 'repair-already-tried'
        return True, 'repair-hypothesis: ' + (f'rejected ({rejected})' if rejected else 'compile error')
    return False, 'unchanged' if score == best_before else 'worse'


def target_fingerprint(target, drafts, context=None, inputs=None):
    """Inputs that make a parked target worth asking again: source, seeds, context, policy."""
    h = hashlib.sha256()
    h.update(json.dumps([inputs if inputs is not None else scratch_runs.fingerprint(ROOT).get('inputs_sha256'), context or PROMPT_CONTEXT.get(),
                         POLICY_VERSION, REPAIR_VERSION, BUNDLE_VERSION, target]
                        + ([f'edit-lines={EDIT_LINES.get()}'] if EDIT_LINES.get() is not None else [])).encode())
    for draft in drafts:
        h.update(Path(draft).read_bytes() if draft and Path(draft).is_file() else b'none')
    return h.hexdigest()[:16]


def log_policy(target, owner, decision, reason, evidence=None):
    import matching as m
    m.log_attempt(m.Queue(m.default_queue()), kind='policy', target=target, owner=owner, tier='retry-policy',
                  model=POLICY_VERSION, outcome=decision, limitations=reason, evidence=evidence)


def retry_note(target, path, score, best_score, rejected, focus=None, best=None):
    if rejected and rejected.startswith('no change'):
        why = 'returned the draft unchanged; you must change at least one line'
    elif rejected and rejected.startswith('edit too large'):
        why = f'was discarded: {rejected}; change only the few lines behind the differing instructions'
    elif rejected:
        why = f'was rejected ({rejected}); reply with one ```c block, plain C only'
    elif score is None:
        why = 'did not compile'
    else:
        why = f'scored {score} diff lines (best so far {best_score})'
    head = ''
    if not rejected:
        from match_bundle import diff
        h, body, _ = diff(target, path, 8)
        head = '\n' + h + '\n' + '\n'.join(body)
    if focus is not None:  # R94: steer each retry at a different differing target instruction
        from match_bundle import diff
        _, lines, _ = diff(target, best if rejected and best else path, 40)
        wanted = [l for l in lines if l.startswith('-')]
        if wanted:
            head += f'\n\nFocus on this target instruction this time: `{wanted[(focus - 1) % len(wanted)].strip()}`'
    return (f'\n## Previous attempt\n\nYour previous reply {why}. Do not repeat it; try a different '
            f'transformation.{head}\n')


PERM_SIMILARITY = 0.95  # R09: permuter only on near misses


def similarity(target, score):
    """1 - diff lines / (2 x target instructions): cmpfn counts both - and + lines. None = no compile."""
    if score is None:
        return None
    from match_bundle import compact_asm
    n = sum(1 for l in compact_asm(target).splitlines() if l.startswith('  '))
    return max(0.0, 1 - score / max(2 * n, 1))


def cpu(*cmd, timeout=None):
    py = ROOT / '.venv/bin/python'
    py_bin = str(py) if (py.is_file() and os.access(py, os.X_OK)) else sys.executable
    return subprocess.run([py_bin, *cmd], cwd=ROOT, stdin=subprocess.DEVNULL,
                          capture_output=True, text=True, timeout=timeout, env=scratch_runs.environment())


def tier0(target, perm_time=300, scratch=None):
    with scratch_runs.scope('cpu-tier', target, ROOT) as run:
        return _tier0(target, perm_time, scratch or run / 'cache')


def _tier0(target, perm_time=300, scratch=None):
    """R09 CPU-only tier: automatch variants (reusing try/am/<fn>.c when present), then
    permute_batch if the best draft is a near miss. Returns (score, draft or None, notes);
    try/am/<fn>.c is kept as the best attempt and seeds the model tier."""
    tu, fn = target.split('/')
    notes = []
    if default_draft(target) is None:
        only = Path(tempfile.mkstemp(prefix='t0-', suffix='.txt', dir=scratch or ROOT / 'try')[1])
        only.write_text(fn + '\n')
        cpu('tools/automatch.py', 'try', '--only', str(only), '--tu', tu, '--max', str(1 << 30), '--jobs', '1')
        only.unlink()
        notes.append('automatch')
    draft = default_draft(target)
    if draft is None:
        return None, None, notes + ['no draft']
    from match_bundle import cause, diff, parse_score
    head, body, _ = diff(target, draft, 40)
    score = parse_score(head)
    sim = similarity(target, score)
    if score and cause(body) == 'target-only paddub':
        notes.append('permute skipped: target-only paddub')  # s89: permuter cannot add it
    elif score and perm_time and sim is not None and sim >= PERM_SIMILARITY:
        lst = Path(tempfile.mkstemp(prefix='t0-', suffix='.txt', dir=scratch or ROOT / 'try')[1])
        out = lst.with_suffix('.out')
        lst.write_text(fn + '\n')
        cpu('tools/permute_batch.py', str(lst), '--time', str(perm_time), '--par', '1', '--out', str(out))
        res = out.read_text().split() if out.is_file() else []
        notes.append('permute ' + (' '.join(res[1:2]) or 'none'))
        if res[1:2] == ['MATCH']:
            cpu('tools/permute_splice.py', str(out))  # rewrites try/am/<fn>.c on MATCH
            score = parse_score(diff(target, draft, 0)[0])
        elif res[1:2] and res[1].startswith('diff=') and int(res[1][5:]) < score:
            notes.append('permuter best not spliced: ' + res[2])
        lst.unlink(); out.unlink(missing_ok=True)
    return score, draft, notes + [f'similarity {sim:.3f}' if sim is not None else 'no compile']


class RepairBudget:
    """Shared across a run/pool; serialize CPU repair and charge actual elapsed time."""
    def __init__(self, seconds=600):
        self.remaining = seconds
        self.lock = threading.Lock()


def repair_best(target, draft, score, seconds=30, max_variants=12, budget=None, stop=None):
    """Hard-bound only this child's process group; retain each fully scored improvement."""
    import signal
    budget = budget or RepairBudget(seconds)
    stop = stop or (lambda: False)
    info = dict(before=score, after=score, best=str(draft) if draft else None,
                attempts=[], stopped=None, reasons=[])
    if draft is None or not Path(draft).is_file() or seconds <= 0 or max_variants <= 0:
        info['stopped'] = 'repair-disabled-or-no-draft'
        return score, draft, info
    while not budget.lock.acquire(timeout=0.1):
        if stop():
            info['stopped'] = 'user-stop-or-until'
            return score, draft, info
    try:
        allowed = min(seconds, budget.remaining)
        if allowed <= 0 or stop():
            info['stopped'] = 'run-cpu-cap' if allowed <= 0 else 'user-stop-or-until'
            return score, draft, info
        with scratch_runs.scope('cpu-repair', target, ROOT) as run:
            out = run / 'targets' / target
            out.mkdir(parents=True, exist_ok=True)
            report = out / 'repair.json'
            cmd = [sys.executable, str(ROOT / 'tools/match_repair.py'), target,
                   '--draft', str(Path(draft).resolve()), '--out', str(out),
                   '--seconds', str(allowed), '--max-variants', str(max_variants)]
            started = time.monotonic()
            stopped = None
            try:
                with (run / 'logs' / 'repair.log').open('w') as log:
                    proc = subprocess.Popen(cmd, cwd=ROOT, stdin=subprocess.DEVNULL, stdout=log, stderr=log,
                                            env=scratch_runs.environment(), **xplat.group_kwargs())
                    try:
                        while proc.poll() is None:
                            remaining = allowed - (time.monotonic()-started)
                            if stop() or remaining <= 0:
                                stopped = 'user-stop-or-until' if stop() else 'target-or-run-cpu-cap'
                                break
                            try:
                                proc.wait(timeout=min(0.1, remaining))
                            except subprocess.TimeoutExpired:
                                pass
                    finally:
                        # Kill the child's group even if its parent exited unexpectedly;
                        # compiler grandchildren must not survive a timeout/error.
                        try:
                            xplat.killpg(proc.pid, xplat.SIGKILL)
                        except ProcessLookupError:
                            pass
                        proc.wait()
                if report.is_file():
                    data = json.loads(report.read_text())
                    path = Path(data.get('best') or '')
                    if (data.get('target') == target and type(data.get('after')) is int
                            and path.is_relative_to(out.resolve()) and path.is_file()):
                        info = data
                if stopped:
                    info['stopped'] = stopped
                elif proc.returncode and not report.is_file():
                    info['stopped'] = 'repair-error'
                info['evidence'] = str(report)
                info['wall_s'] = round(time.monotonic()-started, 3)
            finally:
                budget.remaining = max(0, budget.remaining-(time.monotonic()-started))
            info['input_score'] = score
            improved = type(info.get('after')) is int and (score is None or info['after'] < score)
            if not improved:
                info.update(after=score, best=str(draft))
            info['improved'] = improved
            from atomic_write import write_atomic
            write_atomic(str(report), json.dumps(info, indent=2) + '\n')
            return info['after'], Path(info['best']), info
    finally:
        budget.lock.release()


def log_repair(target, owner, info):
    import matching as m
    m.log_attempt(m.Queue(m.default_queue()), kind='cpu', target=target, owner=owner,
                  tier='cpu-repair', model='cpu', tokens_in=0, tokens_out=0, cost_usd=0,
                  diff_before=info.get('input_score', info.get('before')), diff_after=info.get('after'),
                  wall_s=info.get('wall_s', 0), evidence=info.get('evidence'),
                  outcome='match' if info.get('after') == 0 else 'improved' if info.get('improved') else 'fail',
                  limitations=info.get('stopped'))


TWIN_REPAIR_OUT = ROOT / 'try/r101/daemon'


def twin_repair(target, draft=None, out=None):
    """R101 opt-in CPU step: matched exact twin's C transplanted/dupret-fixed onto target,
    scored with tucmp (src/ untouched). Returns (score, draft path or None, info)."""
    import match_twin_repair as tr
    if not tr.is_game(target.split('/')[0]):
        return None, None, {'skipped': 'library'}
    t0 = time.time()
    res = tr.repair(target, draft=str(draft) if draft else None)
    info = {k: res.get(k) for k in ('name', 'twin', 'tried')}
    info['wall_s'] = round(time.time() - t0, 1)
    if res.get('score') is None:
        return None, None, info
    path = Path(out or TWIN_REPAIR_OUT) / (target.replace('/', '__') + '.c')
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(res['code'])
    return res['score'], path, info


def log_twin_repair(target, owner, before, after, info):
    import matching as m
    m.log_attempt(m.Queue(m.default_queue()), kind='cpu', target=target, owner=owner, tier='twin-repair',
                  model='cpu', tokens_in=0, tokens_out=0, cost_usd=0, diff_before=before, diff_after=after,
                  wall_s=info.get('wall_s', 0), outcome='match' if after == 0 else
                  'improved' if after is not None and (before is None or after < before) else 'fail',
                  limitations='; '.join(f'{k}={v}' for k, v in info.items() if v is not None) or None)


def apply_twin_repair(a, target, score, best):
    """Run twin_repair when enabled and the target is not yet a MATCH; keep the better draft."""
    if not getattr(a, 'twin_repair', False) or score == 0:
        return score, best, False
    PHASE.get()(dict(stage='twin-repair'))
    t_score, t_draft, info = twin_repair(target, best)
    log_twin_repair(target, a.owner, score, t_score, info)
    if t_score is not None and (score is None or t_score < score):
        return t_score, t_draft, True
    return score, best, False


def log_tier0(target, owner, score, notes, wall_s, outcome):
    import matching as m
    m.log_attempt(m.Queue(m.default_queue()), kind='cpu', target=target, owner=owner, tier='tier0', model='cpu',
                  tokens_in=0, tokens_out=0, cost_usd=0, wall_s=wall_s, diff_after=score,
                  outcome=outcome, limitations='; '.join(notes) or None)


def matching(*args, env=None):
    r = subprocess.run([sys.executable, str(ROOT / 'tools/matching.py'), *args], cwd=ROOT, env=env,
                       stdin=subprocess.DEVNULL, capture_output=True, text=True)
    if r.returncode:
        raise RuntimeError(f'matching.py {args[0]}: ' + (r.stderr or r.stdout).strip()[-400:])
    return r.stdout


def include_asm_count():
    """Game-code INCLUDE_ASM only; library/SDK TUs (config/library_tus.txt) stay asm and are not counted."""
    from library import is_library_tu
    return sum(p.read_text().count('INCLUDE_ASM(') for p in (ROOT / 'src').glob('*.c') if not is_library_tu(p.stem))


# Context is installed separately in each pool worker; totals belong to one run.
RUN_ACCOUNTING = ContextVar('run_accounting', default=None)


class RunAccounting:
    def __init__(self):
        self.lock = threading.Lock()
        self.before = include_asm_count()
        self.usage = dict(tokens_in=0, tokens_out=0, cost_usd=0.0)
        self.calls = self.done = 0
        self.outs = []
        self.reason = 'error'

    def call(self, usage):
        import math
        with self.lock:
            self.calls += 1
            for key, total in self.usage.items():
                value = usage.get(key)
                valid = (isinstance(value, (int, float)) and not isinstance(value, bool)
                         and math.isfinite(value) and value >= 0)
                self.usage[key] = total + value if total is not None and valid else None

    def result(self, out):
        with self.lock:
            self.done += 1
            self.outs.append(out)  # batch integration updates these dictionaries

    def handoff(self, a):
        after = include_asm_count()
        shown = lambda value: 'unknown' if value is None else str(value)
        statuses = {}
        for out in self.outs:
            status = out.get('status', 'unknown')
            statuses[status] = statuses.get(status, 0) + 1
        commits = ', '.join(sorted({o['commit'] for o in self.outs if o.get('commit')})) or 'none'
        blocked = sorted({o['openai_stop'] for o in self.outs if o.get('openai_stop')})
        uncommitted = 'verified sources for review' if statuses.get('verified') else 'not inspected'
        reasons = {o['target']: o['reason'] for o in self.outs if o.get('reason') and o.get('target')}
        skips = f'skip reasons={json.dumps(reasons, sort_keys=True)}; ' if reasons else ''
        return (f'- {datetime.now().date()} (Match: automatic daemon handoff; {a.owner}): '
                f'{self.done} targets, {self.calls} model calls; stopped={self.reason}; '
                f'statuses={json.dumps(statuses, sort_keys=True)}; {skips}dispatch blocks={blocked} (commits: {commits}). '
                f'Before → after {self.before} -> {after} game INCLUDE_ASM; '
                f'tokens in/out {shown(self.usage["tokens_in"])}/{shown(self.usage["tokens_out"])}; '
                f'cost USD {shown(self.usage["cost_usd"])}; tests: not run by handoff. '
                f'Uncommitted: {uncommitted}. Running: no daemon workers. '
                f'Next: review queue/results and ownership before resuming. Released: none (ownership unchanged).')


def docs_owned(owner):
    if not owner:
        return False
    try:
        lines = (ROOT / 'CONTEXT.md').read_text().splitlines()
    except OSError:
        return False
    for line in lines:
        cells = [cell.strip() for cell in line.split('|')]
        if len(cells) == 7 and cells[1:3] == ['Docs', 'Operating manual']:
            return cells[4:6] == [owner, 'claimed']
    return False


def run_one(a, log):
    accounting = getattr(a, 'accounting', None)
    token = RUN_ACCOUNTING.set(accounting)
    import matching as m, uuid
    run_token = m.RUN_ID.set(uuid.uuid4().hex)  # R29: links call/cpu records to the run summary
    try:
        try:
            out = _run_one(a, log)
            out['run_id'] = m.RUN_ID.get()
            if out.get('status') != 'submitted MATCH':
                record_result(out, a.owner)
        except BaseException as error:
            out = dict(target=a.target, status='skipped' if isinstance(error, RuntimeError) else 'error',
                       reason=skip_reason(error))
            if isinstance(error, RuntimeError):
                record_result(out, a.owner)
            if accounting is not None:
                accounting.result(out)
            raise
        if accounting is not None:
            accounting.result(out)
        return out
    finally:
        m.RUN_ID.reset(run_token)
        RUN_ACCOUNTING.reset(token)


class Heartbeat:
    """Background `matching.py heartbeat` every `interval` seconds until stopped.
    Failures are ignored (the claim may have been recovered); the dashboard then
    shows the true age instead of a fabricated fresh heartbeat."""
    def __init__(self, target, owner, token, env=None, interval=15):
        self.args = ('heartbeat', target, '--owner', owner, '--token', token)
        self.env, self.interval, self.beats = env, interval, 0
        self.done = threading.Event()
        self.thread = threading.Thread(target=self.loop, daemon=True)
        self.thread.start()

    def loop(self):
        while not self.done.wait(self.interval):
            try:
                matching(*self.args, env=self.env)
                self.beats += 1
            except Exception:  # noqa: BLE001 - a missed beat must not stop the run
                pass

    def stop(self):
        self.done.set()
        self.thread.join(self.interval + 5)


def record_phase(target, owner, token, value, env=None):
    # Telemetry must not fail an otherwise valid matching run.
    try:
        matching('phase', target, '--owner', owner, '--token', token,
                 '--value', json.dumps(value), env=env)
    except Exception:
        pass


def batch_phase(targets, owner, value, env):
    import matching as m
    # Batch candidates retain their original claims. Never serialize these tokens.
    try:
        import match_db
        tasks = match_db.read_tasks(m.default_queue())
        claims = [(t, tasks[t].get('token')) for t in targets if tasks.get(t, {}).get('owner') == owner]
    except (OSError, ValueError, KeyError):
        return
    for target, token in claims:
        record_phase(target, owner, token, value, env)


def _run_one(a, log):
    with scratch_runs.scope('daemon-target', getattr(a, 'target', None), ROOT):
        return _run_one_scoped(a, log)


def _run_one_scoped(a, log):
    """Claim one queue target, attempt it, integrate and commit on MATCH. Returns a summary dict."""
    env = dict(scratch_runs.environment(), **({'MATCH_ROW_OWNER': a.row_owner} if a.row_owner else {}))
    claim = json.loads(matching('claim', '--owner', a.owner, *(['--target', a.target] if a.target else []),
                                *(['--retry-submitted'] if getattr(a, 'retry_submitted', False) else []), env=env))
    target, token = claim['target'], claim['token']
    # Keep the claim's heartbeat fresh through tier 0 and model calls; `matching.py run`
    # (submission) heartbeats itself, so stop before any further queue command.
    beat = Heartbeat(target, a.owner, token, env)
    phase_token = PHASE.set(lambda value: record_phase(target, a.owner, token, value, env))
    repair_info = None
    try:
        import matching as m
        if m.RUN_ID.get():
            env['MATCH_RUN_ID'] = m.RUN_ID.get()
        t0 = time.time()
        tier = a.backend
        model = a.backend
        park_reason = None
        perm_time = getattr(a, 'perm_time', 300)
        # R62: with model calls ahead, the permuter waits until they fail (s95: ~300 s stalls
        # before one-call model MATCHes). --permute-first restores the R09 order.
        defer = bool(perm_time) and a.attempts > 0 and not getattr(a, 'permute_first', False)
        fingerprint = unchanged = None
        if RETRY_POLICY.get() == 'progress':
            # R88: a parked target is not re-asked until its inputs change or a retry is explained.
            import matching as m
            seed_draft = (claim.get('seed') or {}).get('draft')
            fingerprint = target_fingerprint(target, [default_draft(target), seed_draft])
            previous = parked_targets(m.default_queue() / 'attempts.jsonl').get(target)
            reason = getattr(a, 'retry_reason', None)
            if previous and f'fp={fingerprint}' in (previous.get('limitations') or '') and not reason:
                unchanged = previous  # no tier 0 and no model call; re-parked below with the same fp
            elif previous and reason:
                log_policy(target, a.owner, 'explicit-retry', reason, 'fp=' + fingerprint)
        run_tier0 = getattr(a, 'tier0', True) and not unchanged
        if run_tier0:
            PHASE.get()(dict(stage='tier0'))
        score, best, notes = tier0(target, 0 if defer else perm_time) if run_tier0 else (None, None, [])
        if run_tier0:
            log_tier0(target, a.owner, score, notes, round(time.time() - t0, 1), 'match' if score == 0 else 'fail')
        seed = claim.get('seed') or {}
        if seed.get('draft') and Path(seed['draft']).is_file() and (score is None or seed['score'] < score):
            score, best = seed['score'], Path(seed['draft'])  # R52: retry keeps the best earlier draft
        if not unchanged:  # R101: exact-twin repair before any model call (opt-in)
            score, best, _ = apply_twin_repair(a, target, score, best)
        if unchanged:
            score, best, tier = unchanged.get('diff_after'), None, 'parking'
            usage = {'tokens_in': 0, 'tokens_out': 0, 'cost_usd': 0.0}
            park_reason = 'parked-unchanged; fp=' + fingerprint
        elif score == 0:  # full CPU match: straight to integration, no model call
            tier, usage = 'tier0', {'tokens_in': 0, 'tokens_out': 0, 'cost_usd': 0.0}
        elif getattr(a, 'strong_tier', False):
            import matching as m
            previous = parked_targets(m.default_queue() / 'attempts.jsonl').get(target)
            if previous and not getattr(a, 'retry_parked', False):
                usage = {'tokens_in': 0, 'tokens_out': 0, 'cost_usd': 0.0}
                tier, park_reason = 'parking', previous.get('limitations') or 'already-parked'
            else:
                score, best, usage, tier, park_reason = strong_route(target, score, best, a.owner, a.attempts, log)
        elif getattr(a, 'cheap_tier', False):
            score, best, usage, tier = model_tier(target, score, best, a.owner, a.attempts, log)
        elif getattr(a, 'cross_vendor_retry', None):
            score, best, usage, tier, model = cross_vendor_attempts(
                target, a.backend, a.cross_vendor_retry, a.attempts, best, a.owner, log,
                budget=getattr(a, 'openai_budget', None))
        else:
            routes = getattr(a, 'routes', None) or {}
            if routes:  # R15: learned cheapest backend for this failure class, else --backend
                from match_route import diff_class
                tier = model = routes.get(diff_class(score), a.backend)
            # R29: serial/pool/learned-route calls get per-call records like the other tiers.
            progress = None
            if fingerprint is not None:
                seconds = getattr(a, 'target_seconds', None)
                progress = {'deadline': time.time() + seconds} if seconds else {}
            score, best, usage = attempt_loop(target, configured_backend(model, getattr(a, 'openai_budget', None)),
                                             a.attempts, draft=best, log=call_recorder(target, a.owner, tier, model, log),
                                             **({'progress': progress} if progress is not None else {}))
            if progress is not None and score != 0 and progress.get('stop') not in (None, 'global-call-cap'):
                park_reason = f"{progress['stop']}; fp={fingerprint}"
            if a.attempts <= 0:  # no model was asked: label the summary by what actually ran
                tier = model = 'tier0' if getattr(a, 'tier0', True) else 'none'
        if defer and getattr(a, 'tier0', True) and score != 0 and tier not in ('parking', 'tier0'):
            PHASE.get()(dict(stage='tier0'))
            if not hasattr(a, 'repair_budget'):
                a.repair_budget = RepairBudget(getattr(a, 'repair_cpu_seconds', 600))
            deadline = getattr(a, 'repair_deadline', None)
            stopped = getattr(a, 'repair_stopped', [])
            p_score, p_draft, repair_info = repair_best(
                target, best, score, seconds=min(perm_time, getattr(a, 'repair_seconds', 30)),
                max_variants=getattr(a, 'repair_variants', 12), budget=a.repair_budget,
                stop=lambda: bool(stopped) or (deadline is not None and time.time() >= deadline))
            log_repair(target, a.owner, repair_info)
            if p_score is not None and (score is None or p_score < score):
                score, best = p_score, p_draft
                # Keep nonzero progress through the normal worker submission too.
                park_reason = None
                if score == 0:
                    tier = 'tier0'  # CPU attribution; model usage remains charged.
            if score != 0 and repair_info.get('reasons'):
                park_reason = '; '.join(repair_info['reasons'])
                if fingerprint:
                    park_reason += '; fp=' + fingerprint

        if tier not in ('parking', 'tier0') and score != 0:  # R101: repair retained non-MATCH draft
            score, best, fixed = apply_twin_repair(a, target, score, best)
            if fixed:
                park_reason = None
                if score == 0:
                    tier = 'tier0'  # CPU attribution; model usage remains charged.

    except BundleTooLarge as error:
        beat.stop()
        matching('recover', target, '--expected-owner', a.owner, '--force',
                 '--reason', 'daemon: prompt too large; target skipped', env=env)
        return {'target': target, 'status': 'skipped', 'reason': str(error),
                'tier': tier, 'tokens_in': 0, 'tokens_out': 0, 'cost_usd': 0.0}
    except BackendError as error:
        beat.stop()
        # R76: release the claim so the target stays available; the run stops upstream.
        matching('recover', target, '--expected-owner', a.owner, '--force',
                 '--reason', 'daemon: backend error: ' + str(error)[-200:], env=env)
        raise
    finally:
        beat.stop()
        record_phase(target, a.owner, token, None, env)
        PHASE.reset(phase_token)
    out = {'target': target, 'score': score, 'tier': tier, 'draft': str(best) if best else None, **usage}
    if repair_info is not None:
        out['cpu_repair'] = repair_info
    if tier == 'cheap-skipped':
        out['reason'] = park_reason or cheap_skip_reason(target, score, best)
    budget = getattr(a, 'openai_budget', None)
    if budget is not None:
        with budget.lock:
            out.update(openai_cost_usd=budget.spent, openai_stop=budget.reason)
    meta = ['--tier', tier, '--model', 'cpu' if tier == 'tier0' else TIER_POLICY[tier]['backend'] if tier in TIER_POLICY else model,
            '--tokens-in', str(usage['tokens_in'] or 0), '--tokens-out', str(usage['tokens_out'] or 0)]
    if usage['cost_usd'] is not None:
        meta += ['--cost-usd', str(usage['cost_usd'])]
    if park_reason:
        submitted = False
        if repair_info and repair_info.get('improved') and best is not None:
            try:
                matching('run', target, '--owner', a.owner, '--token', token, '--draft', str(best), *meta, env=env)
                submitted = True
            except RuntimeError as error:
                out.update(status='blocked', error=str(error))
                return out
        park_target(target, a.owner, score, best, park_reason)
        if not submitted:
            matching('recover', target, '--expected-owner', a.owner, '--force',
                     '--reason', 'daemon parked: ' + park_reason, env=env)
        out.update(status='parked', reason=park_reason)
        return out
    if best is None or score is None:
        reason = 'no draft' if best is None else 'draft does not compile'
        matching('recover', target, '--expected-owner', a.owner, '--reason',
                 'daemon: ' + reason + '; no worker launched', '--force', env=env)
        out['status'] = reason
        return out
    try:
        matching('run', target, '--owner', a.owner, '--token', token, '--draft', str(best), *meta, env=env)
    except RuntimeError as e:
        out.update(status='blocked', error=str(e))
        return out
    if score != 0:
        out['status'] = 'submitted (not MATCH)'
        return out
    if getattr(a, 'batch', 1) > 1:
        out['status'] = 'submitted MATCH'  # integrated later by flush_batch
        return out
    before = include_asm_count()
    record_phase(target, a.owner, token, dict(stage='build-gates'), env)
    try:
        matching('integrate', target, '--owner', a.owner, env=env)
    except RuntimeError as e:
        out.update(status='rejected', error=str(e))  # integrate restored the source
        return out
    finally:
        record_phase(target, a.owner, token, None, env)
    after = include_asm_count()
    out.update(status='verified', include_asm=[before, after])
    record_phase(target, a.owner, token, None, env)
    if a.commit:
        record_phase(target, a.owner, token, dict(stage='committing'), env)
        tu, fn = target.split('/')
        msg = (f'Match: {fn} via match_daemon ({tier}), +1 matched ({after} game INCLUDE_ASM)\n\n'
               f'{before} -> {after} game INCLUDE_ASM; {round(time.time() - t0)} s, tokens in/out '
               f'{usage["tokens_in"]}/{usage["tokens_out"]}.\n\nCo-Authored-By: {a.coauthor}\n')
        try:
            paths = [f'src/{tu}.c']
            if subprocess.run(['git', 'diff', '--quiet', '--', 'config/c_data.txt'], cwd=ROOT).returncode:
                paths.append('config/c_data.txt')
            subprocess.run(['git', 'commit', '-q', '-m', msg, '--', *paths], cwd=ROOT, check=True)
        finally:
            record_phase(target, a.owner, token, None, env)
        rev = subprocess.run(['git', 'rev-parse', 'HEAD'], cwd=ROOT, capture_output=True, text=True).stdout.strip()
        matching('finish', target, '--commit', rev, env=env)
        out.update(status='integrated', commit=rev)
    return out


def skip_reason(error):
    """R53: the queue's per-target reason (matching.py claim), not the generic empty-queue text."""
    text = str(error)
    for marker in ('target not available: ', 'STOP: '):
        if marker in text:
            text = text.split(marker, 1)[1]
    return text.strip()[-300:]


def record_result(out, owner):
    """Terminal outcome, not another billable attempt; batch submission is provisional."""
    import matching as m
    m.log_attempt(m.Queue(m.default_queue()), kind='result', target=out.get('target'),
                  owner=owner, run_id=out.get('run_id'), tier=out.get('tier'),
                  outcome=out.get('status'), evidence=out.get('commit'),
                  limitations=out.get('reason') or out.get('error'))


def flush_batch(a, outs):
    """R20: one integrate-batch (one gate build unless something fails) for the MATCHes in outs."""
    env = dict(scratch_runs.environment(), **({'MATCH_ROW_OWNER': a.row_owner} if a.row_owner else {}))
    targets = [o['target'] for o in outs]
    if len(targets) > 1:
        import automatch as am
        am._DATA.clear()
        if any(am._fn_tables((ROOT / 'src' / (t.split('/')[0] + '.c')).read_text(), t.split('/')[1])
               for t in targets):
            return sum(flush_batch(a, [out]) for out in outs)
    before = include_asm_count()
    batch_phase(targets, a.owner, dict(stage='build-gates'), env)
    try:
        r = json.loads(matching('integrate-batch', *targets, '--owner', a.owner, env=env).split('\nCommit')[0])
    finally:
        batch_phase(targets, a.owner, None, env)
    after = include_asm_count()
    for o in outs:
        t = o['target']
        if t in r['verified']:
            o['status'] = 'verified'
        else:
            o.update(status='rejected', error=(r['rejected'].get(t) or r['skipped'].get(t) or '')[-300:])
    if r['verified'] and a.commit:
        tus = sorted({f"src/{t.split('/')[0]}.c" for t in r['verified']} | set(r.get('commit_paths', [])))
        msg = (f'Match: {len(r["verified"])} via match_daemon batch ({a.backend}), +{before - after} matched '
               f'({after} game INCLUDE_ASM)\n\n{before} -> {after} game INCLUDE_ASM; {r["builds"]} gate build(s): '
               + ', '.join(t.split('/')[1] for t in r['verified']) + f'.\n\nCo-Authored-By: {a.coauthor}\n')
        batch_phase(r['verified'], a.owner, dict(stage='committing'), env)
        try:
            subprocess.run(['git', 'commit', '-q', '-m', msg, '--', *tus], cwd=ROOT, check=True)
        finally:
            batch_phase(r['verified'], a.owner, None, env)
        rev = subprocess.run(['git', 'rev-parse', 'HEAD'], cwd=ROOT, capture_output=True, text=True).stdout.strip()
        for o in outs:
            if o['status'] == 'verified':
                matching('finish', o['target'], '--commit', rev, env=env)
                o.update(status='integrated', commit=rev)
    for out in outs:
        record_result(out, a.owner)
    return r['builds']


def read_targets(path):
    lines = (l.split('#')[0].strip() for l in Path(path).read_text().splitlines())
    return [l for l in lines if l]


def run_targets(run_id):
    """Targets from a matching.db runs row (settings.targets), the R155/R156 replacement for target text files."""
    import match_db
    row = match_db.run_get(ROOT / 'try/matching', run_id)
    listed = (row or {}).get('settings', {}).get('targets')
    if not isinstance(listed, list) or not listed:
        raise SystemExit(f'run {run_id} has no targets in matching.db')
    return [str(t).split()[0] for t in listed]


def until_ts(hhmm, now=None):
    """Epoch time of the next HH:MM (today, or tomorrow if already past)."""
    now = now or time.time()
    h, m = map(int, hhmm.split(':'))
    lt = time.localtime(now)
    t = time.mktime((lt.tm_year, lt.tm_mon, lt.tm_mday, h, m, 0, 0, 0, -1))
    return t + 86400 if t <= now else t


def stop_reason(deadline, max_usd, spent, now=None):
    """Checked between targets only, so in-flight work always drains (R16)."""
    if deadline is not None and (now or time.time()) >= deadline:
        return 'until'
    if max_usd is not None and spent >= max_usd:
        return 'max-usd'
    return None


def claude_usage(a):
    """R17: Claude five-hour usage percent from --usage-cmd, or None when no gate is set.
    Claude CLI rate_limit_event carries only status, not a percentage, so the
    reading comes from a user-supplied command (method UNVERIFIED beyond that)."""
    cmd = getattr(a, 'usage_cmd', None)
    if not cmd:
        return None
    r = subprocess.run(cmd, shell=True, cwd=ROOT, stdin=subprocess.DEVNULL,
                       capture_output=True, text=True, timeout=60)
    m = re.search(r'\d+(?:\.\d+)?', r.stdout)
    if r.returncode or not m:
        raise RuntimeError('usage command gave no percentage: ' + (r.stdout + r.stderr)[-200:])
    return float(m.group())


def uses_claude(a, names):
    """True when this run can dispatch to Claude (backend, pool, tiers or retry)."""
    return (any(BACKEND_VENDORS.get(n) == 'anthropic' for n in names)
            or getattr(a, 'cheap_tier', False) or getattr(a, 'strong_tier', False)
            or BACKEND_VENDORS.get(getattr(a, 'cross_vendor_retry', None)) == 'anthropic'
            or any(BACKEND_VENDORS.get(b) == 'anthropic' for b in (getattr(a, 'routes', None) or {}).values()))


def usage_gate(a, names):
    """Checked between dispatches. Returns (stop reason or None, names still allowed).
    >= --claude-hard-stop: stop everything; >= --claude-soft-stop: no new Claude work."""
    try:
        pct = claude_usage(a)
    except Exception as e:  # unknown usage: fail closed
        return 'usage-check-failed: %s' % e, names
    if pct is None:
        return None, names
    if pct >= a.claude_hard_stop:
        return 'claude-5h-hard (%.0f%% >= %.0f%%)' % (pct, a.claude_hard_stop), names
    if pct >= a.claude_soft_stop and uses_claude(a, names):
        kept = [n for n in names if BACKEND_VENDORS.get(n) not in ('anthropic',)]
        tiered = getattr(a, 'cheap_tier', False) or getattr(a, 'strong_tier', False) or getattr(a, 'routes', None) \
            or BACKEND_VENDORS.get(getattr(a, 'cross_vendor_retry', None)) == 'anthropic'
        if not kept or tiered:
            return 'claude-5h-soft (%.0f%% >= %.0f%%)' % (pct, a.claude_soft_stop), names
        return None, kept
    return None, names


def backend_wave(names, workers):
    """Weighted round-robin wave: cheapest first, one per backend per pass.
    Respect both the global worker cap and every backend's configured cap."""
    order = sorted(set(names), key=lambda name: (BACKEND_POLICY[name]['cost_weight'], name))
    wave = []
    while len(wave) < workers:
        added = False
        for name in order:
            if len(wave) >= workers:
                break
            if wave.count(name) < BACKEND_POLICY[name]['concurrency']:
                wave.append(name)
                added = True
        if not added:
            break
    if not wave:
        raise ValueError('backend policy provides no worker slots')
    return wave


def run_parallel(a, targets, log=None):
    """Rolling pool of queue workers; the calling thread alone integrates.
    A worker is run_one with batching forced, so it can submit but cannot apply
    source. R62: a free backend slot takes the next target at once (no wave barrier,
    s95 idled ~630 s on one slow sibling). Limits are checked before each dispatch.
    Every flush first pauses dispatch and drains all in-flight workers, so integration
    never overlaps scoring, including on worker errors."""
    from concurrent.futures import FIRST_COMPLETED, ThreadPoolExecutor, wait
    names = a.backends.split(',') if a.backends else [a.backend]
    slots = backend_wave(names, a.workers)
    deadline = until_ts(a.until) if a.until else None
    spent, done, index, pending, errors = 0.0, 0, 0, [], []
    running = {}  # future -> (dispatch order, worker)
    coordinator = argparse.Namespace(**vars(a))
    coordinator.backend = ','.join(sorted(set(names)))

    def emit(out):
        accounting = getattr(a, 'accounting', None)
        if accounting is not None and 'stopped' in out:
            accounting.reason = out['stopped']
        print(json.dumps(out), flush=True)

    def collect(futures):
        nonlocal spent, done
        for future in sorted(futures, key=lambda f: running[f][0]):
            worker = running.pop(future)[1]
            try:
                out = future.result()
            except RuntimeError as e:
                out = {'target': worker.target, 'status': 'skipped', 'reason': skip_reason(e), 'error': str(e)[-300:]}
            except Exception as e:
                errors.append(e)
                out = {'target': worker.target, 'status': 'error', 'error': str(e)[-300:]}
            spent += out.get('cost_usd') or 0
            done += 1
            if out.get('status') == 'submitted MATCH':
                pending.append((worker.order, out))
            else:
                emit(out)

    def drain():
        if running:
            collect(wait(running)[0])

    def flush():
        drain()  # integration cannot overlap scoring
        if pending:
            outs = [out for _, out in sorted(pending, key=lambda p: p[0])]
            flush_batch(coordinator, outs)
            for out in outs:
                emit(out)
            pending.clear()

    def free_slot():
        busy = [w.backend for _, w in running.values()]
        for name in dict.fromkeys(slots):
            if slots.count(name) > busy.count(name):
                return name
        return None

    why = None
    with ThreadPoolExecutor(max_workers=len(slots)) as pool:
        while not errors:
            if len(pending) >= a.batch:
                flush()
                continue
            backend = free_slot() if index < len(targets) else None
            if backend:
                why = 'user-stop' if getattr(a, 'repair_stopped', []) else stop_reason(deadline, a.max_usd, spent)
                if not why:
                    why, allowed = usage_gate(a, names)
                    if allowed != names:
                        names = allowed
                        slots = backend_wave(names, a.workers)
                        emit({'usage_gate': 'claude dropped from pool', 'backends': names})
                        continue
                if why:
                    break
                worker = argparse.Namespace(**vars(a))
                worker.target, worker.backend, worker.order = targets[index], backend, index
                worker.batch = max(2, a.batch)  # workers never integrate, even --batch 1
                running[pool.submit(copy_context().run, run_one, worker, log)] = (index, worker)
                index += 1
                continue
            if not running:
                break
            collect(wait(running, return_when=FIRST_COMPLETED)[0])
        flush()
    if errors and isinstance(errors[0], BackendError):  # R76: report the API text, not a crash
        emit({'stopped': 'backend-error', 'error': str(errors[0])[-300:], 'done': done, 'cost_usd': round(spent, 4)})
        return
    if errors:
        raise RuntimeError('parallel worker failed after draining pool: ' + str(errors[0])) from errors[0]
    emit({'stopped': why or 'exhausted', 'done': done, 'cost_usd': round(spent, 4)})


def execute_run(a, targets):
    import signal
    stopped = []
    deadline_token = RUN_DEADLINE.set(None)
    previous = signal.signal(signal.SIGINT, lambda *_: stopped.append(True))
    try:
        return _execute_run(a, targets, stopped)
    finally:
        signal.signal(signal.SIGINT, previous)
        RUN_DEADLINE.reset(deadline_token)


def _execute_run(a, targets, stopped):
    a.repair_stopped = stopped
    a.repair_deadline = getattr(a, 'local_deadline', None) or (until_ts(a.until) if a.until else None)
    RUN_DEADLINE.set(a.repair_deadline)
    a.repair_budget = RepairBudget(getattr(a, 'repair_cpu_seconds', 600))
    def emit(out):
        if 'stopped' in out:
            a.accounting.reason = out['stopped']
        print(json.dumps(out), flush=True)

    if a.workers > 1 or a.backends:
        run_parallel(a, targets, log=lambda r: print(json.dumps(r), file=sys.stderr))
        return
    deadline = a.repair_deadline
    spent, done, pending = 0.0, 0, []
    def flush(outs):
        if outs:
            flush_batch(a, outs)
            for o in outs: emit(o)
            outs.clear()
    for t in targets:
        budget = CALL_BUDGET.get()
        why = 'user-stop' if stopped else 'global-call-cap' if budget is not None and budget['left'] <= 0 else stop_reason(deadline, a.max_usd, spent)
        if not why:
            why, allowed = usage_gate(a, [a.backend])
            why = why or (None if allowed else 'claude-5h-soft')
        if why:
            flush(pending)
            emit({'stopped': why, 'done': done, 'cost_usd': round(spent, 4)})
            return
        a.target = t
        try:
            out = run_one(a, log=lambda r: print(json.dumps(r), file=sys.stderr))
        except BackendError as e:  # R76: auth/model/quota failure: no further target can succeed
            flush(pending)
            emit({'target': t, 'status': 'error', 'error': str(e)[-300:]})
            emit({'stopped': 'backend-error', 'error': str(e)[-300:], 'done': done, 'cost_usd': round(spent, 4)})
            return
        except RuntimeError as e:  # e.g. target already claimed/done: skip, keep sweeping
            out = {'target': t, 'status': 'skipped', 'reason': skip_reason(e), 'error': str(e)[-300:]}
        spent += out.get('cost_usd') or 0
        done += 1
        if out.get('status') == 'submitted MATCH':
            pending.append(out)
            if len(pending) >= a.batch:
                flush(pending)
            continue
        emit(out)
    flush(pending)
    emit({'stopped': 'exhausted', 'done': done, 'cost_usd': round(spent, 4)})
    return


def run_session(a, targets):
    with scratch_runs.scope('daemon-session', repo=ROOT):
        return _run_session(a, targets)


def _run_session(a, targets):
    a.accounting = RunAccounting()
    try:
        execute_run(a, targets)
    finally:
        line = a.accounting.handoff(a)
        # Check at write time: a foreign claim must never be overridden.
        written, write_error = False, None
        original_error = sys.exc_info()[0] is not None
        try:
            if docs_owned(a.docs_owner):
                with Path(a.history).open('a') as history:
                    history.write('\n' + line + '\n')
                written = True
        except OSError as error:
            write_error = error
        print(json.dumps(dict(handoff=line, history_written=written,
                              history_error=str(write_error) if write_error else None)), flush=True)
        if write_error and not original_error:
            raise write_error


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest='cmd', required=True)
    p = sub.add_parser('parked', help='latest parked targets and reason codes from attempts log')
    p.add_argument('--log', default=str(ROOT / 'try/matching/attempts.jsonl'))
    p = sub.add_parser('report', help='candidate match rates per tier (not integration rates)')
    p.add_argument('--log', default=str(ROOT / 'try/matching/attempts.jsonl'))
    p = sub.add_parser('try', help='run the attempt loop on one target without touching the queue')
    p.add_argument('target'); p.add_argument('--backend', choices=sorted(BACKENDS), default='stub')
    p.add_argument('--attempts', type=int, default=3); p.add_argument('--scratch'); p.add_argument('--draft')
    p.add_argument('--max-openai-usd', type=float, help='OpenAI per-call dispatch threshold; unknown costs block dispatch')
    p = sub.add_parser('run', help='unattended: claim -> attempts -> integrate -> commit (R08)')
    p.add_argument('--target', help='exact queue target (default: next available)')
    p.add_argument('--backend', choices=sorted(BACKENDS), default='stub')
    p.add_argument('--attempts', type=int, default=3); p.add_argument('--owner', default='daemon')
    p.add_argument('--workers', type=int, default=1, help='R13: concurrent submit workers; integration stays serial')
    p.add_argument('--backends', help='R13: comma-separated backend pool (overrides --backend)')
    p.add_argument('--count', type=int, default=1, help='targets to process (ignored with --targets)')
    p.add_argument('--targets', help='file of TU/FN lines (# comments ok); run each in order')
    p.add_argument('--run', dest='run_id', help='read targets from this matching.db runs row (settings.targets), as the dashboard records them')
    p.add_argument('--local-run-manifest', help='R90 dashboard-owned durable plan')
    p.add_argument('--max-targets', type=int, help='stop after this many targets (R16)')
    p.add_argument('--until', help='HH:MM local: start no new target at or after this time (R16)')
    p.add_argument('--max-usd', type=float, help='stop once summed cost_usd reaches this (R16)')
    p.add_argument('--max-openai-usd', type=float, help='OpenAI per-call dispatch threshold; unknown costs block dispatch')
    p.add_argument('--learned-routes', help='R15: match_route.py report JSON; per-class backend, serial mode only')
    p.add_argument('--usage-cmd', help='R17: shell command printing Claude five-hour usage percent; checked between dispatches')
    p.add_argument('--claude-soft-stop', type=float, default=85, help='R17: at/over this %%, dispatch no new Claude work')
    p.add_argument('--claude-hard-stop', type=float, default=95, help='R17: at/over this %%, stop the run')
    p.add_argument('--history', default=str(ROOT / 'docs/HISTORY.md'), help='R19: handoff destination')
    p.add_argument('--docs-owner', help='R19: exact claimed Docs owner; otherwise handoff is emitted only')
    p.add_argument('--row-owner', help='CONTEXT Match row owner this run acts for (if the row is claimed)')
    p.add_argument('--commit', action='store_true', help='commit verified matches (else leave verified for review)')
    p.add_argument('--batch', type=int, default=1, help='R20: integrate this many MATCHes per gate build')
    p.add_argument('--coauthor', default='match_daemon <noreply@anthropic.com>')
    p.add_argument('--cross-vendor-retry', choices=sorted(BACKENDS),
                   help='R14: opt in to ONE call on this alternate vendor after a miss; serial mode only')
    p.add_argument('--strong-tier', action='store_true', help='R11: explicitly enable strong escalation after cheap tier')
    p.add_argument('--retry-parked', action='store_true', help='R11: retry parked targets with fresh tier-0 result')
    p.add_argument('--retry-submitted', action='store_true',
                   help='R52: re-claim submitted non-MATCH targets (best draft kept as seed)')
    p.add_argument('--cheap-tier', action='store_true', help='R10: Haiku only for <=8 diff lines, max 3 calls, no escalation')
    p.add_argument('--no-tier0', dest='tier0', action='store_false', help='R09: skip the CPU tier (automatch + permuter)')
    p.add_argument('--twin-repair', action='store_true', help='R101: opt-in exact-twin transplant/dupret before model calls and on retained non-MATCH drafts')
    p.add_argument('--perm-time', type=int, default=300, help='R09: permuter seconds on a near miss (0 = off)')
    p.add_argument('--repair-seconds', type=float, default=30, help='R89: hard deferred CPU seconds per target')
    p.add_argument('--repair-cpu-seconds', type=float, default=600, help='R89: cumulative deferred CPU wall seconds per run')
    p.add_argument('--repair-variants', type=int, default=12, help='R89: maximum directed variants per target')
    p.add_argument('--permute-first', action='store_true',
                   help='R62: permute before model calls (default: only after they fail)')
    p.add_argument('--retry-policy', choices=('baseline', 'progress'), default='baseline',
                   help='R88: progress = retry only on improvement or one repair hypothesis; local backends')
    p.add_argument('--target-seconds', type=float, help='R88: per-target model wall-clock cap (progress policy)')
    p.add_argument('--max-calls', type=int, help='R88: global model-call cap for this run; outranks per-target caps')
    p.add_argument('--edit-lines', type=int, help='R93: opt-in edit mode; reject replies changing more than N lines of the best draft (progress policy)')
    p.add_argument('--retry-temperature', type=float, help='R94: local sampling temperature for retries (attempt 2+)')
    p.add_argument('--retry-reason', help='R88: explicit, logged reason to re-ask parked targets with unchanged inputs')
    p.add_argument('--reopen-t4', action='store_true', help='reopen targets whose prior t4 attempt used older bundle version')
    for name in ('try', 'run'):
        sub.choices[name].add_argument('--prompt-context', choices=('baseline', 'rich'), default='baseline',
                                      help='opt-in R87 source evidence; baseline remains default')
    a = ap.parse_args()
    PROMPT_CONTEXT.set(getattr(a, 'prompt_context', 'baseline'))
    if a.cmd == 'parked':
        print(json.dumps(parked_targets(a.log), sort_keys=True))
        return
    if a.cmd == 'report':
        print(json.dumps(tier_report(a.log), sort_keys=True))
        return
    import math
    if a.cmd == 'run' and (any(not math.isfinite(v) or v < 0 for v in (a.repair_seconds, a.repair_cpu_seconds)) or a.repair_variants < 0):
        ap.error('repair limits must be finite and nonnegative')
    limit = getattr(a, 'max_openai_usd', None)
    if limit is not None and (not math.isfinite(limit) or limit < 0):
        ap.error('--max-openai-usd must be finite and nonnegative')
    a.openai_budget = OpenAIBudget(limit) if limit is not None else None
    if a.cmd == 'run':
        os.environ.setdefault('MATCH_SESSION_ID', uuid.uuid4().hex)  # R55: groups this invocation's rows
        if a.cross_vendor_retry:
            if a.cheap_tier or a.strong_tier or a.workers > 1 or a.backends:
                ap.error('--cross-vendor-retry requires serial backend mode (no pool or tier routing)')
            if ('stub' in (a.backend, a.cross_vendor_retry)
                    or BACKEND_VENDORS[a.backend] == BACKEND_VENDORS[a.cross_vendor_retry]):
                ap.error('--cross-vendor-retry requires two explicit, different model vendors')
        if a.retry_policy == 'progress':
            if a.backend not in LOCAL_BACKENDS or a.backends or a.workers > 1 or a.cheap_tier \
                    or a.cross_vendor_retry or a.learned_routes:
                ap.error('--retry-policy progress is serial and local-backend only (local-qwen14b/32b)')
            RETRY_POLICY.set('progress')
            if a.edit_lines is not None:
                if a.edit_lines < 1:
                    ap.error('--edit-lines must be positive')
                EDIT_LINES.set(a.edit_lines)
            if a.retry_temperature is not None:
                if not 0 <= a.retry_temperature <= 2:
                    ap.error('--retry-temperature must be within 0..2')
                RETRY_TEMPERATURE.set(a.retry_temperature)
        elif a.target_seconds or a.retry_reason or a.edit_lines is not None or a.retry_temperature is not None:
            ap.error('--target-seconds, --retry-reason and --edit-lines require --retry-policy progress')
        if a.max_calls is not None:
            if a.max_calls < 0:
                ap.error('--max-calls must be nonnegative')
            CALL_BUDGET.set({'left': a.max_calls})
        if a.workers < 1 or a.batch < 1:
            ap.error('--workers and --batch must be positive')
        a.routes = None
        if a.learned_routes:
            if a.cheap_tier or a.strong_tier or a.workers > 1 or a.backends or a.cross_vendor_retry:
                ap.error('--learned-routes is serial default routing only (no pool, tiers or retry)')
            from match_route import load_routes
            a.routes = load_routes(a.learned_routes)
            if any(b not in BACKENDS or b == 'stub' for b in a.routes.values()):
                ap.error('--learned-routes names an unknown backend')
        if a.backends and any(name not in BACKENDS for name in a.backends.split(',')):
            ap.error('--backends must contain known backend names separated by commas')
        if (a.workers > 1 or a.backends) and a.cheap_tier:
            ap.error('backend-pool concurrency and tier routing are separate modes')
        if a.cheap_tier and a.backend != 'stub':
            ap.error('--cheap-tier uses its own Haiku backend; omit --backend or --cheap-tier')
        if a.strong_tier and not a.cheap_tier:
            ap.error('--strong-tier requires explicit --cheap-tier')
        if a.cheap_tier and not a.tier0:
            ap.error('--cheap-tier requires tier 0')
        if a.run_id and a.targets:
            ap.error('give --run or --targets, not both')
        targets = run_targets(a.run_id) if a.run_id else read_targets(a.targets) if a.targets else [a.target] * a.count
        if a.max_targets is not None:
            targets = targets[:a.max_targets]
        if a.local_run_manifest:
            import match_local
            match_local.execute(sys.modules[__name__], a, targets)
        else:
            run_session(a, targets)
        return
    score, best, usage = attempt_loop(a.target, configured_backend(a.backend, a.openai_budget), a.attempts, a.scratch, a.draft,
                                      log=lambda r: print(json.dumps(r), file=sys.stderr))
    print(json.dumps({'target': a.target, 'score': score, 'draft': str(best) if best else None, **usage}))


if __name__ == '__main__':
    main()
