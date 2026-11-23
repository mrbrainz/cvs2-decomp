#!/usr/bin/env python3
"""Bounded prompt bundle for one matching target (roadmap R04).

Holds everything a model needs for one attempt so it never reads files itself:
target asm (address/encoding columns stripped), the first differing instructions from
tools/cmpfn.py led by a one-line cause guess, the current C draft (self-contained
externs from automatch) and the C of a matched exact twin/look-alike if one exists (R25).
Compiler notes and lessons belong in the backend's cached system prefix, not here.

  match_bundle.py TU/FN [--draft F] [--max-chars N]
"""
import argparse
from contextvars import ContextVar
import json
from pathlib import Path
import re
import subprocess
import scratch_runs
import sys

ROOT = Path(__file__).resolve().parent.parent
FLAGS = '-c -O3,p -Iinclude'
PROMPT_CONTEXT = ContextVar('prompt_context', default='baseline')


class BundleTooLarge(ValueError):
    """Required evidence cannot fit; caller must skip, never dispatch partial asm."""

    def __init__(self, message, score=None, needed=None):
        super().__init__(message)
        self.score = score
        self.needed = needed  # chars the required asm/draft/diff alone take

ENCODING = re.compile(r'/\*[^*]*\*/\s*')  # "/* 226750 003266D0 F0FFBD27 */"


def compact_asm(target):
    lines = []
    for l in (ROOT / 'asm/nonmatchings' / (target + '.s')).read_text(errors='replace').splitlines():
        l = ENCODING.sub('', l).strip()
        if l and not l.startswith(('nonmatching', 'endlabel', '.size', '.end')):
            lines.append(l if l.endswith(':') or l.startswith('glabel') else '  ' + re.sub(r'\s+', ' ', l))
    return '\n'.join(lines)


def default_draft(target):
    p = ROOT / 'try/am' / (target.split('/')[1] + '.c')
    return p if p.is_file() else None


BUNDLE_VERSION = 'bundle-v2'


def tu_top_decls(tu, root=None):
    """Harvest struct, extern and prototype declarations from the top of src/<tu>.c."""
    root = root or ROOT
    p = root / f'src/{tu}.c'
    if not p.is_file():
        return ''
    src = p.read_text(errors='replace')
    m = re.search(r'\n[A-Za-z_][\w\s*]+?\b\w+\s*\([^;{}]*\)\s*\{', src)
    if not m:
        return ''
    top = src[:m.start()]
    lines = [l for l in top.splitlines() if not re.match(r'#include\s*[\"<](common\.h|plw\.h|m2c\.h|types\.h)[\">]', l.strip())]
    return '\n'.join(lines).strip()


def tu_siblings(target, asm, max_siblings=2, root=None):
    """Find up to max_siblings matched sibling functions in src/<tu>.c ranked by shared callees, globals and opcodes."""
    root = root or ROOT
    tu, fn = target.split('/')
    p = root / f'src/{tu}.c'
    if not p.is_file():
        return []
    src = p.read_text(errors='replace')

    target_callees = set(re.findall(r'\bjal\s+([A-Za-z_]\w*)', asm))
    target_globals = set(re.findall(r'\b(?:la|lui|lw|sw)\s+[^,]+,\s*([A-Za-z_]\w*)', asm))
    target_opcodes = set(re.findall(r'^\s*([a-z][a-z0-9.]+)\b', asm, re.M))

    clean = src
    pattern = r'\n((?:static\s+|extern\s+)?(?:const\s+)?[\w*]+[\s*]+(\w+)\s*\([^;{}]*\)\s*\{)'
    candidates = []
    for m in re.finditer(pattern, clean):
        start = m.start(1)
        name = m.group(2)
        if name in ('if', 'while', 'for', 'switch') or name == fn:
            continue
        depth = 0
        i = m.end() - 1
        while i < len(clean):
            if clean[i] == '{':
                depth += 1
            elif clean[i] == '}':
                depth -= 1
                if depth == 0:
                    break
            i += 1
        if depth == 0 and i < len(clean):
            code = clean[start:i+1]
            callee_overlap = len(target_callees & set(re.findall(r'\b([A-Za-z_]\w*)\s*\(', code)))
            global_overlap = len(target_globals & set(re.findall(r'\b([A-Za-z_]\w*)\b', code)))
            code_opcodes = set(re.findall(r'\b([a-z][a-z0-9.]+)\b', code))
            opcode_overlap = len(target_opcodes & code_opcodes)
            score = callee_overlap * 4 + global_overlap * 2 + opcode_overlap
            candidates.append((score, name, code))

    candidates.sort(key=lambda x: x[0], reverse=True)
    return [(name, code) for score, name, code in candidates[:max_siblings]]


