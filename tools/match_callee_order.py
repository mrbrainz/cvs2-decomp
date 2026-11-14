#!/usr/bin/env python3
"""Callee-first target order for ELF-LOCAL functions (R178). Read-only.

MWCC uses a static callee's clobber set for callers compiled after its definition
(docs/matching/lessons.md). A game INCLUDE_ASM caller of a LOCAL callee that is
still asm has no clobber set, so it may be unmatchable until the callee is C and
static. This tool lists the unmatched game functions with no unmatched LOCAL
callee ("leaves"), smallest first, and reports how many callers are blocked.

Inputs: `mipsel-linux-gnu-readelf -sW disc/SLUS_202.46` (LOCAL FUNC), INCLUDE_ASM
lines in src/*.c (unmatched), `jal` targets in asm/nonmatchings/TU/FN.s, names in
asm/data/*.s (data-table references block `static`), try/matching/matching.db
(best draft per target).

  match_callee_order.py                     summary + 30 smallest leaves
  match_callee_order.py --drafted -n 30     only leaves with a DB draft
  match_callee_order.py --json              full report as JSON
  match_callee_order.py static-safe FN...   can FN be declared static now?
  match_callee_order.py static-candidates   matched ELF-LOCAL functions still not static
"""
import argparse
import json
import re
import sqlite3
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))

DISC = 'disc/SLUS_202.46'
DB = 'try/matching/matching.db'
INC = re.compile(r'INCLUDE_ASM\(\s*"asm/nonmatchings/([^"]+)"\s*,\s*(\w+)\s*\)')
INSN = re.compile(r'/\*\s*[0-9A-Fa-f]+\s+([0-9A-Fa-f]{8})\s+([0-9A-Fa-f]{8})\s*\*/\s*(\w+)')
WORD = re.compile(r'[A-Za-z_]\w*')


def parse_readelf(text):
    """{name: (addr, size)} for LOCAL FUNC symbols."""
    """Duplicate names (per-TU statics) keep the first as-is and key the rest
    `name_ADDR`, the project's naming for them; callers use the addresses."""
    out = {}
    for line in text.splitlines():
        f = line.split()
        if len(f) >= 8 and f[3] == 'FUNC' and f[4] == 'LOCAL':
            a, name = int(f[1], 16), f[7]
            if name in out and out[name][0] != a:
                name = f'{name}_{a:08X}'
            out[name] = (a, int(f[2], 0))
    return out


def local_funcs(root=ROOT):
    text = subprocess.run(['mipsel-linux-gnu-readelf', '-sW', str(root / DISC)],
                          capture_output=True, text=True, check=True).stdout
    return parse_readelf(text)


def parse_unmatched(src_texts):
    """{fn: tu} from {tu: c source}."""
    out = {}
    for tu, text in src_texts.items():
        for m in INC.finditer(text):
            path, fn = m.groups()
            out[fn] = path.split('/')[0] if path.split('/')[0] else tu
    return out


def parse_asm(asm_text):
    """(entry vram, [jal target vram]) from a splat function file; targets decoded
    from the instruction word, so renamed or duplicate-named callees still resolve."""
    entry, out = None, []
    for line in asm_text.splitlines():
        m = INSN.search(line)
        if not m:
            continue
        vram, word, op = int(m.group(1), 16), m.group(2), m.group(3)
        if entry is None:
            entry = vram
        if op == 'jal':
            w = int.from_bytes(bytes.fromhex(word), 'little')
            t = (vram & 0xF0000000) | ((w & 0x03FFFFFF) << 2)
            if t not in out:
                out.append(t)
    return entry, out


def asm_size(asm_text):
    m = re.search(r'nonmatching\s+\w+,\s*(0x[0-9A-Fa-f]+|\d+)', asm_text)
    return int(m.group(1), 0) if m else 0


def data_refs(root=ROOT):
    names = set()
    for p in (root / 'asm/data').glob('*.s'):
        for line in p.read_text(errors='replace').splitlines():
            if '.word' in line:
                names.update(WORD.findall(line.split('.word', 1)[1]))
    return names


def drafts(root=ROOT):
    """{tu/fn: best_diff} for targets with a stored best draft."""
    p = root / DB
    if not p.exists():
        return {}
    con = sqlite3.connect(f'file:{p}?mode=ro', uri=True)
    try:
        return {t: d for t, d in con.execute(
            'select target, best_diff from targets where best_draft_text is not null')}
    finally:
        con.close()


