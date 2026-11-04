#!/usr/bin/env python3
"""R161 Gate Auto-Fixer: diagnose and repair ladder targets stuck at the `no-compile` gate.

  match_gate_fix.py list [--limit N]            classify every blocked target (static, no compiler)
  match_gate_fix.py fix TARGET... [--max-rounds N]   repair, re-score with tools/tucmp.py, promote into the ladder
  match_gate_fix.py fix --class CLASS [--limit N]

A target is blocked when its ladder record has no best_score (match_ladder.gate -> 'no-compile'). Classes:
  stale      function already left INCLUDE_ASM in src/ (matched outside the ladder); fix = record it as integrated
  no-draft   no draft file or no definition of the function in it (m2c produced nothing); needs another route
  s64        draft still holds m2c's `second half of s64` marker (float/128-bit register move); not fixable here
  stack      draft uses m2c stack/saved-register locals (spN, saved_reg_*); not fixable here
  compile    anything else; `fix` compiles it and repairs the call-arity class deterministically
Repair never touches src/. A repaired draft that compiles replaces try/am/FN.c (old copy kept as FN.c.orig) and its
score becomes the ladder record's best_score, so the next free pass and the model pool see it again. tucmp MATCH is
provisional: only the full-ELF byte-identical build counts (integration gates)."""
import argparse
import json
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'tools'))
STORE = ROOT / 'try/matching'
FIXABLE = ('stale', 'compile')
ARITY = re.compile(r"function call '(\w+)\(([^)]*)\)' does not match\s*#?\s*'\w+\(([^)]*)\)'")


def _count(params):
    params = params.strip()
    return 0 if params in ('', 'void') else params.count(',') + 1


def parse_arity_errors(output):
    """Distinct (function, supplied, wanted) for every MWCC 'function call ... does not match' error."""
    flat = re.sub(r'\n#\s*', ' ', output)
    found = []
    for m in ARITY.finditer(flat):
        item = (m.group(1), _count(m.group(2)), _count(m.group(3)))
        if item not in found:
            found.append(item)
    return found


def parse_arity_error(output):
    """First arity error of an MWCC log, else None."""
    found = parse_arity_errors(output)
    return found[0] if found else None


def first_errors(output, n=2):
    """Compact text of the first compiler errors (the lines under each `Error:` marker)."""
    lines, out = output.splitlines(), []
    for i, line in enumerate(lines):
        if 'Error:' in line:
            ctx = lines[i - 1].strip('# ').strip() if i else ''
            msg = lines[i + 1].strip('# ').strip() if i + 1 < len(lines) else ''
            out.append(f'{ctx[:80]} -> {msg[:80]}')
        if len(out) == n:
            break
    return ' | '.join(out)


def _args_end(text, open_index):
    depth = 0
    for i in range(open_index, len(text)):
        depth += text[i] == '('
        depth -= text[i] == ')'
        if depth == 0:
            return i
    return None


def _split_args(inner):
    out, depth, start = [], 0, 0
    for i, c in enumerate(inner):
        depth += c in '([{'
        depth -= c in ')]}'
        if c == ',' and depth == 0:
            out.append(inner[start:i])
            start = i + 1
    tail = inner[start:]
    if tail.strip() or out:
        out.append(tail)
    return out


def rewrite_calls(source, name, supplied, wanted):
    """Make every `name(...)` call with `supplied` arguments pass `wanted`: pad with 0, or drop trailing ones.
    Skips the definition/prototype. Returns the new source, or None when no call matched."""
    pattern = re.compile(r'(?<![\w.>])' + re.escape(name) + r'\s*\(')
    out, pos, changed = [], 0, False
    for m in pattern.finditer(source):
        if m.start() < pos:
            continue
        end = _args_end(source, m.end() - 1)
        if end is None:
            continue
        args = _split_args(source[m.end():end])
        head = source[source.rfind('\n', 0, m.start()) + 1:m.start()].strip()
        declaration = bool(re.fullmatch(r'[\w\s*]+', head)) and head.split()[-1] not in ('return', 'else', 'do')
        if len(args) != supplied or declaration:
            continue  # arity differs from the error, or this is a definition/prototype (a type precedes the name)
        new = args[:wanted] + [' 0'] * (wanted - len(args))
        out.append(source[pos:m.end()] + ','.join(new))
        pos, changed = end, True
    if not changed:
        return None
    return ''.join(out) + source[pos:]


def static_class(target, rec, remaining):
    """(class, detail) without running the compiler."""
    if target not in remaining:
        return 'stale', 'function is no longer INCLUDE_ASM in src/'
    fn = target.split('/')[1]
    path = Path(rec.get('best') or ROOT / 'try/am' / f'{fn}.c')
    if not path.is_absolute():
        path = ROOT / path
    if not path.is_file():
        return 'no-draft', 'no draft file'
    text = path.read_text(errors='replace')
    if not re.search(r'(?m)^[\w *]+\b' + re.escape(fn) + r'\s*\([^;{)]*\)\s*\{', text):
        return 'no-draft', 'draft has no definition (m2c internal error?)'
    if 'second half of s64' in text:
        return 's64', "m2c left 'second half of s64' (float or 128-bit register move)"
    if re.search(r'\b(?:sp[0-9A-Fa-f]*|saved_reg_\w+)\b', text) and re.search(r'\bs128\b|saved_reg_|\bsp\b|&sp[0-9A-Fa-f]+', text):
        return 'stack', 'm2c stack or saved-register locals'
    return 'compile', 'needs a compile to see the first error'


