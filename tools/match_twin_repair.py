#!/usr/bin/env python3
"""Twin-shape repair (roadmap R101): CPU-only drafts for targets with a matched exact twin.

R100 fixed 14 model drafts of exact twins by hand with two rules; this tool applies them:
  transplant  the matched twin's C, renamed: callees, data symbols and constants are mapped
              position by position from the twin's asm to the target's asm (an exact twin has
              the same instruction stream with only symbols/immediates masked, so positions
              line up); the signature follows the target TU's prototype and the twin's
              parameters become casts of the new ones. Fixes m2c's lost call arguments
              (`callee(); if (uninit_v0 == 1)`), which the asm mapping never sees.
  dupret      a draft with m2c's redundant inner `return X;` ("Duplicate return node")
              dropped (automatch_variants.drop_dup_ret) and the twin's M2C_FIELD access
              types and assignment casts copied at the same offsets ((u8) on 0xA4 <- 0x1B6,
              s8 store at 0x1AF).
Every candidate is scored in its TU with tools/tucmp.py (src/ is never edited).

  match_twin_repair.py one TU/FN [--draft D.c] [--base REV] [--out DIR] [-v]
  match_twin_repair.py replay [--base REV] [--out DIR] [--only NAMES]   R100 fixtures (try/r100_drafts.json)
  match_twin_repair.py dry-run [--jobs N] [--out DIR] [--limit N]
      all remaining game targets with a matched exact twin (libraries and lobby excluded);
      writes OUT/results.json and OUT/<TU>__<FN>.c for each MATCH. No model calls.
"""
import argparse
from concurrent.futures import ThreadPoolExecutor
import json
import os
from pathlib import Path
import re
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'tools'))
import match_twins as mt  # noqa: E402
from automatch_variants import drop_dup_ret  # noqa: E402

HDR = '#include "common.h"\n#include "plw.h"\n#include "m2c.h"\n'
KEYWORDS = {'if', 'while', 'for', 'switch', 'return', 'sizeof', 'M2C_FIELD', 'else', 'do'}
R100_BASE = 'b89d0f3~1'


# ---------- C helpers ----------

def fn_source(src, fn):
    """Full definition of fn in src (header through closing brace), or None."""
    m = re.search(rf'^[A-Za-z_][^\n;=]*?\b{re.escape(fn)}\s*\(([^;{{}}]*)\)\s*\{{', src, re.M)
    if not m:
        return None
    depth, i = 0, m.end() - 1
    while i < len(src):
        depth += {'{': 1, '}': -1}.get(src[i], 0)
        i += 1
        if depth == 0:
            return src[m.start():i]
    return None


def split_params(params):
    return [p.strip() for p in params.split(',') if p.strip() and p.strip() != 'void']


def param_name(p):
    m = re.search(r'(\w+)\s*$', p)
    return m.group(1) if m and re.search(r'[\s*]', p) else None


def param_type(p):
    n = param_name(p)
    return ' '.join(p[:p.rindex(n)].split()) if n else ' '.join(p.split())


def prototype(src, fn):
    """`ret fn(params)` declared or defined in a TU source, or None."""
    m = re.search(rf'^(?:extern\s+|static\s+)?([A-Za-z_][\w \t*]*?)[\s*]*?\b{re.escape(fn)}\s*\(([^;{{}}()]*)\)\s*[;{{]', src, re.M)
    if not m:
        return None
    ret = m.group(0)[:m.group(0).index(fn)].replace('extern', '').replace('static', '').strip()
    return ret, m.group(2)


def callee_prototype(src, fn):
    """Like prototype(), but the last declaration with parameters wins (`f();` then `f(s32, s32);`)."""
    found = [m for m in re.finditer(rf'^(?:extern\s+|static\s+)?[A-Za-z_][\w \t*]*?[\s*]*?\b{re.escape(fn)}\s*\(([^;{{}}()]*)\)\s*[;{{]',
                                    src, re.M) if m.group(1).strip() not in ('', 'void')]
    return (None, found[-1].group(1)) if found else prototype(src, fn)


def add_externs(code, syms, twin_src, tu_src):
    """Declare mapped data symbols the target TU lacks, copying the twin's extern line."""
    decls = []
    for old, new in syms.items():
        if old == new or not re.fullmatch(r'\w+', new) or not re.search(rf'\b{new}\b', code):
            continue
        if re.search(rf'\b{new}\b', tu_src):
            continue
        m = re.search(rf'^extern\b[^;(]*\b{re.escape(old)}\b[^;(]*;', twin_src, re.M)
        if m:
            decls.append(re.sub(rf'\b{re.escape(old)}\b', new, m.group(0)))
    if not decls:
        return code
    i = code.index(HDR) + len(HDR) if code.startswith(HDR) else 0
    return code[:i] + '\n'.join(decls) + '\n' + code[i:]


