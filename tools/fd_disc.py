"""Frame data, disc layer: the ELF tables and AFS files framedata reads (D55).

ELF reads (elf_u16/elf_u32), the character roster (NAMES, from up_name 0x38AE30), animation and
hit file tables (pl_tbl_tbl/pl_hit_tbl), ATKBOX field decoding (atk_extras) and the hit_back,
damage and knockdown tables. No labels, no timing. Output is disc-derived: never commit it."""
import functools, struct
from charset_calls import elf_offset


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


@functools.lru_cache(None)
def _elf():
    return open(ELF, "rb").read()


def elf_u32(addr):
    d = _elf()
    o = elf_offset(d, addr)
    return struct.unpack_from("<I", d, o)[0] if 0 <= o <= len(d) - 4 else 0


def elf_u16(addr):
    """Raises on an address outside the file: a wrong table address must not read garbage."""
    d = _elf()
    o = elf_offset(d, addr)
    if not 0 <= o <= len(d) - 2:
        raise ValueError(f"elf_u16: 0x{addr:X} outside the ELF")
    return struct.unpack_from("<H", d, o)[0]


def u32(d, o):
    return struct.unpack_from("<I", d, o)[0]


def box(d, o):
    return struct.unpack_from("<4h", d, o)


HIT_BACK_KIND = 0x3C71B0  # s8[63][2]: (hit, guard) -> hit_back_tbl row, indexed by ATKBOX+0x09


HIT_BACK_TBL = 0x3C7DB0   # u32[52] -> s16 per-frame pushback lists, -1 terminated


HS_TIMER_TBL = 0x381450   # u8[35][4]: (hit attacker, hit defender, guard attacker, guard defender) per ATKBOX+0x10


def hitstop(lv, guard):
    """Attacker hitstop for ATKBOX+0x10 = lv (hs_timer_set src/dm.c: row lv, +2 when def+0x187 is guard; lv < 0 = none).
    Rows 0..31 are (lv, lv, lv, lv); 32..34 differ (32 guard 4, 33 guard 31, 34 defender-only 12)."""
    if lv < 0:
        return 0
    return elf_u32(HS_TIMER_TBL + 4 * lv) >> (16 if guard else 0) & 0xFF


@functools.lru_cache(None)
def stun_tables():
    """Stun frames per ATKBOX+0x09 value: (hit, guard). pl_dm01/pl_dm11 run hit_back_sub
    each frame until the list hits -1, so stun = list length (standing; UNVERIFIED +-1)."""
    out = []
    for st in range(63):
        r = []
        for g in (0, 1):
            k = struct.unpack("b", bytes([elf_u16(HIT_BACK_KIND + 2 * st) >> (8 * g) & 0xFF]))[0]
            if k < 0:
                raise ValueError(f"stun_tables: negative hit_back kind {k} for 0x{st:X}")
            a = elf_u32(HIT_BACK_TBL + 4 * k)
            n = 0
            while elf_u16(a + 2 * n) < 0x8000:
                n += 1
                if n > 1000:
                    raise ValueError(f"stun_tables: no -1 end in list 0x{a:X}")
            r.append(n)
        out.append(tuple(r))
    return out


def atk_extras(a):
    """Per-hit values from one 32-byte ATKBOX (D59; src/dm.c, matched):
    stun: piyo_calc 0x148380: s8 +0x0C, -1 = none, 0 = level & 0x7F for kind 0/1 (0 for kind 2/3 or
      level bit 0x80); added to defender +0x19E on hit, x120% on a counter hit.
    guard_damage: damage_set 0x148620 guard path: s8 +0x1A, 0 = level & 0x7F, < 0 = none (None);
      standing guard with no groove modifier: halved (g - g/2), /4 for kind 2, min 1; subtracted
      from defender +0x1A9.
    meter: sp_point_set 0x14BD40: s8 +0x11, -1 = 0, 0 = default by kind (kind 0: first hit
      2/4/6 by attacker strength +0x142, later combo hits 2, guarded 1; kind 1: 4 / 2 / 1; kind 2/3
      0); super_add(atk, pt * 2), so gauge units (+0x1E2) are pt * 2; hit_first is [L, M, H]."""
    lv, kind = a[8], a[0x13]
    raw = struct.unpack_from("b", a, 0x0C)[0]
    if raw == -1:
        stun = 0
    elif raw == 0:
        stun = lv & 0x7F if not lv & 0x80 and kind in (0, 1) else 0
    else:
        stun = raw & 0xFF
    g = struct.unpack_from("b", a, 0x1A)[0]
    if g < 0:
        guard = None
    else:
        g = (g or lv) & 0x7F
        g -= g * 100 // 2 // 100
        if kind == 2:
            g //= 4
        guard = g or 1
    pt = struct.unpack_from("b", a, 0x11)[0]
    if pt == -1:
        meter = {"hit_first": [0, 0, 0], "hit_combo": 0, "guard": 0}
    elif pt == 0:
        first = {0: [4, 8, 12], 1: [8, 8, 8]}.get(kind)
        meter = {"hit_first": first or [0, 0, 0], "hit_combo": 4 if first else 0, "guard": 2 if first else 0}
    else:
        meter = {"hit_first": [pt * 2] * 3, "hit_combo": pt * 2, "guard": pt * 2}
    return {"stun": stun, "stun_counter": stun * 120 // 100, "guard_damage": guard, "meter": meter}


PL_PIYO_TBL = 0x3D0480  # u8[48]: starting stun threshold per character (pl_type_set -> PLW+0x19F)


ATCK_LEVEL_TBL = 0x3C88C0  # u8[128][32]: base damage / 100 by (ATKBOX+0x08 & 0x7F, PLW+0x1DD)


DM_BOUND_TBL = 0x3C7E80   # u8[.][2]: (fall, bounce) dm_vector_tbl index per ATKBOX+0x0A (dm_rate_set)


DM_VECTOR_TBL = 0x3C7FB0  # s32[.][4]: vel_x, acc_x, vel_y, acc_y


DAMAGE_TBL = 0x3CFEF0     # u8 by def+0x187: kind-1 anim set by dm_down_init
