"""Frame data, timing layer: startup/active/recovery/advantage per animation (D55).

frame_numbers turns a frame list into timings; the *_total sims, kyo_path and super_freeze_path
step individual handlers for code-driven moves (CODE_DRIVEN, filled by _code_driven); knockdown
exits and super-freeze records. Uses the disc layer only (D63-D66 replace the sims with
measurements from the matched C)."""
import struct
from afs import entry
from fd_disc import DAMAGE_TBL, DM_BOUND_TBL, DM_VECTOR_TBL, NAMES, PL_HIT_TBL, PL_TBL_TBL, elf_u16, elf_u32, hitstop, stun_tables, u32


def hs_steps(summ, hs, i, guard):
    """Attacker frames that still play during the hitstop of a box connecting on record i's first frame (D68).
    pl_move0 0x268620 spends each hitstop frame in hs_char_move 0x1A3090, which runs pl_char_move only while the
    current record's frame_attr[1] has bit 0x01 (hs[j][0]); char_set3 reloads frame_attr on every record change, so
    stepping stops on the first record without it. A 0x40 hold record is never stepped (pl_char_move). Measured on the
    native harness: Ryu far HP (records 3, 4 have the bit) steps 6 of its 14 hitstop frames (try/scratch/d63)."""
    h = hitstop(hs[i][1], guard)
    steps, j, left = 0, i, summ[i][0] & 0xFF or 256
    for _ in range(h):
        if not hs[j][0] or summ[j][1] & 0x40:
            break
        steps += 1
        left -= 1
        if not left:
            if summ[j][1] & 0x80 or j + 1 >= len(summ):
                break
            j += 1
            left = summ[j][0] & 0xFF or 256
    return steps


END_FRAMES = 2  # frames from entering the 0x40 hold record to the first actionable frame


def frame_numbers(summ, stun, code=None, hs_rec=None, exit_frames=END_FRAMES):
    """startup/active/recovery from the frame list, and advantage if the first active
    frame connects (docs/mechanics.md "Hitstun / blockstun / pushback", timing).
    recovery/total add END_FRAMES: the 0x40 hold record is entered at t, the player acts
    2 frames later (matches the wiki recovery for 34 of 37 Ryu/Terry/Sagat normals). Hitstop
    freezes both sides equally (pl_move0 vs pl_dm_init0 + pl_dm_init1; guard's pl_dm_init2
    waits one frame more, which cancels hit's extra pl_dm02 frame, so hit == block).
    adv = hit_back list length + ADV_EXTRA - remaining attacker frames (from the asm trace).
    boxes: one entry per attack box change, with the advantage if that box is the one that
    connects on its first frame; new_hit marks where the move can hit again (pl_ck_sub:
    def+0x19D != ATKBOX+0x0E; damage_set stores 0x0E & 0x7F, hit_type_clr clears it on a
    frame without a box). adv_*_last = the last hit, for a combo where every hit connects.
    code: CODE_DRIVEN override for timing the frame list alone does not give.
    exit_frames: frames from entering the hold record to the first actionable frame (END_FRAMES; 1 for a move whose
    handler steps before it tests frm_flags, SAME_FRAME_EXIT, D73): the attacker's remaining frames shrink with it.
    hs_rec: per summ record (frame_attr[1] & 1, ATKBOX+0x10 hitstop level), from fd_export; the attacker frames hs_char_move
    plays during hitstop (hs_steps) come off the remaining frames, separately for hit and block. Not applied to a
    code-driven timeline (its records are not the stored list)."""
    if code and "timeline" in code:
        summ, hs_rec = code["timeline"], None
    if code and "rec0" in code:
        summ = [(code["rec0"], *summ[0][1:])] + summ[1:]
    total = code.get("total") if code else None
    jump = bool(code and code.get("jump"))
    if not summ or (summ[-1][1] & 0xC0 == 0x80 and total is None and not jump):
        return None
    t = 0
    act = []
    for i, (tm, fl, ai, st, kd, _, grp) in enumerate(summ):
        # a jump normal's handler does not end on (s8)frm_flags < 0, so its 0x80 record plays out (pl_char_move
        # 0x1A3110 jumps only when that record's timer runs out) with its box live (D73, native harness: 14 jump
        # normals 4-7 frames longer active, all 516 measured equal); ground handlers end on entering it
        if fl & 0xC0 and total is None and not (jump and fl & 0xC0 == 0x80):
            break
        if ai:
            act.append((t, t + tm, st, kd, ai, grp, i))
        if fl & 0xC0 and not (jump and fl & 0xC0 == 0x80):
            break
        t += tm
        if fl & 0xC0:
            break
    if total is not None:
        t = total - END_FRAMES
    if not act or t <= 0 or act[0][2] >= 63:
        return None
    s0, e0, st, kd = act[0][0], min(act[-1][1], t), act[0][2], act[0][3]
    if code and code.get("act_end"):  # sim: a box record held past its frame count
        e0 = max(e0, code["act_end"])
    def played(i):  # (hit, block) attacker frames played during hitstop, box on record i (hs_steps)
        if not hs_rec or jump:
            return 0, 0
        return hs_steps(summ, hs_rec, i, False), hs_steps(summ, hs_rec, i, True)
    hs_hit, hs_blk = played(act[0][6])
    hs, gs = stun[st]
    early = END_FRAMES - exit_frames  # D73: the attacker acts this many frames sooner
    rem = t - s0 - ADV_EXTRA - early
    if jump:  # deepest jump-in: the box connects on the last airborne frame L - 1
        rem = -1  # pl_land_set (wait_timer 0): pl_mv032 acts on L + 1 = suki exit at L
    # startup_community: frames before the first active frame (SuperCombo convention; D58)
    n = {"startup": s0 + 1, "startup_community": s0, "active": e0 - s0, "recovery": t - e0 + exit_frames, "total": t + exit_frames,
         "str": st, "hitstun": hs, "blockstun": gs, "adv_hit": hs - rem + hs_hit, "adv_block": gs - rem + hs_blk, "adv_counter": None}
    air = code.get("air_btn") if code else None

    def hit_str(bst, bkd):  # dm_set_h_back (hit only): airborne attacker (+0x157) -> 0x20 / 0
        return (0x20 if air == 0 else 0) if air is not None and bst < 3 and bkd == 0 else bst
    hs = stun[hit_str(st, kd)][0]
    n["hitstun"], n["adv_hit"] = hs, hs - rem + hs_hit
    if st < 3 and kd == 0 and air is None:  # dm_set_h_back: counter hit (def+0x15F) -> str 0x22 + st
        n["adv_counter"] = stun[0x22 + st][0] - rem + hs_hit
    elif air is not None and st < 3 and kd == 0:  # 0x20 / 0 then go through the counter switch
        n["adv_counter"] = (hs if air == 0 else stun[0x22][0]) - rem + hs_hit
    if hs_hit or hs_blk:
        n["hitstop_played"] = {"hit": hs_hit, "block": hs_blk}
    boxes, prev = [], None
    for b0, b1, bst, bkd, ai, grp, i in act:
        if prev and prev[4] == ai and prev[1] == b0:
            prev = (b0, b1, bst, bkd, ai, grp)
            continue  # same box continues
        new = prev is None or prev[1] != b0 or grp & 0x80 or (prev[5] & 0x7F) != grp
        if bst < 63:
            r = -1 if jump else t - b0 - ADV_EXTRA - early
            ph, pb = played(i)
            boxes.append({"frame": b0 + 1, "atk": ai, "str": bst, "new_hit": bool(new),
                          "adv_hit": stun[hit_str(bst, bkd)][0] - r + ph, "adv_block": stun[bst][1] - r + pb})
            if ph or pb:
                boxes[-1]["hitstop_played"] = {"hit": ph, "block": pb}
        prev = (b0, b1, bst, bkd, ai, grp)
    n["hits"] = sum(x["new_hit"] for x in boxes)
    n["boxes"] = boxes
    last = [x for x in boxes if x["new_hit"]][-1:] or [None]
    n["adv_hit_last"] = last[0] and last[0]["adv_hit"]
    n["adv_block_last"] = last[0] and last[0]["adv_block"]
    if jump:  # lands when the jump arc does: no total; landing recovery 0 (pl_land_set)
        n["recovery"], n["total"] = 0, None
    if code:
        n["code"] = code["why"]
    return n



