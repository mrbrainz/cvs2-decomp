/* Host bodies for the damage-path effect holes that are still INCLUDE_ASM, transcribed from the asm
   (asm/nonmatchings/<tu>/<name>.s) so the native slice runs hit_mark_sub / damage_set without effect holes.
   Weak: once the matching session matches one of these, the game C definition wins.
   Not matched C: offsets/branches follow the asm; names are the PLW.txt / ATKBOX field names.
   Callees that are still asm (ef_hit_comn, hit_efct_set, super_calc, sp_gauge_up_sub, most pl_*_sd) stay holes. */
#include "common.h"
#include "plw.h"

void ef_hit_comn(PLW *wk, s16 x, s16 y, s32 part, s32 no);
void hit_efct_set(PLW *wk, s16 x, s16 y);
void super_add(PLW *wk, s32 pts);
void damage_point_set(PLW *def);
void super_calc(PLW *wk, s32 lv);
void sp_gauge_up_sub(PLW *wk);
void pl_gauge_max_sd(PLW *wk);
void pl_n_stock_sd(PLW *wk);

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

/* Gauge +0x1E2 crossing `lv` on the way to g + n. */
static int crosses(s16 g, s32 n, s32 lv) { return g < lv && g + (s16)n >= lv; }

/* 0x14C590 (dm): super gauge +0x1E2 += pts. Skipped when Sys +0x13B / +0x032, wk +0x180, either side's
   +0x1F7 or wk +0x15A is set. pts <= 0: add, clamp at 0, and when pts != 0 and Sys +0x130[wk +0x548] is set,
   wk +0x556 = 120. pts > 0 by groove +0x1E9 (jump table anon_2283, 0x3C6C90, indexed +0x1E9 + 1):
   0: cap 168, pl_gauge_max_sd on crossing 56/112 and on reaching the cap; 1: cap 144, crossing 72;
   2: cap 192, sound only at the cap; 4 (only while +0x208 == 0): cap 216, pl_n_stock_sd on crossing 72/144,
   pl_gauge_max_sd + pl_n_stock_sd at the cap; -1, 3, 5: nothing. Already at the cap: nothing. */
__attribute__((weak)) void super_add(PLW *wk, s32 pts) {
    PLW *opp = wk->opp;
    s16 n = (s16)pts;
    s16 cap, lv1, lv2;
    void (*lv_sd)(PLW *) = pl_gauge_max_sd;

    if (Sys->unk_13B || wk->unk_17C[0x180 - 0x17C] || wk->unk_1F7 || opp->unk_1F7 || wk->unk_15A || Sys->unk_032) return;
    if (n <= 0) {
        wk->unk_1E2 += n;
        if (wk->unk_1E2 < 0) wk->unk_1E2 = 0;
        if (pts != 0 && Sys->unk_130[wk->unk_548]) wk->unk_556 = 0x78;
        return;
    }
    switch (wk->unk_1E9) {
    case 0: cap = 0xA8; lv1 = 0x38; lv2 = 0x70; break;
    case 1: cap = 0x90; lv1 = 0x48; lv2 = 0; break;
    case 2: cap = 0xC0; lv1 = lv2 = 0; break;
    case 4:
        if (wk->unk_208) return;
        cap = 0xD8; lv1 = 0x48; lv2 = 0x90; lv_sd = pl_n_stock_sd; break;
    default: return;
    }
    if (wk->unk_1E2 >= cap) return;
    if (lv1 && crosses(wk->unk_1E2, pts, lv1)) lv_sd(wk);
    if (lv2 && crosses(wk->unk_1E2, pts, lv2)) lv_sd(wk);
    wk->unk_1E2 += pts;
    if (wk->unk_1E2 < cap) return;
    wk->unk_1E2 = cap;
    pl_gauge_max_sd(wk);
    if (wk->unk_1E9 == 4) pl_n_stock_sd(wk);
}

/* 0x14BE80 (dm): nothing for a guarding (+0x187 == -1) groove-5 defender or action +0x006 0x12 / 0x0D.
   n = ATKBOX level & 0x7F; n == 0 or +0x208 set: only sp_gauge_up_sub. Otherwise groove != 5:
   super_calc(def, 2); groove 5: n = (n + 2) & 0x7F below 126, then by vital +0x144 vs max +0x148:
   above half -> n, above a quarter -> n * 110 / 100, else n * 125 / 100 (& 0x7F); super_calc(def, n).
   Then sp_gauge_up_sub(def). */
__attribute__((weak)) void damage_point_set(PLW *def) {
    s32 n, mx;

    if (def->unk_187 == -1 && def->unk_1E9 == 5) return;
    if (def->unk_006 == 0x12 || def->unk_006 == 0xD) return;
    n = def->hit_atk->level & 0x7F;
    if (n != 0 && def->unk_208 == 0) {
        if (def->unk_1E9 != 5) {
            super_calc(def, 2);
        } else {
            if (n < 0x7E) n = (n + 2) & 0x7F;
            mx = def->unk_148;
            if (mx / 2 < def->unk_144) super_calc(def, n);
            else if (mx / 4 < def->unk_144) super_calc(def, (s16)(n * 110 / 100) & 0x7F);
            else super_calc(def, (s16)(n * 125 / 100) & 0x7F);
        }
    }
    sp_gauge_up_sub(def);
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
