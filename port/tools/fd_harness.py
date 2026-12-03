#!/usr/bin/env python3
"""D63: frame data from the native slice (port/tools/fd_harness.c), one move by P1 against the training dummy.

  python3 port/tools/fd_harness.py run --bin BIN --out DIR --kind 3 --no 5 --input 5+HP [--dist N] [--guard]
      [--p1 sakura|terry|guile|sagat|cammy]                    # D71: another attacker (SELECT); default Ryu
  python3 port/tools/fd_harness.py check --bin BIN --out DIR      # the D63 set against the D12 live check
  python3 port/tools/fd_harness.py summary FILE.jsonl --kind K --no N

Boots with the P68 script's menu prefix (port/recomp/p68_fight.pad, flips < 1800: training, Ryu P1 vs Kyo P2), then
the harness walks P1 to --dist (P2 pos_x - P1 pos_x), presses the input and records one JSON line per flip.
Definitions are the D12 live check's (docs/chardata.md): F0 = the frame the move's animation is set (first flip whose
P1 anim_kind/anim_no is the move's); a row f >= 1 is the state after frame F0 + f - 1, so a flip k flips after F0's
is frame k + 1. startup = first frame with atk_idx != 0; active = first to last such frame (before actionable);
total = the frame after pl_to_normal / pl_to_sit, i.e. the first flip with W+4..6 = 1/0/0 counted the same way.
On contact: freeze = attacker frames lost to hitstop (see frozen()); D12 is compared net of them; stun = defender frames from the first flip in
routine_1 1 (damage/guard) to its first neutral flip; advantage = defender's first actionable frame - attacker's (D68):
the defender's is its first neutral flip (pl_move1_exit 0x26F3F0 checks throw/attack/guard input on that frame before
pl_to_normal), the attacker's is the frame after its first neutral flip (pl_suki_move 0x29A010 -> pl_to_normal
0x2726C0 checks none; after far HP whiff a single LP press at frame 37 = total is dropped, at 38 it starts 3/1).
"""
import argparse
import concurrent.futures
import json
import os
import pathlib
import shutil
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parents[2]
PAD_PREFIX_END = 1800                     # P68 fight presses start here; everything before is menus (training select)
UP, RIGHT, DOWN, LEFT = 0x10, 0x20, 0x40, 0x80
# P1 button masks (raw PS2 pad bits, host_pad.c) under port/recomp/mc0's config, measured 2026-12-03 by the far normal
# each one alone sets (anim 3/1, 3/3, 3/5, 3/7, 3/9, 3/11): Square LP, Triangle MP, R1 HP, Cross LK, Circle MK, R2 HK
# (L1 = HP and L2 = HK as well)
BUTTONS = {'LP': 0x8000, 'MP': 0x1000, 'HP': 0x800, 'LK': 0x4000, 'MK': 0x2000, 'HK': 0x200}
NUMPAD = {'1': DOWN | LEFT, '2': DOWN, '3': DOWN | RIGHT, '4': LEFT, '5': 0, '6': RIGHT, '7': UP | LEFT, '8': UP,
          '9': UP | RIGHT}                 # P1 on the left facing right: forward = right

# D12 live check (docs/chardata.md, PCSX2, 2026-11-23): startup/active/total on whiff, Ryu
D12 = {(3, 5): (8, 10, 37), (2, 0): (5, 14, 47)}
# D68: advantage measured here (2026-12-03), equal to framedata.py export adv_hit/adv_block once hs_steps (fd_timing.py)
# counts the attacker records hs_char_move plays during hitstop
ADV = {'far HP hit': 0, 'far HP block': 0, 'close LP hit': 7, 'L shoryuken block': -19, 'M shoryuken block': -30,
       'H shoryuken block': -41}