def diff(target, draft, max_lines=20):
    """(summary line, first max_lines diff lines) scored with real TU context via tucmp if possible, falling back to cmpfn -v."""
    tu, fn = target.split('/')
    srcfile = ROOT / 'src' / f'{tu}.c'
    if srcfile.is_file():
        env = scratch_runs.environment()
        env['TUN'] = str(max_lines)
        r = subprocess.run([sys.executable, str(ROOT / 'tools/tucmp.py'), '-v', tu, fn, str(draft)],
                           cwd=ROOT, stdin=subprocess.DEVNULL, capture_output=True, text=True,
                           timeout=120, env=env)
        out = (r.stdout + r.stderr).strip().splitlines()
        if r.returncode == 0 and out:
            head = out[0]
            body = [l for l in out[1:] if not l.startswith(('---', '+++', 'LUI MISMATCH'))]
            return head, body[:max_lines], len(body) > max_lines

    r = subprocess.run([sys.executable, str(ROOT / 'tools/cmpfn.py'), str(ROOT / 'asm/nonmatchings' / (target + '.s')),
                        str(draft), FLAGS, '-v'], cwd=ROOT, stdin=subprocess.DEVNULL,
                       capture_output=True, text=True, timeout=120, env=scratch_runs.environment())
    out = (r.stdout + r.stderr).splitlines()
    head = out[0] if out else 'no output'
    body = [l for l in out[1:] if not l.startswith(('---', '+++'))]
    return head, body[:max_lines], len(body) > max_lines


def bundle(target, draft=None, max_chars=8000, diff_lines=20, with_score=False, score_draft=True, context=None, evidence=None):
    """Prompt text; with_score also returns the draft score.
    score_draft=False is read-only evidence retrieval: no compile or hidden attempt.
    """
    draft = Path(draft) if draft else default_draft(target)
    score = None
    asm = compact_asm(target)
    parts = [f'TARGET {target}  (MWCC 2.4.1 {FLAGS}, PS2 EE R5900)']
    if draft:
        if score_draft:
            head, body, more = diff(target, draft, diff_lines)
            score = parse_score(head)
            parts += [f'## Diff vs target ({head}; - target, + draft)\nLikely cause: {cause(body)}',
                      '\n'.join(body) + ('\n…' if more else '')]
        parts += ['## Current C draft', draft.read_text().strip()]
    else:
        parts += ['## Current C draft', '(none: write from the asm)']
    parts[1:1] = ['## Target asm', asm]
    text = '\n\n'.join(parts) + '\n'
    mode = context or PROMPT_CONTEXT.get()
    if mode not in ('baseline', 'rich'):
        raise ValueError('Unknown prompt context: ' + mode)
    report = evidence if evidence is not None else {}
    report.update(mode=mode, budget_chars=max_chars, included=[], omitted=[])
    if len(text) > max_chars:
        report['ineligible'] = 'complete required asm/draft/diff exceeds budget'
        raise BundleTooLarge(f'{target}: {report["ineligible"]} ({len(text)} > {max_chars} chars)', score, len(text))
    # Required asm, draft and bounded compiler feedback are never displaced by extras.
    extras = rich_evidence(target, draft.read_text() if draft else '', asm) if mode == 'rich' else []
    tu, _ = target.split('/')
    decls = tu_top_decls(tu)
    if decls:
        extras.append(dict(symbol=f'{tu}_top_decls', source=f'src/{tu}.c',
                           text=f'## TU Declarations (src/{tu}.c)\n{decls}'))
    siblings = tu_siblings(target, asm, max_siblings=2)
    for sib_name, sib_code in siblings:
        extras.append(dict(symbol=sib_name, source=f'src/{tu}.c',
                           text=f'## Matched TU Sibling ({sib_name} from src/{tu}.c)\n{sib_code}'))
    twin_report = []
    twin = twin_c(target, max_chars=None, omissions=twin_report)
    if twin:
        kind, name, code = twin
        extras.append(dict(symbol=name, source='src/' + name.split('/')[0] + '.c',
                           text=f'## Matched {kind} ({name}): same asm modulo symbols/constants'
                           + (' and registers' if kind == 'look-alike' else '') + '\n' + code))
    elif mode == 'rich':
        report['omitted'].append(dict(symbol='family example', reason='; '.join(twin_report) or 'no matched twin/look-alike'))
    for entry in extras:
        block = '\n' + entry['text'] + '\n'
        info = {k: v for k, v in entry.items() if k != 'text'}
        if len(text) + len(block) <= max_chars:
            text += block
            report['included'].append(info)
        else:
            report['omitted'].append(dict(info, reason='complete evidence exceeds remaining context budget'))
    # Metadata always survives in the caller's report; in-prompt status is all-or-none.
    if mode == 'rich':
        status = '\n## Context omissions\n' + json.dumps(report['omitted'], sort_keys=True) + '\n'
        if len(text) + len(status) <= max_chars:
            text += status
    report['chars'] = len(text)
    return (text, score) if with_score else text


