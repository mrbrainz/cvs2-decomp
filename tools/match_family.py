#!/usr/bin/env python3
"""R21 read-only family prompt context and provider-separated usage comparison.

Report existing supervisor summaries without launching workers:
  python3 tools/match_family.py try/matching/supervisor/*/summary.json
"""
import argparse
import json
import os
from pathlib import Path
import re

from match_bundle import compact_asm


def context(assignments, max_chars=24000, assembly_by_target=None):
    """Include complete asm/drafts; factor an exact common prefix within one TU.

    No compiler or queue access. On missing/oversized evidence the supervisor
    retains its original assignment prompt. Character counts are not tokens.
    """
    targets = [a['target'] for a in assignments]
    if len(set(targets)) != len(targets) or not targets:
        raise ValueError('family context requires distinct targets')
    if len({t.split('/')[0] for t in targets}) != 1:
        raise ValueError('family context requires one translation unit')
    drafts, prefixes, suffixes, assembly = [], [], [], []
    for a in assignments:
        path = Path(a['best_draft'])
        if path.stat().st_size > max_chars * 4:
            raise ValueError('family draft exceeds context budget')
        text = path.read_text()
        fn = a['target'].split('/')[1]
        # Only split at an unambiguous target definition, never a prototype.
        matches = list(re.finditer(r'^[^\n;#{}]*\b' + re.escape(fn) +
                                   r'\s*\([^;{}]*\)\s*\{', text, re.M))
        if len(matches) != 1:
            raise ValueError('cannot locate unique target definition')
        drafts.append(text)
        prefixes.append(text[:matches[0].start()].splitlines(keepends=True))
        assembly.append(compact_asm(a['target']) if assembly_by_target is None
                        else assembly_by_target[a['target']])
    shared_lines = os.path.commonprefix(prefixes) if len(prefixes) > 1 else []
    shared = ''.join(shared_lines)
    for text in drafts:
        suffixes.append(text[len(shared):])
    intro = ('Read-only prepared evidence (MWCC 2.4.1 -O3,p, PS2 EE R5900). '
             'Each independent draft is the literal shared prefix followed by its target suffix. '
             'Do not combine functions or reconcile differing declarations. Copy the complete '
             'draft into that target\'s assigned scratch before editing; assignment limits still apply.\n')
    def render(prefix, pieces):
        sections = [intro]
        if prefix:
            sections.append('## Shared C prefix\n' + prefix)
        for target, asm, piece in zip(targets, assembly, pieces):
            sections += [f'## TARGET {target}\n### Target asm\n{asm}',
                         '### C suffix\n' + piece]
        return '\n\n'.join(sections)
    text = render(shared, suffixes)
    if len(text) > max_chars:
        raise ValueError('family context exceeds character budget; no evidence truncated')
    return text, dict(prompt_mode='family' if len(targets) > 1 else 'single',
                      context_chars=len(text), repeated_context_chars=len(render('', drafts)),
                      shared_prefix_chars=len(shared),
                      shared_chars_saved=len(shared) * (len(targets) - 1))


def compare(summaries):
    """Aggregate actual CLI counters by provider/model/mode, never impute usage.

    A batch's counters belong to the process, with accepted targets as the
    denominator. Preflight-only matches are excluded. Zero matches -> null.
    Unknown costs stay null; missing usage invalidates that group's ratios.
    """
    groups, seen, skipped = {}, set(), 0
    for path in summaries:
        path = Path(path).resolve()
        if path in seen:
            continue
        seen.add(path)
        summary = json.loads(path.read_text())
        accepted = set(summary['accepted'])
        # A target must belong to exactly one process to attribute its acceptance.
        counts = {}
        for p in summary['processes']:
            for target in set(p['targets']):
                counts[target] = counts.get(target, 0) + 1
        for p in summary['processes']:
            mode = p.get('prompt_metrics', {}).get('prompt_mode')
            if mode not in ('single', 'family'):
                skipped += 1
                continue
            key = (p['model'], p['worker_model'], mode)
            g = groups.setdefault(key, dict(provider=key[0], model=key[1], mode=mode,
                processes=0, accepted_matches=0, usage_complete=True,
                counters={}, cost_usd=0.0, cost_complete=True))
            g['processes'] += 1
            own = set(p['targets']) & accepted
            if any(counts[t] != 1 for t in own):
                raise ValueError('ambiguous accepted target attribution')
            g['accepted_matches'] += len(own)
            if p['model'] == 'codex':
                counters = {'reported_tokens': p.get('codex_reported_tokens')}
                cost = None  # plan-auth CLI has no dollar billing evidence
            elif p['model'] == 'claude':
                usage = p.get('claude_usage') or {}
                counters = {k: usage.get(k) for k in ('input_tokens', 'cache_creation_input_tokens',
                            'cache_read_input_tokens', 'output_tokens')}
                cost = p.get('claude_cost_usd')
            else:
                counters, cost = {}, None
            if not counters or any(type(v) not in (int, float) or v < 0 for v in counters.values()):
                g['usage_complete'] = False
            else:
                for k, v in counters.items():
                    g['counters'][k] = g['counters'].get(k, 0) + v
            if type(cost) not in (int, float) or cost < 0:
                g['cost_complete'] = False
            else:
                g['cost_usd'] += cost
    for g in groups.values():
        n = g['accepted_matches']
        g['counters_per_accepted_match'] = ({k: v / n for k, v in g['counters'].items()}
                                           if n and g['usage_complete'] else None)
        if not g['cost_complete']:
            g['cost_usd'] = None
    return dict(groups=list(groups.values()), skipped_unlabelled_processes=skipped,
                interpretation='Observed CLI counters, not a controlled efficiency claim. Compare only like provider/model counters; input/cache/output remain separate. Character savings are not token savings.')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('summaries', nargs='+', type=Path)
    args = parser.parse_args()
    print(json.dumps(compare(args.summaries), indent=2))


if __name__ == '__main__':
    main()
