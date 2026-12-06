#!/usr/bin/env python3
"""D64: measure every exported move on the native frame-data harness (port/tools/fd_harness.py, D63).

  make -C port fdmeasure                      # builds the native slice, then runs this over all 48 characters
  python3 tools/framedata_measure.py --bin BIN [--export try/framedata_export.json] [--out try/framedata_measured.json]
      [--chars 0,18] [--jobs 3] [--work try/fd_measure]
  python3 tools/framedata_measure.py --rescore --export EXPORT.json   # no boots: re-derive from the logs in --work

For each character (P1, selected with fd_harness.select_pad; P2 is the Kyo training dummy) every move with a decoded
input is played on hit and on block (training guard mode 2, always guard), many moves per boot. Per move the result holds startup,
active, recovery and total (on hit and block net of the attacker frames hitstop froze, as fd_harness check does) and
the hit / block advantage, next to the export's numbers. Moves the harness cannot start are listed with the reason:
no decoded input (follow-ups, CPU-only and shared animations), projectiles, aliases, Start (pause menu), and on each
side the move that never started, never connected or was not guarded after the retries. Jump normals are measured on
whiff only (jump-in advantage depends on when the button is pressed in the arc). Writes a gitignored JSON under try/;
per-boot logs stay in --work. Read docs/chardata.md (D64) for the definitions.
"""
import argparse
import concurrent.futures
import json
import os
import pathlib
import re
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'port/tools'))
import fd_harness as fd  # noqa: E402

STRENGTH = {'L': 0, 'M': 1, 'H': 2}
PUNCH, KICK = ('LP', 'MP', 'HP'), ('LK', 'MK', 'HK')
CHARGE = 60            # frames a [d] charge direction is held
JUMP_DELAY = 10        # frames from the jump input to the button (airborne after the pre-jump)
RETRIES = 2            # extra boots for moves skipped, not connected or not guarded
GAPS = {'far': [90, 70, 60], 'near': [90], 'close': [40, 80, 120]}   # gap per try after 'no contact'
DUMMY = 'KYO'          # P2 in the P68 prefix (docs/chardata.md D68)


def strength(m):
    lab = (m.get('label') or '').split()
    return STRENGTH.get(lab[-1], 0) if lab else 0


def buttons(spec, st):
    """'P' / 'K' / 'PP' / 'KK' / 'PK' / 'LP' ... -> fd_harness button names; P/K take the move's strength."""
    if spec in BUTTON_NAMES:
        return [spec]
    out = []
    for i, ch in enumerate(spec):
        row = PUNCH if ch == 'P' else KICK if ch == 'K' else None
        if row is None:
            return None
        out.append(row[(st + i) % 3] if spec.count(ch) > 1 else row[st])
    return out


BUTTON_NAMES = set(PUNCH + KICK)


def tokens(inp, st):
    """Export input notation -> fd_harness.encode() input, or None when it is not a single motion + buttons."""
    inp = inp.split(' / ')[0].strip()
    m = re.fullmatch(r'(n?j)\.([LMH][PK])', inp)
    if m:
        return ('8' if m.group(1) == 'nj' else '9') + ',5*%d,5+%s' % (JUMP_DELAY, m.group(2))
    m = re.fullmatch(r'(?:\[(\d)\])?(\d*)((?:[LMH][PK])|P{1,2}|K{1,2}|PK)', inp)
    if not m:
        return None
    charge, motion, btn = m.groups()
    b = buttons(btn, st)
    if b is None:
        return None
    steps = ([charge + '*%d' % CHARGE] if charge else []) + [d + '*2' for d in motion[:-1]]
    last = motion[-1] if motion else '5'
    return ','.join(steps + ['+'.join([last] + b)])


def plan(m):
    """(input, dist, jump) for a move the harness can start, or a reason string."""
    if m.get('alias_of') is not None:
        return 'alias of %s (same frame data)' % m['alias_of']
    if m['kind'] == 'proj':
        return 'projectile (not a P1 animation)'
    if not m.get('input'):
        return 'no decoded input (follow-up, CPU-only or shared animation)'
    if m['input'] == 'Start':
        return 'Start opens the training pause menu'
    tok = tokens(m['input'], strength(m))
    if tok is None:
        return 'input %r not a single motion + buttons' % m['input']
    jump = m['input'].split(' / ')[0].startswith(('j.', 'nj.'))
    lab = m.get('label') or ''
    # 4/6 + HP/HK at close range is a throw: those command normals start from the far gap
    gaps = None if jump else 'far' if lab.startswith('far ') else \
        'near' if re.fullmatch(r'[46]H[PK]', m['input'].split(' / ')[0]) else 'close'
    return tok, gaps, jump