def cause(body):
    """One-line guess at the diff's cause from -/+ lines (heuristic, UNVERIFIED)."""
    minus = [l[1:].strip() for l in body if l.startswith('-')]
    plus = [l[1:].strip() for l in body if l.startswith('+')]
    ops = lambda xs: [x.split()[0] for x in xs if x]
    if not minus and not plus:
        return 'none visible in shown lines'
    if len(minus) == len(plus) and ops(minus) == ops(plus):
        regs = sorted({w for m, p in zip(minus, plus) for w, v in zip(re.split(r'[ ,()]+', m), re.split(r'[ ,()]+', p))
                       if w != v})
        return 'register allocation (same ops, different registers: ' + ' '.join(regs[:6]) + ')'
    if sorted(minus) == sorted(plus):
        return 'instruction order'
    missing = sorted(set(ops(minus)) - set(ops(plus)))
    extra = sorted(set(ops(plus)) - set(ops(minus)))
    parts = (['target-only ' + ' '.join(missing)] if missing else []) + (['draft-only ' + ' '.join(extra)] if extra else [])
    return ', '.join(parts) or f'{len(minus)} target vs {len(plus)} draft lines differ'


def twin_c(target, max_chars=1500, omissions=None):
    """(kind, matched target, C text) of a matched exact twin or look-alike, else None."""
    try:
        from match_twins import scan, unmatched
    except ImportError:
        return None
    rows = scan()
    me = next((r for r in rows if r[0] == target), None)
    if not me:
        return None
    todo = unmatched()
    for kind, key in (('exact twin', 2), ('look-alike', 3)):
        for r in rows:
            if r[key] == me[key] and r[0] not in todo and r[0] != target:
                tu, fn = r[0].split('/')
                src = (ROOT / 'src' / (tu + '.c')).read_text(errors='replace')
                clean = mask_c(src)
                m = re.search(r'^[^\n;#]*\b' + re.escape(fn) + r'\s*\([^;{]*\)\s*\{', clean, re.M)
                if not m:
                    continue
                depth, i = 0, m.end() - 1
                for i in range(m.end() - 1, len(src)):
                    depth += {'{': 1, '}': -1}.get(clean[i], 0)
                    if depth == 0:
                        break
                if depth != 0:
                    continue
                code = src[m.start():i + 1]
                if max_chars is not None and len(code) > max_chars:
                    if omissions is not None:
                        omissions.append(r[0] + ': complete example exceeds budget')
                    continue
                return kind, r[0], code
    return None


def mask_c(source):
    """Blank comments/literals without moving source offsets (hoist_callee_prototypes)."""
    return re.sub(r'/\*[\s\S]*?\*/|//[^\n]*|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'',
                  lambda m: re.sub(r'[^\n]', ' ', m.group()), source)


def source_records(path):
    """Conservative file-scope declarations/definitions; preserve exact source and location.

    Complex declarators are deliberately unknown. No first-wins resolution, preprocessing,
    generated prototypes or assertions that a source signature proves the target ABI.
    """
    source = path.read_text(errors='replace')
    clean = mask_c(source)
    pattern = r'^([A-Za-z_][\w \t*]*?[ \t*])(\w+)\s*\(([^;{}]*)\)\s*([;{])'
    for m in re.finditer(pattern, clean, re.M):
        before = clean[:m.start()]
        if before.count('{') != before.count('}'):
            continue
        # Ignore nested function pointer declarators rather than guessing their ABI.
        if '(' in m[3] or ')' in m[3]:
            continue
        signature = source[m.start():m.end()-1].strip() + ';'
        yield dict(symbol=m[2], signature=signature, params=m[3], result=m[1],
                   static=bool(re.search(r'\bstatic\b', m[1])),
                   source=str(path.relative_to(ROOT)), line=source.count('\n', 0, m.start()) + 1)


