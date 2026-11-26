#!/usr/bin/env python3
"""P87: generate the stage and groove sweep pad scripts for the recomp probe (port/recomp/sweep/*.pad).

Each script boots to VS MODE > SINGLE MATCH, picks one stage and one groove for both players, takes Ryu (P1) vs
Kyo (P2) at their default cursors, and plays round 1 until the timer runs out (VS timer 999, about 4,800 flips).
Pad format (port/recomp/probe.cpp parse_pad_script): flip:buttons(hex):frames[:port]; no port = both pads.

Menu facts (screens from the recomp probe, 2026-11-24, try/scratch/p87/walk):
- Mode select: Right, Right from ARCADE MODE reaches VS MODE; Down, Down picks SINGLE MATCH.
- Stage select starts at RANDOM (stage_type 0x3F2564 = 11). esel_sel_stg 0x2E5970 steps stage_type for each
  player whose lever moved (Up = -1 mod 12) and skips stages missing from the mask 0xCFF | 0x100 (Sys+0x179 bit 0)
  | 0x200 (Sys+0x179 bit 1) (0x2E59A8..0x2E59C0). Stages 8 and 9 are locked with this save, so P1-only Up presses
  give RANDOM -> 10 -> 7 -> 6 -> 5 -> 4 -> 3 -> 2 -> 1 -> 0.
- Groove select: Down steps C -> A -> P -> S -> N -> K for both players.
Each super attempt is sent for both facings, since rolls switch sides. Fight input goes to P1 only (port 0), except P2 (port 1) attacks in the defence cycles so parry (P) and just
defend (K) have something to catch.
"""
import argparse
import sys
from pathlib import Path

UP, DOWN, LEFT, RIGHT, START = 0x10, 0x40, 0x80, 0x20, 0x8
SQ, CR, TR, CI = 0x8000, 0x4000, 0x1000, 0x2000   # Square = LP, Cross = LK (roll); Triangle, Circle: other attacks
HP, HK = 0x400, 0x200                              # L1, R2: holding them starts the S charge (ef_tame_set at the
                                                   # L1+R2 step of a 27-pair sweep, try/scratch/p87/charge.pad); roll on
                                                   # Square+Cross runs pl_escape_vc
GROOVES = "CAPSNK"
STAGE_UPS = {10: 1, 7: 2, 6: 3, 5: 4, 4: 5, 3: 6, 2: 7, 1: 8, 0: 9}   # stage_type -> P1 Up presses from RANDOM
LOCKED_STAGES = (8, 9)
FIGHT_AFTER = 1200       # handicap confirm -> fight input (Osaka: confirm 1460, ROUND 1 at about 2450)
CYCLES = 82              # 60 flips each: about 4,900 flips, past the round 1 time-out
STOP_FLIP = 8000


def menu(stage, groove):
    ev = [(596, START, 2), (622, START, 1), (684, RIGHT, 2), (704, RIGHT, 2), (729, CR, 1),
          (1000, DOWN, 2), (1020, DOWN, 2), (1045, CR, 1)]
    t = 1150
    for _ in range(STAGE_UPS[stage]):
        ev.append((t, UP, 1, 0))
        t += 16
    ev.append((t + 14, CR, 1))
    t += 104                                                 # groove select is up about 70 flips after the stage
    for _ in range(GROOVES.index(groove)):
        ev.append((t, DOWN, 2))                              # both players, one step each
        t += 12
    ev += [(t + 14, CR, 1), (t + 74, CR, 1), (t + 174, CR, 1)]   # groove, character (defaults), handicap
    return ev, t + 174 + FIGHT_AFTER


