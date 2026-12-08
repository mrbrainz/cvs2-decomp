#!/usr/bin/env python3
"""P88: every selectable fighter walks, jumps and plays its normals, specials and every super level on the native game.

  python3 port/tools/char_sweep.py run --bin BIN [--chars 0,18] [--sides p1,p2] [--jobs 1] [--wrap 'CMD ...'] [--work DIR]
  python3 port/tools/char_sweep.py replay --bin BIN [...]     # second run of every boot, traces compared
  python3 port/tools/char_sweep.py report [--work DIR] [-v]   # totals and every move that did not come out

Both commands resume: a character/side with a result in --work (try/char_sweep) is skipped; --redo plays it again.

Cases per character (cases()): walks, jumps and dashes; every normal tools/framedata.py export --json gives an input;
every special id (PLW+0x200) the character's own input checkers set (tools/fd_labels.py SPECIALS, which lists fireballs
too: the export only has moves with an attack box of the player's), at L, M and H, which for a super is level 1, 2, 3
in C groove; and the D64 follow-ups. fd_harness.c plays them in training mode in C groove, waiting for neutral before
each. The proof that a move came out is game state, never the input: the animation (kind, no) for normals, the routine
(special 7 / super 8), special id and strength for specials, the position for walks and jumps.

The harness runs without its test aids (PORT_FD_PLAIN), so the pads it held are the whole input: pad.txt in each boot's
folder is a PORT_BOOT_PAD script. replay runs that script on the game alone, without the harness, and requires the same
PORT_BOOT_STATE_HASH rows. Two kinds of boot need memory writes and are run twice through the harness instead: the
hidden characters 45 and 46 (PORT_FD_UNLOCK) and 'p2' boots, where the dummy must attack (guard cancels, counters).
P2 boots enter training with pad 2 alone, so the fighter under test is slot 1 and the dummy slot 0.

--vs (P225; results in WORK/vs) plays what that fight does not reach, in a VS MODE single match against Kyo or Ryu, both
players human, A groove for Haohmaru and C for the rest (vs_tries): the 53 Start moves, Haohmaru's two custom combo
normals and Vega's three normals without his claw. Taunt = Start with LK held (cmd_start_check 0x2941A0); Start alone
pauses (CS_PauseCheckSub 0x2DAF30 leaves it to the fight while LK is held). The state those moves need comes from the
pads too: the opponent's taunts fill the fighter's gauge (provoke_gauge_up 0x14C070), its LPs knock the claw off.
"""
import argparse
import concurrent.futures
import gzip
import hashlib
import json
import os
import pathlib
import re
import shlex
import shutil
import subprocess
import sys
import threading

ROOT = pathlib.Path(__file__).resolve().parents[2]
sys.path[:0] = [str(ROOT / 'port/tools'), str(ROOT / 'tools')]
import fd_harness as fd  # noqa: E402
import framedata_measure as fm  # noqa: E402

R2_SP, R2_SUPER = 7, 8                     # include/states.h PL_R2_SP, PL_R2_SUPER
P2_START = 16                              # P2's cursor starts on Kyo (SelectWork+0x14 = 10, 7, PORT_FD_SELTRACE)
MAX_BOOTS = 6
TAIL = 400                                 # flips recorded at most after a move's last input
PUNCH, KICK = fm.PUNCH, fm.KICK
GAPS = (40, 100, 160)                      # gap for L, M, H: the move lands close, at range, and flies
MOVEMENT = [('walk forward', '6*24', 'x+'), ('walk back', '4*24', 'x-'), ('jump up', '8*3', 'y'),
            ('jump forward', '9*3', 'y'), ('jump back', '7*3', 'y'), ('dash forward', '6*2,5*2,6*2', 'x+'),
            ('dash back', '4*2,5*2,4*2', 'x-')]
HOLD = {'trnp_lmp': 'LP+MP', 'trnp_lhp': 'LP+HP', 'trnp_mhp': 'MP+HP', 'trnp_lmk': 'LK+MK', 'trnp_lhk': 'LK+HK',
        'trnp_mhk': 'MK+HK'}