def signature_key(record):
    """Ignore parameter identifiers; retain widths, signedness and unknown () vs (void)."""
    types = {'void', 'char', 'short', 'int', 'long', 'float', 'double', 'signed', 'unsigned',
             'const', 'volatile', 'struct', 'union', 'enum'}
    def param(p):
        p = re.sub(r'\s+', ' ', p.strip())
        # Strip a final name only when another type token/pointer precedes it.
        m = re.search(r'\b([A-Za-z_]\w*)$', p)
        if m and m[1] not in types and p[:m.start()].strip() and not re.fullmatch(r'(struct|union|enum)\s*', p[:m.start()]):
            p = p[:m.start()].strip()
        return re.sub(r'\s+', '', p)
    result = re.sub(r'\b(?:extern|static|inline)\b', '', record['result'])
    return re.sub(r'\s+', '', result), tuple(param(p) for p in record['params'].split(','))


TRIM_TYPEDEF_CHARS = 3000  # R95: larger typedefs (PLW) are sent as referenced-member excerpts


def referenced_offsets(draft, asm):
    """R95: struct offsets the function touches: M2C_FIELD offsets in the draft, base+offset in asm (not $sp)."""
    found = {int(m, 16) for m in re.findall(r'M2C_FIELD\([^;]*?,\s*(0x[0-9A-Fa-f]+)\s*\)', draft)}
    found |= {int(m, 16) for m in re.findall(r'\b(0x[0-9A-Fa-f]+)\(\$(?!sp\b)\w+\)', asm)}
    return found


def trim_typedef(code, relevant, offsets):
    """R95: (excerpt, kept, total) keeping top-level members named in `relevant` or whose
    [offset, next offset) covers a referenced offset. Omitted members are marked, never invented."""
    lines = code.splitlines()
    chunks, depth, current = [], 0, None
    head, tail = [], []
    for line in lines:
        bare = mask_c(line)
        m = re.match(r'\s*/\*\s*(0x[0-9A-Fa-f]+)\s*\*/', line)
        if depth == 1 and m and current is None:
            current = dict(off=int(m[1], 16), lines=[])
        if current is not None:
            current['lines'].append(line)
        elif depth == 0 or not chunks:
            head.append(line)
        else:
            tail.append(line)
        depth += bare.count('{') - bare.count('}')
        if current is not None and depth == 1 and ';' in bare:
            chunks.append(current)
            current = None
    if not chunks:
        return code, 0, 0
    size = re.search(r'size=(0x[0-9A-Fa-f]+)', code)
    ends = [c['off'] for c in chunks[1:]] + [int(size[1], 16) if size else chunks[-1]['off'] + 0x10]
    out, kept, gap = list(head), 0, 0
    for c, end in zip(chunks, ends):
        names = set(re.findall(r'(\w+)\s*(?:\[[^\]]*\])?\s*;', mask_c('\n'.join(c['lines']))))
        named = any(re.search(r'(?:->|\.)\s*' + re.escape(n) + r'\b', relevant) for n in names)
        if named or any(c['off'] <= o < max(end, c['off'] + 1) for o in offsets):
            if gap:
                out.append(f'    /* ... {gap} unreferenced member(s) omitted (they exist; layout unchanged) ... */')
                gap = 0
            out.extend(c['lines'])
            kept += 1
        else:
            gap += 1
    if gap:
        out.append(f'    /* ... {gap} unreferenced member(s) omitted (they exist; layout unchanged) ... */')
    return '\n'.join(out + tail), kept, len(chunks)