def sub_words(text, mapping):
    """Simultaneous whole-word replacement."""
    if not mapping:
        return text
    pat = re.compile(r'(?<![\w.])(' + '|'.join(sorted(map(re.escape, mapping), key=len, reverse=True)) + r')\b')
    return pat.sub(lambda m: mapping[m.group(1)], text)


NUM_C = re.compile(r'(?<![\w.])(0[xX][0-9a-fA-F]+|\d+)([uUlL]*)\b')


def sub_numbers(text, mapping):
    def rep(m):
        v = int(m.group(1), 0)
        if v not in mapping:
            return m.group(0)
        n = mapping[v]
        body = (f'0x{n:X}' if n >= 0 else f'-0x{-n:X}') if m.group(1).lower().startswith('0x') else str(n)
        return body + m.group(2)
    return NUM_C.sub(rep, text)


# ---------- asm mapping ----------

def asm_path(target):
    return ROOT / 'asm/nonmatchings' / (target + '.s')


def operands(target):
    """Ordered (kind, value) operands that match_twins masks: symbols 'S' and numbers 'N'."""
    out = []
    for _, args in mt.insns(asm_path(target)):
        a = mt.REG.sub(' ', args)
        for m in re.finditer(r'%(?:hi|lo|gp_rel)\(([^)]*)\)|(\.L\w+)|\b([A-Za-z_][\w.]*)\b|(-?\b(?:0x[0-9a-fA-F]+|\d+)\b)', a):
            if m.group(1) is not None:
                s = re.match(r'\s*([A-Za-z_][\w.]*)\s*(?:\+\s*(\w+))?', m.group(1))
                if s:
                    out.append(('S', s.group(1)))
            elif m.group(2):
                continue  # local labels
            elif m.group(3):
                out.append(('S', m.group(3)))
            else:
                out.append(('N', int(m.group(4), 0)))
    return out


def align_operands(a, b, max_skips=2):
    """Align operand lists a and b allowing up to max_skips unaligned elements."""
    la, lb = len(a), len(b)
    if abs(la - lb) > max_skips:
        return None
    dp = [[0] * (lb + 1) for _ in range(la + 1)]
    for i in range(la):
        for j in range(lb):
            if a[i][0] == b[j][0]:
                dp[i + 1][j + 1] = dp[i][j] + 1
            else:
                dp[i + 1][j + 1] = max(dp[i + 1][j], dp[i][j + 1])
    matches = dp[la][lb]
    if (la - matches) + (lb - matches) > max_skips * 2:
        return None
    pairs = []
    i, j = la, lb
    while i > 0 and j > 0:
        if a[i - 1][0] == b[j - 1][0] and dp[i][j] == dp[i - 1][j - 1] + 1:
            pairs.append((a[i - 1], b[j - 1]))
            i -= 1
            j -= 1
        elif dp[i - 1][j] >= dp[i][j - 1]:
            i -= 1
        else:
            j -= 1
    pairs.reverse()
    return pairs


def operand_maps(twin, target, allow_near=False):
    """(symbol map, number map) twin -> target; inconsistent pairs dropped."""
    a, b = operands(twin), operands(target)
    if len(a) != len(b):
        if not allow_near:
            return None
        pairs = align_operands(a, b)
        if pairs is None:
            return None
    else:
        pairs = list(zip(a, b))
    maps = {'S': {}, 'N': {}}
    bad = {'S': set(), 'N': set()}
    for (k1, v1), (k2, v2) in pairs:
        if k1 != k2:
            return None
        if maps[k1].setdefault(v1, v2) != v2:
            bad[k1].add(v1)
    for k in maps:
        for v in bad[k]:
            maps[k].pop(v)
        maps[k] = {x: y for x, y in maps[k].items() if x != y}
    return maps['S'], maps['N']


# ---------- candidates ----------