ADV_EXTRA = 1   # defender: list + terminator frame + exit frames, net of the attacker's END_FRAMES


# D73: handlers that call pl_char_move before testing frm_flags < 0 (e.g. pl2c_nml_p05 0x2560B0) exit on the frame
# pl_char_move (0x1A3110) enters the 0x40 hold record and sets frm_flags = -1, one frame before the generic handlers
# (pl_atck_move 0x298EA0, pl_suki_move 0x29A010 test first, then step: END_FRAMES). The move is 1 frame shorter and the
# attacker acts 1 frame sooner (advantage +1). Handler = the plNN_atck / plNN_spN step table entry for the step on the
# move's exit frame, from the native harness logs (try/fd_measure, D64); on those logs every move-first handler ends
# without a visible hold frame (47 moves) and every test-first one with it (651). Moves not measured keep END_FRAMES
# (UNVERIFIED where their handler is move-first).
SAME_FRAME_EXIT_BY_HANDLER = {
    ((2, 2, 34),): 'pl02_sp36',
    ((6, 2, 36),): 'pl06_sp48',
    ((8, 2, 38),): 'pl08_sp93',
    ((15, 3, 2),): 'pl0f_nml_p03',
    ((36, 2, 5), (36, 2, 6), (36, 2, 7)): 'pl24_sp01',
    ((36, 3, 11),): 'pl24_nml_k02',
    ((37, 2, 39),): 'pl25_sp73',
    ((38, 3, 2),): 'pl26_nml_p02',
    ((38, 3, 30),): 'pl26_nml_k02',
    ((39, 2, 12), (39, 2, 13), (39, 2, 14)): 'pl27_sp11',
    ((39, 3, 2), (39, 3, 3)): 'pl27_nml_p02',
    ((39, 3, 8), (39, 3, 9)): 'pl27_nml_k02',
    ((39, 3, 30),): 'pl27_sit_p02',
    ((40, 3, 5),): 'pl28_nml_p02',
    ((40, 3, 11), (40, 3, 30)): 'pl28_nml_k02',
    ((40, 3, 14),): 'pl28_sit_p02',
    ((42, 2, 10), (42, 2, 11), (42, 2, 12)): 'pl2a_sp01',
    ((42, 2, 17), (42, 2, 18), (42, 2, 19)): 'pl2a_sp17',
    ((42, 2, 39),): 'pl2a_sp75',
    ((42, 2, 57),): 'pl2a_sp63',
    ((42, 3, 4),): 'pl2a_nml_p02',
    ((42, 3, 9),): 'pl2a_nml_k02',
    ((43, 2, 30),): 'pl2b_sp54',
    ((43, 3, 9),): 'pl2b_nml_k03',
    ((43, 3, 11),): 'pl2b_nml_k02',
    ((44, 2, 15), (44, 2, 16), (44, 2, 17)): 'pl2c_sp01',
    ((44, 2, 22),): 'pl2c_sp53',
    ((44, 3, 0), (44, 3, 1)): 'pl2c_nml_p05',
    ((44, 3, 2), (44, 3, 3)): 'pl2c_nml_p02',
    ((44, 3, 11),): 'pl2c_nml_k03',
    ((44, 3, 17),): 'pl2c_sit_k02',
    ((44, 3, 30),): 'pl2c_nml_k02',
}
SAME_FRAME_EXIT = {k: h for ks, h in SAME_FRAME_EXIT_BY_HANDLER.items() for k in ks}


def land_frame(vy, ay, start=2):
    """First frame (1-based) a pl_rate_add_y + land_pos_ck loop starting at `start` lands
    (pos_y + frame byte 0x0B < ground_y; byte 0x0B is 0 in the records used here)."""
    y, f = 0, start
    while True:
        y += vy
        vy += ay
        if vy < 0 and y >> 16 < 0:
            return f
        f += 1


class _Anim:
    """pl_char_set / pl_char_move stepper over a character's anim records (kind, no)."""

    def __init__(self, ch, kind, no):
        self.anim = entry(elf_u16(PL_TBL_TBL + ch * 2))
        self.ks = u32(self.anim, u32(self.anim, 0) + 4 * kind)
        self.act_end = None
        self.set(no)

    def seen(self, f, held_box=False):  # code-driven arcs may keep a 0x40 attack box out
        if self.anim[self.cur + 9] and (held_box or self.b3 != 0xFF):
            self.act_end = f

    def set(self, no):  # pl_char_set
        self.setr(u32(self.anim, self.ks + 4 * no))

    def setr(self, o):
        r = self.anim[o:o + 20]
        self.cur, self.b2, self.b3 = o, struct.unpack("b", r[0:1])[0], r[1]
        self.b0 = struct.unpack("b", r[3:4])[0]  # frm_03

    def move(self):  # char_move
        anim = self.anim
        if anim[self.cur + 1] & 0x40:
            self.b3 = 0xFF
            return
        self.b2 -= 1
        if self.b2:
            return
        nxt = self.cur + 20
        self.setr(u32(anim, nxt) if self.b3 & 0x80 else nxt)
        if anim[self.cur + 1] & 0x40:
            self.b3 = 0xFF


def syoryu_total(ch, kind, no, vx, vy, ax, ay, land):
    """pl00_sp00..sp03 + pl_suki_move frame-step: sp01 leaves on the first frame whose record
    has frm_03 (byte 3) == 0, sp02 = pl_rate_add until vel_x == 0, sp03 = pl_rate_add_y until
    land_pos_ck, then pl_char_set(2, land) and pl_char_move in the same frame; pl_suki_move
    exits when frm_flags < 0. Returns (exit frame = total (END_FRAMES convention), last frame with a box)."""
    a = _Anim(ch, kind, no)
    y, step, f = 0, 1, 1
    while f < 300:
        a.seen(f)
        f += 1
        if step == 1:
            step += a.b0 == 0
        elif step == 2:
            vx += ax
            y += vy
            vy += ay
            step += vx == 0
        elif step == 3:
            y += vy
            vy += ay
            if y >> 16 < 0:
                step = 4
                a.set(land)
        elif a.b3 & 0x80:
            return f, a.act_end
        a.move()
    return None, None


