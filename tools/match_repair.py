#!/usr/bin/env python3
"""Bounded, diff-directed CPU repair of one explicit retained draft; no shared writes.

The coordinator supplies a hard process-group deadline/stop. This child persists its
best scored source and report after every completed score, so interrupted work can
retain progress. No random permutation, model dispatch, headers or integration.
"""
import argparse
import json
from pathlib import Path
import re
import subprocess
import sys
import time

import automatch_variants as variants
from atomic_write import write_atomic
import match_bundle as bundle
import scratch_runs

ROOT = Path(__file__).resolve().parent.parent
MAX_ROUNDS = 3


def classify(asm, score, body):
    count = sum(line.startswith('  ') and not line.strip().startswith('.') for line in asm.splitlines())
    similarity = max(0, 1 - score / max(2 * count, 1)) if score is not None else None
    changed = [line[1:].strip() for line in body if line.startswith(('-', '+'))]
    ops = {line.split()[0] for line in changed if line}
    classes = []
    if ops & {'lb', 'lbu', 'lh', 'lhu', 'sb', 'sh', 'sll', 'sra', 'srl'}:
        classes.append('signedness')
    if any(op.startswith(('b', 'slt', 'mov')) for op in ops):
        classes.append('branch')
    if bundle.cause(body).startswith(('register allocation', 'instruction order')):
        classes.append('allocation')
    if 'jal' in ops or any(re.search(r'\ba[0-3]\b', line) for line in changed):
        classes.append('abi')
    if similarity is None:
        return None, [], 'not-near: no similarity'
    if count < 4:
        # Very short function (<4 insns): require high similarity
        if similarity < 0.85:
            return similarity, [], f'not-near: similarity {similarity:.3f} below 0.85'
    elif not (score is not None and score <= 20 or similarity >= 0.85):
        return similarity, [], f'not-near: score {score} > 20 and similarity {similarity:.3f} < 0.85'
    if not changed:
        return similarity, [], 'no usable instruction diff'
    return similarity, classes, None if classes else 'unsupported diff class'


def call_sites(code, name):
    """Direct body calls only, balanced argument parsing; no macro/declaration rewriting."""
    clean = bundle.mask_c(code)
    start = clean.find('{')
    if start < 0:
        return
    for m in re.finditer(r'(?<![\w.>])\b' + re.escape(name) + r'\s*\(', clean[start:]):
        left = start + m.end()
        i, depth = left, 1
        while i < len(clean) and depth:
            depth += (clean[i] == '(') - (clean[i] == ')')
            i += 1
        if depth:
            continue
        rest = code[left:i-1].strip()
        args = []
        while rest:
            split = variants._split_top(bundle.mask_c(rest), ',')
            args.append(rest if split < 0 else rest[:split].strip())
            rest = '' if split < 0 else rest[split+1:].strip()
        yield left, i-1, args