def transplant(twin_src, twin_fn, fn, maps, sig, cast_args=None):
    """Twin's C renamed to fn with the asm operand maps; sig=(ret, params) from the target TU."""
    syms, nums = maps
    body = fn_source(twin_src, twin_fn)
    if body is None:
        return None
    head, rest = body[:body.index('{')], body[body.index('{'):]
    old = split_params(re.search(r'\((.*)\)', head, re.S).group(1))
    ret, params = sig if sig else (head[:head.index(twin_fn)].strip(), ', '.join(old))
    new = split_params(params)
    if len(new) != len(old):
        return None
    rename = {}
    for i, (o, n) in enumerate(zip(old, new)):
        on, nn = param_name(o), param_name(n)
        if not on:
            return None
        if not nn:  # prototype without names
            nn = f'arg{i}'
            new[i] = f'{n} {nn}'
        rename[on] = nn if param_type(o) == param_type(n) else f'(({param_type(o)}) {nn})'
    rest = sub_words(rest, {**{k: v for k, v in syms.items() if re.fullmatch(r'\w+', k)}, twin_fn: fn})
    rest = sub_numbers(rest, nums)
    rest = sub_words(rest, rename)
    rest = re.sub(r'\(\(([\w ]+\*?)\) (\w+)\) \+', r'(\1) \2 +', rest)  # ((s32) pl) + 4 reads as (s32) pl + 4
    if cast_args:
        rest = cast_call_args(rest, cast_args)
    return f'{HDR}{ret} {fn}({", ".join(new) or "void"}) ' + rest + '\n'


def cast_call_args(body, protos):
    """Cast each argument of a known callee to its TU prototype's parameter type."""
    def rep(m):
        callee = m.group(1)
        params = split_params(protos.get(callee, ''))
        start, depth, i = m.end(), 1, m.end()
        while depth and i < len(body):
            depth += {'(': 1, ')': -1}.get(body[i], 0)
            i += 1
        return None, start, i, params
    out, pos = [], 0
    for m in re.finditer(r'(?<![\w.>])(\w+)\s*\(', body):
        if m.start() < pos or m.group(1) in KEYWORDS or m.group(1) not in protos:
            continue
        _, start, end, params = rep(m)
        args = [x.strip() for x in mt_split(body[start:end - 1])]
        if len(args) != len(params) or not args:
            continue
        cast = []
        for a, p in zip(args, params):
            t = param_type(p)
            while re.fullmatch(r'\((.*)\)', a) and len(mt_split(a[1:-1])) == 1 and a.count('(') == 1 + a[1:-1].count('('):
                a = a[1:-1].strip()  # ((PLW *) arg0) -> (PLW *) arg0
            a = re.sub(r'^\([\w ]+\*?\)\s*(?=\w+$)', '', a)
            cast.append(f'({t}) {a}' if re.fullmatch(r'\w+', a) else f'({t})({a})')
        out.append(body[pos:start] + ', '.join(cast) + ')')
        pos = end
    return ''.join(out) + body[pos:]


def mt_split(text):
    out, depth, cur = [], 0, ''
    for ch in text:
        depth += ch in '(['
        depth -= ch in ')]'
        if ch == ',' and depth == 0:
            out.append(cur)
            cur = ''
        else:
            cur += ch
    return out + [cur] if cur.strip() else out


FIELD = re.compile(r'M2C_FIELD\(([^,()]+(?:\([^()]*\)[^,()]*)?),\s*([\w ]+\*),\s*(0x[0-9A-Fa-f]+|\d+)\)')


def copy_access_types(draft, twin):
    """Twin's M2C_FIELD types per offset, and its `dst = (T) src` casts, applied to the draft."""
    types, casts = {}, {}
    for m in FIELD.finditer(twin):
        types.setdefault(int(m.group(3), 0), set()).add(m.group(2))
    for m in re.finditer(r'M2C_FIELD\([^;]*?(0x[0-9A-Fa-f]+|\d+)\)\s*=\s*\(([\w ]+)\)\s*M2C_FIELD\([^;]*?(0x[0-9A-Fa-f]+|\d+)\);', twin):
        casts[(int(m.group(1), 0), int(m.group(3), 0))] = m.group(2)
    out = FIELD.sub(lambda m: f'M2C_FIELD({m.group(1)}, {next(iter(types[int(m.group(3), 0)]))}, {m.group(3)})'
                    if len(types.get(int(m.group(3), 0), ())) == 1 else m.group(0), draft)

    def cast(m):
        t = casts.get((int(m.group(2), 0), int(m.group(4), 0)))
        return f'{m.group(1)} = ({t}) {m.group(3)};' if t else m.group(0)
    return re.sub(r'(M2C_FIELD\([^;=]*?(0x[0-9A-Fa-f]+|\d+)\))\s*=\s*(M2C_FIELD\([^;]*?(0x[0-9A-Fa-f]+|\d+)\));', cast, out)