# the export's input misses what the code asks for: src/pl07.c pl07_nml_p00 plays 3/31 for close MP with left or right held
NORMAL_TRIES = {(7, 31): ['6+MP', '4+MP']}
START = '+LK+0x8*2'                        # raw pad bit 0x8 = Start
VS_GROOVE = {43: 1}                        # presses of Down at groove select (C A P S N K)
VS_FROM, VS_CONFIRM, VS_FIGHT = 1460, 1472, 2960   # port/tests/pads/sweep: select input, its confirm, first fight input
# normals for a state a C groove training fight does not reach (src/pl08.c PLW+0x3C0 == 0; src/pl2b.c oricom_timer != 0)
STATE = {**{(8, (3, n)): 'Vega without his claw' for n in (32, 33, 34)},
         **{(43, (3, n)): 'Haohmaru in an A groove custom combo' for n in (30, 31)},
         (37, (3, 10)): 'src/pl25.c pl25_nml_k00 plays 3/11 for every standing HK'}
# (character, special id) that only starts inside another move -> (inputs to put before its own, times its own repeats):
# src/pl1e.c com_kamui, com_eye during the Mamahaha ride 214K; src/pl26.c cmd_sp_shoot_ck during Shining Crystal Bit (its
# strength goes to another field); src/pl24.c cmd_delta2_ck in the air at the screen edge (PLW+0x1E0); src/pl16.c
# com_dead_sw and src/pl29.c cmd_sp_rave_ck2 after Deadly Rave's parts; src/pl2f.c cmd_feint2_ck falling, at most 0x20
# above the ground
_PARTS = ('LP', 'LP', 'LK', 'LK', 'MP', 'MK', 'HP', 'HK')         # dead_sw_t, rave_sw_tbl; a part lasts about 14 flips
_RAVE = [fm.tokens('632146LK', 0) + ',5*46' + ',5,5+LP' * 6 + ''.join((',5,5+' + b) * n for b in _PARTS) + ',5,2,1,4,4+HP' * 14
         for n in (7, 8, 6, 9)]
_RIDE = [fm.tokens('214K', 0) + ',5*%d' % n for n in (20, 28, 14, 36)]
_BIT = [fm.tokens('6321463214P', 0) + ',5*%d' % n for n in (60, 90, 40, 120)]
_WALL = ['4*170,5*4,7*3,5*%d' % n for n in (12, 18, 24, 8)]
_LAND = ['9*2,5*%d' % n for n in (28, 30, 26, 32, 24, 34, 22)]
PARENT = {(47, 12): (_LAND, 1), (38, 7): (_BIT, 4), (36, 3): (_WALL, 1), (30, 7): (_RIDE, 1), (30, 8): (_RIDE, 1),
          (22, 'dead_sw'): (_RAVE, 1), (41, 'sp_rave_ck2'): (_RAVE, 1)}


def special_tokens(inp, st):
    """Inputs (fd_harness.encode notation), in the order to try, for a special's motion at strength st; [] = none."""
    m = re.fullmatch(r'(360|720)([PK])', inp)
    if m:
        b = (PUNCH if m.group(2) == 'P' else KICK)[st]
        n = 2 if m.group(1) == '720' else 1
        slow, fast = '6*2,3*2,2*2,1*2,4*2,7,8', '6,3,2,1,4,7,8,9'
        if n == 1:
            return ['%s,5+%s' % (turn, b) for turn in (fast, slow)] + ['6,2,4,8,9+' + b]
        # two turns from neutral jump before the button: turn during a normal's recovery or a jump, then press until it is over
        press = ',' + ','.join(['5+%s*2,5' % b] * 8)
        return [start + ',' + ','.join([fast] * 2) + press for start in
                ('5+HK,5*8', '2+HK,5*10', '5+HP,5*8', '8*3,5*24', '8*3,5*30', '5+HK,5*16', '2+HK,5*20')] + \
               [','.join([fast] * 2) + ',5+' + b]                # in the air: Maki's Ajaratengu
    m = re.fullmatch(r'([PK]) \(rapid\)', inp)
    if m:
        b = (PUNCH if m.group(1) == 'P' else KICK)[st]
        return [','.join(['5+%s*2,5*%d' % (b, k)] * 10) for k in (2, 1, 4)]
    if inp == 'LP LP 6 LK HP':
        return ['5+LP*2,5*%d,5+LP*2,5*2,6*2,6+LK*2,5+HP*2' % k for k in (2, 4)] + \
               ['5+LP,5,5+LP,5,6,5+LK,5+HP*2']
    t = fm.tokens(inp, st)
    if inp in ('PP', 'KK'):                                      # Blanka's Surprise Back / Forward: the lever picks the id
        return [t] + [d + t[1:] for d in '46']
    if not t:
        return []
    late = re.sub(r',(\d)(\+[^,]+)$', r',\1*2,\1\2', t)          # the button after the last direction (Kim 22K), not with it
    more = []
    if re.match(r'22[PK]', inp):
        b = t.rsplit('+', t.count('+', t.rindex(',')))[1:]
        more = [x + '+'.join([''] + b) for x in ('2*2,5*2,2*3,5', '2*3,5*3,2*2,2', '2*2,5*3,2*2,5*2,5')]
    return ([t, late] if late != t else [t]) + more


