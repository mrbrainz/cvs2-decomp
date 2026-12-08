#!/usr/bin/env python3
"""P224: the arcade runs that earn stages 8 and 9 by play (docs/native-port.md "Stages 8 and 9").

  python3 port/tools/arcade_bot.py check --bin BIN --out DIR      # make -C port stageunlocktest
  python3 port/tools/arcade_bot.py play 8 --bin BIN --out DIR [--seeds 1-20] [--from SAVE_DIR]
  python3 port/tools/arcade_bot.py play 9 --bin BIN --out DIR --from DIR_OF_PLAY_8/save

check replays port/tests/pads/unlock/st08.pad from an empty save folder and st09.pad from the save that leaves, on the
game alone (no pipe, no test aid), and reads the saved unlock byte CS_Option_Work+0x1F (1, then 3). Then it boots again
from that save, walks the training mode stage select and starts a fight on 8 and on 9; an empty save offers neither.

play makes such a pad: a player program (Bot) reads the fighters' state through pad_pipe.c, which cannot write memory,
and holds P1's pad. It plays Ryu, C groove, SINGLE MATCH, with the options of OPTIONS; run 8 wants four super finishes
and no Finest KO (Akuma or Rugal), run 9 one Finest KO (Shin Akuma or God Rugal). Seeds are tried until one beats the
boss; DIR/pad.txt is the script. A change that moves the fights (RNG, load timing) breaks the pads: play them again.
"""
import argparse
import os
import pathlib
import random
import shutil
import struct
import subprocess
import sys
ROOT = pathlib.Path(__file__).resolve().parents[2]


class Game:
    """The game with its pads driven from here (pad_pipe.c): read() looks at memory, step() sets the pads and runs a frame."""
    def __init__(self, binary, out, save, env=()):
        self.dir = pathlib.Path(out).resolve()
        self.dir.mkdir(parents=True, exist_ok=True)
        for n in ('pipe.in', 'pipe.out'):
            (self.dir / n).unlink(missing_ok=True)
            os.mkfifo(self.dir / n)
        e = game_env(save, '1:0:1')
        e.update(PORT_PAD_PIPE='pipe', **dict(env))
        self.log = open(self.dir / 'run.log', 'w')
        self.proc = subprocess.Popen([str(pathlib.Path(binary).resolve())], cwd=self.dir, env=e, stdin=subprocess.DEVNULL,
                                     stdout=self.log, stderr=subprocess.STDOUT)
        self.rd = open(self.dir / 'pipe.out')
        self.wr = open(self.dir / 'pipe.in', 'w')
        hello = self.rd.readline().split()
        self.sym = {k: int(v, 16) for k, v in (t.split('=') for t in hello[1:])}
        self.runs = []                     # (flip, mask) whenever the pad changes
        self.flip = int(self.rd.readline().split()[1])

    def read(self, addr, n):
        if isinstance(addr, str):
            addr = self.sym[addr]
        self.wr.write('r %x %x\n' % (addr, n))
        self.wr.flush()
        return bytes.fromhex(self.rd.readline().strip())

    def step(self, mask=0):
        if (self.runs[-1][1] if self.runs else 0) != mask:
            self.runs.append((self.flip, mask))
        self.wr.write('p %x 0\n' % mask)
        self.wr.flush()
        line = self.rd.readline()
        if not line:
            raise SystemExit('the game ended at flip %d (exit %s), see %s' % (self.flip, self.proc.wait(), self.dir / 'run.log'))
        self.flip = int(line.split()[1])

    def quit(self):
        self.wr.write('q\n')
        self.wr.flush()
        self.proc.wait()

    def script(self):
        out, runs = [], self.runs + [(self.flip, 0)]
        for (a, m), (b, _) in zip(runs, runs[1:]):
            if m:
                out.append('%d:%x:%d:0' % (a, m, b - a))
        return ','.join(out)


def game_env(save, pad):
    """The player's game (desktop saves) without a window; no PORT_* setting of the caller's and no test aid."""
    e = {k: v for k, v in os.environ.items() if not k.startswith('PORT_')}
    e.update(PORT_HEADLESS='1', PORT_NO_PACE='1', PORT_FIXED_CLOCK='1', PORT_BOOT_STRICT='1', PORT_BOOT_PAST_TITLE='1',
             PORT_BOOT_FRAMES='4000000', PORT_SAVE_FLOW='desktop', PORT_SAVE_LOG='1', PORT_BOOT_PAD=pad,
             PORT_SAVE_DIR=str(pathlib.Path(save).resolve()), PORT_DISC_DIR=str(ROOT / 'disc/PS2'))
    if os.environ.get('PORT_GPU'):                             # the renderer does not change the game
        e['PORT_GPU'] = os.environ['PORT_GPU']
    return e


