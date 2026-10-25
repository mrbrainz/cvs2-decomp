/* Host bodies for the damage-path effect holes that are still INCLUDE_ASM, transcribed from the asm
   (asm/nonmatchings/<tu>/<name>.s) so the native slice runs hit_mark_sub / damage_set without effect holes.
   Weak: once the matching session matches one of these, the game C definition wins.
   Not matched C: offsets/branches follow the asm; names are the PLW.txt / ATKBOX field names.
   Callees that are still asm (ef_hit_comn, hit_efct_set, super_add, damage_point_set, most pl_*_sd) stay holes. */
#include "common.h"
#include "plw.h"

void ef_hit_comn(PLW *wk, s16 x, s16 y, s32 part, s32 no);
void hit_efct_set(PLW *wk, s16 x, s16 y);
void super_add(PLW *wk, s32 pts);
void damage_point_set(PLW *def);

/* 0x1475A0 (dm): shell hit (at_shl_ck(atk) == 1) -> def +0x182 = 1; ATKBOX kind 2: owner +0x194 = 2,
   def +0x194 = -2; other kinds: owner +0x194 = 1, def +0x194 = -1. */
__attribute__((weak)) void shl_slow_ck(PLW *atk, PLW *def) {
    ATKBOX *ab = def->hit_atk;
    PLW *own = atk->owner;

    if (at_shl_ck(atk) != 1) return;
    def->unk_17C[0x182 - 0x17C] = 1;
    if (ab->kind == 2) {
        own->unk_194 = 2;
        def->unk_194 = -2;
    } else {
        own->unk_194 = 1;
        def->unk_194 = -1;
    }
}

/* 0x14BD50 (dm): nothing when def->opp or def is KO (+0x144 < 0). Points = 2 * n, n = ATKBOX +0x11
   (-1 -> 0), or when +0x11 is 0 by kind: 0 -> 1 on guard (+0x187 == -1), 2 unless +0x184 == 1, else by
   opp +0x142 (0 -> 2, 1 -> 4, 2 -> 6, other -> 0); 1 -> 1 on guard, else 4 if +0x184 == 1 else 2;
   2, 3 and other kinds -> 0. Then super_add(def->opp, points) and damage_point_set(def). */
__attribute__((weak)) void sp_point_set(PLW *def) {
    PLW *opp = def->opp;
    ATKBOX *ab = def->hit_atk;
    s32 n;

    if (opp->unk_144 < 0 || def->unk_144 < 0) return;
    n = (s8)ab->unk_11;
    if (n == -1) {
        n = 0;
    } else if (n == 0) {
        switch (ab->kind) {
        case 0:
            if (def->unk_187 == -1) n = 1;
            else if (def->unk_184 != 1) n = 2;
            else if (opp->unk_142 == 2) n = 6;
            else if (opp->unk_142 == 1) n = 4;
            else if (opp->unk_142 == 0) n = 2;
            break;
        case 1:
            if (def->unk_187 == -1) n = 1;
            else n = def->unk_184 == 1 ? 4 : 2;
            break;
        }
    }
    super_add(opp, n * 2);
    damage_point_set(def);
}

/* 0x145E70 (camera_1459C0): scroll_work +0x4C = lv, +0x4D = 0, +0x58 = +0x5A = (s8)shake_time_tbl[lv]
   (0x3C6910, 6 bytes). */
extern u8 scroll_work[];
extern s8 shake_time_tbl[];
__attribute__((weak)) void cam_shake_set(u8 lv) {
    s16 t = shake_time_tbl[lv];

    scroll_work[0x4C] = lv;
    scroll_work[0x4D] = 0;
    *(s16 *)&scroll_work[0x58] = t;
    *(s16 *)&scroll_work[0x5A] = t;
}

/* 0x2BEB90 (pl_2BD270): calls hit_sd_tbl__730[no](wk) unless no == -1. The PS2 table (0x395620, 26 words)
   holds these functions in this order (read from the ELF and resolved with config/symbol_addrs.txt).
   Host divergence: indices outside 0..25 are ignored (the PS2 code would jump through adjacent data). */
