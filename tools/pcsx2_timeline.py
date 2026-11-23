#!/usr/bin/env python3
"""Per-frame move timeline in live PCSX2: inject an input sequence, log every game frame and chosen calls.

  python3 -I tools/pcsx2_timeline.py --input 2,2,3,3,6,6+LP --frames 100
  python3 -I tools/pcsx2_timeline.py --input 6+HP --player 1 --break pl_atck_set --break 0x2713D0 --field 0x14D:1
  python3 -I tools/pcsx2_timeline.py --input 2x2,3x2,6,6+LP --json > try/scratch/x/hadou.jsonl

Frame marker: sw_set 0x19F808 (after both sw_data_conv_sub calls, before lever_src is stored), one stop per
game frame. The player's Csw words (cur, prev, press, release; Csw 0x49D580 + 0x14 * slot) are overwritten there
for each input frame, so the button-config conversion is bypassed for those frames only; nothing is written
afterwards (the real pad, normally idle). F0 = the frame of the last input token. Each frame row is the state at the
marker, i.e. after the previous frame's logic; event rows carry the frame they ran in (a0, ra, a1, a2).

Input tokens (comma separated, one game frame each, `xN` repeats): numpad direction relative to the player's facing
(5 = neutral) plus buttons LP MP HP LK MK HK joined by `+` (e.g. `6+LP`, `5+LP+LK`, `x3` alone is not valid), or a
raw Csw word (`0x108`). Forward is raw 8 when W+0x1B6 != 0 (opponent-side swap read by motion checks via lever2),
else raw 4; see docs/mechanics.md D05.

Turbo: Sys+0x117 (level) and Sys+0x11A (period = 9 - level) are printed in the header; with turbo on, every
period-th frame runs a second game update (docs/mechanics.md D06), so animation timers can drop by 2 in one row.
Needs the patched PCSX2 DebugServer on 127.0.0.1:21512 (tools/pcsx2dbg.py) and a game state in a fight.
"""
import argparse
import json
import pathlib
import re
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))

MARK = 0x0019F808
PLW0, PLW_SIZE = 0x00481780, 0x5D0
CSW, CSW_STRIDE = 0x0049D580, 0x14
SYS_PTR = 0x003F2570
FLFRAME = 0x003F1F5C
BUTTONS = {'LP': 0x100, 'MP': 0x200, 'HP': 0x400, 'LK': 0x10, 'MK': 0x20, 'HK': 0x40}
# numpad -> (up/down bits, horizontal: +1 forward, -1 back, 0 none); raw bits 1 up, 2 down, 4/8 horizontal
NUMPAD = {'1': (2, -1), '2': (2, 0), '3': (2, 1), '4': (0, -1), '5': (0, 0), '6': (0, 1),
          '7': (1, -1), '8': (1, 0), '9': (1, 1)}
DEFAULT_BREAKS = ('char_set3', 'pl_to_normal', 'pl_to_sit', 'dm_data_set', 'hs_timer_set')  # exits: D12
SHELL_PTR = 0x3AC   # PLW: last shell spawned by pshl*_set (pshl00_set stores it)


def parse_input(spec, forward_raw):
    """Input spec -> list of raw Csw words, one per frame."""
    back_raw = 0xC ^ forward_raw
    out = []
    for tok in filter(None, (t.strip() for t in spec.split(','))):
        m = re.fullmatch(r'(.+?)(?:x(\d+))?', tok)
        body, rep = m.group(1), int(m.group(2) or 1)
        if body.lower().startswith('0x'):
            word = int(body, 16)
        else:
            parts = body.upper().split('+')
            if parts[0] not in NUMPAD:
                raise ValueError(f'bad direction in {tok!r}')
            vert, horiz = NUMPAD[parts[0]]
            word = vert | (forward_raw if horiz > 0 else back_raw if horiz < 0 else 0)
            for b in parts[1:]:
                if b not in BUTTONS:
                    raise ValueError(f'bad button {b!r} in {tok!r}')
                word |= BUTTONS[b]
        out += [word] * rep
    return out


def csw_frames(words, prev=0):
    """Raw words -> (cur, prev, press, release) per frame, as sw_data_conv_sub would store them."""
    rows = []
    for w in words:
        rows.append((w, prev, w & ~prev & 0xFFFF, prev & ~w & 0xFFFF))
        prev = w
    return rows


def resolve(names, symbols_path='config/symbol_addrs.txt'):
    """Names or hex addresses -> {address: name}."""
    want = {n for n in names if not n.lower().startswith('0x')}
    table = {}
    if want:
        from symbol_addrs import iter_symbols
        for name, addr, _ in iter_symbols(symbols_path):
            if name in want and name not in table.values():
                table[addr] = name
        missing = want - set(table.values())
        if missing:
            raise ValueError(f'unknown symbols: {", ".join(sorted(missing))}')
    for n in names:
        if n.lower().startswith('0x'):
            table[int(n, 16)] = n.lower()
    return table


def parse_field(spec):
    off, _, size = spec.partition(':')
    return int(off, 16), int(size or 1)


def rd(d, addr, n):
    return bytes.fromhex(d.call('read_memory', address=addr, length=n)['hex'])


def u(b, signed=False):
    return int.from_bytes(b, 'little', signed=signed)