UP, RIGHT, DOWN, LEFT, START = 0x10, 0x20, 0x40, 0x80, 8
BTN = {'LP': 0x8000, 'MP': 0x1000, 'HP': 0x800, 'LK': 0x4000, 'MK': 0x2000, 'HK': 0x200}   # the default button config
OK = BTN['LK']
CANCEL = BTN['MK']
DIRS = {'1': DOWN | LEFT, '2': DOWN, '3': DOWN | RIGHT, '4': LEFT, '5': 0, '6': RIGHT, '7': UP | LEFT, '8': UP, '9': UP | RIGHT}
MOVES = {'hadou': '2*2 3*2 6*2 6{b}*2', 'shoryu': '6*2 2*2 3*2 3{b}*3', 'super': '2*2 3*2 6*2 2*2 3*2 6*2 6{b}*3',
         'sweep': '2HK*3', 'cmksuper': '2*2 3*2 6*2 2MK*3 3*2 6*2 6{b}*4 5{b}*1',
         'throw': '6HP*3', 'fwd': '6*8', 'jumpin': '9*3 5*24 5HK*4', 'cmkhadou': '2MK*4 2*2 3*2 6*2 6{b}*3'}

# mode select -> OPTION MODE -> GAME OPTION: DIFFICULTY lowest, TIME LIMIT none, ROUNDS (1P SINGLE) 1, exit; the cursor is
# back on ARCADE MODE. The game saves these options, so the second run starts with them.
OPTIONS = {684: DOWN, 714: DOWN, 744: RIGHT, 794: OK, 944: OK, 1040: LEFT, 1056: LEFT, 1072: DOWN, 1088: RIGHT, 1104: DOWN,
           1120: LEFT, 1140: CANCEL, 1160: OK, 1300: CANCEL, 1320: OK}
OPTIONS_END = 1430


class Pl:
    """What a player sees of a fighter (include/fields/PLW.txt)."""
    def __init__(self, g, slot):
        b = g.read(g.sym['player_work'] + 0x5D0 * slot, 0x5D0)
        h = lambda o: struct.unpack_from('<h', b, o)[0]
        self.raw = b
        self.r0, self.r1, self.r2, self.step = b[4:8]
        self.x, self.y, self.vit, self.vmax, self.gauge = h(0x3E), h(0x42), h(0x144), h(0x148), h(0x1E2)
        self.char, self.dizzy, self.inv = b[1], b[0x19A], b[0x140] or b[0x141]


