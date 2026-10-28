#!/usr/bin/env python3
"""Headless matching loop: models return C only; this script compiles and scores (roadmap R05+).

One attempt = bundle (asm + current draft + diff) -> backend -> C file in scratch ->
cmpfn score. Repeat up to --attempts, keeping the best draft. Models never run tools,
so the only tokens spent are the bundle and the reply.

  match_daemon.py try TU/FN --backend stub [--attempts 3] [--scratch DIR]
"""
import argparse
import json
from pathlib import Path
import re
import subprocess
import sys
import tempfile
import time

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'tools'))
from match_bundle import bundle, default_draft  # noqa: E402

# Stable across calls so backends can cache it. Lessons (R12) are appended here.
SYSTEM = """You match C to PS2 EE assembly compiled by Metrowerks MWCC 2.4.1 with -O3,p.
Reply with ONE complete C file in a ```c block and nothing else. Keep the #includes and
extern declarations; change only what is needed for byte-identical output. Preserve behaviour.
Do not invent struct fields: use existing types or raw offsets with casts."""
LESSONS = ROOT / 'docs/matching-lessons.md'

C_BLOCK = re.compile(r'```(?:c|C)?\n(.*?)```', re.S)


def system_prompt():
    return SYSTEM + ('\n\n' + LESSONS.read_text().strip() if LESSONS.is_file() else '')


def extract_c(reply):
    m = C_BLOCK.search(reply)
    return (m.group(1) if m else reply).strip() + '\n'


def stub_backend(prompt, system):
    """Echo the current draft back: exercises plumbing without spending tokens."""
    m = re.search(r'## Current C draft\n\n(.*?)\n\n## ', prompt, re.S)
    return '```c\n' + (m.group(1) if m else 'void f(void) {}') + '\n```', {'tokens_in': 0, 'tokens_out': 0, 'cost_usd': 0.0}


def claude_backend(model, effort='low'):
    """Headless Claude Code: no tools, no settings/MCP/CLAUDE.md, no saved session."""
    def call(prompt, system):
        r = subprocess.run(['claude', '-p', '--model', model, '--system-prompt', system, '--tools', '',
                            '--setting-sources', '', '--strict-mcp-config', '--no-session-persistence',
                            '--effort', effort, '--output-format', 'json'], input=prompt, capture_output=True, text=True,
                           timeout=600, cwd=tempfile.gettempdir())  # cwd outside repo: no CLAUDE.md
        out = json.loads(r.stdout)
        u = out.get('usage', {})
        return out.get('result', ''), {
            'tokens_in': (u.get('input_tokens') or 0) + (u.get('cache_read_input_tokens') or 0)
                         + (u.get('cache_creation_input_tokens') or 0),
            'tokens_out': u.get('output_tokens'), 'cost_usd': out.get('total_cost_usd'),
            'cache_read': u.get('cache_read_input_tokens'), 'model': model}
    return call


def codex_backend(model=None, effort='low'):
    """Headless Codex: read-only sandbox, ephemeral, run outside the repo. System text is
    prefixed to the prompt (codex has its own ~16k-token base prompt, mostly cached).
    ChatGPT-plan auth reports no dollar cost, so cost_usd is None."""
    def call(prompt, system):
        args = ['codex', 'exec', '--json', '--ephemeral', '--skip-git-repo-check', '-s', 'read-only',
                '-c', f'model_reasoning_effort={effort}'] + (['-m', model] if model else []) + ['-']
        r = subprocess.run(args, input=system + '\n\n' + prompt, capture_output=True, text=True,
                           timeout=600, cwd=tempfile.gettempdir())
        text, u = '', {}
        for line in r.stdout.splitlines():
            try:
                ev = json.loads(line)
            except ValueError:
                continue
            if ev.get('type') == 'item.completed' and ev['item'].get('type') == 'agent_message':
                text = ev['item']['text']
            elif ev.get('type') == 'turn.completed':
                u = ev.get('usage', {})
        return text, {'tokens_in': u.get('input_tokens'), 'cache_read': u.get('cached_input_tokens'),
                      'tokens_out': (u.get('output_tokens') or 0) + (u.get('reasoning_output_tokens') or 0),
                      'cost_usd': None, 'model': model or 'codex-default'}
    return call


BACKENDS = {'stub': stub_backend, 'codex': codex_backend(), 'claude-haiku': claude_backend('haiku'),
            'claude-sonnet': claude_backend('sonnet'), 'claude-opus': claude_backend('opus')}


def attempt_loop(target, backend, attempts=3, scratch=None, draft=None, log=None):
    """Best (score, draft path, usage) after up to `attempts` model calls. score 0 = MATCH."""
    scratch = Path(scratch or tempfile.mkdtemp(prefix='daemon-', dir=ROOT / 'try'))
    scratch.mkdir(parents=True, exist_ok=True)
    fn = target.split('/')[1]
    current = Path(draft) if draft else default_draft(target)
    prompt, best_score = bundle(target, current, with_score=True)
    best = current
    usage = {'tokens_in': 0, 'tokens_out': 0, 'cost_usd': 0.0}
    for i in range(attempts):
        if best_score == 0:
            break
        t0 = time.time()
        reply, u = backend(prompt, system_prompt())
        for k in usage:
            usage[k] = (usage[k] or 0) + (u.get(k) or 0)
        u = {k: v for k, v in u.items() if k not in ('attempt', 'score', 'best', 'wall_s')}
        path = scratch / f'{i}' / f'{fn}.c'  # cmpfn names the function after the file
        path.parent.mkdir(exist_ok=True)
        path.write_text(extract_c(reply))
        prompt, score = bundle(target, path, with_score=True)
        if log:
            log(dict(attempt=i, score=score, best=best_score, wall_s=round(time.time() - t0, 1), **u))
        if score is not None and (best_score is None or score < best_score):
            best, best_score = path, score
        elif best is not None:
            prompt = bundle(target, best)  # feed back the best draft, not a regression
    return best_score, best, usage


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest='cmd', required=True)
    p = sub.add_parser('try', help='run the attempt loop on one target without touching the queue')
    p.add_argument('target'); p.add_argument('--backend', choices=sorted(BACKENDS), default='stub')
    p.add_argument('--attempts', type=int, default=3); p.add_argument('--scratch'); p.add_argument('--draft')
    a = ap.parse_args()
    score, best, usage = attempt_loop(a.target, BACKENDS[a.backend], a.attempts, a.scratch, a.draft,
                                      log=lambda r: print(json.dumps(r), file=sys.stderr))
    print(json.dumps({'target': a.target, 'score': score, 'draft': str(best) if best else None, **usage}))


if __name__ == '__main__':
    main()