def rich_evidence(target, draft, asm):
    """Read-only relevant source evidence; conflicts remain visible and unresolved."""
    from automatch import typedef_names
    tu, fn = target.split('/')
    calls = set(re.findall(r'\bjal\s+([A-Za-z_]\w*)', asm))
    body = mask_c(draft)
    if '{' in body:
        calls |= set(re.findall(r'(?<![\w.>])(\w+)\s*\(', body[body.index('{'):]))
    calls -= {fn, 'if', 'while', 'for', 'switch', 'sizeof', 'return'}
    records = {name: [] for name in calls}
    paths = sorted((ROOT / 'src').glob('*.c')) + sorted((ROOT / 'include').rglob('*.h'))
    for path in paths:
        for record in source_records(path):
            if record['symbol'] in calls and (not record['static'] or path == ROOT / 'src' / (tu + '.c')):
                records[record['symbol']].append(record)
    extras = []
    relevant = draft
    for name in sorted(calls):
        rows = records[name]
        if not rows:
            extras.append(dict(symbol=name, text=f'## Callee {name}\nUNKNOWN: no supported source signature found. Do not invent one.'))
            continue
        conflict = len({signature_key(r) for r in rows if r['params'].strip()}) > 1
        lines = []
        seen = set()
        # Prefer the target TU, then headers; never hide a conflicting signature.
        rows.sort(key=lambda r: (r['source'] != f'src/{tu}.c', not r['source'].startswith('include/'), r['source']))
        for r in rows:
            key = signature_key(r)
            if key not in seen:
                lines.append(f'{r["source"]}:{r["line"]}: {r["signature"]}')
                seen.add(key)
        relevant += '\n' + '\n'.join(r['signature'] for r in rows)
        extras.append(dict(symbol=name, sources=[{k: r[k] for k in ('source', 'line')} for r in rows],
                           conflict=conflict,
                           text=f'## Callee {name}: ' + ('CONFLICT — do not choose an ABI automatically' if conflict else 'source signature evidence')
                           + '\nEmpty () is unprototyped/unspecified, not a zero-argument signature. '
                           + 'Source may be conditional; check TU/header compatibility; full-byte verification remains required.\n'
                           + '\n'.join(lines)))
    # Complete typedef records only, selected by referenced names. Large PLW definitions
    # are omitted by the outer budget rather than sliced or rewritten into invented fields.
    for path in paths:
        if path.suffix != '.h' and path != ROOT / 'src' / (tu + '.c'):
            continue
        source = path.read_text(errors='replace')
        clean = mask_c(source)
        for m in re.finditer(r'\btypedef\b', clean):
            before = clean[:m.start()]
            if before.count('{') != before.count('}'):
                continue
            i, depth = m.end(), 0
            while i < len(clean) and (depth or clean[i] != ';'):
                depth += {'{': 1, '}': -1}.get(clean[i], 0)
                i += 1
            if i == len(clean):
                continue
            code = source[m.start():i+1]
            names = typedef_names(code)
            if '{' not in clean[m.start():i] or not any(re.search(r'\b' + re.escape(n) + r'\b', relevant) for n in names):
                continue
            loc = str(path.relative_to(ROOT)) + ':' + str(source.count('\n', 0, m.start()) + 1)
            label = 'source evidence, may be conditional'
            record = dict(symbol=','.join(sorted(names)), source=loc)
            if len(code) > TRIM_TYPEDEF_CHARS:  # R95: referenced members only
                code, kept, total = trim_typedef(code, draft, referenced_offsets(draft, asm))
                label += f'; excerpt: {kept} of {total} members referenced by name or offset'
                record.update(trimmed=True, members_kept=kept, members_total=total)
            extras.append(dict(record, text=f'## Referenced type ({loc}; {label})\n{code}'))
    return extras


def parse_score(head):
    """0 for MATCH, N for 'N diff lines', None for compile errors/other output."""
    if head.endswith(': MATCH'):
        return 0
    m = re.search(r': (\d+) diff lines$', head)
    return int(m.group(1)) if m else None


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('target'); ap.add_argument('--draft'); ap.add_argument('--max-chars', type=int, default=8000)
    ap.add_argument('--context', choices=('baseline', 'rich'), default='baseline')
    ap.add_argument('--evidence-json', help='write provenance/omission report')
    a = ap.parse_args()
    evidence = {}
    try:
        sys.stdout.write(bundle(a.target, a.draft, a.max_chars, context=a.context, evidence=evidence))
    finally:
        if a.evidence_json:
            Path(a.evidence_json).write_text(json.dumps(evidence, indent=2) + '\n')


if __name__ == '__main__':
    main()