#define SD(n) void n(PLW *wk);
SD(pl_punch0_sd) SD(pl_punch1_sd) SD(pl_punch2_sd) SD(pl_kick0_sd) SD(pl_kick1_sd) SD(pl_kick2_sd)
SD(pl_blade0_sd) SD(pl_blade1_sd) SD(pl_blade2_sd) SD(pl_catch_sd) SD(pl_guard_sd) SD(pl_bone_sd)
SD(pl_tight_sd) SD(pl_elec_sd) SD(pl_down3_sd) SD(pl_crash_sd) SD(pl_explose_sd) SD(pl_fire_sd)
SD(pl_bite_sd) SD(pl_down4_sd) SD(pl_sting_sd) SD(pl_shell_hit_sd) SD(pl_sp0_hit_sd) SD(pl_sp1_hit_sd)
SD(pl_no_hit_sd)
#undef SD
void (*const port_hit_sd_tbl[26])(PLW *wk) = {
    pl_punch0_sd, pl_punch1_sd, pl_punch2_sd, pl_kick0_sd, pl_kick1_sd, pl_kick2_sd,
    pl_blade0_sd, pl_blade1_sd, pl_blade2_sd, pl_catch_sd, pl_guard_sd, pl_punch0_sd,
    pl_bone_sd, pl_tight_sd, pl_elec_sd, pl_down3_sd, pl_crash_sd, pl_explose_sd,
    pl_fire_sd, pl_bite_sd, pl_down4_sd, pl_sting_sd, pl_shell_hit_sd, pl_sp0_hit_sd,
    pl_sp1_hit_sd, pl_no_hit_sd,
};
__attribute__((weak)) void pl_hit_tbl_sd(PLW *wk, s32 no) {
    no = (s8)no;
    if (no == -1 || no < 0 || no >= 26) return;
    port_hit_sd_tbl[no](wk);
}

/* 0x2C19E0 (ef_2C19E0): hit sparks at (+0x24C, +0x24E) via ef_hit_comn(wk, x, y, part, no), then
   hit_efct_set(wk, x, y). Special path when the opponent has +0x196 != 0 or char id (+0x001) != 8, and
   ATKBOX +0x0F is 6, 7, 8 or 0x15: +0x15F set -> (2,6) + (3,0xE..0x10); else kind > 0 -> (2,7) then
   (3,0xE..0x10) for kind 2 or (3,0xB..0xD); kind <= 0 -> (3,0x8..0xA). Otherwise: (0,kind), (1,kind+3),
   (2,7) if kind > 0, (2,6) if +0x15F. */
__attribute__((weak)) void ef_hit_set(PLW *wk) {
    PLW *opp = wk->opp;
    ATKBOX *ab = wk->hit_atk;
    s16 x = wk->hit_mark_x, y = wk->hit_mark_y;
    s32 i, base, k;

    k = ab->unk_0F;
    if ((opp->unk_196[0] != 0 || opp->unk_001 != 8) && (k == 6 || k == 0x15 || (u32)(k - 7) < 2)) {
        if (wk->unk_15F != 0) {
            ef_hit_comn(wk, x, y, 2, 6);
            base = 0xE;
        } else if (ab->kind > 0) {
            ef_hit_comn(wk, x, y, 2, 7);
            base = ab->kind == 2 ? 0xE : 0xB;
        } else {
            base = 0x8;
        }
        for (i = 0; i < 3; i++) ef_hit_comn(wk, x, y, 3, base + i);
    } else {
        ef_hit_comn(wk, x, y, 0, ab->kind);
        ef_hit_comn(wk, x, y, 1, ab->kind + 3);
        if (ab->kind > 0) ef_hit_comn(wk, x, y, 2, 7);
        if (wk->unk_15F != 0) ef_hit_comn(wk, x, y, 2, 6);
    }
    hit_efct_set(wk, x, y);
}