def guile_hop_total(ch, kind, no, vx, vy, ay, land):
    """pl03_nml_k05/k06 + pl_suki_move: k05 = char_move, then jump (vel/acc set) once the
    record has frm_03 != 0; k06 = char_move + pl_rate_add until vel_y < 0 and land_pos_ck,
    then pl_char_set(3, land) without a move; pl_suki_move exits on frm_flags < 0."""
    a = _Anim(ch, kind, no)
    y, step, f = 0, 5, 1
    while f < 300:
        a.seen(f)
        f += 1
        if step == 5:
            a.move()
            step += a.b0 != 0
        elif step == 6:
            a.move()
            y += vy
            vy += ay
            if vy < 0 and y >> 16 < 0:
                step = 4
                a.set(land)
        elif a.b3 & 0x80:
            return f, a.act_end
        else:
            a.move()
    return None, None


def sakura_total(ch, kind, no, vy, land):
    """pl0b_sp10..sp13 (Shououken): sp11 = char_move, then slide (frm_03 < 0) or jump once
    frm_03 > 0 (vel_y by strength, acc_y -0x6000); sp12 = acc_y -0x5000 once falling,
    pl_rate_add_y, on land_pos_ck pl_char_set(2, land) without a move, else char_move;
    sp13 = exit on frm_flags < 0, else char_move."""
    a = _Anim(ch, kind, no)
    y, ay, step, f = 0, -0x6000, 1, 1
    while f < 300:
        a.seen(f)
        f += 1
        if step == 1:
            a.move()
            if a.b0 > 0:
                step = 2
        elif step == 2:
            if vy < 0:
                ay = -0x5000
            y += vy
            vy += ay
            if y >> 16 < 0:
                step = 3
                a.set(land)
            else:
                a.move()
        elif a.b3 & 0x80:
            return f, a.act_end
        else:
            a.move()
    return None, None


def dan_total(ch, kind, no, vx, vy, ax, ay):
    """pl21_sp00..sp03 + pl_suki_move (Koryuken): like syoryu_total, but sp03 only char_moves
    while frm_03 == 0 (the frm_03 = 1 record holds in the air) and landing sets no anim."""
    a = _Anim(ch, kind, no)
    y, step, f = 0, 1, 1
    while f < 300:
        a.seen(f)
        f += 1
        if step == 1:
            step += a.b0 == 0
        elif step == 2:
            vx += ax
            y += vy
            vy += ay
            step += vx == 0
        elif step == 3:
            y += vy
            vy += ay
            if y >> 16 < 0:
                step = 4
                continue
            if a.b0 != 0:
                continue
        elif a.b3 & 0x80:
            return f, a.act_end
        a.move()
    return None, None


def sagat_total(ch, kind, no, vx, vy, ax, ay, land):
    """pl09_sp00..sp05 (Tiger Uppercut): sp01 = char_move, leave once frm_03 != 0; sp02 =
    leave on frm_03 == 0, char_move; sp03 = if vel_x < 0 stop x, else pl_rate_dir, char_move;
    sp04 = pl_rate_dir, on land_pos_ck pl_char_set(2, land) without a move, else char_move;
    sp05 = exit on frm_flags < 0, else char_move."""
    a = _Anim(ch, kind, no)
    y, step, f = 0, 1, 1
    while f < 300:
        a.seen(f)
        f += 1
        if step == 1:
            a.move()
            step += a.b0 != 0
            continue
        if step == 2:
            step += a.b0 == 0
        elif step == 3:
            if vx < 0:
                step = 4
            else:
                vx += ax
                y += vy
                vy += ay
        elif step == 4:
            y += vy
            vy += ay
            if y >> 16 < 0:
                step = 5
                a.set(land)
                continue
        elif a.b3 & 0x80:
            return f, a.act_end
        a.move()
    return None, None


def joe_total(ch, kind, no, vx, vy, ax, ay):
    """pl22_sp00..sp03 + pl_suki_move: sp01 = char_move, leave on frm_03 == 0; sp02 =
    pl_rate_dir, on vel_x <= 0 leave and clear frm_03, char_move only while frm_03 == 0;
    sp03 = pl_rate_add_y, on land_pos_ck frm_time = 1 + char_move, else char_move only
    while frm_03 == 0 and falling."""
    a = _Anim(ch, kind, no)
    y, step, f = 0, 1, 1
    while f < 300:
        a.seen(f)
        f += 1
        if step == 1:
            a.move()
            step += a.b0 == 0
            continue
        if step == 2:
            vx += ax
            y += vy
            vy += ay
            if vx <= 0:
                step, a.b0 = 3, 0
            if a.b0 != 0:
                continue
        elif step == 3:
            y += vy
            vy += ay
            if y >> 16 < 0:
                step, a.b2 = 4, 1
            elif a.b0 != 0 or vy >= 0:
                continue
        elif a.b3 & 0x80:
            return f, a.act_end
        a.move()
    return None, None


def terry_total(ch, kind, no, vy, trace=None):
    """pl12_sp20..23 + pl_suki_move: move then jump on frm_03 == 0; move +
    pl_rate_add until vel_y <= 0, set apex anim 2/0xE; move + rate_y until
    landing, set 2/0xF without moving it that frame. Horizontal offsets do not
    affect timing. Returns (total, act_end)."""
    a = _Anim(ch, kind, no)
    y, step, f = 0, 1, 1
    while f < 300:
        if trace is not None:
            trace.append(a.anim[a.cur + 9])
        a.seen(f, held_box=True)
        f += 1
        if step == 1:
            a.move()
            step += a.b0 == 0
        elif step == 2:
            a.move()
            y += vy
            vy -= 0x6000
            if vy <= 0:
                step = 3
                a.set(0xE)
        elif step == 3:
            a.move()
            y += vy
            vy -= 0x6000
            if y >> 16 < 0:
                step = 4
                a.set(0xF)
        elif a.b3 & 0x80:
            return f, a.act_end
        else:
            a.move()
    return None, None


def god_rugal_total(ch, kind, no, vy, acc, strength, trace=None):
    """D81: God Rugal's Destroyer Cutter, pl2e_sp3_tbl 0x391BB0 = sp30, sp31, sp32, pl_suki_move, sp34. As
    rugal_total, except that sp30 gives H vy 0x50000 with acc -0x4000 (L/M acc -0x6000), and sp31 at the apex sends H
    to 2/0x4D (vy 0x48000, acc -0x4000, step 4: pl2e_sp34 rises until vy <= 0, then step 2 without a new animation)."""
    a = _Anim(ch, kind, no)
    y, step, f = 0, 1, 1
    while f < 300:
        if trace is not None:
            trace.append(a.anim[a.cur + 9])
        a.seen(f, held_box=True)
        f += 1
        if step == 1:
            if a.b0 == 0:
                y += vy
                vy += acc
                if vy <= 0:
                    if strength == 2:
                        step, vy, acc = 4, 0x48000, -0x4000
                        a.set(0x4D)
                    else:
                        step = 2
                        a.set(0x11 + strength)
        elif step == 4:
            y += vy
            vy += acc
            if vy <= 0:
                step = 2
        elif step == 2:
            y += vy
            vy += acc
            if (y >> 16) + struct.unpack_from("b", a.anim, a.cur + 11)[0] < 0:
                step = 3
                a.set(0x14 + strength)
        elif a.b3 & 0x80:
            return f, a.act_end
        a.move()
    return None, None


