#!/usr/bin/env python3
"""Dump per-character animation frames with hurtboxes and attack boxes.

Reads the character's files straight from the AFS archives (see tools/afs.py) using the
tables in the ELF: pl_tbl_tbl (animation file) and pl_hit_tbl (hitbox file), 48 entries
each. Layouts (evidence in NOTES.md "Character data files"):
  anim file: u32[0] -> u32 kind_off[]; kind_off[k] -> u32 frame_off[no]; frames are 20-byte
             PL_FRAME records at base + frame_off (pl_char_set 0x1A31F0, pl_char_move 0x1A3110)
  hit file:  u32[1] -> 8-byte hurt sets; u32[2] -> u32[5] tables: head, body, foot boxes
             (HITBOX), table 3 (unknown, PLW+0x16C), ATKBOX[] (32 bytes) (pl_type_set 0x272A10)
Output is derived from the disc: write it under assets/ (gitignored), never commit it.

Usage: framedata.py <char 0..47 | code e.g. RYU> [kind]"""
import struct, sys
sys.path.insert(0, "tools")
from afs import entry

ELF = "disc/SLUS_202.46"
PL_TBL_TBL, PL_HIT_TBL = 0x3CC1B0, 0x3CC210
# chr_id -> code from up_name (0x38AE30, Japanese naming) and US name. Index == TU plNN
# (move names in each TU confirm several: pl08 barcelona_set, pl0a psy_hand, pl20 trnp, pl2f delta).
NAMES = [("RYU", "Ryu"), ("KEN", "Ken"), ("CHU", "Chun-Li"), ("GUI", "Guile"), ("ZAN", "Zangief"),
         ("DHA", "Dhalsim"), ("HON", "E. Honda"), ("BLA", "Blanka"), ("BAL", "Vega (claw)"),
         ("SAG", "Sagat"), ("VEG", "M. Bison (dictator)"), ("SAK", "Sakura"), ("CAM", "Cammy"),
         ("GOU", "Akuma"), ("MOR", "Morrigan"), ("RY2", "Evil Ryu"), ("KYO", "Kyo"), ("IOR", "Iori"),
         ("TER", "Terry"), ("RYO", "Ryo"), ("MAI", "Mai"), ("KIM", "Kim"), ("GEE", "Geese"),
         ("YAM", "Yamazaki"), ("RAI", "Raiden"), ("RUG", "Rugal"), ("VIC", "Vice"), ("BEN", "Benimaru"),
         ("YUR", "Yuri"), ("KIN", "King"), ("NAK", "Nakoruru"), ("IO2", "Orochi Iori"),
         ("BIS", "Balrog (boxer)"), ("DAN", "Dan"), ("JOE", "Joe"), ("EAG", "Eagle"), ("MAK", "Maki"),
         ("KSK", "Kyosuke"), ("ATH", "Athena"), ("CHA", "Chang"), ("TOD", "Todoh"), ("ROK", "Rock"),
         ("HIB", "Hibiki"), ("HAO", "Haohmaru"), ("YUN", "Yun"), ("SGK", "Shin Akuma"),
         ("GOD", "Ocean/God Rugal"), ("ROL", "Rolento")]


def elf_u16(addr):
    d = open(ELF, "rb").read()
    phoff, = struct.unpack_from("<I", d, 0x1C)
    off, va = struct.unpack_from("<II", d, phoff + 4)
    return struct.unpack_from("<H", d, addr - va + off)[0]


def u32(d, o):
    return struct.unpack_from("<I", d, o)[0]


def box(d, o):
    return struct.unpack_from("<4h", d, o)


def main():
    a = sys.argv[1].upper()
    ch = int(a) if a.isdigit() else [c for c, _ in NAMES].index(a)
    print(f"# {ch:#04x} {NAMES[ch][0]} {NAMES[ch][1]}")
    only = int(sys.argv[2]) if len(sys.argv) > 2 else None
    anim = entry(elf_u16(PL_TBL_TBL + ch * 2))
    hit = entry(elf_u16(PL_HIT_TBL + ch * 2))

    hurtsets = u32(hit, 4)
    tbls = [u32(hit, u32(hit, 8) + 4 * i) for i in range(5)]  # head, body, foot, ?, atk

    kind_tbl = u32(anim, 0)
    kinds = []
    o = kind_tbl
    while o < kind_tbl + 4 * 64 and (not kinds or o < min(kinds)):
        kinds.append(u32(anim, o))
        o += 4
    starts = sorted(set(kinds)) + [min(u32(anim, s) for s in set(kinds))]
    for k, ks in enumerate(kinds):
        if only is not None and k != only:
            continue
        if ks in kinds[:k]:
            print(f"kind {k}: same table as kind {kinds.index(ks)}")
            continue
        end = min(s for s in starts if s > ks)
        for no in range((end - ks) // 4):
            fo = u32(anim, ks + 4 * no)
            print(f"kind {k} no {no} @{fo:#x}")
            for i in range(256):
                f = anim[fo + 20 * i: fo + 20 * i + 20]
                if len(f) < 20:
                    break
                tm, fl, b2, b3, spr, snd, hs, ai, b10, b11, b12, gd, b14 = struct.unpack_from("<bBbbhhBBBBBbB", f)
                hi = hit[hurtsets + 8 * hs: hurtsets + 8 * hs + 8]
                parts = []
                for p, name in enumerate(("head", "body", "foot")):
                    if hi[p]:
                        parts.append(f"{name}{box(hit, tbls[p] + 8 * hi[p])}")
                line = f"  {i:2d} t={tm:3d} fl={fl:02x} spr={spr:#x} grd={gd:2d} hurt={hs}:{' '.join(parts) or '-'}"
                if snd != -1:
                    line += f" snd={snd}"
                if ai:
                    a = hit[tbls[4] + 32 * ai: tbls[4] + 32 * ai + 32]
                    line += (f"\n       ATK {ai}: box={box(a, 0)} lv={a[8]:#x} hitstop={struct.unpack_from('b', a, 0x10)[0]}"
                             f" kind={a[0x13]} grd_at={struct.unpack_from('b', a, 0x1A)[0]} raw={a[8:].hex(' ')}")
                print(line)
                if fl & 0x40:  # terminal frame (held)
                    break
                if fl & 0x80:  # next record is a jump: u32 offset from the anim base
                    print(f"  -> loop to @{u32(anim, fo + 20 * (i + 1)):#x}")
                    break


main()
