#!/usr/bin/env python3
"""D64: measure every exported move on the native frame-data harness (port/tools/fd_harness.py, D63).

  make -C port fdmeasure                      # builds the native slice, then runs this over all 48 characters
  python3 tools/framedata_measure.py --bin BIN [--export try/framedata_export.json] [--out try/framedata_measured.json]
      [--chars 0,18] [--jobs 3] [--work try/fd_measure]
  python3 tools/framedata_measure.py --rescore --export EXPORT.json   # no boots: re-derive from the logs in --work
  python3 tools/framedata_measure.py --timelines                      # no boots: fd_timing.MEASURED against the logs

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
MAX_BOOTS = 8          # D72: boots per side at most when a move holds the boot (each hang costs one more)
FRAMES = 600           # D72: flips recorded after a move's last input (was 200: long supers and throws had no total)
GAPS = {'far': [90, 70, 60], 'near': [90, 80], 'close': [40, 80, 120]}   # gap per try after 'no contact'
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
    m = re.fullmatch(r'(n?j)\.(\d?)([LMH][PK])', inp)     # j.4LP: the button with back held (D72, Dhalsim)
    if m:
        return ('8' if m.group(1) == 'nj' else '9') + ',5*%d,%s+%s' % (JUMP_DELAY, m.group(2) or '5', m.group(3))
    m = re.fullmatch(r'j\.(\d{2,}(?:[LMH][PK]|P{1,2}|K{1,2}|PK))', inp)   # D81: an air special (jdsmash j.236P)
    if m:
        rest = tokens(m.group(1), st)
        wait = JUMP_DELAY - 2 * (len(re.match(r'\d*', m.group(1)).group(0)) - 1)   # the button JUMP_DELAY after the jump
        return rest and '9,' + ('5*%d,' % wait if wait > 0 else '') + rest
    m = re.fullmatch(r'(?:\[(\d)\])?(\d*)((?:[LMH][PK])|P{1,2}|K{1,2}|PK)', inp)
    if not m:
        return None
    charge, motion, btn = m.groups()
    b = buttons(btn, st)
    if b is None:
        return None
    steps = [charge + '*%d' % CHARGE] if charge else []
    for i, d in enumerate(motion[:-1]):
        steps += ['5*2'] if i and d == motion[i - 1] else []   # D81: 22KK needs a release between the downs
        steps.append(d + '*2')
    last = motion[-1] if motion else '5'
    if len(motion) > 1 and last == motion[-2]:
        steps.append('5*2')
    return ','.join(steps + ['+'.join([last] + b)])


# D80: moves set by a press after their parent's input starts: (char id, kind, no) -> (parent input, its strength,
# follow-up tokens appended to the parent's, gap). Probed on the harness (try/scratch/d80 probe.py).
_RAVE_CYCLE = ''.join(',5*2,5+' + b for _ in range(14) for b in ('LP', 'LK', 'MP', 'MK', 'HP', 'HK'))
_GC = [(5, 46), (10, 57), (10, 58), (11, 0), (14, 49), (19, 94), (26, 79), (27, 59), (29, 79), (29, 80), (35, 41),
       (39, 37), (47, 44)]
# (input ('' = none), strength, follow-up tokens, gap[, tokens before the input])
FOLLOWUP = {
    # Vega Red Impact ([4]646P): the [4] charge walks P1 back (x 310 -> 122) and the grab whiffs from ~230; charged
    # in down-back it grabs at every gap and plays 2/39 (pl08_sp93, hit_flag > 0)
    **{(8, 2, n): ('[1]646P', 2, '', 'close') for n in (38, 39)},
    # Bison devil reverse: [2]8P then any punch from 12 frames on (pl0a_sp072, lever_chg & 0x700 above ground_y +
    # 0x40); 2/24-26 follow the stomp's own strength
    **{(10, 2, 24 + s): ('[2]8P', s, ',5*12,5+LP', 'close') for s in range(3)},
    # Akuma hyakki: a punch while falling (pl0d_sp0e3: vel_y < 0, lever2_trg & 0x700 -> pl0d_sp0e_p_check sets
    # 2/0x3F + the flip's strength); the probe hit it 26-38 frames after the flip's input
    **{(13, 2, 63 + s): ('623K', s, ',5*32,5+LP', 'close') for s in range(3)},
    # Maki Tesshinhou (236236K): a kick 60-80 frames on plays 2/45 then 2/48 (pl24_sp74 / pl24_sp75, lever_trg & 0x70)
    **{(36, 2, n): ('236236K', 2, ',5*70,5+LK', 'close') for n in (45, 48)},
    # Rolento delta (214P): a punch 8-14 frames on plays the air attack 2/28 LP, 29 MP, 30 HP (pl2f_sp7_atck_set)
    **{(47, 2, 28 + s): ('214P', 0, ',5*11,5+' + b, 'close') for s, b in enumerate(('LP', 'MP', 'HP'))},
    # Nakoruru Mamahaha ride (214K): a button 24-32 frames on plays 2/28 LP, 29 MP, 30 HP, 31 LK, 32 MK (pl1e_sp63)
    # com_tukamaru also needs +0x3C9 set, still clear at fight start (the boot's first move): wait 120 flips first
    **{(30, 2, n): ('214K', 0, ',5*28,5+' + b, 'close', '5*120,') for n, b in ((28, 'LP'), (29, 'MP'), (31, 'LK'),
                                                                             (32, 'MK'))},
    # Deadly Rave (Geese pl16_sp75 / com_dead_sw, Rock pl29_sp85): after the dash hits (2/31, 2/68) each part needs
    # a fresh press equal to the next dead_sw_t / rave_sw_tbl entry (LP LP LK LK MP MK HP HK) while frm_02 is set;
    # cycling all six buttons every 3 frames plays all eight parts (2/32-39, 2/69-76)
    **{(c, 2, n): ('632146LK', 0, _RAVE_CYCLE, 'close') for c, r in ((22, range(32, 40)), (41, range(69, 77)))
       for n in r},
    # D66: Guile's hop knee (pl03_nml_k00: LK with lever_act & 0xC) has no decoded input; Akuma's and Rugal's first 623
    # of a boot misses the motion (LP / LK comes out instead) unless P1 waits after the walk
    (3, 3, 33): ('', 0, '6+LK', 'close'),
    (13, 2, 0): ('623P', 0, '', 'close', '5*60,'),
    (25, 2, 14): ('623K', 0, '', 'close', '5*60,'),
    # D82, P2 attacks ('|' = P2's pad, fd_harness.c). Guard cancels: cmd_gc_check needs forward + a fresh MP+MK (BTN_MM)
    # in blockstun. P1 holds back until it guards P2's LP, then cancels 13 flips on: P2 is neutral again, so the cancel
    # is no counter hit and P2 can guard it
    **{(c, 2, n): ('', 0, '4*w,4*13,6+MP+MK|5*4,5+LP', 'close') for c, n in _GC},
    # Counters (src/dm.c, DEF_ATTR_CNTR_*): Geese's low atemi and Shin Akuma's 22KK (2/53, attribute 18: the caught
    # attack's step++ starts the drop 2/54, 2/55) catch a low LK; Todoh's singan catches an LP after its super freeze
    (22, 2, 8): ('63214P', 2, '|5*14,2+LK', 'close'),
    (45, 2, 55): ('22KK', 0, '|5*6,2+LK', 'close'),
    **{(40, 2, 28 + s): ('2363214P', s, '|5*80,5+LP', 'close') for s in range(3)},
}


def plan(m, cid=None):
    """(input, dist, jump) for a move the harness can start, or a reason string. cid: the character (FOLLOWUP)."""
    f = FOLLOWUP.get((cid, m['kind'], m['no']))
    if f:
        return (f[4] if len(f) > 4 else '') + (tokens(f[0], f[1]) if f[0] else '') + f[2], f[3], False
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
    jump = bool(re.fullmatch(r'n?j\.\d?[LMH][PK]', m['input'].split(' / ')[0]))   # jump normals (D81: not j. specials)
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


def real_rows(rows):
    """D65: rows without the flips the game skipped in slow motion. slow_time_set (src/dm.c, ATKBOX flag) runs one
    game frame every 3 flips for 20 frames, for both players (Haohmaru close HP and 2/30 on hit): each frame then
    shows as 3 equal rows. Runs of at least 5 such triples lose the copies and later flips close up."""
    same = [i > 0 and (r['p1'], r['p2']) == (rows[i - 1]['p1'], rows[i - 1]['p2']) for i, r in enumerate(rows)]
    drop, i = set(), 1
    while i + 1 < len(rows):
        j = i
        while j + 1 < len(rows) and same[j] and same[j + 1] and not same[j - 1]:
            j += 3
        if j - i >= 15:
            drop |= {x for x in range(i, j) if same[x]}
        i = max(j, i + 1)
    if not drop:
        return rows
    out = []
    for i, r in enumerate(rows):
        if i not in drop:
            out.append(dict(r, flip=r['flip'] - (i - len(out))))
    return out


def last_advantage(rows, s):
    """D65: the advantage after the last hit where P2 is back to neutral between two hits (Guile 2HK guarded), None
    otherwise. fd_harness.summary takes P2's first neutral flip after the first hit."""
    f0, total = s['f0_flip'], s.get('total')
    if not total:
        return None
    hits = [b['flip'] for a, b in zip(rows, rows[1:]) if f0 <= b['flip'] < f0 + total - 1
            and b['p2']['r'][1] == 1 and fd.neutral(a['p2'])]
    if len(hits) < 2:
        return None
    end = next((r['flip'] for r in rows if r['flip'] > hits[-1] and fd.neutral(r['p2'])), None)
    return end - f0 + 1 - (total + 1) if end else None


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
        late = last_advantage(rows, s)
        if late is not None:
            out['advantage'] = late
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