def dhalsim_slide_total(strength, vx, trace=None):
    """D74: Dhalsim's crouching kicks without back held, pl05_sk_tbl 0x38C8E8 = pl05_sit_k00, pl_atck_move,
    pl05_sit_k02. sit_k02 moves the animation (3/0x21 + strength, looping), then while frm_03 is set adds vel_x
    (acc -0x10000); once vel_x < 0 it sets 3/0x24 + strength, which pl_atck_move plays to its end."""
    a = _Anim(5, 3, 0x21 + strength)
    step, f = 2, 1
    while f < 300:
        if trace is not None:
            trace.append(a.anim[a.cur + 9])
        a.seen(f)
        f += 1
        if step == 2:
            a.move()
            if a.b0 != 0:
                vx -= 0x10000
            if vx < 0:
                step = 1
                a.set(0x24 + strength)
        elif a.b3 & 0x80:
            return f, a.act_end
        else:
            a.move()
    return None, None


def rugal_total(ch, kind, no, vy, strength, trace=None):
    """pl19_sp30..32 + pl_suki_move (Genocide Cutter). sp31 tests frm_03
    before moving; apex and landing animations both move in their set frame."""
    a = _Anim(ch, kind, no)
    y, step, f = 0, 1, 1
    while f < 300:
        if trace is not None:
            trace.append(a.anim[a.cur + 9])
        a.seen(f, held_box=True)
        f += 1
        if step == 1:
            if a.b0 == 0:
                y += vy
                vy -= 0x6000
                if vy <= 0:
                    step = 2
                    a.set(0x11 + strength)
        elif step == 2:
            y += vy
            vy -= 0x6000
            if (y >> 16) + struct.unpack_from("b", a.anim, a.cur + 11)[0] < 0:
                step = 3
                a.set(0x14 + strength)
        elif a.b3 & 0x80:
            return f, a.act_end
        a.move()
    return None, None


def terry_crack_total(ch, kind, no, vy, trace=None):
    """pl12_sp30..32 + pl_suki_move: char_move then takeoff; char_move +
    pl_jump_sub until landing, set 2/0x13 without moving that new anim."""
    a = _Anim(ch, kind, no)
    y, step, f = 0, 1, 1
    while f < 300:
        if trace is not None:
            trace.append(a.anim[a.cur + 9])
        a.seen(f, held_box=True)
        f += 1
        if step == 1:
            a.move()
            step += a.b0 == 0
        elif step == 2:
            a.move()
            y += vy
            vy -= 0x8000
            if (y >> 16) + struct.unpack_from("b", a.anim, a.cur + 11)[0] < 0:
                step = 3
                a.set(0x13)
        elif a.b3 & 0x80:
            return f, a.act_end
        else:
            a.move()
    return None, None


def kyo_path(first=None, second=None):
    """Uninterrupted pl10_spb0..5 / pl_suki_move, flat ground, no contact.

    first: invocation-frame where cmd_63214p_check returns 1 (not raw motion
    start); checker runs before the handler. second: frame of forward+P trigger
    (lever 4, trigger 0x100), read inside spb2 after char_move. None = no input.
    Frame 1 is spb0's pl_char_set. See docs/chardata.md session 40.
    """
    if any(v is not None and (not isinstance(v, int) or v < 2) for v in (first, second)):
        raise ValueError("input frames must be integers >= 2, or None")
    a = _Anim(16, 2, 0xF)
    step, count, pending, y, vx, vy = 1, 0, False, 0, 0, 0
    trace, events = [], []
    for f in range(1, 301):
        if f > 1:
            # cmd_dokutuika_ck: first input may latch before the frm_03 gate.
            if f == first and not pending and count == 0:
                pending = True
                events.append((f, "63214+P accepted"))
            if step in (1, 2, 6) and a.b3 & 0x80:
                return {"inputs": {"63214p_result_frame": first,
                                   "forward_p_trigger_frame": second},
                        "extensions": count, "events": events,
                        **frame_numbers([], stun_tables(),
                                        {"why": "explicit input path (pl10_spb0..5)",
                                         "total": f, "act_end": a.act_end,
                                         "timeline": _box_timeline(16, trace)})}
            if step in (1, 2):
                a.move()
                if step == 1 and a.b0 == -1 and pending:
                    pending, count, step = False, 1, 2
                    a.set(0x56)
                    events.append((f, "set 2/0x56"))
                elif step == 2:
                    if f == second and not pending:
                        pending = True
                        events.append((f, "forward+P latched"))
                    if a.b0 != 0 and count == 1 and pending:
                        pending, count, step = False, 2, 3
                        a.set(0x57)
                        events.append((f, "set 2/0x57"))
            elif step == 3:
                a.move()
                if a.b0 != 0:
                    step, vx, vy = 4, 0x40000, 0x70000
                    events.append((f, "takeoff"))
            elif step == 4:
                # pl_jump_sub = pl_rate_add + pure land_pos_ck; no clamp.
                y += vy
                vy -= 0x6000
                vx -= 0x8000
                if vx == 0:
                    step = 5
                a.move()
            elif step == 5:
                y += vy
                vy -= 0x6000
                a.move()
                if (y >> 16) + struct.unpack_from("b", a.anim, a.cur + 11)[0] < 0:
                    step, y = 6, 0
                    a.set(0x58)
                    events.append((f, "land; set 2/0x58"))
            else:
                a.move()
        trace.append(a.anim[a.cur + 9])
        a.seen(f, held_box=True)
    raise RuntimeError("Kyo path did not finish in 300 frames")


KNOCKDOWN_187 = {0x0C: 12, 0x0D: 13, 0x0E: 14, 0x12: 18, 0x15: 21, 0x18: 24, 0x1A: 26, 0x1E: 30}
# ATKBOX+0x0D -> def+0x187 for a grounded defender (dm_set_nml_jmp__536 0x3814E0) and its pl_dm_init0_jmp__2264
# 0x3922E0 entry. 0x186 = 4 (pl_dm40..45), only the first anim differs: 0x12 dm_set_dkihon -> 18 dm_down;
# 0x18 dm_set_pdown -> 24 dm_dpsy; 0x0E dm_set_ashi -> 14 dm_ashi -> dm_down (D76); 0x0D dm_set_down -> 13 dm_down0
# (anim dm_down0_tbl[def+0x18B] while 0x18B <= 0xF, else damage_tbl[13]); 0x15 dm_set_fdown -> 21 dm_dfire
# (fire_set: elem_kind + effect only); 0x1A dm_set_guru -> 26 dm_guru (D77). 0x0C dm_set_tobi: ATKBOX+0x13 != 0
# -> dm_set_down (13, see knockdown_kind), else 12 dm_tobi (0x186 = 3, pl_dm30/31: fall, exit on landing).
# 0x1E dm_set_sleep -> 30 dm_sleep (0x186 = 7, pl_dm70/71: 0x1E ticks, then pl_dm44/45 with down_timer + 8).
DM_DOWN0_TBL = 0x3CFF30  # u8[16] by def+0x18B: dm_down0's first anim


def knockdown_kind(a):
    """def+0x187 for ATKBOX a on a grounded defender, or None (no knockdown/launch model). dm_set_tobi 0x147F30
    goes to dm_set_down when ATKBOX+0x13 (kind) != 0 (fresh defender: no dizzy, vital >= 0, down_flag 0)."""
    kind = KNOCKDOWN_187.get(a[0x0D])
    return 13 if kind == 12 and a[0x13] else kind


def s8(v):
    return (v + 0x80 & 0xFF) - 0x80


def _u8_tbl(base, i):
    return elf_u32(base + (i & ~3)) >> 8 * (i & 3) & 0xFF