def frame_row(d, f, plw, opp, fields):
    a = rd(d, plw + 0xB0, 12)
    row = {'f': f, 'flframe': u(rd(d, FLFRAME, 4)),
           'w': rd(d, plw, 8).hex(), 'opp_w': rd(d, opp, 8).hex(),
           'frame': u(a[8:12]), 'time': u(a[2:3], True), 'flags': a[3], 'unk03': a[0],
           'fields': {f'{o:#x}': u(rd(d, plw + o, n)) for o, n in fields},
           'opp_fields': {f'{o:#x}': u(rd(d, opp + o, n)) for o, n in fields}}
    shell = u(rd(d, plw + SHELL_PTR, 4))
    if 0x100000 < shell < 0x2000000:
        s = rd(d, shell + 0xB0, 12)
        row['shell'] = {'at': shell, 'w': rd(d, shell, 8).hex(), 'frame': u(s[8:12]),
                        'time': u(s[2:3], True), 'flags': s[3], 'x': u(rd(d, shell + 0x3C, 4), True)}
    return row


def fmt_frame(r):
    fl = ' '.join(f'{k}={v}' for k, v in r['fields'].items())
    ofl = ' '.join(f'{k}={v}' for k, v in r['opp_fields'].items())
    s = (f"F{r['f']:4d} W {r['w']} frm={r['frame']:06X} t={r['time']} fl={r['flags']:02X} b0={r['unk03']}"
         f"{' ' + fl if fl else ''} | opp {r['opp_w']}{' ' + ofl if ofl else ''}")
    if 'shell' in r:
        sh = r['shell']
        s += f" | shell@{sh['at']:06X} {sh['w']} frm={sh['frame']:06X} t={sh['time']} fl={sh['flags']:02X} x={sh['x']:#x}"
    return s


def run(d, words, frames, breaks, fields, player=0, all_objects=False, emit=print):
    """Drive PCSX2 (d = pcsx2dbg.DebugServer-like) and emit dict rows. Leaves no breakpoints set and resumes."""
    plw = PLW0 + PLW_SIZE * player
    opp = PLW0 + PLW_SIZE * (1 - player)
    csw = CSW + CSW_STRIDE * player
    injected = csw_frames(words)
    if not d.status()['paused']:
        d.call('pause')
        d.wait_paused()
    d.call('clear_breakpoints')
    d.call('set_breakpoint', address=MARK)
    for a in breaks:
        d.call('set_breakpoint', address=a)
    try:
        f = -len(injected)       # first marker = first input frame; last input frame = F0
        while f < frames:        # rows F0..F<frames> inclusive
            d.call('resume')
            if d.wait_paused(timeout=20) is None:
                emit({'error': 'timeout', 'f': f})
                break
            r = d.gprs()
            pc = r['pc'] & 0xFFFFFFFF
            if pc == MARK:
                f += 1
                if f == -len(injected) + 1:
                    sysp = u(rd(d, SYS_PTR, 4))
                    t = rd(d, sysp + 0x117, 4)
                    emit({'header': True, 'player': player, 'plw': plw, 'turbo_level': t[0], 'turbo_period': t[3],
                          'input': [f'{w:#x}' for w in words]})
                if f <= 0:
                    d.call('write_memory', address=csw, data=b''.join(
                        x.to_bytes(2, 'little') for x in injected[f + len(injected) - 1]).hex())
                if f >= 0:
                    emit(frame_row(d, f, plw, opp, fields))
            else:
                a0 = r['a0'] & 0xFFFFFFFF
                if not all_objects and breaks.get(pc) == 'char_set3' and a0 not in (plw, opp):
                    continue
                emit({'f': f, 'event': breaks.get(pc, hex(pc)), 'pc': pc, 'a0': a0, 'ra': r['ra'] & 0xFFFFFFFF,
                      'a1': r['a1'] & 0xFFFFFFFF, 'a2': r['a2'] & 0xFFFFFFFF})
    finally:
        d.call('clear_breakpoints')
        d.call('resume')


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--input', required=True, help='input tokens, e.g. 2,2,3,3,6,6+LP or 0x108')
    ap.add_argument('--frames', type=int, default=80, help='frames to log after F0 (default 80)')
    ap.add_argument('--player', type=int, choices=(0, 1), default=0, help='player slot to drive (default 0)')
    ap.add_argument('--break', dest='breaks', action='append', default=None,
                    help=f'symbol or 0xADDR to log (repeatable; default {", ".join(DEFAULT_BREAKS)})')
    ap.add_argument('--field', action='append', default=[], help='extra PLW field OFF[:SIZE] for both players (hex)')
    ap.add_argument('--all-objects', action='store_true', help='log char_set3 for every object, not only the two players')
    ap.add_argument('--json', action='store_true', help='one JSON object per line')
    args = ap.parse_args(argv)

    import pcsx2dbg
    d = pcsx2dbg.DebugServer()
    if not d.status()['paused']:
        d.call('pause')
        d.wait_paused()
    plw = PLW0 + PLW_SIZE * args.player
    forward = 8 if rd(d, plw + 0x1B6, 1)[0] else 4
    words = parse_input(args.input, forward)
    breaks = resolve(args.breaks or DEFAULT_BREAKS)
    fields = [parse_field(s) for s in args.field]

    def emit(row):
        if args.json:
            print(json.dumps(row), flush=True)
        elif row.get('header'):
            print(f"# player {row['player']} W={row['plw']:06X} turbo level {row['turbo_level']} period "
                  f"{row['turbo_period']} input {' '.join(row['input'])}", flush=True)
        elif 'event' in row:
            print(f"      F{row['f']:4d} {row['event']} a0={row['a0']:06X} ra={row['ra']:06X} "
                  f"a1={row['a1']:#x} a2={row['a2']:#x}", flush=True)
        elif 'error' in row:
            print(f"# {row['error']} at F{row['f']}", flush=True)
        else:
            print(fmt_frame(row), flush=True)

    run(d, words, args.frames, breaks, fields, args.player, args.all_objects, emit)


if __name__ == '__main__':
    main()