def candidates(target, twin, draft, base, allow_near=True):
    """[(name, code)] for one target and one matched twin."""
    tu, fn = target.split('/')
    ttu, tfn = twin.split('/')
    tu_src = git_show(base, f'src/{tu}.c')
    twin_src = git_show(base, f'src/{ttu}.c')
    out = []
    maps = operand_maps(twin, target, allow_near=allow_near)
    sig = prototype(tu_src, fn)
    if maps is not None:
        twin_body = fn_source(twin_src, tfn)
        callees = set(re.findall(r'(?<![\w.>])(\w+)\s*\(', twin_body or '')) - KEYWORDS
        protos = {}
        for c in {maps[0].get(x, x) for x in callees}:
            p = callee_prototype(tu_src, c)
            if p and c != fn:
                protos[c] = p[1]
        for name, s, ca in (('transplant', sig, None), ('transplant_cast', sig, protos),
                            ('transplant_twinsig', None, None)):
            if name == 'transplant_cast' and not protos:
                continue
            code = transplant(twin_src, tfn, fn, maps, s, ca)
            if code:
                code = add_externs(code, maps[0], twin_src, tu_src)
                out.append((name, code))
    if draft:
        twin_c = (out[0][1] if out else fn_source(twin_src, tfn)) or ''
        dr = drop_dup_ret(draft) or draft
        out.append(('dupret', dr))
        typed = copy_access_types(dr, twin_c)
        if typed != dr:
            out.append(('dupret_types', typed))
    seen, uniq = set(), []
    for n, c in out:
        if c not in seen:
            seen.add(c)
            uniq.append((n, c))
    return uniq


# ---------- scoring ----------

_SHOW = {}


def git_show(rev, path):
    key = (rev, path)
    if key not in _SHOW:
        _SHOW[key] = subprocess.run(['git', 'show', f'{rev}:{path}'], cwd=ROOT, capture_output=True,
                                    text=True, check=True).stdout
    return _SHOW[key]


def score(target, code, base, keep=None):
    """tucmp result: 0 for MATCH, diff lines, or None (compile/other failure)."""
    tu, fn = target.split('/')
    with tempfile.TemporaryDirectory(prefix='twinrep-', dir=os.environ.get('MATCH_SCRATCH')) as d:
        p = Path(d) / f'{fn}.c'
        p.write_text(code)
        r = subprocess.run([sys.executable, 'tools/tucmp.py', tu, fn, str(p), '--base', base], cwd=ROOT,
                           capture_output=True, text=True, stdin=subprocess.DEVNULL, timeout=600)
    lines = r.stdout.strip().splitlines()
    last = next((x for x in reversed(lines) if x.startswith(f'{tu}/{fn}:')), '')
    if last.endswith('MATCH'):
        return 0
    m = re.search(r'(\d+) diff lines', last)
    return int(m.group(1)) if m else None


def matched_twins(target, todo, near=False, max_dist=2):
    rows = mt.scan()
    me = next((r for r in rows if r[0] == target), None)
    if not me:
        return []
    exact = [r[0] for r in rows if r[2] == me[2] and r[0] != target and r[0] not in todo]
    if not near:
        return exact
    t_ops = mt.target_opcodes(target)
    L = len(t_ops)
    near_matches = []
    seen = set(exact)
    for r in rows:
        if r[0] != target and r[0] not in todo and r[0] not in seen:
            m_ops = mt.target_opcodes(r[0])
            if abs(L - len(m_ops)) <= max_dist:
                d = mt.edit_distance(t_ops, m_ops, max_dist=max_dist)
                if 0 < d <= max_dist:
                    near_matches.append((d, abs(L - len(m_ops)), r[0]))
    near_matches.sort()
    return exact + [m[2] for m in near_matches]


def repair(target, draft=None, base='HEAD', todo=None, twins=None, out=None, only=None, near=False, max_dist=2):
    """Best {name, twin, score, code} over all matched twins' candidates (MATCH stops early)."""
    todo = mt.unmatched() if todo is None else todo
    best = {'target': target, 'score': None, 'name': None, 'twin': None, 'tried': 0}
    for twin in (twins or matched_twins(target, todo, near=near, max_dist=max_dist)):
        for name, code in candidates(target, twin, draft, base):
            if only and name not in only:
                continue
            s = score(target, code, base)
            best['tried'] += 1
            if s is not None and (best['score'] is None or s < best['score']):
                best.update(score=s, name=name, twin=twin, code=code)
            if s == 0:
                break
        if best['score'] == 0:
            break
    if out and best['score'] == 0:
        Path(out).mkdir(parents=True, exist_ok=True)
        (Path(out) / target.replace('/', '__')).with_suffix('.c').write_text(best['code'])
    return best