CASES = [  # name, kind, no, input, dist (None = round-start gap), guard
    ('far HP whiff', 3, 5, '5+HP', None, False),
    ('far HP hit', 3, 5, '5+HP', 'near', False),
    ('far HP block', 3, 5, '5+HP', 'near', True),
    ('L shoryuken whiff', 2, 0, '6,2,3+LP', None, False),
    ('L shoryuken hit', 2, 0, '6,2,3+LP', 'close', False),
    ('L shoryuken block', 2, 0, '6,2,3+LP', 'close', True),
    ('M shoryuken hit', 2, 1, '6,2,3+MP', 'close', False),
    ('M shoryuken block', 2, 1, '6,2,3+MP', 'close', True),
    ('H shoryuken hit', 2, 2, '6,2,3+HP', 'close', False),
    ('H shoryuken block', 2, 2, '6,2,3+HP', 'close', True),
    ('close LP hit', 3, 0, '5+LP', 'close', False),
]
# D71: attacker -> pad-0 presses added to the prefix (P1 vs the Kyo dummy). Character select moves a free cursor 4 units
# per held frame (point_lever_ck 0x1B9320 reads the held Psw word); a press shorter than ~8 frames snaps back on release
# and input is read from about flip 1018. Checked by the char_id the harness prints at its start (2026-12-03).
SELECT = {'ryu': '', 'sakura': '1025:20:8', 'terry': '1020:20:44,1068:40:6', 'guile': '1020:40:14,1038:20:28',
          'sagat': '1020:40:22,1046:20:28', 'cammy': '1020:40:22,1046:20:10'}
SELECT_ID = {'ryu': 0, 'sakura': 11, 'terry': 18, 'guile': 3, 'sagat': 9, 'cammy': 12}   # PLW+0x001 char_id
DISTS = {'near': 90, 'close': 40}         # P2 pos_x - P1 pos_x; 'near' must stay outside close-HP range


def encode(inp):
    """'6,2,3+LP' -> hex masks for PORT_FD_INPUT, one game frame each; '*N' repeats a token, '0x..' is a raw mask."""
    out = []
    for tok in inp.split(','):
        rep = ''
        if '*' in tok:                     # 6*3 = three frames of 6
            tok, rep = tok.split('*')
            rep = 'x' + rep
        parts = tok.split('+')
        m = NUMPAD[parts[0]] if parts[0] in NUMPAD else 0
        for b in parts[1:] if parts[0] in NUMPAD else parts:
            m |= int(b, 16) if b.startswith('0x') else BUTTONS[b]   # a raw mask: 5+0x8000
        out.append('%02x%s' % (m, rep) if rep else '%x' % m)   # '00x3': strtoul(16) would read '0x3' as 3
    return ','.join(out)


SELECT_CONFIRM = 1048                     # the prefix's character-select Cross (cursor starts on Ryu, input from ~1018)


def select_shift(p1):
    """Flips the prefix after character select moves back so p1's presses end 8 flips before its confirm."""
    ends = [int(f) + int(n) for f, _, n in (t.split(':') for t in p1.split(',') if t)]
    return max(0, max(ends, default=0) + 8 - SELECT_CONFIRM)


def prefix_pad(p1=''):
    """The P68 menu prefix, plus p1 = extra 'flip:mask:frames' presses on pad 0 only (character select, SELECT);
    presses from the select confirm on move back by select_shift(p1)."""
    toks = (ROOT / 'port/recomp/p68_fight.pad').read_text().strip().split(',')
    toks = [t for t in toks if int(t.split(':')[0]) < PAD_PREFIX_END]
    sh = select_shift(p1)
    toks = [t if int(t.split(':')[0]) < SELECT_CONFIRM else '%d:%s' % (int(t.split(':')[0]) + sh, t.split(':', 1)[1])
            for t in toks]
    return ','.join(toks + [t + ':0' for t in p1.split(',') if t])