def abi_candidates(target, code, asm):
    """Only add missing zero args supported by a concrete source signature AND call asm.

    Multiple call sites, indirect calls, >4 arguments and ambiguous signatures park;
    ABI variants never guess values, change shared declarations or discard arguments.
    """
    tu, _ = target.split('/')
    lines = [line.strip().replace('$', '') for line in asm.splitlines()]
    callees = sorted(set(re.findall(r'\bjal\s+(\w+)', asm)))
    records = {name: [] for name in callees}
    for path in sorted((ROOT / 'src').glob('*.c')) + sorted((ROOT / 'include').rglob('*.h')):
        for record in bundle.source_records(path):
            if record['symbol'] in records and record['params'].strip() and (not record['static'] or record['source'] == f'src/{tu}.c'):
                records[record['symbol']].append(record)
    candidates, reasons = [], []
    for name in callees:
        rows = records[name]
        sites = list(call_sites(code, name))
        if not sites:
            continue
        keys = {bundle.signature_key(row) for row in rows}
        if len(keys) != 1:
            reasons.append(f'abi-unverified {name}: missing/ambiguous concrete source signature')
            continue
        authoritative = []
        for record in rows:
            prefix = (ROOT / record['source']).read_text().splitlines()[:record['line']-1]
            depth = 0
            for line in prefix:
                if re.match(r'^\s*#\s*(?:if|ifdef|ifndef)\b', line):
                    depth += 1
                elif re.match(r'^\s*#\s*endif\b', line):
                    depth = max(0, depth-1)
            if depth == 0:
                authoritative.append(record)
        if not authoritative:
            reasons.append(f'abi-unverified {name}: source signature is conditional')
            continue
        row = authoritative[0]
        params = row['params'].strip()
        arity = 0 if params == 'void' else len(params.split(','))
        if any(len(args) != arity for _, _, args in sites):
            hits = [i for i, line in enumerate(lines) if re.fullmatch(r'jal\s+' + re.escape(name), line)]
            if len(sites) != 1 or len(hits) != 1 or not 0 < arity <= 4 or len(sites[0][2]) >= arity or '...' in params:
                reasons.append(f'abi-unverified {name}: unsupported argument/call-site shape')
                continue
            index = hits[0]
            window = lines[max(0, index-8):index] + lines[index+1:index+2]  # include delay slot
            # Use only evidence after the most recent control boundary. A prior
            # call's delay slot executes before that callee, so discard it too.
            cut = 0
            for i, line in enumerate(window[:-1]):
                if re.match(r'(?:j\w*|b\w*)\s|.*:', line):
                    cut = i + (2 if re.match(r'jalr?\s', line) else 1)
            window = window[cut:]
            zero = set()
            for line in window:
                dest = re.match(r'\w+\s+(a[0-3])\s*,', line)
                if not dest:
                    continue
                reg = dest[1]
                zero.discard(reg)
                if re.fullmatch(r'(?:move\s+' + reg + r',\s*zero|(?:paddub|addu|daddu|or)\s+' + reg + r',\s*zero,\s*zero|(?:addiu|daddiu|ori)\s+' + reg + r',\s*zero,\s*(?:0|0x0))', line):
                    zero.add(reg)
            left, right, args = sites[0]
            if not all(f'a{i}' in zero for i in range(len(args), arity)):
                reasons.append(f'abi-unverified {name}: missing literal-zero caller evidence')
                continue
            repaired = code[:left] + ', '.join(args + ['0'] * (arity-len(args))) + code[right:]
            # Correct only a simple draft-made file-scope prototype; use exact source types.
            head, tail = repaired.split('{', 1)
            head = re.sub(r'^[\w \t*]+\b' + re.escape(name) + r'\s*\([^;{}]*\)\s*;', row['signature'], head, flags=re.M)
            candidates.append((f'abi-zero-args:{name} ({row["source"]}:{row["line"]})', head + '{' + tail))
    return candidates, reasons


def _unique_signature(tu, name):
    """The single unconditional source record for name, or (None, reason)."""
    rows = []
    for path in sorted((ROOT / 'src').glob('*.c')) + sorted((ROOT / 'include').rglob('*.h')):
        for record in bundle.source_records(path):
            if record['symbol'] == name and record['params'].strip() and (not record['static'] or record['source'] == f'src/{tu}.c'):
                rows.append(record)
    keys = {bundle.signature_key(row) for row in rows}
    if not rows or len({len(key[1]) for key in keys}) != 1:  # types may differ across TUs; arity may not
        return None, f'literal-args {name}: missing/ambiguous concrete source signature'
    for row in sorted(rows, key=lambda r: '*' not in r['params'].split(',')[0]):
        depth = 0
        for line in (ROOT / row['source']).read_text().splitlines()[:row['line']-1]:
            if re.match(r'^\s*#\s*(?:if|ifdef|ifndef)\b', line):
                depth += 1
            elif re.match(r'^\s*#\s*endif\b', line):
                depth = max(0, depth-1)
        if depth == 0:
            return row, None
    return None, f'literal-args {name}: source signature is conditional'


def _literal_args(lines, index):
    """Nearest literal a1-a3 assignment before the jal at index; None where it is not a literal.

    Looks back at most 8 lines, stopping after the previous call/return (a call's delay
    slot runs before its callee, so it is discarded too). Branches and labels are crossed:
    the compiler may duplicate an argument load into a branch delay slot (pl10_jatck_set),
    so the last assignment in file order wins. This can be wrong at a join; the compiler
    scores the candidate, so a wrong guess costs one compile.
    """
    window = lines[max(0, index-8):index] + lines[index+1:index+2]  # include delay slot
    cut = 0
    for i, line in enumerate(window[:-1]):
        if re.match(r'(?:jalr?|jr|j)\s', line):
            cut = i + (2 if re.match(r'jalr?\s', line) else 1)
    values = {}
    for line in window[cut:]:
        dest = re.match(r'\w+\s+(a[1-3])\s*,', line)
        if not dest:
            continue
        reg = dest[1]
        lit = re.fullmatch(r'(?:addiu|daddiu|ori)\s+' + reg + r',\s*zero,\s*(-?(?:0x[0-9a-fA-F]+|\d+))', line)
        value = int(lit[1], 0) if lit else None
        values[reg] = value
    return values