def analyse(local, unmatched, entry, calls, sizes, is_lib, data=frozenset(), draft=None):
    """Pure core. local {fn:(addr,size)} (disc names), unmatched {fn:tu},
    entry {fn:vram}, calls {fn:[target vram]}, sizes {fn:bytes}, is_lib(tu)->bool.
    LOCAL-ness and callee identity are decided by address. Returns report dict."""
    draft = draft or {}
    local_addr = {a for a, _ in local.values()}
    by_addr = {entry[f]: f for f in unmatched if f in entry}
    game = {f: t for f, t in unmatched.items() if not is_lib(t)}
    blockers, blocked_by_data, edges, ordered = {}, 0, 0, 0
    for fn in game:
        me = entry.get(fn)
        bl = [by_addr[a] for a in calls.get(fn, []) if a != me and a in local_addr and a in by_addr]
        blockers[fn] = bl
        edges += len(bl)
        if me is not None:
            ordered += sum(1 for c in bl if entry[c] < me)
        if any(c in data for c in bl):
            blocked_by_data += 1
    unblocks = {}
    for fn, bl in blockers.items():
        for c in bl:
            unblocks[c] = unblocks.get(c, 0) + 1
    leaves = []
    for fn, tu in game.items():
        if blockers[fn]:
            continue
        key = f'{tu}/{fn}'
        a = entry.get(fn)
        leaves.append(dict(fn=fn, tu=tu, addr=f'0x{a:X}' if a is not None else None,
                           size=sizes.get(fn, 0), local=a in local_addr,
                           data_ref=fn in data,
                           callers_blocked=unblocks.get(fn, 0),
                           draft=key in draft, best_diff=draft.get(key)))
    leaves.sort(key=lambda r: (r['size'], r['tu'], r['fn']))
    blocked = [f for f, bl in blockers.items() if bl]
    return dict(game_unmatched=len(game), leaves=leaves, leaf_count=len(leaves),
                blocked_callers=len(blocked), blocking_edges=edges,
                blocking_edges_callee_first=ordered,
                blocked_by_data_ref_callee=blocked_by_data,
                blockers={f: blockers[f] for f in blocked},
                tu_of={f: game[f] for f in blocked},
                unblocks={f: n for f, n in unblocks.items() if f in game})


def static_safe(fn, tu, is_local, data, src_texts):
    """(ok, reason). LOCAL (by address), no asm/data reference (asm uses project
    names), not named in another TU's C, not already static."""
    if not is_local:
        return False, 'not ELF-LOCAL'
    if fn in data:
        return False, 'referenced from asm/data'
    pat = re.compile(rf'\b{re.escape(fn)}\b')
    for other, text in src_texts.items():
        if other != tu and pat.search(text):
            return False, f'named in src/{other}.c'
    if re.search(rf'\bstatic\b[^;{{]*\b{re.escape(fn)}\s*\(', src_texts.get(tu, '')):
        return False, 'already static'
    return True, 'ok'


def static_candidates(local, data, src_texts, unmatched, root=ROOT):
    """[(tu, fn, addr)] for C-defined (not INCLUDE_ASM) ELF-LOCAL functions that
    static_safe accepts. LOCAL is decided by the splat file's entry address."""
    local_addr = {v[0] for v in local.values()}
    out = []
    for p in sorted((root / 'asm/nonmatchings').glob('*/*.s')):
        tu, fn = p.parent.name, p.stem
        if fn in unmatched or tu not in src_texts:
            continue
        if not re.search(rf'\b{re.escape(fn)}\s*\(', src_texts[tu]):
            continue
        e = parse_asm(p.read_text(errors='replace'))[0]
        if e in local_addr and static_safe(fn, tu, True, data, src_texts)[0]:
            out.append((tu, fn, e))
    return out


def readiness(rep):
    """{tu/fn: {ready, callers_blocked, blockers}} from an analyse() report, for every
    unmatched game function. ready = no unmatched LOCAL callee (a leaf)."""
    out = {}
    for r in rep['leaves']:
        out[f"{r['tu']}/{r['fn']}"] = dict(ready=True, callers_blocked=r['callers_blocked'], blockers=[])
    for fn, bl in rep['blockers'].items():
        tu = rep.get('tu_of', {}).get(fn)
        if tu:
            out[f'{tu}/{fn}'] = dict(ready=False, callers_blocked=rep.get('unblocks', {}).get(fn, 0), blockers=list(bl))
    return out


def order_callee_first(targets, ready):
    """Stable reorder: callee-ready targets first, most callers unblocked first;
    targets unknown to `ready` (library, already matched) keep their place at the end."""
    idx = {t: i for i, t in enumerate(targets)}
    def key(t):
        r = ready.get(t)
        if r is None:
            return (2, 0, idx[t])
        return (0 if r['ready'] else 1, -r['callers_blocked'], idx[t])
    return sorted(targets, key=key)