class Bot:
    def __init__(self, g, finest, seed, say=print):
        self.g, self.finest, self.say = g, finest, say
        self.rnd = random.Random(seed)
        self.plan, self.last, self.oy, self.clock, self.wait = [], None, 0, 0, 0

    def do(self, name, right, button=''):
        for t in MOVES[name].format(b=button).split():
            t, n = t.split('*')
            m = DIRS[t[0]] | (BTN[t[1:]] if t[1:] else 0)
            self.plan += [m if right else (m & ~0xA0) | (m & RIGHT) << 2 | (m & LEFT) >> 2] * int(n)
        return self.plan.pop(0)

    def fight(self, me, op):
        right = me.x < op.x
        finest = self.finest and not self.s[0x14C]
        done = not self.finest and self.s[0x14A] >= 4 or self.finest and not finest
        gap, vy, self.oy = abs(op.x - me.x), op.y - self.oy, op.y
        back, back_down = (LEFT if right else RIGHT), (LEFT if right else RIGHT) | DOWN
        busy = me.r1 != 0 or me.r2 in (3, 5, 7, 8, 9, 10, 12)
        if me.r1 != 0:
            self.plan = []
        if self.plan:
            return self.plan.pop(0)
        hit = op.r1 in (1, 3)
        attacking = op.r1 == 0 and op.r2 in (5, 7, 8)
        guard = back if op.y > 10 else back_down
        if busy or op.vit < 0 or me.vit < 0 or op.r1 > 3:
            return guard if me.r1 == 1 or attacking else 0
        low = op.vit < (op.vmax * 30 // 100 if finest and me.gauge >= 168 else op.vmax * 14 // 100)
        r = self.rnd.random()
        want = me.gauge >= (168 if finest else 56)
        if not self.finest and op.r2 == 8 and op.r1 == 0 and op.vit < op.vmax * 4 // 10 and self.s[0x100] < 5:
            return guard                                           # a super KO on a super is a Finest KO
        if not done and want and low and not op.inv and not hit and self.clock < 9000:
            b = 'HP' if finest else 'LP'
            special = op.r1 == 0 and op.r2 in (7, 8)
            if special and op.y < 60 or not finest and (op.dizzy or attacking and op.y < 30 and 90 < gap < 200
                                                             or op.r2 == 3 and vy < 0 and 5 < op.y < 45 and gap < 220):
                return self.do('cmksuper' if gap < 70 and op.y < 10 else 'super', right, b)
            if not finest and gap < 80 and op.y < 10 and r < (.5 if attacking else .12):
                return self.do('cmksuper', right, b)
            if me.vit > me.vmax // 3 and self.clock < 9000:                              # with little vitality left, just win
                return guard if attacking or op.y > 10 or r > .06 or gap < (110 if finest else 75) else self.do('fwd', right)
        if op.r1 == 1 and op.dizzy and gap > 60:
            return RIGHT if right else LEFT
        if hit:
            return back_down
        if op.r2 == 3 or op.y > 15:                                # in the air
            if gap < 75 and vy < 0 and 20 < op.y < 90:
                return self.do('shoryu', right, 'HP')
            return back
        if attacking:
            if op.r2 != 8 and gap < 85 and op.step > 0 and r < .25:
                if gap < 75 and me.gauge >= (56 if done else 112) and not finest:
                    return self.do('cmksuper', right, 'LP')
                return self.do('sweep' if gap > 45 else 'shoryu', right, 'HP')
            return back_down
        if gap < 80 and me.gauge >= (56 if done else 112) and not finest and r < .10:
            return self.do('cmksuper', right, 'LP')
        if gap < 55 and op.r2 in (0, 1, 2, 6, 10, 11) and r < .6:
            return self.do('throw', right)
        if gap < 85 and r < .20:
            return self.do('sweep' if r < .08 else 'cmkhadou', right, 'LP')
        if gap > 170 and r < .08:
            return self.do('hadou', right, 'LP' if r < .03 else 'HP')
        if 120 < gap < 170 and r < .04:
            return self.do('jumpin', right)
        if 85 <= gap and r < .16:
            return self.do('fwd', right)
        return back_down

    def frame(self):
        """The pad for this frame."""
        g, s = self.g, self.g.read('Sys', 0x200)
        self.s = s
        f = g.flip
        key = (s[0:4], s[0x100], s[0x106], s[0x111], s[0x11E], s[0x148], s[0x14A], s[0x14C], s[0x17A], s[0x17C], s[0x176], s[0x179])
        if key != self.last:
            p = Pl(g, 0)
            gp = struct.unpack_from('<i', p.raw, 0x530)[0] + struct.unpack_from('<i', p.raw, 0x4E4)[0]
            self.say(f, 'sys', *s[0:4], 'stage', s[0x100], 'won', s[0x106], s[0x111], 'mid', s[0x11E], 'boss', s[0x148],
                     'fin', s[0x14A], s[0x14C], s[0x17A], s[0x17C], 'unl', s[0x176], s[0x179], 'gp', gp,
                     '543', p.raw[0x543], '545', p.raw[0x545], '54B', hex(p.raw[0x54B]), 'op', Pl(g, 1).char, 'bg', g.read('stage_type', 1)[0])
            self.last = key
        tap = f % 20 < 2
        if f == 550:
            o = g.read('CS_Option_Work', 0x50)
            self.set_options = (o[0], o[1], o[0x40]) != (0, 3, 0)
        if s[0] == 1:
            return START if tap and s[1] in (1, 5) and f > 550 else 0
        if s[0] == 3 and f < OPTIONS_END and self.set_options:
            return OPTIONS.get(f, 0) or OPTIONS.get(f - 1, 0)
        if s[0] == 3:                                             # mode select: arcade, SINGLE MATCH
            if s[1] == 4:
                self.wait += 1
                return DOWN if self.wait in (40, 41, 60, 61) else OK if self.wait in (80, 81) else 0
            return OK if tap and s[1] < 4 else 0
        if s[0] != 2:
            return 0
        me, op = Pl(g, 0), Pl(g, 1)
        if s[1] == 1 and s[2] == 2 and me.r0 == 1 and op.r0 == 1 and me.r1 < 4 and op.r1 < 4:
            self.clock += 1
            return self.fight(me, op)
        self.plan, self.clock = [], 0
        return OK if tap else 0


PADS = ROOT / 'port/tests/pads/unlock'


def fresh(path, src=None):
    shutil.rmtree(path, ignore_errors=True)
    (path / 'save').mkdir(parents=True)
    if src:
        shutil.copytree(src, path / 'save', dirs_exist_ok=True)
    return path / 'save'


def saved_unlocks(log):
    """CS_Option_Work+0x1F in the last save of a run (host_save.c PORT_SAVE_LOG), or None."""
    lines = [x for x in pathlib.Path(log).read_text(errors='replace').splitlines() if x.startswith('[save] save kind 0 -> 0 ')]
    return bytes.fromhex(lines[-1].split()[-1])[0x1F] if lines else None


def play(a):
    lo, _, hi = a.seeds.partition('-')
    for seed in range(int(lo), int(hi or lo) + 1):
        out = pathlib.Path(a.out).resolve()
        save = fresh(out, a.src)
        g = Game(a.bin, out, save)
        with open(out / 'bot.txt', 'w') as log:
            bot = Bot(g, a.stage == 9, seed, lambda *t: print(*t, file=log))
            result, started = 'no end', False
            while g.flip < 90000:
                mask, s = bot.frame(), bot.s
                started |= s[0] == 2
                if started and s[0] == 1:
                    result = 'ended'
                    break
                if started and s[0] == 2 and s[2] == 3:
                    result = 'lost'
                    break
                if s[0] == 2 and s[2] == 2 and s[0x148] and s[0x148] != a.stage - 7:
                    result = 'the other boss'
                    break
                if s[0] == 2 and s[2] == 4 and not s[0x176]:
                    result = 'no final boss'
                    break
                g.step(mask)
        g.step()
        g.quit()
        (out / 'pad.txt').write_text(g.script() + '\n')
        got = saved_unlocks(out / 'run.log')
        print('seed %d: %s at flip %d, stage %d, saved unlocks %s' % (seed, result, g.flip, bot.s[0x100], got), flush=True)
        if result == 'ended' and got and got & 1 << a.stage - 8:
            return 0
    return 1


def replay(binary, out, pad, src=None):
    save = fresh(out, src)
    text = pad.read_text().strip()
    last = text.split(',')[-1].split(':')
    e = game_env(save, text)
    e['PORT_BOOT_FRAMES'] = str(int(last[0]) + int(last[2]) + 60)
    with open(out / 'run.log', 'w') as log:
        subprocess.run([str(pathlib.Path(binary).resolve())], cwd=out, env=e, stdin=subprocess.DEVNULL, stdout=log, stderr=log)
    if 'stopped at frame %s (frame limit); 0 holes' % e['PORT_BOOT_FRAMES'] not in (out / 'run.log').read_text(errors='replace'):
        sys.exit('arcade_bot: %s did not run to its end, see %s' % (pad.name, out / 'run.log'))
    return save, saved_unlocks(out / 'run.log')


def offered(binary, out, src, pick=None):
    """The stages training mode's stage select offers from a save folder; with pick, the fight is started on it."""
    g = Game(binary, out, fresh(out, src))
    tap = lambda m, rest: [g.step(m if i < 2 else 0) for i in range(rest)]
    stage = lambda: g.read('stage_type', 1)[0]
    while g.flip < 561:
        g.step()
    tap(START, 20)
    tap(START, 110)
    tap(DOWN, 45)
    tap(OK, 270)                                                  # TRAINING MODE; STAGE SELECT comes first
    seen = []
    for _ in range(12):
        seen.append(stage())
        tap(UP, 12)
    if pick is not None:
        while stage() != pick:
            if g.flip > 3000:
                sys.exit('arcade_bot: stage %d cannot be picked, offered: %s' % (pick, seen))
            tap(UP, 12)
        live = lambda: all((p.r0, p.r1) == (1, 0) and p.vit > 0 for p in (Pl(g, 0), Pl(g, 1)))
        while g.flip < 6000 and not live():                       # groove, characters, ratios, round start
            tap(OK, 60)
        seen = (stage(), live())
    g.quit()
    return seen


def check(a):
    out, bad = pathlib.Path(a.out).resolve(), 0

    def want(what, got, ok):
        nonlocal bad
        bad += not ok
        print('%-4s %s: %s' % ('ok' if ok else 'FAIL', what, got), flush=True)
    none = offered(a.bin, out / 'empty', None)
    want('an empty save offers', sorted(set(none)), set(none) == set(range(12)) - {8, 9})
    save, got = replay(a.bin, out / 'st08', PADS / 'st08.pad')
    want('st08.pad saves the unlock byte', got, got == 1)
    save, got = replay(a.bin, out / 'st09', PADS / 'st09.pad', save)
    want('st09.pad saves the unlock byte', got, got == 3)
    both = offered(a.bin, out / 'next', save)
    want('the next boot offers', sorted(set(both)), set(both) == set(range(12)))
    for n in (8, 9):
        if n in both:
            got = offered(a.bin, out / ('fight%d' % n), save, n)
            want('a training fight on stage %d, both fighters free' % n, got, got == (n, True))
    return bad != 0


def main(argv=None):
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = p.add_subparsers(dest='cmd', required=True)
    c, q = sub.add_parser('check'), sub.add_parser('play')
    q.add_argument('stage', type=int, choices=(8, 9))
    q.add_argument('--seeds', default='1-20')
    q.add_argument('--from', dest='src')
    for x in (c, q):
        x.add_argument('--bin', required=True)
        x.add_argument('--out', required=True)
    a = p.parse_args(argv)
    return play(a) if a.cmd == 'play' else check(a)


if __name__ == '__main__':
    sys.exit(main())