def literal_arg_candidates(target, code, asm):
    """Restore call arguments m2c dropped from no-argument calls (R126).

    Only when every direct call of the callee in the draft is `name()`, their count equals
    the asm `jal name` count (matched in order), the callee has one unconditional source
    signature of 2-4 parameters, each extra argument is a literal assigned right before
    the jal, and a0 is never written in the function (so it is still the draft's first
    parameter). Anything else parks with a reason; the compiler scores the candidate.
    """
    tu, _ = target.split('/')
    lines = [line.strip().replace('$', '') for line in asm.splitlines()]
    header = re.search(r'\b' + re.escape(target.split('/')[1]) + r'\s*\(\s*(?:[\w \t]+?[ \t*])?(\w+)\s*(?:,|\))', code)
    candidates, reasons = [], []
    if not header or any(re.match(r'\w+\s+a0\s*,', line) for line in lines):
        return candidates, ['literal-args: a0 is rewritten or the first parameter is unnamed']
    first = header[1]
    for name in sorted(set(re.findall(r'\bj(?:al)?\s+(\w+)', asm))):
        sites = list(call_sites(code, name))
        hits = [i for i, line in enumerate(lines) if re.fullmatch(r'j(?:al)?\s+' + re.escape(name), line)]
        if not sites or any(args for _, _, args in sites):
            continue
        row, why = _unique_signature(tu, name)
        if row is None:
            reasons.append(why)
            continue
        params = [x.strip() for x in row['params'].split(',')]
        if len(sites) != len(hits) or not 2 <= len(params) <= 4 or '...' in row['params']:
            reasons.append(f'literal-args {name}: unsupported call-site shape')
            continue
        rows = []
        for index in hits:
            values = _literal_args(lines, index)
            if any(values.get(f'a{k}') is None for k in range(1, len(params))):
                rows = None
                break
            rows.append(values)
        if rows is None:
            reasons.append(f'literal-args {name}: missing literal caller evidence')
            continue
        cast = '(s32) ' if re.match(r'(?:s32|u32|int|s64|u64)\b', params[0]) else ''
        repaired = code
        for (left, right, _), values in reversed(list(zip(sites, rows))):
            args = [cast + first] + [(hex(v) if v > 9 else str(v)) for v in (values[f'a{k}'] for k in range(1, len(params)))]
            repaired = repaired[:left] + ', '.join(args) + repaired[right:]
        candidates.append((f'literal-args:{name} ({row["source"]}:{row["line"]})', repaired))
    return candidates, reasons


def directed_candidates(target, code, asm, classes):
    """Small existing transforms only; transformation returning None means inapplicable."""
    names = []
    if 'signedness' in classes:
        names += ['u8_view', 'u8_dec', 'compound']
    if 'branch' in classes:
        names += ['ge_gt', 'drop_dup_ret', 'flip_cmp', 'if_ternary', 'ternary_if', 'sdiv_pow2']
    if 'allocation' in classes:
        names += ['compound', 'drop_self_casts', 'hoist_ptr', 'sink_store']
    out, reasons = [], []
    if 'abi' in classes:
        repairs, reasons = abi_candidates(target, code, asm)
        out.extend(repairs)
        literal, literal_reasons = literal_arg_candidates(target, code, asm)
        out.extend(literal)
        reasons = reasons + [x for x in literal_reasons if x not in reasons]
    for name in dict.fromkeys(names):
        candidate = getattr(variants, name)(code)
        if candidate and candidate != code:
            out.append((name, candidate))
    seen, unique = {code}, []
    for name, candidate in out:
        if candidate not in seen:
            unique.append((name, candidate))
            seen.add(candidate)
    return unique, reasons