def start_tokens(inp):
    """'Start', '236+Start'...: the inputs to try; a plain taunt on the ground, then in a jump (Dan, Dhalsim)."""
    d = inp.replace('+', '').replace('Start', '')
    if not d:
        return ['5' + START, '8*3,5*16,5' + START]
    return [','.join(x + '*2' for x in d) + ',' + d[-1] + START]


def fed(tok, flips):
    """tok after `flips` flips in which the opponent does nothing but taunt."""
    return '5*%d,%s|%s' % (flips, tok, ','.join(['5%s,5*8' % START] * (flips // 10)))


def vs_tries(cid, case):
    """The versus inputs of a case the training fight leaves out, or None."""
    if 'Start' in case.get('input', ''):
        t = start_tokens(case['input'])
        return [fed(x, n) for n in (1500, 2500) for x in t] if case['cat'] == 'super' else t
    if cid == 43 and case['anim'][1] in (30, 31):                # 3/31 close, 3/30 from 0x48 on: HP during the custom combo
        return [fed('5+HP+HK*2,5*%d,5+HP*2' % k, n) for n in (1800, 2500) for k in (50, 70)]
    if cid == 8 and case['anim'][1] in (32, 33, 34):             # close LP, crouching LP, far LP once the claw is off
        press = ','.join(['5+LP*2,5*30,2*4,2+LP*2,5*30'] * 3)
        return ['5*%d,%s,4*40,5*8,5+LP*2|%s,6*240' % (26 * n + 44, press, ','.join(['6*8,5+LP*2,5*16'] * n))
                for n in (14, 18, 22, 26)]
    return None


def special_cases(cid, sp):
    """sp: fd_labels.SPECIALS[cid] (ids, inputs, super, air, names)."""
    out, skip = [], []
    for i in sorted(sp['inputs']):
        ins = [x[0] for x in sp['inputs'][i] if x]
        name = sp['ids'][i] + (' ' + '/'.join(dict.fromkeys(map(str, sp['names'].get(i) or []))) if sp['names'].get(i) else '')
        base = {'cat': 'super' if sp['super'].get(i) else 'special', 'sid': i, 'name': name}
        if not ins:
            hold = [HOLD[sp['ids'][i]]] if sp['ids'][i] in HOLD else \
                ['LK+MK', 'LK+HK', 'MK+HK'] if sp['ids'][i] == 'sdrop_k' else []
            if not hold:
                skip.append(dict(base, why='no player input decoded'))
                continue
            out.append(dict(base, str=None, input='hold', gap=100,
                            tries=['5+%s*%d,5*2' % (h, n) for n in (100, 200) for h in hold]))
            continue
        inp = ins[0]
        if 'Start' in inp:
            skip.append(dict(base, str=None, input=inp, gap=160, why='played by --vs'))
        elif inp == '6PK':
            out.append(dict(base, cat='guard cancel', str=None, input=inp, gap=40, p2=True,
                            tries=['4*w,4*%d,6+MP+MK|5*4,5+LP' % n for n in (4, 13, 8)]))
        else:
            lv3 = i in sp.get('level3', ()) or (cid, i) == (38, 7)                      # super3_ck: needs a full gauge, level 3 only
            one = lv3 or not re.search(r'(?<![PKLMH])[PK]( \(rapid\))?$', inp)      # PP, KK, LP...: no strength to choose
            for st in (2,) if lv3 else (0,) if one else (0, 1, 2):
                air = [t for d in (10, 16, 6) for t in air_tokens(inp, st, d)]
                ground = special_tokens(inp, st)
                first, n = PARENT.get((cid, i)) or PARENT.get((cid, sp['ids'][i])) or (None, 0)
                if first:
                    ground, air = [f + (',5*2,' + ground[0]) * n for f in first], []
                tries = air + ground if sp['air'].get(i) else ground + air
                out.append(dict(base, str=None if one else st, input=inp, gap=40 if first else 160 if inp.startswith('22') else GAPS[st],   # the walk in ends where command_check's timer misses a 22 motion (docs/native-port.md P225)
                                tries=tries))
    return out, skip


def air_tokens(inp, st, delay):
    """The motion during a forward jump, its button about `delay` flips after the jump input."""
    t = special_tokens(inp, st)
    if not t or re.search('360|720|rapid|LP LP', inp) or inp.startswith('['):
        return []
    wait = delay - 2 * max(0, len(re.match(r'\d*', inp).group()) - 1)
    return ['9*2,' + ('5*%d,' % wait if wait > 0 else '') + t[0]]


def cases(cid, moves, sp):
    """(cases, skipped) for a character: moves = its export rows, sp = fd_labels.SPECIALS[cid]."""
    out = [{'cat': 'movement', 'name': n, 'check': c, 'gap': 130, 'tries': [t]} for n, t, c in MOVEMENT]
    skip, seen = [], set()
    for m in moves:
        follow = (cid, m['kind'], m['no']) in fm.FOLLOWUP
        if m['kind'] != 3 and not follow:
            continue                                             # specials: below, by special id
        p = fm.plan(m, cid)
        base = {'cat': 'follow-up' if m['kind'] != 3 else 'normal', 'name': m['label'], 'anim': [m['kind'], m['no']]}
        if isinstance(p, str):
            if not p.startswith('alias'):
                skip.append(dict(base, why=p))
            continue
        tok, gap, _ = p
        if m['kind'] != 3 and tok.startswith('4*w'):
            continue                                             # guard cancels: by special id
        gaps = list(fm.GAPS[gap] if gap else [130])
        gaps += [g for g in (130, 110, 75, 50, 160) if g not in gaps]
        key = (tok, tuple(base['anim']))
        if key not in seen:
            seen.add(key)
            out.append(dict(base, gap=gaps[0], gaps=gaps, tries=NORMAL_TRIES.get((cid, m['no']), [tok]) + p2_waits(tok), input=m['input'], p2='|' in tok))
    for c in [c for c in out if (cid, tuple(c.get('anim') or ())) in STATE]:
        out.remove(c)
        skip.append(dict(c, why=STATE[cid, tuple(c['anim'])]))
    s, k = special_cases(cid, sp)
    return out + s, skip + k


def vs_cases(cid, skipped):
    """(cases, skipped) of the versus sweep, from what cases() left out."""
    out = [dict(c, tries=vs_tries(cid, c)) for c in skipped if ('anim' in c or 'input' in c) and vs_tries(cid, c)]
    for c in out:
        c.pop('why')
        if 'anim' in c:
            c['gaps'] = [c['gap']] if c['anim'] != [3, 30] else [140]
            c['gap'] = c['gaps'][0]
    return out, []


def p2_waits(tok):
    """A counter's input with the dummy attacking sooner: FOLLOWUP's waits were measured with turbo off."""
    m = re.search(r'\|5\*(\d+)', tok)
    if m and tok.startswith('2*2,5*2,2+'):                        # 22KK: the buttons after the second down
        tok = tok.replace('2*2,5*2,2+', '2*2,5*2,2*2,2+', 1)
        m = re.search(r'\|5\*(\d+)', tok)
        return [tok[:m.start()] + '|5*%d' % n + tok[m.end():] for n in (8, 10, 13, 17)]
    return [tok[:m.start()] + '|5*%d' % (int(m.group(1)) * k // 100) + tok[m.end():] for k in (88, 76, 64, 112)] if m else []


def came_out(case, rows):
    """None, or what the game state shows: 'yes', or 'strength N' when the right special ran at another strength."""
    a = [r['p1'] for r in rows]
    if not a:
        return None
    if 'check' in case:
        if case['check'] == 'y':
            return 'yes' if max(abs(p['y'] - a[0]['y']) for p in a) >= 40 else None
        side = 1 if rows[0]['p2']['x'] > a[0]['x'] else -1        # forward = towards the dummy
        d = [side * (p['x'] - a[0]['x']) for p in a]
        return 'yes' if (max(d) if case['check'] == 'x+' else -min(d)) >= 20 else None
    if 'anim' in case:
        return 'yes' if any([p['kind'], p['no']] == case['anim'] and not fd.neutral(p) for p in a) else None
    want = {'super': (R2_SUPER,), 'special': (R2_SP,)}.get(case['cat'], (R2_SP, R2_SUPER))
    got = [p['str'] for p in a if p['r'][0] == 1 and p['r'][1] == 0 and p['r'][2] in want and p['sid'] == case['sid']]
    if not got:
        return None
    return 'yes' if case['str'] is None or case['str'] in got else 'strength %d' % got[0]


def pad_script(lines, prefix, end):
    """PORT_BOOT_PAD: the menu prefix plus the harness's PORT_FD_PAD lines 'flip mask0 mask1', released at flip end."""
    runs = [(int(f), (int(a, 16), int(b, 16))) for f, a, b in (x.split() for x in lines if x.strip())]
    out = []
    for port in (0, 1):
        held, since = 0, 0
        for f, m in runs + [(end, (0, 0))]:
            if m[port] != held:
                if held:
                    out.append((since, '%d:%x:%d:%d' % (since, held, f - since, port)))
                held, since = m[port], f
    return ','.join([prefix] + [t for _, t in sorted(out)])


def menu_prefix(cid, side):
    """(pad script to the fight, first flip of the fight input) with character cid on that side."""
    sel = fd.select_pad(str(cid), P2_START if side else 0)
    pad = fd.prefix_pad(sel)
    if side:
        pad = ','.join(':'.join(t.split(':')[:3] + ['1']) for t in pad.split(','))
    return pad, 1950 + fd.select_shift(sel)


def vs_prefix(cid, side):
    """menu_prefix for --vs: the menus of a P129 versus pad, then the groove and character on the fighter's pad."""
    menu = (ROOT / 'port/tests/pads/modes/vs.pad').read_text().strip().split(',')
    menu = [t for t in menu if int(t.split(':')[0]) < 2700]
    out = ['%d:40:2:%d' % (1372 + 20 * i, side) for i in range(VS_GROOVE.get(cid, 0))]
    f = VS_FROM
    for k, n in fd.select_steps(cid, P2_START if side else 0):
        out.append('%d:%x:%d:%d' % (f, fd.SELECT_STEPS[k][0], n, side))
        f += n
    shift = max(0, f + 8 - VS_CONFIRM)
    menu = [t if int(t.split(':')[0]) < VS_CONFIRM else '%d:%s' % (int(t.split(':')[0]) + shift, t.split(':', 1)[1]) for t in menu]
    return ','.join(menu + out), VS_FIGHT + shift


def boot(args, out, cid, side, todo, p2, replay=False):
    """Runs one boot of todo [(case, input, gap)] (replay: again, from what that boot recorded): (return code, log)."""
    for mc in ('mc0', 'mc1'):
        shutil.rmtree(out / 'save' / mc, ignore_errors=True)
        shutil.copytree(ROOT / 'port/tests/cards' / mc, out / 'save' / mc)
    env = {k: v for k, v in os.environ.items() if not k.startswith('PORT_')}
    env.update(json.loads((out / 'env.json').read_text()) if replay else {})
    trace, log = ('trace2.csv', 'run2.log') if replay else ('trace.csv', 'run.log')
    if not replay:
        prefix, start = (vs_prefix if args.vs else menu_prefix)(cid, side)
        e = dict(PORT_BOOT_PAD=prefix, PORT_BOOT_FRAMES=str(6000 + 1400 * len(todo)), PORT_FD='fd.jsonl',
                 PORT_FD_PAD='pad.log', PORT_FD_PLAIN='1', PORT_FD_SIDE=str(side), PORT_FD_START=str(start),
                 PORT_FD_FRAMES=str(TAIL),
                 PORT_FD_INPUT=';'.join('%d/%s' % (g, fd.encode(t)) for _, t, g in todo))
        if args.vs:
            e.update(PORT_FD_VS='1', PORT_BOOT_FRAMES='40000')
        if cid in fd.UNLOCK:
            e['PORT_FD_UNLOCK'] = '%x' % fd.UNLOCK[cid]
        e.update(PORT_HEADLESS='1', PORT_GPU='1', PORT_NO_PACE='1', PORT_STALL_SECONDS='60', PORT_NO_DIALOG='1',
                 PORT_BOOT_PAST_TITLE='1', PORT_BOOT_STRICT='1', PORT_SAVE_DIR='save')
        (out / 'env.json').write_text(json.dumps(e))
        env.update(e)
    elif not harness_replay(cid, p2):
        for k in [k for k in env if k.startswith('PORT_FD')]:
            del env[k]
        end = last_row(out / 'trace.csv.gz')
        env.update(PORT_BOOT_PAD=(out / 'pad.txt').read_text().strip(), PORT_BOOT_FRAMES=str(end))
    else:
        env.update(PORT_FD='fd2.jsonl', PORT_FD_PAD='pad2.log')
    env.update(PORT_DISC_DIR=str(ROOT / 'disc/PS2'), PORT_BOOT_STATE_HASH=trace)
    with open(out / log, 'w') as f:
        rc = subprocess.call(shlex.split(args.wrap) + [str(pathlib.Path(args.bin).resolve())], cwd=out, env=env, stdout=f,
                             stderr=subprocess.STDOUT, stdin=subprocess.DEVNULL)
    text = (out / log).read_text(errors='replace')
    return rc, text


def harness_replay(cid, p2):
    return p2 or cid in fd.UNLOCK


def last_row(gz):
    with gzip.open(gz, 'rt') as f:
        return int(f.read().rstrip().rsplit('\n', 1)[-1].split(',')[0])


def failure(rc, text, cid):
    """Why a harness boot did not end normally, or None."""
    if '[fd] done at flip' in text and rc == 0:
        m = re.search(r'move 0 start, gap -?\d+, chars (-?\d+)', text)
        return None if not m or int(m.group(1)) == cid else 'wrong character %s' % m.group(1)
    for pat in (r'\[boot\] frame \d+ hole \S+', r'\[boot\] frame \d+: .*', r'.*(?:trap|freeze|stall|no frame for).*',
                r'\[boot\] stopped at frame \d+ \(frame limit\)'):
        m = re.search(pat, text, re.I)
        if m:
            return 'exit %d: %s' % (rc, m.group(0)[:160])
    return 'exit %d: %s' % (rc, (text.strip().splitlines() or ['no output'])[-1][:160])


def load_rows(path):
    by = {}
    if path.exists():
        for line in open(path):
            try:
                r = json.loads(line)
            except ValueError:                                   # the run stopped inside a line
                break
            by.setdefault(r['m'], []).append(r)
    return by


def attempt(case, n):
    """(input, gap) of try n, or None when every input and gap was tried."""
    tries, gaps = case['tries'], case.get('gaps') or [case['gap']] + [g for g in GAPS if g != case['gap']]
    plans = [(t, gaps[0]) for t in tries] + [(t, g) for g in gaps[1:] for t in tries[:2]]
    return plans[n] if n < len(plans) else None


def next_plan(todo, tries, state, last, p2, first):
    """[(case index, input, gap)] for the next boot: one try of each open case in the first boot, every try it has left in
    a retry boot (fd_harness.c's limits: 256 moves, 4096 tokens). Moves that held a boot go last."""
    now = [i for i in tries if i not in state and bool(todo[i].get('p2')) == p2]
    plan, tokens = [], 0
    for i in [i for i in now if i not in last] + [i for i in now if i in last]:
        n = tries[i]
        while attempt(todo[i], n) and len(plan) < 250:
            t, gap = attempt(todo[i], n)
            tokens += t.count(',') + 2
            if tokens > 4000:
                return plan
            plan.append((i, t, gap))
            n += 1
            if first:
                break
    return plan


def sweep(args, cid, name, side, todo, skipped):
    """Plays a character's cases on one side, retrying those that did not come out; writes its result file."""
    base = pathlib.Path(args.work) / ('%02d_p%d' % (cid, side + 1))
    if base.exists():
        shutil.rmtree(base)
    tries = {i: 0 for i in range(len(todo))}
    state, boots, anims, last = {}, [], set(), set()
    for p2 in (False, True):
        for n_boot in range(MAX_BOOTS):
            plan = next_plan(todo, tries, state, last, p2, n_boot == 0)
            if not plan:
                break
            out = base / ('boot%d' % len(boots))
            (out / 'save').mkdir(parents=True)
            rc, text = boot(args, out, cid, side, plan, p2)
            by, bad = load_rows(out / 'fd.jsonl'), failure(rc, text, cid)
            stuck = re.search(r'\[fd\] stuck at move (\d+)', text)
            end = max((r[-1]['flip'] for r in by.values()), default=0)
            (out / 'pad.txt').write_text(pad_script((out / 'pad.log').read_text().splitlines() if (out / 'pad.log').exists()
                                                    else [], (vs_prefix if args.vs else menu_prefix)(cid, side)[0], end + 2000) + '\n')
            boots.append({'dir': str(out.relative_to(args.work)), 'p2': p2, 'moves': len(plan), 'last_flip': end,
                          'problem': bad, 'stuck': bool(stuck), 'trace': keep_trace(out / 'trace.csv')})
            for n, (i, t, _) in enumerate(plan):
                rows = by.get(n)
                if not rows:
                    continue
                tries[i] += 1
                anims |= {(r['p1']['kind'], r['p1']['no']) for r in rows if not fd.neutral(r['p1'])}
                got = came_out(todo[i], rows)
                if got and state.get(i, {}).get('got') != 'yes' and (got == 'yes' or i not in state):
                    state[i] = {'got': got, 'boot': len(boots) - 1, 'flip': rows[0]['flip'], 'played': t}
                if n == max(by) and (bad or stuck):
                    last.add(i)
                    if bad:                                      # the move playing when the game stopped: do not repeat it
                        state[i] = {'got': got, 'boot': len(boots) - 1, 'flip': rows[0]['flip'], 'played': t, 'problem': bad}
            if not bad:
                (out / 'fd.jsonl').unlink(missing_ok=True)
            if not by:
                break
    res = {'id': cid, 'name': name, 'side': side + 1, 'boots': boots, 'skipped': skipped,
           'cases': [dict({k: v for k, v in c.items() if k not in ('tries', 'gaps')}, **state.get(i, {'got': None}))
                     for i, c in enumerate(todo)], 'anims': sorted(anims)}
    (base / 'result.json').write_text(json.dumps(res))
    return res


def keep_trace(path):
    """Compresses a state trace; its SHA-256."""
    if not path.exists():
        return None
    data = path.read_bytes()
    with gzip.open(str(path) + '.gz', 'wb', 5) as f:
        f.write(data)
    path.unlink()
    return hashlib.sha256(data).hexdigest()


def line(res):
    c = res['cases']
    ok = sum(x['got'] == 'yes' for x in c)
    bad = [b['problem'] for b in res['boots'] if b['problem']]
    rep = [b.get('replay') for b in res['boots']]
    return '%02d %-10s P%d  %3d/%3d came out  boots %d  flips %d  %s%s' % (
        res['id'], res['name'][:10], res['side'], ok, len(c), len(res['boots']), sum(b['last_flip'] for b in res['boots']),
        'PROBLEM ' + '; '.join(bad) if bad else 'no trap, freeze or hole',
        '' if not any(rep) else '  replay ' + ('equal' if all(r == 'equal' for r in rep) else str(rep)))


def compare(first, second):
    """'equal', or where the second trace leaves the first (whose rows it must all repeat)."""
    a, b = first.splitlines(), second.splitlines()
    for n, row in enumerate(a):
        if n >= len(b) or b[n] != row:
            return 'differs at flip %s' % row.split(',')[0] if n < len(b) else 'ends at row %d of %d' % (n, len(a))
    return 'equal' if len(a) > 1 else 'empty'


def replay(args, path):
    res = json.loads(path.read_text())
    for b in res['boots']:
        if b.get('replay') and not args.redo:
            continue
        out = pathlib.Path(args.work) / b['dir']
        if not (out / 'trace.csv.gz').exists():
            b['replay'] = 'no first trace'
            continue
        boot(args, out, res['id'], res['side'] - 1, [], b['p2'], replay=True)
        with gzip.open(out / 'trace.csv.gz', 'rt') as f:
            b['replay'] = compare(f.read(), (out / 'trace2.csv').read_text())
        for f in ('trace2.csv', 'fd2.jsonl'):
            if b['replay'] == 'equal':
                (out / f).unlink(missing_ok=True)
    path.write_text(json.dumps(res))
    return res


def load_moves(work):
    """Per character id: name, cases, skipped (from the disc's tables; cached in --work for the next start)."""
    cache = pathlib.Path(work) / 'export.json'
    if not cache.exists():
        subprocess.check_call([sys.executable, 'tools/framedata.py', 'export', '--json', str(cache.resolve())], cwd=ROOT,
                              stdout=subprocess.DEVNULL)
    os.chdir(ROOT)                                               # tools/fd_labels.py reads repo-relative paths
    import framedata  # noqa: F401 (fd_labels needs it first)
    import fd_labels
    out = {}

    def level3(cid, ids):
        """Special ids whose input checker calls super3_ck."""
        hit = {re.sub(r'^(cmd|com)_|_ck$', '', re.sub(r'_[0-9A-F]{8}$', '', pathlib.Path(p).stem))
               for p in fd_labels.asm_glob('pl%02x*/*.s' % cid) if re.search(r'\bjal\s+super3_ck\b', open(p).read())}
        return {i for i, n in ids.items() if n in hit}
    for c in json.loads(cache.read_text())['characters']:
        fd_labels.char_labels(c['id'])
        sp = fd_labels.SPECIALS[c['id']]
        out[c['id']] = (c['name'],) + cases(c['id'], c['moves'], dict(sp, level3=level3(c['id'], sp['ids'])))
    return out


def sibling(case, cs):
    """The special id the same input checker picks at this strength instead (Kyo 236P: 3 at L and M, 11 at H), if it came
    out there and case's own id did at another strength."""
    if case.get('str') is None or 'sid' not in case:
        return None
    same = [c for c in cs if c['cat'] == case['cat'] and c['name'].split()[0] == case['name'].split()[0] and c['got'] == 'yes']
    if any(c['sid'] == case['sid'] for c in same):
        return next((c['sid'] for c in same if c['sid'] != case['sid'] and c['str'] == case['str']), None)
    return None


def report(work, verbose):
    results = [json.loads(p.read_text()) for p in sorted(pathlib.Path(work).glob('*_p?/result.json'))]
    total = {}
    for r in results:
        print(line(r))
        for c in r['cases']:
            t = total.setdefault((r['side'], c['cat']), [0, 0, 0])
            sib = None if c['got'] == 'yes' else sibling(c, r['cases'])
            t[0] += c['got'] == 'yes'
            t[1] += sib is not None
            t[2] += 1
            if verbose and sib is not None:
                print('     %-12s %s: id %d is never %s: id %d there' % (c['cat'], c['name'], c['sid'], 'LMH'[c['str']], sib))
            elif verbose and c['got'] != 'yes':
                print('     %-12s %s: %s %s' % (c['cat'], c['name'], c.get('input', ''), '' if c.get('str') is None else 'LMH'[c['str']]),
                      '-> %s' % (c.get('problem') or c['got'] or 'never came out'))
    for (side, cat), (ok, sib, n) in sorted(total.items()):
        print('P%d %-12s %d/%d came out, %d another id at that strength, %d did not' % (side, cat, ok, n, sib, n - ok - sib))
    return results


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('cmd', choices=('run', 'replay', 'report'))
    ap.add_argument('--bin')
    ap.add_argument('--work', default=str(ROOT / 'try/char_sweep'))
    ap.add_argument('--chars', default='')
    ap.add_argument('--sides', default='p1,p2')
    ap.add_argument('--jobs', type=int, default=1)
    ap.add_argument('--wrap', default='', help='command put before each game run (a run-slot lock)')
    ap.add_argument('--vs', action='store_true', help='the versus cases only (P225), results in WORK/vs')
    ap.add_argument('--redo', action='store_true')
    ap.add_argument('-v', action='store_true')
    a = ap.parse_args(argv)
    a.work = str(pathlib.Path(a.work).resolve() / ('vs' if a.vs else ''))
    if a.cmd == 'report':
        report(a.work, a.v)
        return 0
    if not a.bin:
        ap.error('--bin is required')
    a.bin = str(pathlib.Path(a.bin).resolve())
    if not 1 <= a.jobs <= 3:
        ap.error('--jobs: 1 to 3 game runs at once')
    pathlib.Path(a.work).mkdir(parents=True, exist_ok=True)
    chars = [int(x) for x in a.chars.split(',') if x] or list(range(48))
    sides = [int(s[-1]) - 1 for s in a.sides.split(',')]
    moves = load_moves(a.work) if a.cmd == 'run' else None
    lock, bad = threading.Lock(), []

    def one(side, cid):
        path = pathlib.Path(a.work) / ('%02d_p%d' % (cid, side + 1)) / 'result.json'
        if a.cmd == 'run':
            if path.exists() and not a.redo:
                return
            name, todo, skipped = moves[cid]
            if a.vs:
                todo, skipped = vs_cases(cid, skipped)
            res = sweep(a, cid, name, side, todo, skipped)
        elif path.exists():
            res = replay(a, path)
        else:
            return
        with lock:
            print(line(res), flush=True)
            if any(b['problem'] or b.get('replay', 'equal') != 'equal' for b in res['boots']):
                bad.append(res['name'])

    with concurrent.futures.ThreadPoolExecutor(a.jobs) as pool:
        for f in [pool.submit(one, s, c) for s in sides for c in chars]:
            f.result()
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