def dm_vector(launch, i):
    """dm_rate_set 0x26F610's (vel_y, acc_y) for def+0x18B = launch: i 0 the launch, 1 the bounce."""
    o = DM_VECTOR_TBL + 16 * (elf_u16(DM_BOUND_TBL + (2 * launch + i & ~1)) >> 8 * (2 * launch + i & 1) & 0xFF)
    return [struct.unpack("<i", struct.pack("<I", elf_u32(o + 4 * k)))[0] for k in (2, 3)]


def knockdown_exit(dch, launch, ground_time, kind, quick_rise=False, height=0):
    """Defender dispatches of pl_dm40..45 (0x186 = 4: dm_down / dm_dpsy) up to and including
    the one that calls move1_exit_set; dispatch 1 = pl_dm40 (+ pl_dm41 in the same call).
    41: fall (dm_rate_set 0) until land_pos_ck with vel_y < 0, anim 0x14, 6-tick timer (42);
    then dm_rate_set 1 + anim 0x15 bounce (43) until landing, ground timer 0x1B0 += 8, anim 0x16
    (44 counts it down, no move on the tick it ends), anim 0x19 get-up (45) exits on frm_flags < 0.
    Grounded defender on flat ground, no quick rise (down_esc_ck), no 0x1E7 +15 extension.
    Checked against the original MIPS (try/session51_wakeup.py, all 48 defenders x 2 kinds).
    quick_rise (training menu SAFE FALL): down_esc_ck fires on the first pl_dm42 dispatch
    (the earliest two-punch input, def +0x1E6 == 1); down_esc_set -> routine (0, 0xC): pl_mv0C0 lands and sets anim (0, 0x3E),
    pl_mv0C1 plays it until frm_flags < 0, pl_mv0C2 counts 0x1C = 6 and calls move1_exit_set.
    The pl_dm43 +15 option (TACTICAL RECOVERY) is ground_time + 15. Both checked by try/session52_quickrise.py.
    D77: kind 13 starts with dm_down0_tbl[launch] (launch <= 0xF). Kind 12 (dm_tobi, damage3): pl_dm30 sets
    frm_time 1 and dm_rate_set 0, pl_dm30/31 fall (pl_char_move only while vel_y < 0) and call move1_exit_set on
    the dispatch that lands with vel_y < 0. Kind 30 (dm_sleep, damage7): pl_dm70 sets timer 0x1E, pl_dm71 counts it
    and on 0 sets 0x186 = 4, step 4, down_timer + 8, then pl_dm44/45 as above. Neither runs pl_dm42/43, so
    quick_rise and the +15 option do not apply (knockdown_numbers gives the plain value).
    height (D65): 16.16 height above the ground the hit finds an already launched defender at (juggle_last)."""
    if kind == 13 and launch <= 0xF:
        anim = _u8_tbl(DM_DOWN0_TBL, launch)
    else:
        anim = _u8_tbl(DAMAGE_TBL, kind)
    a = _Anim(dch, 1, anim)
    lands = lambda: (y >> 16) + struct.unpack("b", a.anim[a.cur + 11:a.cur + 12])[0] < 0
    y, (vy, ay), step, t, g = height, dm_vector(launch, 0), 1, 0, s8(ground_time)
    if kind == 12:  # pl_dm30 + pl_dm31
        a.b2 = 1
        for f in range(1, 400):
            y += vy
            vy += ay
            if lands() and vy < 0:
                return f
            if vy < 0:
                a.move()
        raise AssertionError("tobi did not land")
    if kind == 30:  # pl_dm70 (dispatch 1), pl_dm71 x 0x1E; the last sets step 4
        step, g = 4, s8(g + 8)
        a.set(0x1B)
        f0 = 1 + 0x1E
    else:
        f0 = 0
    for f in range(f0 + 1, 400):
        if step in (1, 3):
            y += vy
            vy += ay
            if lands() and vy < 0:
                y = 0
                if step == 1:
                    step, t = 2, 6
                    a.set(0x14)
                else:
                    step, g = 4, s8(g + 8)  # down_timer is s8: 126 + 8 wraps negative, get-up at once (D77)
                    a.set(0x16)
            a.move()
        elif step == 2:
            if quick_rise:
                q = _Anim(dch, 0, 0x3E)
                q.move()
                n = 1
                while not q.b3 & 0x80:
                    q.move()
                    n += 1
                return f + 1 + n + 6
            a.move()
            t -= 1
            if t == 0:
                step, (vy, ay) = 3, dm_vector(launch, 1)
                a.set(0x15)
        elif step == 4:
            g -= 1
            if g <= 0:
                step = 5
                a.set(0x19)
            else:
                a.move()
        else:
            if a.b3 & 0x80:
                return f
            a.move()
    raise AssertionError("knockdown did not end")


def super_freeze_path(ch, base, strength):
    """Yuri pl1c_sp80..85 / Orochi Iori pl1f_sp70..75 + pl_suki_move, flat ground, no contact.

    Frames are the attacker's own invocation-frames (frame 1 = sp80/sp70 pl_char_set): its
    own 0x1A4 lets it dispatch throughout the freeze (pl_move_2 0x267BE8). Returns
    (total, act_end, trace, set_frame, release_frame). See docs/chardata.md session 45.
    """
    yuri = ch == 28
    tbl = 0x38FA20 if yuri else 0x3900A0  # pl1c_sp82_tbl / pl1f_sp72_tbl: (vel_x, vel_y)
    a = _Anim(ch, 2, base + strength)
    step, frozen, y, vx, ax, vy, ay = 1, False, 0, 0x80000, -0x8000, 0, 0
    s_frame = r_frame = None
    trace = []
    for f in range(1, 301):
        if f > 1:
            if step == 1:  # sp81/sp71: frm_03 != 0 sets own 0x1A4 before char_move
                if a.b0 != 0:
                    step, frozen, s_frame = 2, True, f
                a.move()
            elif step == 2:  # sp82/sp72: char_move first
                a.move()
                if a.b0 < 0:
                    step, ax, ay = 3, -0x8000, -0x6000
                    vx, vy = elf_u32(tbl + 8 * strength), elf_u32(tbl + 8 * strength + 4)
                else:
                    if a.b0 == 2:
                        a.b0, vx, ax = 0, 0x80000, -0x8000
                    if a.b0 == 0:
                        if frozen:  # clear 0x1A4, super_time_set
                            frozen, r_frame = False, f
                        vx += ax
                        if vx < 0:
                            vx = ax = 0
            elif step == 3:  # sp83/sp73: vel_x < 0 ends the slide; char_move either way
                if vx < 0:
                    step = 4
                else:
                    if a.b0 == 0:
                        y += vy
                        vy += ay
                    vx += ax
                a.move()
            elif step == 4:  # sp84 switches to 2/(0x35+str) when falling; sp74 keeps the anim
                y += vy
                vy += ay
                if vy < 0:
                    step = 5
                    if yuri:
                        a.set(0x35 + strength)
                a.move()
            elif step == 5:  # sp85/sp75: landing sets 2/(0x38|0x41 + str) without char_move
                y += vy
                vy += ay
                if (y >> 16) + struct.unpack_from("b", a.anim, a.cur + 11)[0] < 0:
                    step, y = 6, 0
                    a.set((0x38 if yuri else 0x41) + strength)
                elif a.b0 == 0:
                    a.move()
            else:  # pl_suki_move
                if a.b3 & 0x80:
                    return f, a.act_end, trace, s_frame, r_frame
                a.move()
        trace.append(a.anim[a.cur + 9])
        a.seen(f, held_box=True)
    raise RuntimeError("super path did not finish in 300 frames")