def readiness_now(root=ROOT):
    """readiness() for the current tree (readelf + src + asm)."""
    local, data = local_funcs(root), data_refs(root)
    src, unmatched, entry, calls, sizes, is_lib = load(root)
    return readiness(analyse(local, unmatched, entry, calls, sizes, is_lib, data))


DEF_LINE = r'^(?!static\b|extern\b|INCLUDE_ASM\b|#)([A-Za-z_][\w \t*]*?[ \t*]){fn}\s*\('


def make_static(text, fn):
    """Prefix `static ` to every top-level declaration/definition line of fn.
    Returns (new_text, count). Calls (indented or inside expressions) are untouched."""
    pat = re.compile(DEF_LINE.format(fn=re.escape(fn)), re.M)
    return pat.subn(lambda m: 'static ' + m.group(0), text)


def callers_in_tu(fn, tu, src_texts, root=ROOT):
    """Unmatched functions in TU whose asm jal-calls fn's entry address."""
    p = root / 'asm/nonmatchings' / tu / f'{fn}.s'
    if not p.exists():
        return []
    me = parse_asm(p.read_text(errors='replace'))[0]
    out = []
    for m in INC.finditer(src_texts.get(tu, '')):
        other = m.group(2)
        q = root / 'asm/nonmatchings' / tu / f'{other}.s'
        if other != fn and q.exists() and me in parse_asm(q.read_text(errors='replace'))[1]:
            out.append(other)
    return out


def load(root=ROOT):
    from candidates import LIB
    src = {p.stem: p.read_text(errors='replace') for p in sorted((root / 'src').glob('*.c'))}
    unmatched = parse_unmatched(src)
    entry, calls, sizes = {}, {}, {}
    for fn, tu in unmatched.items():
        p = root / 'asm/nonmatchings' / tu / f'{fn}.s'
        if p.exists():
            text = p.read_text(errors='replace')
            e, calls[fn] = parse_asm(text)
            sizes[fn] = asm_size(text)
            if e is not None:
                entry[fn] = e
    return src, unmatched, entry, calls, sizes, lambda t: bool(LIB.match(t))


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('cmd', nargs='?', default='leaves', choices=['leaves', 'static-safe', 'static-candidates'])
    ap.add_argument('names', nargs='*')
    ap.add_argument('-n', type=int, default=30)
    ap.add_argument('--drafted', action='store_true', help='only leaves with a DB draft')
    ap.add_argument('--local-only', action='store_true', help='only ELF-LOCAL leaves')
    ap.add_argument('--json', action='store_true')
    a = ap.parse_args(argv)
    local, data = local_funcs(), data_refs()
    src, unmatched, entry, calls, sizes, is_lib = load()
    if a.cmd == 'static-candidates':
        for tu, fn, e in static_candidates(local, data, src, unmatched):
            print(f'{tu}\t{fn}\t0x{e:X}')
        return 0
    if a.cmd == 'static-safe':
        rc = 0
        local_addr = {v[0] for v in local.values()}
        for fn in a.names:
            tu = unmatched.get(fn) or next((q.parent.name for q in sorted(
                (ROOT / 'asm/nonmatchings').glob(f'*/{fn}.s'))), None)
            p = ROOT / 'asm/nonmatchings' / str(tu) / f'{fn}.s'
            e = parse_asm(p.read_text(errors='replace'))[0] if p.exists() else None
            ok, why = static_safe(fn, tu, e in local_addr, data, src)
            print(f'{fn}\t{tu}\t{"yes" if ok else "no"}\t{why}')
            rc |= 0 if ok else 1
        return rc
    rep = analyse(local, unmatched, entry, calls, sizes, is_lib, data, drafts())
    rows = [r for r in rep['leaves'] if (not a.drafted or r['draft']) and (not a.local_only or r['local'])]
    if a.json:
        rep['leaves'] = rows
        json.dump(rep, sys.stdout, indent=1)
        print()
        return 0
    print(f"game unmatched {rep['game_unmatched']}; leaves {rep['leaf_count']}; "
          f"blocked callers {rep['blocked_callers']} ({rep['blocking_edges']} edges, "
          f"{rep['blocking_edges_callee_first']} callee-before-caller; "
          f"{rep['blocked_by_data_ref_callee']} callers wait on an asm/data-referenced callee)")
    for r in rows[:a.n]:
        print(f"{r['size']:5d} {r['tu']}/{r['fn']} local={int(r['local'])} unblocks={r['callers_blocked']} "
              f"draft={'-' if r['best_diff'] is None else r['best_diff']}{' data_ref' if r['data_ref'] else ''}")
    return 0


if __name__ == '__main__':
    sys.exit(main())