def blocked(store=STORE):
    import match_db
    return {t: r for t, r in match_db.ladder_load(store).items()
            if isinstance(r, dict) and r.get('best_score') is None and not r.get('done')}


def listing(limit=None, store=STORE):
    from match_classify import remaining
    rem = set(remaining())
    items = []
    for target, rec in sorted(blocked(store).items()):
        cls, detail = static_class(target, rec, rem)
        items.append(dict(target=target, cls=cls, detail=detail, fixable=cls in FIXABLE))
    counts = {}
    for it in items:
        counts[it['cls']] = counts.get(it['cls'], 0) + 1
    return dict(total=len(items), classes=counts, items=items[:limit] if limit else items)


def run_tucmp(tu, fn, draft):
    p = subprocess.run([sys.executable, 'tools/tucmp.py', tu, fn, str(draft)], cwd=ROOT, stdin=subprocess.DEVNULL,
                       capture_output=True, text=True, timeout=400)
    out = p.stdout + p.stderr
    last = out.strip().splitlines()[-1] if out.strip() else ''
    if last.endswith(': MATCH') or re.search(r'MATCH\s*$', last):
        return 0, out
    m = re.search(r'(\d+) diff lines', last)
    return (int(m.group(1)) if m else None), out


def _save_record(target, draft, score, store=STORE):
    import match_db
    rec = match_db.ladder_load(store, {target}).get(target) or dict(target=target, tiers={}, sent=[])
    rec.update(best=str(draft), best_score=score, gate_fix='R161')
    rec.pop('gate', None)
    match_db.ladder_save(store, {target: rec})


def reconcile_queue():
    p = subprocess.run([sys.executable, 'tools/matching.py', 'reconcile', '--apply'], cwd=ROOT, stdin=subprocess.DEVNULL,
                       capture_output=True, text=True, timeout=300)
    return p.returncode == 0


def fix_stale(target, reconcile=True):
    """Queue/ladder bookkeeping for a function that was integrated outside the ladder."""
    import match_db
    rec = match_db.ladder_load(STORE, {target}).get(target) or dict(target=target, tiers={}, sent=[])
    rec.update(done=True, gate='integrated', gate_fix='R161')
    match_db.ladder_save(STORE, {target: rec})
    return dict(target=target, status='fixed', detail='already integrated; ladder record closed',
                reconcile=reconcile_queue() if reconcile else None)


def fix_one(target, max_rounds=6, reconcile=True):
    from match_classify import remaining
    rec = blocked().get(target)
    if rec is None:
        return dict(target=target, status='skipped', detail='not blocked at the compile gate')
    cls, detail = static_class(target, rec, set(remaining()))
    if cls == 'stale':
        return fix_stale(target, reconcile)
    if cls not in FIXABLE:
        return dict(target=target, status='manual', cls=cls, detail=detail)
    tu, fn = target.split('/')
    draft = Path(rec.get('best') or ROOT / 'try/am' / f'{fn}.c')
    draft = draft if draft.is_absolute() else ROOT / draft
    text = draft.read_text()
    seen, last = [], ''
    for round_ in range(max_rounds):
        scratch = ROOT / 'try/r161'
        scratch.mkdir(parents=True, exist_ok=True)
        trial = scratch / f'{fn}.c'
        trial.write_text(text)
        score, out = run_tucmp(tu, fn, trial)
        if score is not None:
            if not (draft.with_suffix('.c.orig')).exists():
                draft.with_suffix('.c.orig').write_text(draft.read_text())
            draft.write_text(text)
            _save_record(target, draft, score)
            return dict(target=target, status='fixed', cls='compile', score=score, rounds=round_,
                        detail=f'compiles after {round_} repair round(s); diff {score}')
        last = first_errors(out) or (out.strip().splitlines()[-1][:200] if out.strip() else 'no output')
        fresh = [x for x in parse_arity_errors(out) if x not in seen]
        if not fresh:
            break
        seen += fresh
        new = text
        for item in fresh:
            new = rewrite_calls(new, *item) or new
        if new == text:
            break
        text = new
    return dict(target=target, status='manual', cls='compile', detail='still fails: ' + last)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest='cmd', required=True)
    p = sub.add_parser('list'); p.add_argument('--limit', type=int)
    p = sub.add_parser('fix'); p.add_argument('targets', nargs='*'); p.add_argument('--class', dest='cls')
    p.add_argument('--limit', type=int, default=10); p.add_argument('--max-rounds', type=int, default=6)
    a = ap.parse_args()
    if a.cmd == 'list':
        print(json.dumps(listing(a.limit)))
        return
    targets = a.targets
    if not targets:
        if not a.cls:
            ap.error('give targets or --class')
        targets = [i['target'] for i in listing()['items'] if i['cls'] == a.cls][:a.limit]
    results = [fix_one(t, a.max_rounds, reconcile=False) for t in targets]
    if any(r.get('reconcile') is None and r['status'] == 'fixed' for r in results):
        reconcile_queue()  # once per batch
    print(json.dumps(results))


if __name__ == '__main__':
    main()