def _freeze_numbers(n, fz, ch):
    """Attach the explicit freeze record. Collision is skipped while either 0x1A4 is set
    (check 0x14611C); a hit during the 0x14D hold replaces it (hs_timer_set).
    Block advantage is kept for boxes after the later resume tick R+N+1: every hit or
    guard resets the defender to routine 1/1/0 step 0 (damage_set), pl_dm_init0 clears
    hb_step, so blockstun restarts per guarded hit; hs_timer_set gives both players the
    same hitstop on hit and guard (lv 2/4, ee_interp). Earlier boxes can land while the
    opponent is still held in its pre-freeze state (guardability unknown): null.
    The last box is dm_kind 0x12 (dm_set_dkihon -> 18 dm_down) or 0x18 (dm_set_pdown ->
    24 dm_dpsy): a knockdown (pl_dm40..45), so only adv_hit_last is given, from
    knockdown_exit per defender (exit dispatch D plays the role of hit_back length + 1, as
    pl_dm11 exits on the dispatch that reads the -1): adv = D - 2 - remaining frames (D68, knockdown_numbers);
    adv_hit_last = the minimum over the 48 defenders, all of them in n["knockdown"].
    Earlier boxes stay null (0x10/0x11 on an airborne defender go to dm_set_down, and
    whether every hit connects as hitstun is not simulated)."""
    n["freeze"] = fz
    late = fz["opponent_resume"]["opponent_first_at_release"]
    for b in n.get("boxes") or []:
        for key in ("adv_hit", "adv_counter"):
            if key in b:
                b[key] = None
        if b["frame"] <= late:
            b["adv_block"] = None
    for key in ("adv_hit", "adv_counter", "adv_hit_last"):
        if key in n:
            n[key] = None
    boxes = n.get("boxes") or [{}]
    n["adv_block"] = boxes[0].get("adv_block")
    last = [b for b in boxes if b.get("new_hit")][-1:]
    n["adv_block_last"] = last[0]["adv_block"] if last else None
    if not last:
        return
    k = knockdown_numbers(n, last[0], ch)
    if k:
        n["adv_hit_last"] = last[0]["adv_hit"] = k["adv_hit_last"]["min"]
        n["adv_hit_last_safe_fall"] = k["safe_fall"]["min"]
        n["adv_hit_last_tactical_recovery"] = k["tactical_recovery"]["min"]
        n["knockdown"] = k


def _atkbox(ch, ai):
    hit = entry(elf_u16(PL_HIT_TBL + ch * 2))
    atk = u32(hit, u32(hit, 8) + 16)
    return hit[atk + 32 * ai:atk + 32 * (ai + 1)]


def knockdown_numbers(n, box, ch, air_kind=None, height=0):
    """Knockdown advantage for one box (n["boxes"] entry) whose ATKBOX+0x0D knocks a grounded defender down
    (KNOCKDOWN_187; dm_set_nml_jmp__536 0x3814E0), or None. knockdown_exit gives D = the defender's dispatch that calls
    move1_exit_set, counted from the first one after hitstop. As on the hit path (pl_dm01 reads the -1 on dispatch
    L + 1, pl_dm02 exits on L + 2), the defender acts on the frame after D and the attacker on the frame after its
    first neutral flip, so adv = D - 2 - remaining, remaining = total - box frame - END_FRAMES - attacker frames played
    in hitstop (hs_steps). Native harness (D68, 2026-12-03, P2 = Kyo): Ryu shoryuken L/M/H hit +64/+53/+42 = KYO below,
    dispatch count 106 = knockdown_exit(Kyo). Per defender; the reported value is the minimum over all 48.
    Hitstop 0 (D65): dm_normal enters the reaction at once when both hitstop timers are 0, but dm_down_init, dm_down0
    and dm_sleep do not, so the defender still spends one pl_dm_init1 frame: one frame more for the attacker (Todoh
    2/28-30 and Yamazaki 2/101 on the harness). air_kind, height: a hit on a launched defender (juggle_last)."""
    a = _atkbox(ch, box["atk"])
    kind = air_kind or knockdown_kind(a)
    if kind is None or n.get("total") is None:
        return None
    rem = n["total"] - box["frame"] - END_FRAMES - (box.get("hitstop_played") or {}).get("hit", 0)
    rem -= not hitstop(s8(a[0x10]), False)
    by = {NAMES[d][0]: knockdown_exit(d, a[0x0A], a[0x1C], kind, height=height) - 2 - rem for d in range(len(NAMES))}
    qr = {NAMES[d][0]: knockdown_exit(d, a[0x0A], a[0x1C], kind, quick_rise=True, height=height) - 2 - rem
          for d in range(len(NAMES))}
    ext = {NAMES[d][0]: knockdown_exit(d, a[0x0A], a[0x1C] + 15, kind, height=height) - 2 - rem
           for d in range(len(NAMES))}
    if kind in (12, 30):  # no pl_dm42 (quick rise) or pl_dm43 (+15) on these paths
        qr = ext = by
    return {"reaction": {12: "dm_tobi", 13: "dm_down0", 14: "dm_ashi", 18: "dm_down", 21: "dm_dfire",
                         24: "dm_dpsy", 26: "dm_guru", 27: "dm_delec", 30: "dm_sleep"}[kind], "def_0x187": kind,
            "launch": a[0x0A], "ground_time": s8(a[0x1C]) + 8,
            "adv_hit_last": {"min": min(by.values()), "max": max(by.values()), "by_defender": by},
            "safe_fall": {"min": min(qr.values()), "max": max(qr.values()),
                          "grooves": "A N K (def +0x1E6)",
                          "input": "two punches on the first pl_dm42 tick (earliest; CPU only on the last)"},
            "tactical_recovery": {"min": min(ext.values()), "max": max(ext.values()),
                                  "grooves": "C P S (def +0x1E7)", "input": "two punches held on landing (pl_dm43 +15)"},
            "assumes": "grounded defender, flat ground, every hit connects; adv_hit_last = no option; "
                       "versus Sys+0x182 == 0 (training sets other cases); original-MIPS checks "
                       "try/session51_wakeup.py, try/session52_quickrise.py"}


def knockdown_boxes(n, ch):
    """D68: moves (not freeze supers) whose boxes knock a grounded defender down: adv_hit of each such box, the move's
    adv_hit (first box) and adv_hit_last (last new hit) come from knockdown_numbers instead of a hit_back list;
    adv_counter is null there (a counter hit only changes the list strength, def+0x188, which the chain does not read).
    n["knockdown"] describes the first knockdown box; its by_defender minimum is the value used."""
    boxes = n.get("boxes") or []
    first = None
    for i, b in enumerate(boxes):
        k = knockdown_numbers(n, b, ch)
        if not k:
            continue
        b["adv_hit"] = k["adv_hit_last"]["min"]
        if i == 0:
            n["adv_hit"], n["adv_counter"] = b["adv_hit"], None
        if first is None:
            first = k
            n["knockdown"] = {**k, "box_frame": b["frame"]}
    if first is None:
        return
    last = [b for b in boxes if b["new_hit"]][-1:]
    if last:
        n["adv_hit_last"] = last[0]["adv_hit"]
    k = juggle_last(n, ch)
    if k:
        n["adv_hit_last"] = k["adv_hit_last"]["min"]
        n["knockdown"]["last_hit"] = k