def span_freeze(rows, s):
    """Frozen attacker frames (fd_harness.frozen's rule) inside the active span, first to last frame with a box. The
    hitstop after a move's last box (the box clears when its record steps) is not part of the active span (D73)."""
    f0, end = s['f0_flip'], (s['f0_flip'] + s['total'] - 1) if s.get('total') else None
    move = [r for r in rows if r['flip'] >= f0 and (end is None or r['flip'] < end)]
    atk = [r['flip'] for r in move if r['p1']['atk']]
    return sum(1 for a, b in zip(move, move[1:]) if atk and atk[0] < b['flip'] <= atk[-1] and a['p1']['hs'] > 0
               and (a['p1']['off'], a['p1']['tm']) == (b['p1']['off'], b['p1']['tm']))


def measured(s, kind, no, rows=None):
    """fd_harness.summary -> the D64 numbers (total net of hitstop freeze, active net of the freeze inside its span),
    or None if the move never started. Without rows, active is net of the whole freeze (D64's first definition)."""
    if 'error' in s or s.get('startup') is None:
        return None
    fz = s.get('freeze') or 0
    afz = span_freeze(rows, s) if rows and s.get('active') is not None else fz
    act = s['active'] - afz if s.get('active') is not None else None
    tot = s['total'] - fz if s.get('total') is not None else None
    rec = tot - s['startup'] - act + 1 if tot is not None and act is not None else None
    c = s.get('contact')
    out = {'startup': s['startup'], 'active': act, 'recovery': rec, 'total': tot, 'freeze': fz,
           'contact': bool(c), 'guarded': c['guarded'] if c else None, 'advantage': c['advantage'] if c else None,
           'f0_flip': s['f0_flip']}
    if rows:
        out['chain'] = chain(rows, s, kind, no)
        out['steps'] = steps(rows, s)
        out['gap'] = s.get('gap')
    return out


def steps(rows, s):
    """D78: the P1 routine (routine_2, step) pairs the move runs through before its first neutral frame, in order."""
    f0 = s['f0_flip']
    end = f0 + s['total'] - 1 if s.get('total') else None
    out = []
    for r in rows:
        k = list(r['p1'].get('r') or [])[2:4]
        if len(k) == 2 and r['flip'] >= f0 and (end is None or r['flip'] < end) and k not in out:
            out.append(k)
    return out


def chain(rows, s, kind, no):
    """D75: the other P1 animations [kind, no] the move runs through before its first neutral frame, in order of first
    appearance (empty: the move stays in its own animation). Up to the 200-flip record's end when there is no total."""
    f0 = s['f0_flip']
    end = f0 + s['total'] - 1 if s.get('total') else None
    out = []
    for r in rows:
        k = [r['p1'].get('kind'), r['p1'].get('no')]
        if None not in k and r['flip'] >= f0 and (end is None or r['flip'] < end) and k != [kind, no] and k not in out:
            out.append(k)
    return out


def boot_problem(text, cid):
    """Reason the boot never reached a fight with character cid as P1, or None."""
    m = re.search(r'move 0 start, gap -?\d+, chars (-?\d+)', text)
    if m and int(m.group(1)) != cid:
        return 'character select picks %s, not %d (fd_harness.select_pad)' % (m.group(1), cid)
    if not m:
        bad = re.search(r'\[boot\] frame (\d+): (write below 0x1000 at 0x[0-9A-Fa-f]+|signal \d+)', text)
        return 'native slice stops before the fight (%s at frame %s)' % (bad.group(2), bad.group(1)) if bad else \
            'the harness never started (no move 0 start line)'
    return None