def run(binary, out, kind, no, inp, dist=None, guard=False, frames=150, log=None, p1=''):
    out = pathlib.Path(out)
    if out.exists():
        shutil.rmtree(out)
    (out / 'save').mkdir(parents=True)
    for mc in ('mc0', 'mc1'):
        shutil.copytree(ROOT / 'port/recomp' / mc, out / 'save' / mc)
    env = dict(os.environ, PORT_HEADLESS='1', PORT_SAVE_DIR='save', PORT_DISC_DIR=str(ROOT / 'disc/PS2'),
               PORT_BOOT_PAD=prefix_pad(SELECT.get(p1, p1)), PORT_BOOT_PAST_TITLE='1', PORT_BOOT_FRAMES='4000', PORT_BOOT_STRICT='1',
               PORT_FD='fd.jsonl', PORT_FD_START=str(1950 + select_shift(SELECT.get(p1, p1))), PORT_FD_INPUT=encode(inp), PORT_FD_FRAMES=str(frames))
    if dist is not None:
        env['PORT_FD_DIST'] = str(DISTS.get(dist, dist))
    if guard:
        # training guard mode Sys+0x12E[1]: 3 = auto guard on a 50% roll per check, no guard cancel (grd_enable_ck,
        # cmd_gc_check); 8..12 always guard but also guard cancel (8 attack, 9 random attack, 10/11 roll, 12 random
        # roll; D59's 8 counter-hit P1 here). The run is deterministic; a case that was not guarded is reported.
        env['PORT_FD_GUARD'] = '3'
    with open(out / 'run.log', 'w') as f:
        rc = subprocess.call([str(pathlib.Path(binary).resolve())], cwd=out, env=env, stdout=f, stderr=subprocess.STDOUT,
                             stdin=subprocess.DEVNULL)
    if rc != 0:
        sys.exit('fd_harness: %s exited %d (see %s)' % (binary, rc, out / 'run.log'))
    return load(out / 'fd.jsonl')


def load(path):
    return [json.loads(line) for line in open(path)]


def neutral(p):
    return p['r'][0] == 1 and p['r'][1] == 0 and p['r'][2] == 0


def frozen(rows):
    """Attacker frames lost to hitstop: frames that start with P1 +0x14D > 0 (the flip before) and leave its animation
    where it was (same record and +0xB2 timer). Hitstop alone overcounts: far HP on hit has hitstop 14, but the record
    keeps stepping for the first 6 of those frames and holds for 8 (try/scratch/d63, 2026-12-03)."""
    return sum(1 for a, b in zip(rows, rows[1:]) if a['p1']['hs'] > 0
               and (a['p1']['off'], a['p1']['tm']) == (b['p1']['off'], b['p1']['tm']))


def summary(rows, kind, no):
    """Frame numbers per the module docstring; None where the event did not happen."""
    f0 = next((r['flip'] for i, r in enumerate(rows) if (r['p1']['kind'], r['p1']['no']) == (kind, no)
               and (i == 0 or (rows[i - 1]['p1']['kind'], rows[i - 1]['p1']['no']) != (kind, no))), None)
    if f0 is None:
        seen = sorted({(r['p1']['kind'], r['p1']['no']) for r in rows})
        return {'error': 'move %d/%d never set; P1 anims seen %s' % (kind, no, seen)}
    move = [r for r in rows if r['flip'] >= f0]
    end = next((r['flip'] for r in move if r['flip'] > f0 and neutral(r['p1'])), None)
    in_move = [r for r in move if end is None or r['flip'] < end]
    atk = [r['flip'] for r in in_move if r['p1']['atk']]
    fr = lambda flip: flip - f0 + 1  # noqa: E731
    s = {'f0_flip': f0, 'gap': rows[0]['p2']['x'] - rows[0]['p1']['x'],
         'startup': fr(atk[0]) if atk else None, 'active': (atk[-1] - atk[0] + 1) if atk else None,
         'total': fr(end) if end else None, 'freeze': frozen(in_move),
         'super_freeze': sum(1 for r in in_move if r['p1']['sf'] or r['p2']['sf'])}
    contact = next((r for r in move if r['p2']['r'][1] == 1), None)
    s['contact'] = None
    if contact:
        d_end = next((r['flip'] for r in move if r['flip'] > contact['flip'] and neutral(r['p2'])), None)
        s['contact'] = {'frame': fr(contact['flip']), 'guarded': contact['p2']['gf'] == 1 or contact['p2']['dmk'] == -1,
                        'dm_kind': contact['p2']['dmk'], 'damage': rows[0]['p2']['vit'] - min(r['p2']['vit'] for r in move),
                        'def_actionable': fr(d_end) if d_end else None,
                        'stun': (d_end - contact['flip']) if d_end else None,
                        'advantage': (fr(d_end) - (s['total'] + 1)) if d_end and s['total'] else None}
    return s