# D65: ATKBOX+0x0D -> def+0x187 on an airborne defender already launched (down_flag 1, so dm_set_tobi -> dm_set_down):
# dm_set_jmp_jmp__537 0x3815B0. Entries not listed (sleep, ranbu, vec, poison, throws) are not modelled.
JUGGLE_187 = {**{k: 13 for k in (*range(0x0E), 0x0F, 0x10, 0x11, 0x1D, 0x21, 0x22, 0x26)}, 0x0E: 14, 0x12: 18,
              0x13: 21, 0x14: 21, 0x15: 21, 0x16: 24, 0x17: 24, 0x18: 24, 0x1A: 26, 0x1B: 27, 0x23: 27, 0x24: 27}


def juggle_last(n, ch):
    """D65: knockdown numbers for the last hit of a move whose earlier hit already launched the defender, every hit on
    its box's first frame. The defender keeps its height: pl_dm40 sets new velocities (dm_rate_set 0) and never pos_y,
    so each later hit starts the fall higher up. Checked on the harness (contacts from the logs): the defender's
    frames are exact for every multi-hit knockdown measured (docs/chardata.md D65). None when the last hit is not a
    juggle, the defender lands in between, a reaction is not modelled, or the juggle limit rejects a hit (src/dm.c
    em->juggle_cnt: a hit needs ATKBOX+0x1F >= the launches so far, or def+juggle_timer = ATKBOX+0x19 set)."""
    y, v, cnt, prev, kind = 0, None, 0, None, None
    for b in (x for x in n.get("boxes") or [] if x["new_hit"]):
        a = _atkbox(ch, b["atk"])
        if v:
            pb, pa = prev
            hs0 = not hitstop(s8(pa[0x10]), False)
            for _ in range(b["frame"] - pb["frame"] - (pb.get("hitstop_played") or {}).get("hit", 0) - hs0):
                y, v = y + v[0], (v[0] + v[1], v[1])
                if v[0] < 0 and y >> 16 < 0:
                    return None
            kind = JUGGLE_187.get(a[0x0D])
            if kind is None or (a[0x1F] < cnt and not pa[0x19]):
                return None
        else:
            k = knockdown_kind(a)
            if k in (12, 30):
                return None
            if k is None:
                continue
        v, cnt, prev = dm_vector(a[0x0A], 0), cnt + 1, (b, a)
    if kind is None:
        return None
    k = knockdown_numbers(n, prev[0], ch, kind, y)
    return k and {**k, "box_frame": prev[0]["frame"], "height": round(y / 65536, 2),
                  "assumes": "every hit connects on its first frame; the defender keeps the height of the hits before"}


def _box_timeline(ch, trace):
    """Frame-step attack indices -> the summary format, preserving airborne loops.
    No animation flags: this is an executed sequence, including early anim switches."""
    hit = entry(elf_u16(PL_HIT_TBL + ch * 2))
    atk = u32(hit, u32(hit, 8) + 16)
    out = []
    for ai in trace:
        a = hit[atk + 32 * ai:atk + 32 * (ai + 1)] if ai else b""
        fields = (0, ai, a[9] if ai else 0, a[0x13] if ai else 0,
                  a[8] & 0x7F if ai else 0, a[0x0E] if ai else 0)
        if out and out[-1][1:] == fields:
            out[-1] = (out[-1][0] + 1, *fields)
        else:
            out.append((1, *fields))
    return out


def _sim(r):
    """(total, act_end) from a frame-step sim -> override keys."""
    return {"total": r[0], "act_end": r[1]}