def timeline(rows, s):
    """D66: the attack box index per attacker frame, first frame to the last before neutral, as fd_timing.MEASURED
    writes it ('4:0 4:34 ...' = frames:index). Frames frozen by hitstop (fd_harness.frozen's rule) are left out."""
    f0 = s['f0_flip']
    move = [r['p1'] for r in rows if f0 <= r['flip'] < f0 + s['total'] - 1]
    runs = []
    for a, b in zip([None] + move, move):
        if a and a['hs'] > 0 and (a['off'], a['tm']) == (b['off'], b['tm']):
            continue
        if runs and runs[-1][1] == b['atk']:
            runs[-1][0] += 1
        else:
            runs.append([1, b['atk']])
    return ' '.join('%d:%d' % tuple(r) for r in runs)


def check_timelines(prev, work, table):
    """Lines for every entry of table (fd_timing.MEASURED) whose hit or block log gives another timeline or none."""
    groups, out = log_groups(work), []
    for (cid, kind, no), want in sorted(table.items()):
        row = next((m for m in prev.get(cid, {'moves': []})['moves'] if (m['kind'], m['no']) == (kind, no)), {})
        for side in ('hit', 'block'):
            x = row.get(side)
            rows = groups.get((cid, side, x.get('f0_flip'), (kind, no))) if isinstance(x, dict) else None
            rows = rows and real_rows(rows)
            s = fd.summary(rows, kind, no) if rows else {}
            got = timeline(rows, s) if s.get('total') else 'no log'
            if got != want:
                out.append('%d %s/%s %s: table %s, log %s' % (cid, kind, no, side, want, got))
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