def mechanic(groove, f):
    """Groove-specific action at flip f (P1). Returns events and length in flips."""
    if groove in "CAN":                                      # roll (A: also custom-combo activation HP+HK)
        ev = [(f, SQ | CR, 2, 0)]
        if groove == "A":
            ev.append((f + 30, HP | HK, 2, 0))
        if groove == "N":
            ev += [(f + 30, RIGHT, 2, 0), (f + 34, RIGHT, 20, 0)]   # run
        return ev
    if groove == "S":                                        # charge (hold HP+HK from neutral), then dodge
        return [(f + 10, HP | HK, 40, 0), (f + 54, SQ | CR, 2, 0)]
    return [(f, RIGHT, 2, 0), (f + 4, RIGHT, 20, 0)]         # P, K: run (tap, release, hold forward)


def defence(groove, f, attempt):
    """P2 walks in and attacks; P1 parries (P: tap forward), just-defends (K: tap back) or blocks (hold back)."""
    ev = [(f, LEFT, 24, 1), (f + 26, TR, 2, 1)]
    hit = f + 26 + 2 + attempt % 6                           # tap offset sweeps the expected impact window
    if groove == "P":
        ev.append((hit, RIGHT, 1, 0))
    elif groove == "K":
        ev.append((hit, LEFT, 1, 0))
    else:
        ev.append((f + 20, LEFT, 20, 0))
    return ev


