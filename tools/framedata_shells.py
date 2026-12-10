#!/usr/bin/env python3
"""D85: which projectile (proj animation) each move throws, and on which frame, measured on the native harness.

  python3 tools/framedata_shells.py --bin BIN [--chars 0,3] [--jobs 3] [--work try/fd_shells] [--out tools/framedata_shells.json]

Every special/super with a decoded input (the export's kind-2 animations, fd_export.export_doc(every=True); one play
per distinct input, framedata_measure.plan, at gap GAP) is played once on the hit side with PORT_FD_SHELLS=1: each move's
record lasts until the attacker owns no shell. port/tools/fd_harness.c logs, per flip, the attacker's shells: objects
on Hitck chain 0 whose +0x018 owner is the attacker, with their frame offset in the anim file. A shell is new on the
flip its object first appears (pool objects are reused, so an object that was absent the flip before counts as new);
its animation is the proj list entry whose first record that offset is (shell_char_set sets frame = anim + list[no],
fd_export.proj_starts), and every later proj start it reaches extends its chain (e.g. a fireball's die animation).
The spawning animation is the attacker's animation (PLW +0x210 / +0x23C) on that flip; frame = flips since the attacker
entered it, 1-based as startup (super freeze flips included: the frames the move plays as seen on screen).

Output (committed: animation numbers and frame counts only, no disc bytes): {"characters": {id: {"kind/no":
[[frame, [[proj no, flips after the spawn], ...], [x, y, turned]], ...]}}, "tables": {id: {proj no: [[atk_tbl,
hurt_sets, hurt_tbl[0], +0x144], ...]}}, "unmatched": [...]}; fd_export.SHELLS and SHELL_TABLES read it. D86: [x, y,
turned] is where the shell first exists in the thrower's box coordinates; tables are the shell's pshl_tbl_set tables
as hit-file offsets (fd_harness.c "sh"). --throwers WORK replays only the inputs that threw in an earlier run. Moves the
harness cannot start (no decoded input, follow-ups the plan does not reach) have no entry: their projectiles stay
unlinked. Read docs/chardata.md (D85) for the definitions.
"""
import argparse
import concurrent.futures
import json
import pathlib
import sys

ROOT = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
sys.path.insert(0, str(ROOT / 'port/tools'))
import fd_harness as fd  # noqa: E402
import framedata_measure as fm  # noqa: E402

FRAMES = 300           # flips at most after a move's last input (a shell that never dies ends the record here)
RETRIES = 1            # extra boots for moves the harness skipped or never set
GAP = 200              # P2 pos_x - P1 pos_x before each move (a walk that stalls in the corner starts where it is): a
                       # far dummy, so a projectile flies before it hits (chain "after" values depend on it)


def plays(ch):
    """[(tokens, first "kind/no" with that input)] for one export character: one per distinct input, every
    alternative of an input with ' / ' (Ryu 2/9 '236P / 41236P' is Shakunetsu by its second), and L, M and H buttons
    where the label names no strength (super levels)."""
    seen = {}
    for m in ch['moves']:
        if m['kind'] != 2:
            continue
        for alt in (m.get('input') or '').split(' / ') if (m.get('input') and not fm.FOLLOWUP.get(
                (ch['id'], m['kind'], m['no']))) else [m.get('input')]:
            p = fm.plan(dict(m, input=alt), ch['id'])
            if isinstance(p, str):
                continue
            seen.setdefault(p[0], '%s/%s' % (m['kind'], m['no']))
            lab = (m.get('label') or '').split()
            if alt and not (lab and lab[-1] in fm.STRENGTH):   # no strength in the label: also M and H (super levels)
                for st in (1, 2):
                    t = fm.tokens(alt, st)
                    if t:
                        seen.setdefault(t, '%s/%s' % (m['kind'], m['no']))
    return [(t, k) for t, k in seen.items() if encodable(t)]


def encodable(t):
    """False for an alternative the harness cannot press ('360P' shorthand next to its full circle)."""
    try:
        fd.encode(t)
    except (KeyError, ValueError):
        return False
    return True