def hung(text, by, n):
    """D72: indices of moves that never let both players return to neutral, so the harness skipped the move after
    them ('[fd] skip move i+1 ... state 0'); the last move cannot show it."""
    skipped = {int(x) for x in re.findall(r'\[fd\] skip move (\d+) at flip \d+: state 0', text)}
    return {i for i in range(n - 1) if by.get(i) and i + 1 in skipped}


def motion(tok):
    """A move's tokens without the buttons of its last step: every strength of one motion ('2*2,1*2,4+LK' ->
    '2*2,1*2,4'), so all of a move that holds the boot go to the end together."""
    return tok.rsplit('+', 1)[0] if '+' in tok.rsplit(',', 1)[-1] else tok


def boot_dir(work, cid, side, attempt, keep):
    """Log dir for one boot. keep (redo runs): never reuse a dir, so earlier redo logs stay for --rescore (D72: 19 Ken
    sides lost theirs when a later redo wrote over the same name)."""
    n = attempt
    while keep and (pathlib.Path(work) / ('%02d_%s_%d' % (cid, side, n))).exists():
        n += 1
    return pathlib.Path(work) / ('%02d_%s_%d' % (cid, side, n))


def run_side(binary, work, cid, moves, guard, log, keep=False):
    """Play moves [(key, kind, no, input, dist)] for one character on one side; retries; {key: result or reason}.
    A move that holds the boot (hung()) goes to the end of the next boot with every move of the same motion, and buys
    one more boot (MAX_BOOTS at most)."""
    res, todo, tries, gi, hold = {}, list(moves), {}, {}, set()
    gap = lambda t: None if t[4] is None else GAPS[t[4]][min(gi.get(t[0], 0), len(GAPS[t[4]]) - 1)]  # noqa: E731
    boots, attempt = RETRIES + 1, 0
    while todo and attempt < min(boots, MAX_BOOTS):
        todo = [t for t in todo if motion(t[3]) not in hold] + [t for t in todo if motion(t[3]) in hold]
        out = boot_dir(work, cid, 'block' if guard else 'hit', attempt, keep)
        attempt += 1
        try:
            by, text = fd.run_moves(binary, out, [(t[3], gap(t)) for t in todo], guard=guard, frames=FRAMES, p1=str(cid))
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
        h = hung(text, by, len(todo))
        if h:
            boots += 1
            hold |= {motion(todo[i][3]) for i in h}
        again = []
        for i, t in enumerate(todo):
            key, kind, no = t[:3]
            rows = by.get(i)
            rows = real_rows(rows) if rows else rows
            r = measured(fd.summary(rows, kind, no), kind, no, rows) if rows else None
            want = None if t[4] is None else 'guarded' if guard else 'hit'
            got = r and (r['contact'] and (r['guarded'] == bool(guard)))
            if r and i in h:
                r['hangs'] = True                   # D72: never neutral again within the boot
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
    """Moves a previous run listed on this side (never set, not started, no contact, not guarded) or measured without
    a total (past the record) to play again with --redo; jump normals (whiff only, no total by definition) and
    characters the slice cannot reach stay as they are."""
    out = set()
    for m in prev['moves']:
        s = m.get(side)
        if not isinstance(s, dict):
            continue
        if 'reason' in s and not s['reason'].startswith(('jump normal', 'native slice', 'played inside', 'character select')):
            out.add('%s/%s' % (m['kind'], m['no']))
        elif 'reason' not in s and 'total' in s and s['total'] is None \
                and not (m.get('input') or '').startswith(('j.', 'nj.')):
            out.add('%s/%s' % (m['kind'], m['no']))     # D72: ran past the record (no total): replay with FRAMES
    return out