def fight(groove, f):
    ev = []
    for c in range(CYCLES):
        k = c % 8
        if k == 7 or (c >= CYCLES // 2 and k == 5):        # super: QCF, QCF + LP for either facing (rolls
            for fwd in (RIGHT, LEFT):                        # pass through the opponent, so sides change)
                for b in (DOWN, DOWN | fwd, fwd, DOWN, DOWN | fwd, fwd | SQ):
                    ev.append((f, b, 3, 0))
                    f += 3
                f += 12
            f += 12
            continue
        if k == 3:
            ev += mechanic(groove, f)
        elif k in (2, 6):
            ev += defence(groove, f, c // 4)
        else:
            ev += [(f, RIGHT, 30, 0), (f + 32, TR, 3, 0), (f + 42, CI, 3, 0), (f + 52, DOWN | CI, 3, 0)]
        f += 60
    return ev


def swap_roles(ev):
    """P2 plays P1's part: ports swapped, Left and Right mirrored (P2 starts on the right, facing left)."""
    out = []
    for e in ev:
        f, b, d = e[:3]
        b = (b & ~(LEFT | RIGHT)) | (LEFT if b & RIGHT else 0) | (RIGHT if b & LEFT else 0)
        out.append((f, b, d, 1 - e[3]) if len(e) > 3 else (f, b, d))
    return out


def match_script(stage, groove, round2, round3, cycles=CYCLES):
    """P95: a three-round single match. Round 1 P1 attacks (P2 defends as in the sweep), round 2 the roles swap so
    P2 takes it, round 3 P1 attacks again. round2/round3 are the flips the fight input of those rounds starts at
    (after the previous round's win pose; read from a first run's state trace)."""
    global CYCLES
    ev, start = menu(stage, groove)
    saved, CYCLES = CYCLES, cycles
    try:
        r1 = [e for e in fight(groove, start) if e[0] < round2 - 120]
        r2 = [e for e in swap_roles(fight(groove, round2)) if e[0] < round3 - 120]
        r3 = fight(groove, round3)
    finally:
        CYCLES = saved
    lines = []
    for e in ev + r1 + r2 + r3:
        f, b, d = e[:3]
        lines.append(f"{f}:{b:x}:{d}" + (f":{e[3]}" if len(e) > 3 else ""))
    return ",".join(lines) + "\n"


def script(stage, groove):
    lines = []
    ev, start = menu(stage, groove)
    for e in ev + fight(groove, start):
        f, b, d = e[:3]
        lines.append(f"{f}:{b:x}:{d}" + (f":{e[3]}" if len(e) > 3 else ""))
    return ",".join(lines) + "\n"


def plan():
    """Nine selectable stages; grooves cycle C, A, P, S, N, K so each groove gets at least one fight."""
    stages = sorted(STAGE_UPS)
    return [(s, GROOVES[i % len(GROOVES)]) for i, s in enumerate(stages)]


# Coverage markers (first-hit bodies in a CVS2_BOOT_COVERAGE log, flips from CVS2_BOOT_COVERAGE_FROM on).
SUPER = ("pl_super_set",)                                   # 0x2745F0, every groove's super start
ROUND_END = ("pl00_win",)                                   # 0x1C2930, Ryu's win pose (P1 always wins round 1)
MECHANICS = {
    "C": ("pl_escape_vc",),                                 # 0x2BE740 roll
    "A": ("pl_escape_vc",),
    "P": ("blocking_set", "pl_fstepe_sd"),                  # 0x14A100 parry, 0x2BDF60 P dash step
    "S": ("pl_sake_vc", "ef_tame_set"),                     # 0x2BE1F0 dodge, 0x2C6340 charge
    "N": ("pl_escape_vc", "pl_bdash_set"),                  # roll, 0x271640 back dash
    "K": ("jd_set", "ef_ikari_set"),                        # 0x14A940 just defend, 0x2C5250 rage
}


def first_hits(cov, from_flip):
    hits = {}
    for line in Path(cov).read_text().splitlines():
        flip, name = line.split()[:2]
        base = name.rsplit("_0x", 1)[0]
        if int(flip) >= from_flip and base not in hits:
            hits[base] = int(flip)
    return hits


def report(a_dir, b_dir, from_flip=2400):
    """Table for a sweep: A = coverage-probe records (+ <name>.cov), B = plain-probe records of the same pads."""
    import subprocess
    root = Path(__file__).resolve().parents[1]
    ok = True
    for stage, groove in plan():
        name = f"st{stage:02x}_{groove}"
        cmp = subprocess.run([sys.executable, str(root / "port/tools/determinism.py"), "compare", "--frames",
                              str(Path(a_dir) / name), str(Path(b_dir) / name)], capture_output=True, text=True)
        same = cmp.returncode == 0 and "frame hashes match" in cmp.stdout
        logs = "".join((Path(d) / name / "probe.log").read_text(errors="replace") for d in (a_dir, b_dir))
        bad = [w for w in ("FIRST UNIMPLEMENTED", "STALL") if w in logs]
        hits = first_hits(Path(a_dir) / f"{name}.cov", from_flip)
        need = SUPER + ROUND_END + MECHANICS[groove]
        missing = [n for n in need if n not in hits]
        row_ok = same and not bad and not missing
        ok &= row_ok
        print(f"{name}: {'ok' if row_ok else 'FAIL'}  A/B {'match' if same else 'DIFFER'}"
              f"  round end {hits.get('pl00_win', '-')}  super {hits.get('pl_super_set', '-')}"
              f"  {' '.join(f'{n} {hits.get(n, chr(45))}' for n in MECHANICS[groove])}"
              + (f"  {' '.join(bad)}" if bad else "") + (f"  missing {' '.join(missing)}" if missing else ""))
    return ok


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--out", type=Path, default=Path(__file__).resolve().parents[1] / "port/recomp/sweep")
    ap.add_argument("--report", nargs=2, type=Path, metavar=("A_DIR", "B_DIR"),
                    help="check a recorded sweep instead of writing pads")
    ap.add_argument("--match", nargs=4, metavar=("STAGE", "GROOVE", "ROUND2", "ROUND3"),
                    help="P95: write one three-round match pad (stage as hex, e.g. 05) to --out (a .pad file)")
    args = ap.parse_args()
    if args.match:
        st, g, r2, r3 = args.match
        args.out.write_text(match_script(int(st, 16), g, int(r2), int(r3)))
        print(args.out)
        return
    if args.report:
        sys.exit(0 if report(*args.report) else 1)
    args.out.mkdir(parents=True, exist_ok=True)
    for stage, groove in plan():
        p = args.out / f"st{stage:02x}_{groove}.pad"
        p.write_text(script(stage, groove))
        print(p)


if __name__ == "__main__":
    main()