def run_side(binary, work, cid, moves, guard, log):
    """Play moves [(key, kind, no, input, dist)] for one character on one side; retries; {key: result or reason}."""
    res, todo, tries, gi = {}, list(moves), {}, {}
    gap = lambda t: None if t[4] is None else GAPS[t[4]][min(gi.get(t[0], 0), len(GAPS[t[4]]) - 1)]  # noqa: E731
    for attempt in range(RETRIES + 1):
        if not todo:
            break
        out = pathlib.Path(work) / ('%02d_%s_%d' % (cid, 'block' if guard else 'hit', attempt))
        try:
            by, text = fd.run_moves(binary, out, [(t[3], gap(t)) for t in todo], guard=guard, frames=200, p1=str(cid))
        except SystemExit as e:                     # the slice stopped (crash or frame limit): keep what it recorded
            text = (out / 'run.log').read_text(errors='replace') if (out / 'run.log').exists() else str(e)
            by = {}
            if (out / 'fd.jsonl').exists():
                for line in open(out / 'fd.jsonl'):
                    try:
                        r = json.loads(line)
                    except ValueError:
                        break
                    by.setdefault(r.get('m', 0), []).append(r)
            log.write('%s: %s\n' % (out, str(e)[:200]))
        blocked = boot_problem(text, cid)
        if blocked:                                 # nothing to retry: the boot cannot reach this character's fight
            for t in todo:
                res[t[0]] = {'reason': blocked}
            return res
        again = []
        for i, t in enumerate(todo):
            key, kind, no = t[:3]
            rows = by.get(i)
            r = measured(fd.summary(rows, kind, no), kind, no, rows) if rows else None
            want = None if t[4] is None else 'guarded' if guard else 'hit'
            got = r and (r['contact'] and (r['guarded'] == bool(guard)))
            if r and (want is None or got):
                res[key] = r
                continue
            why = ('not started (no rows: harness skipped it or the run stopped)' if not rows else
                   'move never set' if r is None else
                   'no contact at gap %s' % gap(t) if not r['contact'] else
                   'not guarded' if guard else 'guarded on the hit side')
            tries[key] = why
            if r:
                res[key] = dict(r, reason=why)      # keep the numbers, flagged
            if r and not r['contact']:
                if gi.get(key, 0) + 1 >= len(GAPS[t[4]]):
                    continue                        # no closer gap left
                gi[key] = gi.get(key, 0) + 1
            nset = r is None and rows
            if nset:                                # a motion read can miss right after the walk: one more try
                gi[key + '/set'] = gi.get(key + '/set', 0) + 1
            if not rows or (r and not r['contact']) or (nset and gi[key + '/set'] < 2):
                again.append(t)
        todo = again
    for key, why in tries.items():
        if key not in res or 'reason' in res[key]:
            res.setdefault(key, {'reason': why})
    return res


def kyo_values(x):
    """Every knockdown advantage the export gives against the dummy (by_defender[DUMMY]) anywhere in x."""
    if isinstance(x, dict):
        v = [x['by_defender'][DUMMY]] if isinstance(x.get('by_defender'), dict) and DUMMY in x['by_defender'] else []
        return v + [y for k, w in x.items() if k != 'by_defender' for y in kyo_values(w)]
    if isinstance(x, list):
        return [y for w in x for y in kyo_values(w)]
    return []


def adv_candidates(m, side):
    """Every advantage the export gives for a side: first box, last hit, a later box, the knockdown value against the
    dummy; a side the export took from the harness (D75/D78) its own value, the other side the disc one."""
    h = m.get('harness')
    cand = {m.get('adv_' + side), m.get('adv_%s_last' % side)}
    if h and side not in h['sides']:
        cand.discard(m.get('adv_' + side))
        cand.add(m['disc'].get('adv_' + side))
    cand |= {b.get('adv_' + side) for b in m.get('boxes') or []}
    if side == 'hit':
        cand |= set(kyo_values(m.get('knockdown')))
    cand.discard(None)
    return cand


def check(m, r, side, jump):
    """Measured vs export: timing equal (startup, active, total; jump normals startup/active), advantage equal to any
    value the export gives for that side (first box, last hit, a later box, the knockdown value against the dummy)."""
    if not r or 'startup' not in r:
        return None
    keys = ('startup', 'active') if jump else ('startup', 'active', 'total')
    h = m.get('harness')
    if h:  # D75: a side taken from the harness is checked against that side, the other against the disc numbers
        t = h[side] if side in h['sides'] else m['disc']
        out = {'timing': all(r.get(k) == t.get(k) for k in keys), 'harness': side in h['sides']}
    else:
        out = {'timing': all(r.get(k) == m.get(k) for k in keys)}
    if r.get('advantage') is not None:
        cand = adv_candidates(m, side)
        out['advantage'] = r['advantage'] in cand if cand else None
        out['export_advantage'] = sorted(cand)
    return out