def measure_char(binary, work, ch, log, prev=None):
    """prev: this character's earlier result; then only redo_keys() are played and the rest is kept."""
    moves, listed = [], {}
    for m in ch['moves']:
        key = '%s/%s' % (m['kind'], m['no'])
        p = plan(m, ch['id'])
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
    known = {'%s/%s' % (m['kind'], m['no']) for m in prev['moves']} if prev else set()
    new = {t[0] for t in moves} - known              # D72: moves the export gained since (Cammy/Dan jump normals)
    want = {side: redo_keys(prev, side) | new if prev else None for side in old}
    pick = lambda side, ts: [t[:5] for t in ts if want[side] is None or t[0] in want[side]]  # noqa: E731
    hit = dict(old['hit'], **run_side(binary, work, ch['id'], pick('hit', moves), False, log, bool(prev)))
    block = dict(old['block'], **run_side(binary, work, ch['id'], pick('block', [t for t in moves if not t[5]]), True,
                                          log, bool(prev)))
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
    """{(char id, side, f0 flip, (kind, no)): rows} from every fd.jsonl under work (redo runs included); where two
    boots started the same animation on the same flip, the newer log (the one the runner kept) wins."""
    out = {}
    logs = list(pathlib.Path(work).glob('*/fd.jsonl')) + list(pathlib.Path(work).glob('redo/*/fd.jsonl'))
    for p in sorted(logs, key=lambda p: p.stat().st_mtime, reverse=True):   # D72: the newest boot wins a tie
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
            jump = row['kind'] == 3 and (row.get('input') or '').split(' / ')[0].startswith(('j.', 'nj.'))   # D65: not specials
            for side in ('hit', 'block'):
                s = row.get(side)
                if not isinstance(s, dict) or 'f0_flip' not in s:
                    continue
                rows = groups.get((cid, side, s['f0_flip'], (row['kind'], row['no'])))
                if rows is None:
                    missing += 1
                else:
                    rows = real_rows(rows)
                    new = measured(fd.summary(rows, row['kind'], row['no']), row['kind'], row['no'], rows)
                    s = dict(new, reason=s['reason']) if 'reason' in s else new
                c = check(m, s, side, jump)
                row[side] = dict({k: v for k, v in s.items() if k != 'check'}, **({'check': c} if c else {}))
    return prev, missing


# D72: why each move with no measured sibling of its input is never set in the harness (all single-motion presses
# from neutral against a standing dummy). Evidence is the handler in src/plNN*.c.
NEVER_SET = {
    # D80: ranbu is an air super (j.214214K); measured on hit
    (44, 2, 35): 'ranbu catch (pl2c_sp93, hit_flag == 1 -> ok_catch): hit only; on block (hit_flag < 0) it '
                 'bounces off as 2/33',
}