def score_draft(target, path):
    tu, fn = target.split('/')
    # Try scoring in real TU context via tools/tucmp.py first
    p = subprocess.run([sys.executable, str(ROOT / 'tools/tucmp.py'), tu, fn, str(path), '-v'],
                       cwd=ROOT, stdin=subprocess.DEVNULL, capture_output=True, text=True,
                       env=scratch_runs.environment(), timeout=120)
    out = (p.stdout + p.stderr).strip()
    if p.returncode == 0 and out:
        lines = out.splitlines()
        first_line = lines[0] if lines else ''
        diff_lines = [line for line in lines[1:] if not line.startswith(('---', '+++'))]
        if first_line.endswith(': MATCH'):
            return 0, diff_lines
        m = re.search(r': (\d+) diff lines$', first_line)
        if m:
            return int(m.group(1)), diff_lines

    # Fall back to standalone cmpfn.py
    result = subprocess.run([sys.executable, str(ROOT / 'tools/cmpfn.py'),
                             str(ROOT / 'asm/nonmatchings' / (target + '.s')), str(path), bundle.FLAGS, '-v'],
                            cwd=ROOT, stdin=subprocess.DEVNULL, capture_output=True, text=True,
                            env=scratch_runs.environment())
    lines = (result.stdout + result.stderr).splitlines()
    head = lines[0] if lines else ''
    return bundle.parse_score(head), [line for line in lines[1:] if not line.startswith(('---', '+++'))]


def repair(target, draft, out, seconds=30, max_variants=12, scorer=score_draft):
    out = Path(out)
    out.mkdir(parents=True, exist_ok=True)
    report = dict(target=target, input=str(Path(draft).resolve()), before=None, after=None,
                  best=None, attempts=[], reasons=[], stopped=None)
    started = time.monotonic()
    def save():
        report['wall_s'] = round(time.monotonic()-started, 3)
        write_atomic(str(out / 'repair.json'), json.dumps(report, indent=2) + '\n')
    code = Path(draft).read_text()
    base = out / target.split('/')[1]
    base = base.with_suffix('.c')
    write_atomic(str(base), code)
    before, body = scorer(target, base)
    report.update(before=before, after=before, best=str(base.resolve()))
    asm = bundle.compact_asm(target)
    sim, classes, reason = classify(asm, before, body)
    report.update(similarity=sim, classes=classes)
    if reason or before == 0:
        report['stopped'] = reason or 'already-match'
        save()
        return report
    # Rounds compose repairs: an improving candidate becomes the draft for the next round
    # (R126 args + R128 switch breaks each fix part of the diff). One variant budget overall.
    reasons, index, current, current_score, round_ = [], 0, code, before, 0
    while round_ < MAX_ROUNDS and not report['stopped']:
        round_ += 1
        candidates, new_reasons = directed_candidates(target, current, asm, classes)
        reasons += [x for x in new_reasons if x not in reasons]
        report['reasons'] = reasons
        save()
        improved = None
        for name, candidate in candidates:
            if index >= max_variants or time.monotonic()-started >= seconds:
                report['stopped'] = 'variant-cap' if index >= max_variants else 'target-cpu-cap'
                break
            folder = out / str(index)
            folder.mkdir(exist_ok=True)
            path = folder / base.name
            write_atomic(str(path), candidate)
            score, _ = scorer(target, path)
            index += 1
            report['attempts'].append(dict(variant=name, score=score, path=str(path.resolve()), round=round_))
            if score is not None and (report['after'] is None or score < report['after']):
                report.update(after=score, best=str(path.resolve()))
                if current_score is None or score < current_score:
                    improved = (score, candidate)
                    current_score = score
            save()
            if score == 0:
                report['stopped'] = 'match'
                break
        if not improved:
            break
        current = improved[1]
    report['stopped'] = report['stopped'] or ('abi-review' if reasons else 'variants-exhausted')
    save()
    return report


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('target')
    p.add_argument('--draft', required=True, type=Path)
    p.add_argument('--out', required=True, type=Path)
    p.add_argument('--seconds', type=float, default=30)
    p.add_argument('--max-variants', type=int, default=12)
    a = p.parse_args()
    if not re.fullmatch(r'\w+/\w+', a.target) or a.seconds <= 0 or a.max_variants < 0:
        p.error('invalid target or CPU limits')
    print(json.dumps(repair(a.target, a.draft, a.out, a.seconds, a.max_variants)))


if __name__ == '__main__':
    main()