def check(binary, out, jobs=3):
    out = pathlib.Path(out)
    bad = 0
    with concurrent.futures.ThreadPoolExecutor(jobs) as pool:   # at most 3 runs at once
        runs = [pool.submit(run, binary, out / c[0].replace(' ', '_'), *c[1:]) for c in CASES]
    for (name, kind, no, inp, dist, guard), fut in zip(CASES, runs):
        s = summary(fut.result(), kind, no)
        ref = D12.get((kind, no))
        verdict = '-'
        if 'error' in s:
            verdict, bad = 'ERROR', bad + 1
        else:
            want_contact = 'whiff' not in name
            got_contact = s['contact'] is not None and s['contact']['guarded'] == guard
            # on contact the hitstop freezes the attacker: D12 (whiff) numbers are compared net of it
            got = (s['startup'], s['active'] - s['freeze'] if s['active'] is not None else None,
                   s['total'] - s['freeze'] if s['total'] is not None else None)
            s['net_of_freeze'] = got
            if want_contact and not got_contact:
                verdict, bad = 'NO %s' % ('GUARD' if guard else 'HIT'), bad + 1
            elif not want_contact and s['contact'] is not None:
                verdict, bad = 'CONNECTED', bad + 1
            elif ref or name in ADV:
                adv = s['contact'] and s['contact']['advantage']
                ok = (not ref or got == ref) and (name not in ADV or adv == ADV[name])
                verdict = 'equal' if ok else 'DIFFERS'
                bad += not ok
        s.update(case=name, kind=kind, no=no, d12=ref, adv_ref=ADV.get(name), verdict=verdict)
        print(json.dumps(s), flush=True)
    return bad


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest='cmd', required=True)
    r = sub.add_parser('run')
    r.add_argument('--bin', required=True)
    r.add_argument('--out', required=True)
    r.add_argument('--kind', type=int, required=True)
    r.add_argument('--no', type=int, required=True)
    r.add_argument('--input', required=True)
    r.add_argument('--dist')
    r.add_argument('--guard', action='store_true')
    r.add_argument('--frames', type=int, default=150)
    r.add_argument('--p1', default='', help='attacker: a SELECT name or raw pad-0 presses flip:mask:frames,...')
    c = sub.add_parser('check')
    c.add_argument('--bin', required=True)
    c.add_argument('--out', required=True)
    m = sub.add_parser('summary')
    m.add_argument('file')
    m.add_argument('--kind', type=int, required=True)
    m.add_argument('--no', type=int, required=True)
    a = ap.parse_args(argv)
    if a.cmd == 'run':
        dist = int(a.dist) if a.dist and a.dist.isdigit() else a.dist
        print(json.dumps(summary(run(a.bin, a.out, a.kind, a.no, a.input, dist, a.guard, a.frames, p1=a.p1), a.kind, a.no)))
    elif a.cmd == 'summary':
        print(json.dumps(summary(load(a.file), a.kind, a.no)))
    else:
        bad = check(a.bin, a.out)
        print('fd_harness check: %s' % ('all equal (D12 timing, D68 advantage)' if not bad else '%d case(s) differ' % bad))
        return 1 if bad else 0
    return 0


if __name__ == '__main__':
    sys.exit(main())
