#!/usr/bin/env python3
"""R59 C-only request batching prototype; no queue or integration mutations.

Reuse R21 exact-prefix context factoring. Per-target attempts and scoring remain
independent. Returned candidates require existing matching.py run and R20 gates.
"""
import json
from pathlib import Path
import re
import time

from match_daemon import INLINE_ASM, system_prompt
from match_family import context

TARGET = re.compile(r'[A-Za-z0-9_]+/[A-Za-z0-9_]+')


def definition(code, fn):
    return re.findall(r'^[^\n;#{}]*\b' + re.escape(fn) + r'\s*\([^;{}]*\)\s*\{', code, re.M)


def parse_reply(reply, targets, assignment_targets=None):
    """Return independent valid C and per-target errors; unknown/duplicate keys fail closed."""
    def unique(pairs):
        result = {}
        for key, value in pairs:
            if key in result:
                raise ValueError('duplicate target key')
            result[key] = value
        return result
    try:
        text = reply.strip()
        if text.startswith('```json\n') and text.endswith('\n```'):
            text = text[len('```json\n'):-len('\n```')]
        data = json.loads(text, object_pairs_hook=unique)
        if not isinstance(data, dict) or set(data) - set(targets):
            raise ValueError('expected only supplied target keys')
    except (ValueError, TypeError):
        return {}, {t: 'malformed, duplicate or unrequested target reply' for t in targets}
    valid, errors = {}, {}
    for target in targets:
        code = data.get(target)
        if not isinstance(code, str) or not code.strip():
            errors[target] = 'missing or non-string C'
        elif '```' in code or INLINE_ASM.search(code):
            errors[target] = 'inline assembly or nested code fence'
        elif len(definition(code, target.split('/')[1])) != 1:
            errors[target] = 'missing or ambiguous target definition'
        elif any(definition(code, t.split('/')[1]) for t in (assignment_targets or targets) if t != target):
            errors[target] = 'reply combines assigned function definitions'
        else:
            valid[target] = code.strip() + '\n'
    return valid, errors


def validate(assignments, owner):
    targets, roots, tokens = set(), [], set()
    for row in assignments:
        if not TARGET.fullmatch(row['target']) or row['target'] in targets:
            raise ValueError('distinct valid targets required')
        if row.get('owner') != owner or not owner or not row.get('token') or row['token'] in tokens:
            raise ValueError('assignment owner/token mismatch')
        if type(row.get('remaining_attempts')) is not int or row['remaining_attempts'] < 0:
            raise ValueError('nonnegative per-target attempt limit required')
        root = Path(row['scratch']).resolve()
        if not Path(row['best_draft']).resolve().is_relative_to(root):
            raise ValueError('draft outside assigned scratch')
        if any(root.is_relative_to(other) or other.is_relative_to(root) for other in roots):
            raise ValueError('overlapping target scratch roots')
        roots.append(root); targets.add(row['target']); tokens.add(row['token'])
    if not targets or len({t.split('/')[0] for t in targets}) != 1:
        raise ValueError('one nonempty same-TU batch required')


def instructions():
    old = 'Reply with ONE complete C file in a ```c block and nothing else.'
    system = system_prompt()
    if old not in system:
        raise ValueError('matching reply instructions changed; review JSON protocol')
    return system.replace(old, 'Reply with one JSON object mapping each supplied target name to its complete C source string, and nothing else.') + (
        '\nDo not call tools. Each target is independent. Do not combine functions. '
        'Return only requested targets; omitted targets still consume an attempt.')


def prompt_context(active, assembly):
    evidence, metrics = context(active, assembly_by_target=assembly)
    feedback = '\n\n'.join(f"## Feedback {r['target']}\n{r['feedback']}" for r in active)
    prompt = evidence + '\n\n' + feedback
    return prompt, dict(metrics, prompt_chars=len(prompt))


def attempt_batch(assignments, owner, backend, scorer, assembly, system=None, log=None):
    """Each dispatch consumes one allowance from every included target, even on bad output.

    Backend(prompt, system) returns reply and process-level usage. scorer(row, path)
    validates its own authority and returns score plus bounded compiler feedback.
    Infrastructure exceptions stop the whole batch; misses exhaust only their own
    target allowance. The best draft is retained across worse/invalid replies.
    """
    validate(assignments, owner)
    states = {r['target']: dict(r, attempts_used=0, best_score=r.get('score'),
                              feedback=r.get('feedback', ''), errors=[]) for r in assignments}
    calls = []
    while active := [r for r in states.values() if r['remaining_attempts'] > 0 and r['best_score'] != 0]:
        prompt, metrics = prompt_context(active, assembly)
        for row in active:
            row['remaining_attempts'] -= 1
            row['attempts_used'] += 1
        started = time.monotonic()
        reply, usage = backend(prompt, system or instructions())
        model_wall_s = time.monotonic() - started
        targets = [r['target'] for r in active]
        valid, errors = parse_reply(reply, targets, states)
        scores = {}
        for row in active:
            target = row['target']
            if target in errors:
                row['errors'].append(errors[target])
                row['feedback'] = f"Previous reply rejected: {errors[target]}. Best score: {row['best_score']}."
                scores[target] = None
                continue
            root = Path(row['scratch']).resolve()
            candidate_dir = root / f"attempt-{row['attempts_used']}"
            candidate_dir.mkdir(parents=True, exist_ok=False)
            candidate = candidate_dir / (target.split('/')[1] + '.c')
            candidate.write_text(valid[target])
            score, feedback_text = scorer(row, candidate)
            scores[target] = score
            if score is not None and (row['best_score'] is None or score < row['best_score']):
                row['best_score'], row['best_draft'] = score, str(candidate)
            row['feedback'] = feedback_text + f"\nRetained best score: {row['best_score']}."
        record = dict(usage, targets=targets, scores=scores, errors=errors,
                      model_wall_s=round(model_wall_s, 3), prompt_metrics=metrics)
        calls.append(record)
        if log:
            log(record)
    return dict(calls=calls, targets={t: {k: r[k] for k in
                ('best_score', 'best_draft', 'attempts_used', 'remaining_attempts', 'errors')}
                for t, r in states.items()})