def is_game(tu):
    from candidates import LIB
    return not LIB.match(tu) and not tu.startswith('lobby')


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest='cmd', required=True)
    p = sub.add_parser('one'); p.add_argument('target'); p.add_argument('--draft'); p.add_argument('--twin')
    p.add_argument('--base', default='HEAD'); p.add_argument('--out'); p.add_argument('-v', action='store_true')
    p.add_argument('--near', action='store_true', help='allow near-twins with opcode edit distance <= max-distance')
    p.add_argument('--max-distance', type=int, default=2, help='maximum opcode edit distance for near-twins (default: 2)')
    p = sub.add_parser('replay'); p.add_argument('--base', default=R100_BASE); p.add_argument('--out')
    p.add_argument('--only', help='comma list of candidate names, e.g. dupret,dupret_types')
    p.add_argument('--jobs', type=int, default=4)
    p = sub.add_parser('dry-run'); p.add_argument('--base', default='HEAD'); p.add_argument('--out', default='try/r101/dry')
    p.add_argument('--jobs', type=int, default=4); p.add_argument('--limit', type=int)
    p.add_argument('--near', action='store_true', help='allow near-twins with opcode edit distance <= max-distance')
    p.add_argument('--max-distance', type=int, default=2, help='maximum opcode edit distance for near-twins (default: 2)')
    a = ap.parse_args()
    os.chdir(ROOT)
    if a.cmd == 'one':
        d = Path(a.draft).read_text() if a.draft else None
        r = repair(a.target, d, a.base, twins=[a.twin] if a.twin else None, out=a.out,
                   near=getattr(a, 'near', False), max_dist=getattr(a, 'max_distance', 2))
        print(json.dumps({k: v for k, v in r.items() if k != 'code'}))
        if a.v and r.get('code'):
            print(r['code'])
        return
    if a.cmd == 'replay':
        drafts = json.loads((ROOT / 'try/r100_drafts.json').read_text())
        drafts['pl11/cmd_oniyaki_ck'] = str(ROOT / 'try/r100_oniyaki.c')
        todo = mt.unmatched() | set(drafts)  # integrated after the base: still unmatched there
        jobs = [(t, Path(p).read_text() if Path(p).exists() else None) for t, p in drafts.items()]
    else:
        todo = mt.unmatched()
        seen = set()
        jobs = []
        all_rows = mt.scan()
        exact_matched_rows = [x for x in all_rows if x[0] not in todo]
        for r in all_rows:
            if r[0] in todo and is_game(r[0].split('/')[0]) and r[0] not in seen:
                if any(x[2] == r[2] for x in exact_matched_rows):
                    jobs.append((r[0], None))
                    seen.add(r[0])
                elif getattr(a, 'near', False):
                    t_ops = mt.target_opcodes(r[0])
                    L = len(t_ops)
                    max_d = getattr(a, 'max_distance', 2)
                    for x in exact_matched_rows:
                        m_ops = mt.target_opcodes(x[0])
                        if abs(L - len(m_ops)) <= max_d:
                            if 0 < mt.edit_distance(t_ops, m_ops, max_dist=max_d) <= max_d:
                                jobs.append((r[0], None))
                                seen.add(r[0])
                                break
        jobs = jobs[:a.limit] if a.limit else jobs
    print(f'{len(jobs)} targets', flush=True)

    def run(job):
        r = repair(job[0], job[1], a.base, todo=todo, out=a.out,
                   only=set(a.only.split(',')) if getattr(a, 'only', None) else None,
                   near=getattr(a, 'near', False), max_dist=getattr(a, 'max_distance', 2))
        print(f"{job[0]}: {'MATCH' if r['score'] == 0 else r['score']} via {r['name']} twin {r['twin']} ({r['tried']} tried)", flush=True)
        return r
    with ThreadPoolExecutor(a.jobs) as ex:
        res = list(ex.map(run, jobs))
    n = sum(r['score'] == 0 for r in res)
    print(f'{n}/{len(res)} MATCH')
    if a.out:
        Path(a.out).mkdir(parents=True, exist_ok=True)
        (Path(a.out) / 'results.json').write_text(json.dumps([{k: v for k, v in r.items() if k != 'code'} for r in res], indent=1))


if __name__ == '__main__':
    main()