def spawns(rows, starts):
    """One played move's rows -> [{anim, frame, flip, chain [[proj no, flips after the spawn]], off, pos, tables}].
    D86: pos = [x, y, turned] where the shell first exists, in the thrower's box coordinates (x < 0 in front, y up:
    the thrower's dir mirrors x as hit_range_ck does) and turned = 1 when the shell's dir differs from the thrower's;
    tables = {proj no: [atk_tbl, hurt_sets, hurt_tbl[0], +0x144]} on the shell's first flip in that animation."""
    out, live, prev = [], {}, None
    anim = since = None
    for i, r in enumerate(rows):
        a = '%d/%d' % (r['p1']['kind'], r['p1']['no'])
        if a != anim:
            anim, since = a, r['flip']
        now = {s[0]: s for s in r.get('sh', [])}
        if prev is None:
            prev = set(now)                     # shells already out on the move's first input flip are not its own
        for obj, sh in now.items():
            off = sh[1]
            if obj not in prev:
                live[obj] = {'anim': a, 'frame': r['flip'] - since + 1, 'flip': r['flip'], 'chain': [], 'off': off,
                             'pos': None, 'tables': {}}
                if len(sh) >= 7:
                    dx = sh[3] - r['p1']['x']
                    live[obj]['pos'] = [-dx if sh[6] else dx, sh[4] - r['p1']['y'], int(bool(sh[5]) != bool(sh[6]))]
                out.append(live[obj])
            s = live.get(obj)
            p = starts.get(off)
            if s is not None and p is not None and (not s['chain'] or s['chain'][-1][0] != p):
                s['chain'].append([p, r['flip'] - s['flip']])
                if len(sh) >= 11:
                    s['tables'].setdefault(p, sh[7:11])
        prev = set(now)
    return out


def table(found):
    """{(anim, frame, chain)} spawns of one character -> {"kind/no": [[frame, chain, pos], ...]} (sorted, distinct;
    pos as spawns, D86)."""
    by = {}
    for s in found:   # the first play's chain per (animation, frame, first proj): later plays (other super levels,
        if s['chain']:  # retries) differ only in when the shell hits
            got = by.setdefault(s['anim'], [])
            if not any(e[0] == s['frame'] and e[1][0][0] == s['chain'][0][0] for e in got):
                got.append([s['frame'], s['chain']] + ([s['pos']] if s.get('pos') else []))
    return {k: sorted(v, key=lambda e: (e[0], e[1])) for k, v in sorted(by.items(), key=lambda kv: tuple(
        int(x) for x in kv[0].split('/')))}


def proj_tables(found):
    """D86: {proj no: [[atk_tbl, hurt_sets, hurt_tbl[0], +0x144], ...]} distinct, in the order first seen: the shell
    tables (offsets in the hit file) each projectile animation ran with."""
    by = {}
    for s in found:
        for p, t in s.get('tables', {}).items():
            got = by.setdefault(str(p), [])
            if list(t) not in got:
                got.append(list(t))
    return dict(sorted(by.items(), key=lambda kv: int(kv[0])))


def throwers(work, ch, starts):
    """D86 --throwers: the plays (plays(ch) order, as measure_char ran them) whose rows in an earlier run's work
    directory threw a shell; None when that run left no rows for the character."""
    todo, keep = plays(ch), []
    for attempt in range(RETRIES + 1):
        by = read_boot(pathlib.Path(work) / str(ch['id']) / str(attempt))
        if not by:
            return keep if attempt else None
        again = []
        for i, t in enumerate(todo):
            rows = by.get(i)
            if not rows or all(r['p1']['kind'] != 2 for r in rows):
                again.append(t)
            elif any(s['chain'] for s in spawns(rows, starts)):
                keep.append(t)
        todo = again
    return keep


def read_boot(out):
    by = {}
    if (out / 'fd.jsonl').exists():
        for line in open(out / 'fd.jsonl'):
            try:
                r = json.loads(line)
            except ValueError:
                break
            by.setdefault(r.get('m', 0), []).append(r)
    return by