def redo_keys(prev, side):
    """Moves a previous run listed on this side (never set, not started, no contact, not guarded) to play again with
    --redo; jump normals (whiff only) and characters the slice cannot reach stay as they are."""
    return {'%s/%s' % (m['kind'], m['no']) for m in prev['moves'] if isinstance(m.get(side), dict) and 'reason' in m[side]
            and not m[side]['reason'].startswith(('jump normal', 'native slice'))}


def measure_char(binary, work, ch, log, prev=None):
    """prev: this character's earlier result; then only redo_keys() are played and the rest is kept."""
    moves, listed = [], {}
    for m in ch['moves']:
        key = '%s/%s' % (m['kind'], m['no'])
        p = plan(m)
        if isinstance(p, str):
            listed[key] = p
        else:
            moves.append((key, m['kind'], m['no'], p[0], p[1], p[2]))
    old = {side: {} for side in ('hit', 'block')}
    if prev:
        work = str(pathlib.Path(work) / 'redo')
        for m in prev['moves']:
            for side in old:
                if isinstance(m.get(side), dict):
                    old[side]['%s/%s' % (m['kind'], m['no'])] = {k: v for k, v in m[side].items() if k != 'check'}
    want = {side: redo_keys(prev, side) if prev else None for side in old}
    pick = lambda side, ts: [t[:5] for t in ts if want[side] is None or t[0] in want[side]]  # noqa: E731
    hit = dict(old['hit'], **run_side(binary, work, ch['id'], pick('hit', moves), False, log))
    block = dict(old['block'], **run_side(binary, work, ch['id'], pick('block', [t for t in moves if not t[5]]), True, log))
    out = []
    for m in ch['moves']:
        key = '%s/%s' % (m['kind'], m['no'])
        e = {k: m.get(k) for k in ('startup', 'active', 'recovery', 'total', 'adv_hit', 'adv_block')}
        row = {'kind': m['kind'], 'no': m['no'], 'label': m.get('label'), 'input': m.get('input'), 'export': e}
        if key in listed:
            row['reason'] = listed[key]
        else:
            jump = any(t[0] == key and t[5] for t in moves)
            row['hit'] = hit.get(key)
            row['block'] = {'reason': 'jump normal: whiff only (jump-in timing)'} if jump else block.get(key)
            for side in ('hit', 'block'):
                c = check(m, row[side], side, jump)
                if c:
                    row[side] = dict(row[side], check=c)
        out.append(row)
    return {'id': ch['id'], 'name': ch['name'], 'moves': out}


def log_groups(work):
    """{(char id, side, f0 flip, (kind, no)): rows} from every fd.jsonl under work (redo runs included)."""
    out = {}
    for p in sorted(pathlib.Path(work).glob('*/fd.jsonl')) + sorted(pathlib.Path(work).glob('redo/*/fd.jsonl')):
        cid, side = p.parent.name.split('_')[:2]
        by = {}
        for line in open(p):
            try:
                r = json.loads(line)
            except ValueError:
                break
            by.setdefault(r.get('m', 0), []).append(r)
        for rows in by.values():
            for i, r in enumerate(rows):
                k = (r['p1']['kind'], r['p1']['no'])
                if i == 0 or (rows[i - 1]['p1']['kind'], rows[i - 1]['p1']['no']) != k:
                    out.setdefault((int(cid), side, r['flip'], k), rows)
    return out