def chain_reasons(r):
    """D72: a move never set on a side whose animation another measured move of the character plays inside its chain
    gets that as its reason (its frames are part of that move's harness timing), the same side's owner first."""
    owner = {}
    for m in r['moves']:
        for side in ('hit', 'block'):
            x = m.get(side)
            if isinstance(x, dict) and 'reason' not in x:
                for k in x.get('chain') or []:
                    owner.setdefault((side, tuple(k)), (m['kind'], m['no']))
    for m in r['moves']:
        for side, other in (('hit', 'block'), ('block', 'hit')):
            x = m.get(side)
            why = x.get('reason', '') if isinstance(x, dict) else ''
            if not why.startswith(('move never set', 'played inside')):
                continue
            o = owner.get((side, (m['kind'], m['no']))) or owner.get((other, (m['kind'], m['no'])))
            if o:
                m[side] = {'reason': 'played inside %s/%s (its chain on %s; measured there)' % (
                    o[0], o[1], side if (side, (m['kind'], m['no'])) in owner else other)}
            else:
                m[side] = {'reason': never_set(r, m, side)}
    return r


def never_set(r, m, side):
    """D72: the specific reason a move is never set: the NEVER_SET table, else the measured move its input plays."""
    why = NEVER_SET.get((r['id'], m['kind'], m['no']))
    if why:
        return why if why.startswith('native slice') else 'move never set: ' + why
    sib = ['%s/%s' % (o['kind'], o['no']) for o in r['moves'] if o is not m and m.get('input') and o.get('input') == m['input']
           and isinstance(o.get(side), dict) and 'reason' not in o[side]]
    if sib:
        return 'move never set: %s plays %s here (another branch of its handler)' % (m.get('input'), ', '.join(sib))
    hit = m.get('hit')
    if side == 'block' and isinstance(hit, dict) and ('reason' not in hit or hit['reason'].startswith('played inside')):
        return 'move never set: a part played on hit only (see the hit side)'
    if side == 'block' and isinstance(hit, dict) and hit.get('reason', '').startswith('move never set: '):
        return hit['reason']                            # not set on hit either: the hit side's reason holds
    return 'move never set'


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
    ap.add_argument('--timelines', action='store_true',
                    help='no boots: check fd_timing.MEASURED (D66) against the logs of --out in --work')
    ap.add_argument('--export', default='try/framedata_export.json', help='framedata.py export --json (made if missing)')
    ap.add_argument('--out', default='try/framedata_measured.json')
    ap.add_argument('--work', default='try/fd_measure')
    ap.add_argument('--chars', default='', help='comma-separated char ids (default all)')
    ap.add_argument('--redo', action='store_true',
                    help='replay only the moves --out lists as never set / not started / no contact / not guarded')
    ap.add_argument('--fresh', default='', help='with --redo: char ids to measure from scratch instead (D72: Ken, '
                    'whose redo logs were overwritten; Kim, whose first move used to stop the rest)')
    ap.add_argument('--jobs', type=int, default=3, help='boots at once (at most 3)')
    a = ap.parse_args(argv)
    os.chdir(ROOT)
    if a.timelines:
        import fd_timing
        prev = {c['id']: c for c in json.load(open(a.out))['characters']}
        bad = check_timelines(prev, a.work, fd_timing.MEASURED)
        print('\n'.join(bad + ['%d timelines, %d sides differ from the logs' % (len(fd_timing.MEASURED), len(bad))]))
        return 1 if bad else 0
    if not os.path.exists(a.export):
        subprocess.check_call([sys.executable, 'tools/framedata.py', 'export', '--json', a.export])
    chars = json.load(open(a.export))['characters']
    if a.chars:
        want = {int(x) for x in a.chars.split(',')}
        chars = [c for c in chars if c['id'] in want]
    prev = {c['id']: c for c in json.load(open(a.out))['characters']} if os.path.exists(a.out) else {}
    if a.rescore:
        prev, missing = rescore(prev, chars, a.work)
        prev = {k: chain_reasons(v) for k, v in prev.items()}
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
        fresh = {int(x) for x in a.fresh.split(',') if x}
        futs = {pool.submit(measure_char, a.bin, a.work, c, log,
                            prev.get(c['id']) if a.redo and c['id'] not in fresh else None): c for c in chars}
        for f in concurrent.futures.as_completed(futs):
            r = chain_reasons(f.result())
            prev[r['id']] = r
            json.dump({'source': 'tools/framedata_measure.py (D64)', 'characters': [prev[k] for k in sorted(prev)]},
                      open(a.out, 'w'), indent=None, separators=(',', ':'))
            print(char_line(r), flush=True)
    return 0


if __name__ == '__main__':
    sys.exit(main())