def measure_char(binary, work, ch, log, only_from=None):
    """-> (table, proj tables, unmatched spawns, moves never set). only_from: an earlier run's work directory; play only
    the inputs that threw a shell there (D86)."""
    import fd_export
    starts = fd_export.proj_starts(ch['id'])
    todo, found, missed = plays(ch), [], []
    if only_from:
        t = throwers(only_from, ch, starts)
        todo = todo if t is None else t
    for attempt in range(RETRIES + 1):
        if not todo:
            break
        out = pathlib.Path(work) / str(ch['id']) / str(attempt)
        moves = [(t, GAP) for t, _ in todo]
        try:
            by, _ = fd.run_moves(binary, out, moves, frames=FRAMES, p1=str(ch['id']), shells=True)
        except SystemExit as e:                 # the slice stopped: keep what it recorded
            by = read_boot(out)
            log.write('%s: %s\n' % (out, str(e)[:200]))
        again = []
        for i, t in enumerate(todo):
            rows = by.get(i)
            if not rows or all(r['p1']['kind'] != 2 for r in rows):
                again.append(t)
                continue
            found += spawns(rows, starts)
        todo = again
    missed = sorted(set(k for _, k in todo), key=lambda k: int(k.split('/')[1]))
    return (table(found), proj_tables(found),
            [dict({k: v for k, v in s.items() if k not in ('pos', 'tables')}, char=ch['id']) for s in found if not s['chain']],
            missed)


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--bin', help='native slice (make -C port bootslice-native)')
    ap.add_argument('--chars', help='comma-separated character ids (default all)')
    ap.add_argument('--jobs', type=int, default=3)
    ap.add_argument('--work', default=str(ROOT / 'try/fd_shells'))
    ap.add_argument('--out', default=str(ROOT / 'tools/framedata_shells.json'))
    ap.add_argument('--throwers', metavar='WORK', help='D86: play only the inputs that threw a shell in the run whose '
                    'work directory this is (much faster than every special; "not_started" then keeps that run\'s list)')
    a = ap.parse_args(argv)
    import fd_export
    import fd_timing
    fd_timing.CODE_DRIVEN.update(fd_timing._code_driven())
    fd_export.SHELLS.clear()
    doc = fd_export.export_doc(every=True)
    chars = [c for c in doc['characters'] if not a.chars or c['id'] in {int(x) for x in a.chars.split(',')}]
    prev = json.load(open(a.out)) if pathlib.Path(a.out).exists() else {'characters': {}, 'unmatched': [], 'not_started': {}}
    prev.setdefault('tables', {})
    pathlib.Path(a.work).mkdir(parents=True, exist_ok=True)
    with open(pathlib.Path(a.work) / 'shells.log', 'a') as log, \
            concurrent.futures.ThreadPoolExecutor(a.jobs) as ex:
        futs = {ex.submit(measure_char, a.bin, a.work, c, log, a.throwers): c for c in chars}
        for f in concurrent.futures.as_completed(futs):
            c = futs[f]
            try:
                tbl, tabs, unmatched, missed = f.result()
            except Exception as e:              # one character's failure keeps the others (rerun it with --chars)
                log.write('%d: %r\n' % (c['id'], e))
                print('%2d %-12s failed: %r' % (c['id'], c['name'], e), flush=True)
                continue
            prev['characters'][str(c['id'])] = tbl
            prev['tables'][str(c['id'])] = tabs
            prev['unmatched'] = [u for u in prev['unmatched'] if u['char'] != c['id']] + unmatched
            if not a.throwers:
                prev.setdefault('not_started', {})[str(c['id'])] = missed
            print('%2d %-12s %d throwing animations, %d unmatched shells, %d inputs not started' % (
                c['id'], c['name'], len(tbl), len(unmatched), len(missed)), flush=True)
            prev['characters'] = dict(sorted(prev['characters'].items(), key=lambda kv: int(kv[0])))
            prev['not_started'] = dict(sorted(prev['not_started'].items(), key=lambda kv: int(kv[0])))
            prev['tables'] = dict(sorted(prev['tables'].items(), key=lambda kv: int(kv[0])))
            prev['source'] = 'tools/framedata_shells.py (D85, D86): native harness, fd_harness.c "sh"'
            write(a.out, prev)                  # after every character: a stopped run keeps what it measured


def write(path, doc):
    """One line per character (a reviewable diff), JSON all the same."""
    lines = ['{"source": %s,' % json.dumps(doc['source']), '"characters": {']
    cs = list(doc['characters'].items())
    lines += ['%s: %s%s' % (json.dumps(c), json.dumps(t, separators=(',', ':')), ',' if i < len(cs) - 1 else '')
              for i, (c, t) in enumerate(cs)]
    ts = list(doc.get('tables', {}).items())
    lines += ['},', '"tables": {']
    lines += ['%s: %s%s' % (json.dumps(c), json.dumps(t, separators=(',', ':')), ',' if i < len(ts) - 1 else '')
              for i, (c, t) in enumerate(ts)]
    lines += ['},', '"unmatched": %s,' % json.dumps(doc['unmatched'], separators=(',', ':')),
              '"not_started": %s}' % json.dumps(doc['not_started'], separators=(',', ':'))]
    with open(path, 'w') as f:
        f.write('\n'.join(lines) + '\n')


if __name__ == '__main__':
    main()