def rescore(prev, chars, work):
    """Re-derive each stored measurement from its boot log (matched by f0 flip and anim) with the current definitions
    and re-check it against chars (an export). Sides whose log is gone keep their numbers; returns (result, missing)."""
    groups, by_id, missing = log_groups(work), {c['id']: c for c in chars}, 0
    for cid, r in prev.items():
        ex = {(m['kind'], m['no']): m for m in by_id[cid]['moves']} if cid in by_id else {}
        for row in r['moves']:
            m = ex.get((row['kind'], row['no']))
            if m is None:
                continue
            row['export'] = {k: m.get(k) for k in ('startup', 'active', 'recovery', 'total', 'adv_hit', 'adv_block')}
            jump = (row.get('input') or '').split(' / ')[0].startswith(('j.', 'nj.'))
            for side in ('hit', 'block'):
                s = row.get(side)
                if not isinstance(s, dict) or 'f0_flip' not in s:
                    continue
                rows = groups.get((cid, side, s['f0_flip'], (row['kind'], row['no'])))
                if rows is None:
                    missing += 1
                else:
                    new = measured(fd.summary(rows, row['kind'], row['no']), row['kind'], row['no'], rows)
                    s = dict(new, reason=s['reason']) if 'reason' in s else new
                c = check(m, s, side, jump)
                row[side] = dict({k: v for k, v in s.items() if k != 'check'}, **({'check': c} if c else {}))
    return prev, missing


def char_line(r):
    """One summary line per character: measured / equal counts per side."""
    parts = []
    for side in ('hit', 'block'):
        got = [m[side] for m in r['moves'] if isinstance(m.get(side), dict) and 'check' in m[side]]
        ok = [g for g in got if 'reason' not in g]
        parts.append('%s %d measured, timing = export %d, adv = export %d/%d' % (
            side, len(ok), sum(g['check']['timing'] for g in ok),
            sum(1 for g in ok if g['check'].get('advantage')), sum(1 for g in ok if g['check'].get('advantage') is not None)))
    listed = sum(1 for m in r['moves'] if 'reason' in m)
    return '%2d %-14s %3d moves, %d listed; %s' % (r['id'], r['name'], len(r['moves']), listed, '; '.join(parts))


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--bin', help='native slice with the harness (make -C port bootslice-native)')
    ap.add_argument('--rescore', action='store_true',
                    help='no boots: re-derive --out from the logs in --work and re-check it against --export')
    ap.add_argument('--export', default='try/framedata_export.json', help='framedata.py export --json (made if missing)')
    ap.add_argument('--out', default='try/framedata_measured.json')
    ap.add_argument('--work', default='try/fd_measure')
    ap.add_argument('--chars', default='', help='comma-separated char ids (default all)')
    ap.add_argument('--redo', action='store_true',
                    help='replay only the moves --out lists as never set / not started / no contact / not guarded')
    ap.add_argument('--jobs', type=int, default=3, help='boots at once (at most 3)')
    a = ap.parse_args(argv)
    os.chdir(ROOT)
    if not os.path.exists(a.export):
        subprocess.check_call([sys.executable, 'tools/framedata.py', 'export', '--json', a.export])
    chars = json.load(open(a.export))['characters']
    if a.chars:
        want = {int(x) for x in a.chars.split(',')}
        chars = [c for c in chars if c['id'] in want]
    prev = {c['id']: c for c in json.load(open(a.out))['characters']} if os.path.exists(a.out) else {}
    if a.rescore:
        prev, missing = rescore(prev, chars, a.work)
        json.dump({'source': 'tools/framedata_measure.py (D64)', 'characters': [prev[k] for k in sorted(prev)]},
                  open(a.out, 'w'), indent=None, separators=(',', ':'))
        for k in sorted(prev):
            print(char_line(prev[k]))
        print('rescored from %s; %d measurements had no log and kept their numbers' % (a.work, missing))
        return 0
    if not a.bin:
        ap.error('--bin is required unless --rescore')
    pathlib.Path(a.work).mkdir(parents=True, exist_ok=True)
    with open(pathlib.Path(a.work) / 'runner.log', 'a') as log, \
            concurrent.futures.ThreadPoolExecutor(min(a.jobs, 3)) as pool:
        if a.redo:
            chars = [c for c in chars if c['id'] in prev]
        futs = {pool.submit(measure_char, a.bin, a.work, c, log, prev.get(c['id']) if a.redo else None): c
                for c in chars}
        for f in concurrent.futures.as_completed(futs):
            r = f.result()
            prev[r['id']] = r
            json.dump({'source': 'tools/framedata_measure.py (D64)', 'characters': [prev[k] for k in sorted(prev)]},
                      open(a.out, 'w'), indent=None, separators=(',', ':'))
            print(char_line(r), flush=True)
    return 0


if __name__ == '__main__':
    sys.exit(main())