def _code_driven():
    """(ch, kind, no) -> override, each traced in the character's handler (docs/chardata.md)."""
    out = {}
    # Guile far HK (pl03_nml_k00, 0x202 >= 0x36): step 3 = pl03_nml_k03, a hop (vel_y 0x20000,
    # acc_y -0x9C00) with no pl_char_move: record 0 holds until landing, then frm_time = 1
    out[(3, 3, 11)] = {"rec0": land_frame(0x20000, -0x9C00) - 1,
                       "why": "hop: record 0 held until landing (pl03_nml_k03)"}
    # Guile fb+LK (pl03_nml_k00 str 0, lever_act & 0xC, 0x1B5 == 0): step 5 = pl03_nml_k05
    # jumps (vel 4.0/3.0, acc_y -0x8000) on frm_03; k06 lands into anim 3/0x22, then step 4
    out[(3, 3, 0x21)] = {**_sim(guile_hop_total(3, 3, 0x21, 0x40000, 0x30000, -0x8000, 0x22)),
                         "air_btn": 0,  # k05 sets 0x157 on frame 3, box frames 7-11; LK (0x142 = 0)
                         "why": "jump on frm_03 + landing anim 0x22 (pl03_nml_k05/k06); hit str 0x20 (airborne LK, dm_set_h_back)"}
    # Ryu Shoryuken (pl00_sp00 vel/acc by strength 0x142, landing anim 2/(3 + str))
    # Same 4-step handler (sp0_tbl ends in pl_suki_move): Ken pl01_sp00 (own speeds), Akuma
    # pl0d_sp000, Evil Ryu pl0f_sp000, Shin Akuma pl2d_sp000 (Ryu's speeds)
    ryu = ((0x40000, 0x50000), (0x60000, 0x70000), (0x80000, 0x90000))
    ken = ((0x40000, 0x50000), (0x78000, 0x78000), (0xB0000, 0xA0000))
    for ch, tag, vels in ((0, "pl00_sp00", ryu), (1, "pl01_sp00", ken), (13, "pl0d_sp000", ryu),
                          (15, "pl0f_sp000", ryu), (45, "pl2d_sp000", ryu)):
        for s, (vx, vy) in enumerate(vels):
            out[(ch, 2, s)] = {**_sim(syoryu_total(ch, 2, s, vx, vy, -0x8000, -0x6000, 3 + s)),
                               "why": f"air arc + landing anim ({tag}..)"}
    # Sakura Shououken (pl0b_sp10 anim 2/(0xA + str), vel_x 6.0 slide; pl0b_sp11 jump
    # vel_y 5.0/6.0/7.5 by 0x142; pl0b_sp12 lands into 2/0xD)
    for s, vy in enumerate((0x50000, 0x60000, 0x78000)):
        out[(11, 2, 0xA + s)] = {**_sim(sakura_total(11, 2, 0xA + s, vy, 0xD)),
                                 "why": "slide + jump on frm_03 > 0, landing anim 2/0xD (pl0b_sp10..13)"}
    # Dan Koryuken (pl21_sp00 anim 2/(4 + str), vel 3/5, 5/7, 7/9, acc -0x8000/-0x6000)
    for s, v in enumerate(((0x30000, 0x50000), (0x50000, 0x70000), (0x70000, 0x90000))):
        out[(33, 2, 4 + s)] = {**_sim(dan_total(33, 2, 4 + s, *v, -0x8000, -0x6000)),
                               "why": "air arc, frm_03 hold until landing (pl21_sp00..03)"}
    # Sagat Tiger Uppercut (pl09_sp00 anim 2/str, vel 4/6, 6/7.5, 8/9, landing anim 2/(3 + str))
    for s, v in enumerate(((0x40000, 0x60000), (0x60000, 0x78000), (0x80000, 0x90000))):
        out[(9, 2, s)] = {**_sim(sagat_total(9, 2, s, *v, -0x8000, -0x6000, 3 + s)),
                          "why": "air arc + landing anim (pl09_sp00..05)"}
    # Joe Tiger Kick (pl22_sp00 anim 2/(5 + str), vel 4/5, 6/7, 8/9)
    for s, v in enumerate(((0x40000, 0x50000), (0x60000, 0x70000), (0x80000, 0x90000))):
        out[(34, 2, 5 + s)] = {**_sim(joe_total(34, 2, 5 + s, *v, -0x8000, -0x6000)),
                               "why": "air arc, frm_03 hold until landing (pl22_sp00..03)"}
    # Terry Rising Tackle: the first box precedes takeoff; all boxes are kind 1,
    # outside dm_set_h_back's kind-0 airborne override.
    for strength, vy in enumerate((0x50000, 0x70000, 0x90000)):
        trace = []
        result = terry_total(18, 2, 0xB + strength, vy, trace)
        out[(18, 2, 0xB + strength)] = {**_sim(result),
                                       "timeline": _box_timeline(18, trace),
                                       "why": "air arc + apex 2/0xE + landing 2/0xF (pl12_sp20..23)"}
    # Rugal Genocide Cutter: first box precedes takeoff; all boxes are kind 1.
    for strength, vy in enumerate((0x50000, 0x70000, 0x90000)):
        trace = []
        result = rugal_total(25, 2, 0xE + strength, vy, strength, trace)
        out[(25, 2, 0xE + strength)] = {**_sim(result), "timeline": _box_timeline(25, trace),
                                       "why": "air arc + apex/landing anims (pl19_sp30..32)"}
    # D81: God Rugal Destroyer Cutter (pl2e_sp30..34): H takes 2/0x4D at the apex
    for strength, (vy, acc) in enumerate(((0x50000, -0x6000), (0x70000, -0x6000), (0x50000, -0x4000))):
        trace = []
        result = god_rugal_total(46, 2, 0xE + strength, vy, acc, strength, trace)
        out[(46, 2, 0xE + strength)] = {**_sim(result), "timeline": _box_timeline(46, trace),
                                       "why": "air arc + apex/landing anims (pl2e_sp30..34; H via 2/0x4D)"}
    # D74: Dhalsim slides 2LK / 2MK / 2HK (pl05_sit_k00 vel_x 8.0 / 9.5 / 11.0)
    for strength, vx in enumerate((0x80000, 0x98000, 0xB0000)):
        trace = []
        result = dhalsim_slide_total(strength, vx, trace)
        out[(5, 3, 0x21 + strength)] = {**_sim(result), "timeline": _box_timeline(5, trace),
                                        "why": "slide until vel_x < 0, then 3/36-38 (pl05_sit_k02)"}
    # Terry Crack Shoot: sp31 sets 0x157 before the boxes; sp32 clears on land.
    for strength, vy in enumerate((0x60000, 0x70000, 0x80000)):
        trace = []
        result = terry_crack_total(18, 2, 0x10 + strength, vy, trace)
        out[(18, 2, 0x10 + strength)] = {**_sim(result), "timeline": _box_timeline(18, trace),
                                        "air_btn": strength,
                                        "why": "air arc + landing 2/0x13 (pl12_sp30..32); airborne hit rule"}
    # Yuri Haoh Shoukou Ken-style super 2/0x32.. (pl1c_sp80..85) and Orochi Iori 2/0x3E..
    # (pl1f_sp70..75): own-clock sims; opponent freeze/hold timing is conditional on
    # player_move_main order (docs/chardata.md sessions 34/40/45), so it is exported as a
    # separate record and advantages are left null
    for ch, base in ((28, 0x32), (31, 0x3E)):
        for strength in range(3):
            total, act_end, trace, s, r = super_freeze_path(ch, base, strength)
            hold = 2 + 2 * strength  # super_time_set 0x298CB0: opponent 0x14D
            out[(ch, 2, base + strength)] = {
                "total": total, "act_end": act_end, "timeline": _box_timeline(ch, trace),
                "why": f"super-freeze path ({'pl1c_sp80..85' if ch == 28 else 'pl1f_sp70..75'}); own-clock frames",
                "freeze": {"clock": "attacker invocation-frames",
                           "set_frame": s, "release_frame": r, "opponent_hold": hold,
                           "own_throw_protect": (4, 10, 18)[strength],
                           "opponent_dispatch_skipped": {"min": 48, "max": 50},
                           "opponent_resume": {"attacker_first_at_release": r + hold,
                                               "opponent_first_at_release": r + hold + 1},
                           "assumes": "flat ground, no contact/interruption/simultaneous super, +0x15E zero; "
                                      "order per player_move_main (Rnd()&1); pls1f_set objects (Iori) are effect-pool works with no hit-chain entry (no attack boxes)"}}
    # D65: ground normals whose handler sets air_flag (+0x157) while the box is out, so dm_set_h_back gives the
    # airborne hitstun (M/H -> 0); measured on the harness (13 frames of stun, hit only)
    for key, fn in {(24, 3, 10): "pl18_nml_k02: air_flag = frm_03", (24, 3, 11): "pl18_nml_k02: air_flag = frm_03",
                    (44, 3, 30): "pl2c_nml_k02: air_flag 1 until frm_03", (47, 3, 30): "pl2f_nml_k00: air_flag 1"}.items():
        out.setdefault(key, {"air_btn": 1, "why": f"hop ({fn}); airborne hit rule"})
    # Jump normals (kind 3 no 18..29, pl_jatck_set): the anim runs until the jump arc lands;
    # pl_land_set leaves wait_timer 0, so pl_mv032 takes input on the next frame. Advantage
    # is for the deepest hit (last airborne frame); the hit uses dm_set_h_back's airborne rule
    # (0x157 is set for the whole jump): LP/LK (0x142 = 0) -> 0x20, M/H -> 0
    for ch in range(len(NAMES)):
        for no in range(18, 30):
            out.setdefault((ch, 3, no), {"jump": True, "air_btn": 0 if (no - 18) % 3 == 0 else 1,
                                         "why": "jump normal: deepest hit, landing recovery 0 (pl_land_set); airborne hit rule"})
    # D72: Dhalsim's jump normals without back held are 39-50 (pl05_jatck_set adds 0x15; fd_labels.NML_CHAR)
    for no in range(39, 51):
        out.setdefault((5, 3, no), {"jump": True, "air_btn": 0 if (no - 39) % 3 == 0 else 1,
                                    "why": "jump normal: deepest hit, landing recovery 0 (pl_land_set); airborne hit rule"})
    return out


CODE_DRIVEN = {}


def frame_summary(summ, stun, code=None, hs_rec=None, exit_frames=END_FRAMES):
    n = frame_numbers(summ, stun, code, hs_rec, exit_frames)
    if not n:
        return None
    r = (f"startup {n['startup']} (community {n['startup_community']}) active {n['active']} recovery {n['recovery']} total {n['total']}"
         f" | str {n['str']}: hitstun {n['hitstun']} blockstun {n['blockstun']} adv hit {n['adv_hit']:+d} block {n['adv_block']:+d}")
    if n["adv_counter"] is not None:
        r += f" counter {n['adv_counter']:+d}"
    if len(n["boxes"]) > 1:
        r += " | boxes " + " ".join(f"{'+' if x['new_hit'] else '/'}f{x['frame']}:{x['adv_hit']:+d}/{x['adv_block']:+d}" for x in n["boxes"])
    if "code" in n:
        r += f" | {n['code']}"
    return r
