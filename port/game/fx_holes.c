/* Host bodies for the damage-path effect holes that are still INCLUDE_ASM, transcribed from the asm
   (asm/nonmatchings/<tu>/<name>.s) so the native slice runs hit_mark_sub / damage_set without effect holes.
   Weak: once the matching session matches one of these, the game C definition wins.
   Not matched C: offsets/branches follow the asm; names are the PLW.txt / ATKBOX field names.
   Callees that are still asm (ef_hit_comn, hit_efct_set, ef_ikari_set, most pl_*_sd) stay holes. */
#include "common.h"
#include "plw.h"
#include "m2c.h"
#include <stdint.h>
#include <string.h>

void ef_hit_comn(PLW *wk, s16 x, s16 y, s32 part, s32 no);
void hit_efct_set(PLW *wk, s16 x, s16 y);
void super_add(PLW *wk, s32 pts);
void damage_point_set(PLW *def);
void super_calc(PLW *wk, s32 lv);
void ef_ikari_set(PLW *wk, s32 a, s32 b);
void pl_dm_stop(PLW *wk);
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
        own->shl_hit = 2;
        def->shl_hit = -2;
    } else {
        own->shl_hit = 1;
        def->shl_hit = -1;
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

    if (opp->vital < 0 || def->vital < 0) return;
    n = (s8)ab->unk_11;
    if (n == -1) {
        n = 0;
    } else if (n == 0) {
        switch (ab->kind) {
        case 0:
            if (def->dm_kind == -1) n = 1;
            else if (def->combo_cnt != 1) n = 2;
            else if (opp->strength == 2) n = 6;
            else if (opp->strength == 1) n = 4;
            else if (opp->strength == 0) n = 2;
            break;
        case 1:
            if (def->dm_kind == -1) n = 1;
            else n = def->combo_cnt == 1 ? 4 : 2;
            break;
        }
    }
    super_add(opp, n * 2);
    damage_point_set(def);
}

/* Gauge +0x1E2 crossing `lv` on the way to g + n. */
static int crosses(s16 g, s32 n, s32 lv) { return g < lv && g + (s16)n >= lv; }

/* Shared body of super_add (0x14C590) and super_calc (0x14C1B0): the two asm functions are identical except that
   super_calc's jump table (anon_2202, 0x3C6C70) also handles grooves 3 and 5, where super_add's (anon_2283, 0x3C6C90)
   returns. Super gauge +0x1E2 += pts. Skipped when Sys +0x13B / +0x032, wk +0x180, either side's +0x1F7 or
   wk +0x15A is set. pts <= 0: add, clamp at 0, and when pts != 0 and Sys +0x130[wk +0x548] is set, wk +0x556 = 120.
   pts > 0 by groove +0x1E9: 0: cap 168, pl_gauge_max_sd on crossing 56/112 and on reaching the cap; 1: cap 144,
   crossing 72; 2: cap 192, sound only at the cap; 4 (only while +0x208 == 0): cap 216, pl_n_stock_sd on crossing
   72/144, pl_gauge_max_sd + pl_n_stock_sd at the cap; super_calc only: 3: cap 100, 5: cap 72, each calling
   sp_gauge_up_sub then pl_gauge_max_sd at the cap. Others: nothing. Already at the cap: nothing. */
static void gauge_add(PLW *wk, s32 pts, int calc) {
    PLW *opp = wk->opp;
    s16 n = (s16)pts;
    s16 cap, lv1, lv2;
    void (*lv_sd)(PLW *) = pl_gauge_max_sd;

    if (Sys->unk_13B || wk->unk_17C[0x180 - 0x17C] || wk->ko_state || opp->ko_state || wk->oricom_timer || Sys->unk_032) return;
    if (n <= 0) {
        wk->sp_gauge += n;
        if (wk->sp_gauge < 0) wk->sp_gauge = 0;
        if (pts != 0 && Sys->unk_130[wk->slot]) wk->gauge_delay = 0x78;
        return;
    }
    switch (wk->groove) {
    case 0: cap = 0xA8; lv1 = 0x38; lv2 = 0x70; break;
    case 1: cap = 0x90; lv1 = 0x48; lv2 = 0; break;
    case 2: cap = 0xC0; lv1 = lv2 = 0; break;
    case 3: if (!calc) return; cap = 0x64; lv1 = lv2 = 0; break;
    case 4:
        if (wk->max_timer) return;
        cap = 0xD8; lv1 = 0x48; lv2 = 0x90; lv_sd = pl_n_stock_sd; break;
    case 5: if (!calc) return; cap = 0x48; lv1 = lv2 = 0; break;
    default: return;
    }
    if (wk->sp_gauge >= cap) return;
    if (lv1 && crosses(wk->sp_gauge, pts, lv1)) lv_sd(wk);
    if (lv2 && crosses(wk->sp_gauge, pts, lv2)) lv_sd(wk);
    wk->sp_gauge += pts;
    if (wk->sp_gauge < cap) return;
    wk->sp_gauge = cap;
    if (wk->groove == 3 || wk->groove == 5) sp_gauge_up_sub(wk);
    pl_gauge_max_sd(wk);
    if (wk->groove == 4) pl_n_stock_sd(wk);
}
__attribute__((weak)) void super_add(PLW *wk, s32 pts) { gauge_add(wk, pts, 0); }
__attribute__((weak)) void super_calc(PLW *wk, s32 pts) { gauge_add(wk, pts, 1); }

/* 0x271C60 (pl_266FC0): full gauge triggers, only while +0x208 == 0. Groove 3 at >= 100: +0x1E2 = 100,
   +0x248 = 10, +0x208 = 1, pl_gauge_max_sd unless Sys +0x030 == 0x40. Groove 5 at >= 72: +0x1E2 = 0; if not KO
   (+0x144 >= 0): ef_ikari_set(wk, 0, 0x40), pl_dm_stop(wk), pl_gauge_max_sd unless Sys +0x030 == 0x40,
   +0x208 = 0x438 (1080). */
__attribute__((weak)) void sp_gauge_up_sub(PLW *wk) {
    if (wk->max_timer) return;
    if (wk->groove == 3) {
        if (wk->sp_gauge < 0x64) return;
        wk->sp_gauge = 0x64;
        wk->unk_240[0x248 - 0x240] = 0xA;
        wk->max_timer = 1;
        if (Sys->unk_030 != 0x40) pl_gauge_max_sd(wk);
    } else if (wk->groove == 5) {
        if (wk->sp_gauge < 0x48) return;
        wk->sp_gauge = 0;
        if (wk->vital < 0) return;
        ef_ikari_set(wk, 0, 0x40);
        pl_dm_stop(wk);
        if (Sys->unk_030 != 0x40) pl_gauge_max_sd(wk);
        wk->max_timer = 0x438;
    }
}

/* 0x14BE80 (dm): nothing for a guarding (+0x187 == -1) groove-5 defender or action +0x006 0x12 / 0x0D.
   n = ATKBOX level & 0x7F; n == 0 or +0x208 set: only sp_gauge_up_sub. Otherwise groove != 5:
   super_calc(def, 2); groove 5: n = (n + 2) & 0x7F below 126, then by vital +0x144 vs max +0x148:
   above half -> n, above a quarter -> n * 110 / 100, else n * 125 / 100 (& 0x7F); super_calc(def, n).
   Then sp_gauge_up_sub(def). */
__attribute__((weak)) void damage_point_set(PLW *def) {
    s32 n, mx;

    if (def->dm_kind == -1 && def->groove == 5) return;
    if (def->routine_2 == 0x12 || def->routine_2 == 0xD) return;
    n = def->hit_atk->level & 0x7F;
    if (n != 0 && def->max_timer == 0) {
        if (def->groove != 5) {
            super_calc(def, 2);
        } else {
            if (n < 0x7E) n = (n + 2) & 0x7F;
            mx = def->vital_max;
            if (mx / 2 < def->vital) super_calc(def, n);
            else if (mx / 4 < def->vital) super_calc(def, (s16)(n * 110 / 100) & 0x7F);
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
typedef void (*HitSdFn)(PLW *wk);
HitSdFn hit_sd_tbl__730[26] = {
    pl_punch0_sd, pl_punch1_sd, pl_punch2_sd, pl_kick0_sd, pl_kick1_sd, pl_kick2_sd,
    pl_blade0_sd, pl_blade1_sd, pl_blade2_sd, pl_catch_sd, pl_guard_sd, pl_punch0_sd,
    pl_bone_sd, pl_tight_sd, pl_elec_sd, pl_down3_sd, pl_crash_sd, pl_explose_sd,
    pl_fire_sd, pl_bite_sd, pl_down4_sd, pl_sting_sd, pl_shell_hit_sd, pl_sp0_hit_sd,
    pl_sp1_hit_sd, pl_no_hit_sd,
};
const HitSdFn port_hit_sd_tbl[26] = {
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
    if ((opp->unk_196[0] != 0 || opp->char_id != 8) && (k == 6 || k == 0x15 || (u32)(k - 7) < 2)) {
        if (wk->counter_hit != 0) {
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
        if (wk->counter_hit != 0) ef_hit_comn(wk, x, y, 2, 6);
    }
    hit_efct_set(wk, x, y);
}

/* ---- Effect spawners (Session 53 survey, port/READINESS.md section 6). ----
   Bodies are port_<name> so tests can reach them past the recording doubles in tests/slice_dm.c; the weak
   <name> wrappers at the end forward to them. */

/* ---- Work pool + chains (src/pull.c, port/READINESS.md section 6 "Session 53c"). ----
   PS2: Work_init (0x2D7F80) threads 300 0x140-byte works of Global_work (0x4853A0) into a FIFO free list
   (Work_free_top 0x3F2550 / Work_free_end 0x3F254C, link +0x08, Work_free_ctr 0x3F2548 s16). Live works sit on
   10 doubly linked chains (Work_chain_top 0x485370 / Work_chain_end 0x485340, +0x08 prev, +0x0C next,
   Work_chain_ctr 0x485320 s16). Host: 64 PLWs, links kept in side arrays (pointer-width safe) not in +0x08/+0x0C. */
#define PORT_WORK_MAX 64
#define PORT_CHAINS 10
PLW port_work_pool[PORT_WORK_MAX];
s32 port_work_limit = PORT_WORK_MAX;    /* tests lower it to force exhaustion (max live works) */
s32 port_work_used;                     /* pulls since port_work_reset (port_work_log index) */
s32 port_work_live;                     /* PORT_WORK_MAX - Work_free_ctr */
s16 port_work_chain_ctr[16];            /* host Work_chain_ctr (s16 per chain, 0x2D81C0) */
s32 port_work_log[PORT_WORK_MAX][3];    /* (a0, chain, kind) per successful pull (first PORT_WORK_MAX pulls) */
PLW *port_work_chain_top[PORT_CHAINS], *port_work_chain_end[PORT_CHAINS];
static PLW *wk_prev[PORT_WORK_MAX], *wk_next[PORT_WORK_MAX];   /* PS2 +0x08 / +0x0C */
static PLW *free_top, *free_end;

#define WI(w) ((w) - port_work_pool)
PLW *port_work_prev(PLW *w) { return wk_prev[WI(w)]; }
PLW *port_work_next(PLW *w) { return wk_next[WI(w)]; }

/* Work_init 0x2D7F80 (+ host log/counter reset): free list = pool in order, chains empty. */
void port_work_reset(void) {
    s32 i;
    for (i = 0; i < PORT_WORK_MAX; i++) {
        wk_prev[i] = i + 1 < PORT_WORK_MAX ? &port_work_pool[i + 1] : NULL;   /* free link reuses +0x08 */
        wk_next[i] = NULL;
    }
    free_top = &port_work_pool[0];
    free_end = &port_work_pool[PORT_WORK_MAX - 1];
    port_work_used = port_work_live = 0;
    memset(port_work_chain_ctr, 0, sizeof(port_work_chain_ctr));
    memset(port_work_chain_top, 0, sizeof(port_work_chain_top));
    memset(port_work_chain_end, 0, sizeof(port_work_chain_end));
}

/* Pull_work_jmp__111 (0x39A590) entries, args (anchor, new, chain). */
/* 0x2D8240: push at the chain head (new->prev = 0, new->next = old top). */
__attribute__((weak)) void Pull_work_top(PLW *at, PLW *w, s32 chain) {
    s32 c = (u8)chain;
    (void)at;
    if (port_work_chain_top[c] == NULL && port_work_chain_end[c] == NULL) {
        port_work_chain_end[c] = port_work_chain_top[c] = w;
        return;
    }
    wk_prev[WI(w)] = NULL;
    wk_next[WI(w)] = port_work_chain_top[c];
    wk_prev[WI(port_work_chain_top[c])] = w;
    port_work_chain_top[c] = w;
}
/* 0x2D82B0: append at the chain end. */
__attribute__((weak)) void Pull_work_end(PLW *at, PLW *w, s32 chain) {
    s32 c = (u8)chain;
    (void)at;
    if (port_work_chain_top[c] == NULL && port_work_chain_end[c] == NULL) {
        port_work_chain_end[c] = port_work_chain_top[c] = w;
        return;
    }
    wk_next[WI(w)] = NULL;
    wk_prev[WI(w)] = port_work_chain_end[c];
    wk_next[WI(port_work_chain_end[c])] = w;
    port_work_chain_end[c] = w;
}
/* 0x2D8370: insert after anchor (new end when anchor was last). */
__attribute__((weak)) void Pull_work_next(PLW *at, PLW *w, s32 chain) {
    PLW *n = wk_next[WI(at)];
    wk_prev[WI(w)] = at;
    wk_next[WI(w)] = n;
    if (n == NULL) port_work_chain_end[(u8)chain] = w;
    else wk_prev[WI(n)] = w;
    wk_next[WI(at)] = w;
}
/* 0x2D8320: insert before anchor (new top when anchor was first). */
__attribute__((weak)) void Pull_work_prev(PLW *at, PLW *w, s32 chain) {
    PLW *p = wk_prev[WI(at)];
    wk_prev[WI(w)] = p;
    wk_next[WI(w)] = at;
    if (p == NULL) port_work_chain_top[(u8)chain] = w;
    else wk_next[WI(p)] = w;
    wk_prev[WI(at)] = w;
}
static void (*const Pull_work_jmp__111[4])(PLW *, PLW *, s32) = {
    Pull_work_top, Pull_work_end, Pull_work_next, Pull_work_prev,
};

/* 0x2D8160: pop the free top (NULL when empty), Work_chain_ctr[chain]++, memset 0x140, +0x03 = chain, link
   through Pull_work_jmp__111[kind](a0, work, chain). Host also honours port_work_limit. */
__attribute__((weak)) void *Pull_work(s32 a0, s32 chain, s32 kind) {
    PLW *ef;

    if (free_top == NULL && port_work_used == 0 && port_work_live == 0) port_work_reset();   /* lazy Work_init */
    if (free_top == NULL || port_work_live >= port_work_limit) return NULL;
    ef = free_top;
    free_top = wk_prev[WI(ef)];
    if (free_top == NULL) free_end = NULL;
    port_work_live++;
    if (port_work_used < PORT_WORK_MAX) {
        port_work_log[port_work_used][0] = a0;
        port_work_log[port_work_used][1] = chain;
        port_work_log[port_work_used][2] = kind;
    }
    port_work_used++;
    port_work_chain_ctr[(u8)chain & 0xF]++;
    memset(ef, 0, sizeof(*ef));
    wk_prev[WI(ef)] = wk_next[WI(ef)] = NULL;   /* the PS2 memset clears +0x08/+0x0C */
    ef->chain_id = chain;
    /* a0 is an anchor PLW * for kinds 2/3; s32 on the PS2 ABI, so the host anchors only kinds 0/1 by value. */
    if ((u8)chain < PORT_CHAINS && (u8)kind < 2) Pull_work_jmp__111[(u8)kind]((PLW *)(intptr_t)a0, ef, chain);
    return ef;
}

/* Host entry for kinds 2/3 with a real anchor pointer (Pull_work's s32 a0 cannot carry one on 64-bit). */
PLW *port_pull_work_at(PLW *at, s32 chain, s32 kind) {
    PLW *ef = Pull_work(0, chain, 0x80);   /* kind 0x80: pull without linking */
    if (ef != NULL) Pull_work_jmp__111[kind & 3](at, ef, chain);
    return ef;
}

/* 0x2D83D0: unlink from chain +0x03 (fixing top/end), Work_chain_ctr--, append to the free end. +0x0C (next) is
   left intact, so Work_move's walk continues past a work that frees itself in its move routine. */
__attribute__((weak)) void Push_work(PLW *w) {
    s32 c = w->chain_id, i = WI(w);
    PLW *p = wk_prev[i], *n = wk_next[i];

    if (p == NULL) {
        port_work_chain_top[c] = n;
        if (n == NULL) port_work_chain_end[c] = NULL;
        else wk_prev[WI(n)] = NULL;
    } else if (n == NULL) {
        port_work_chain_end[c] = p;
        wk_next[WI(p)] = NULL;
    } else {
        wk_prev[WI(n)] = p;
        wk_next[WI(p)] = n;
    }
    port_work_chain_ctr[c & 0xF]--;
    if (free_end != NULL) wk_prev[WI(free_end)] = w;
    else free_top = w;
    wk_prev[i] = NULL;
    free_end = w;
    port_work_live--;
}

/* 0x2D8100: per-frame task loop for one chain: for each work from the top, call +0x10 move, then follow +0x0C. */
__attribute__((weak)) void Work_move(s32 chain) {
    PLW *w;
    for (w = port_work_chain_top[(u8)chain]; w != NULL; w = wk_next[WI(w)]) w->move(w);
}

/* 0x2D8060: Push_work every work on the chain, then clear top/end/counter. */
__attribute__((weak)) void Work_chain_init(s32 chain) {
    s32 c = (u8)chain;
    PLW *w;
    for (w = port_work_chain_top[c]; w != NULL; w = wk_next[WI(w)]) Push_work(w);
    port_work_chain_top[c] = port_work_chain_end[c] = NULL;
    port_work_chain_ctr[c] = 0;
}

/* 0x2C5490 ef_ikari_move: +0x20 == 0 -> type00_move_002C54D0, else type01_move_002C56F0 ($a0 passed through). */
void type00_move_002C54D0(PLW *wk);
void type01_move_002C56F0(PLW *wk);
__attribute__((weak)) void ef_ikari_move(PLW *wk) {
    if (wk->unk_020 == 0) type00_move_002C54D0(wk);
    else type01_move_002C56F0(wk);
}

/* 0x1A29F0 motion_float_liner: n keys {s16 val, s16 time}; first key with t < time (0x1A2A00); none -> last val,
   key 0 -> first val, else lerp from the previous key (0x1A2A5C..0x1A2AB8). */
__attribute__((weak)) f32 motion_float_liner(s16 *tbl, s32 t, s32 n) {
    s32 i = 0;
    f32 f, a;
    if (n > 0) {
        while (t >= tbl[i * 2 + 1]) {
            if (++i >= n) break;
        }
    }
    if (i == n) return (f32)tbl[(i - 1) * 2];
    if (i == 0) return (f32)tbl[0];
    f = (f32)(t - tbl[(i - 1) * 2 + 1]) / (f32)(tbl[i * 2 + 1] - tbl[(i - 1) * 2 + 1]);
    a = (f32)tbl[(i - 1) * 2];
    return a + f * ((f32)tbl[i * 2] - a);
}

/* 0x2C56F0 type01_move: +0x04 0 init, 1 wait on --+0x1E, 2 run (scale +0x48/+0x4C, alpha +0x64..6C = key / 16.0),
   3 Push_work. i = s8 +0x20 indexes the 2-entry tables at 0x3F1530..0x3F1554 (keyframe pointers, key counts, end time). */
extern s16 *mot_dataX_tbl[2], *mot_dataY_tbl[2], *mot_dataA_tbl[2];
extern s8 set06_scl_cnt[2], set06_alp_cnt[2];
extern u8 set06_time_tbl[2];
void Push_work(PLW *wk);
/* Run step shared by type00/01_move (0x2C55A8.. / 0x2C5798..): scale/alpha from the keyframes, end at time. */
static void ikari_run(PLW *wk) {
    s16 *t = &M2C_FIELD(wk, s16 *, 0x1C);
    s8 *st = &M2C_FIELD(wk, s8 *, 0x04);
    s8 i;
    f32 a;
    i = M2C_FIELD(wk, s8 *, 0x20);
    M2C_FIELD(wk, f32 *, 0x48) = (f32)(motion_float_liner(mot_dataX_tbl[i], *t, set06_scl_cnt[i]) / 16.0);
    M2C_FIELD(wk, f32 *, 0x4C) = (f32)(motion_float_liner(mot_dataY_tbl[i], *t, set06_scl_cnt[i]) / 16.0);
    a = (f32)(motion_float_liner(mot_dataA_tbl[i], *t, set06_alp_cnt[i]) / 16.0);
    M2C_FIELD(wk, f32 *, 0x64) = M2C_FIELD(wk, f32 *, 0x68) = M2C_FIELD(wk, f32 *, 0x6C) = a;
    *t += 1;
    if (set06_time_tbl[i] < *t) *st = 3;
}

/* 0x2C54D0 type00_move: as type01 without the +0x8F counter; init sets +0x1E = init_time_tbl__62[+0x21 / 3]
   (0x3F1558, s16 x2) and +0xAC = init_ang_tbl__63[+0x21] (0x395E30, u16 x6). */
extern s16 init_time_tbl__62[2];
extern u16 init_ang_tbl__63[6];
__attribute__((weak)) void type00_move_002C54D0(PLW *wk) {
    s8 *st = &M2C_FIELD(wk, s8 *, 0x04);
    s16 *wait = &M2C_FIELD(wk, s16 *, 0x1E);
    u8 n;
    switch (*st) {
    case 3: Push_work(wk); return;
    case 0:
        *st += 1; M2C_FIELD(wk, s8 *, 0x02) = 0;
        n = M2C_FIELD(wk, u8 *, 0x21);
        *wait = init_time_tbl__62[n / 3];
        M2C_FIELD(wk, u16 *, 0xAC) = init_ang_tbl__63[n];
        /* fall through */
    case 1:
        M2C_FIELD(wk, s16 *, 0x1C) = 0;
        if (--*wait >= 0) return;
        *wait = 0; M2C_FIELD(wk, s8 *, 0x02) = 1; *st += 1;
        /* fall through */
    case 2:
        ikari_run(wk);
        return;
    }
}

__attribute__((weak)) void type01_move_002C56F0(PLW *wk) {
    s8 *st = &M2C_FIELD(wk, s8 *, 0x04);
    s16 *t = &M2C_FIELD(wk, s16 *, 0x1C), *wait = &M2C_FIELD(wk, s16 *, 0x1E);
    u8 *cnt = &M2C_FIELD(wk, u8 *, 0x8F);
    switch (*st) {
    case 3: Push_work(wk); return;
    case 0:
        *st += 1; M2C_FIELD(wk, s8 *, 0x02) = 0; *wait = 0; *cnt = 0;
        /* fall through */
    case 1:
        *t = 0;
        if (--*wait >= 0) return;
        *wait = 0; M2C_FIELD(wk, s8 *, 0x02) = 1; *st += 1;
        /* fall through */
    case 2:
        if (*cnt != 9) *cnt += 1;
        ikari_run(wk);
        return;
    }
}

/* 0x2C2A00 set02_ef_move (hit spark particle): +0x04 0 init, 1 fly, 2 Push_work. i = s8 +0x20 indexes particle_data
   (0x395A40, f32 [3][3] = {speed base, decel, hold time}). Init: +0x54 speed = pd[i][0] + Rnd() % 3, +0x70 decel =
   pd[i][1] * (1 + (Rnd() % 6) / 10), +0xAC angle = Rnd() % 0x1800 - (0x1000 - (owner +0x18B << 8)) (u16 math),
   +0xA4 = owner +0x1B6 (side). Fly: ++ +0x1C; past the hold time speed -= decel, alpha +0x64..6C = 1 - 1 / speed,
   speed < 1 -> state 2. x +0x3E +/- (s32)speed by +0xA4; y +0x42 = +0x94 + tan(angle deg) * |+0x90 - x|.
   screen_in_ck(wk) == 0 -> state 2 (freed on the next step). */
extern f32 particle_data[3][3];
u32 Rnd(void);
f32 flTan(f32 x);
s32 fptosi(f32 x);
s32 screen_in_ck(PLW *wk);
/* 0x19FB80 (replay): signed scroll coordinates/bounds; unsigned work extents.
   scroll_work 0x49CFA0 is extern host data (slice_dm sets it by hand). Touching an edge is on screen. */
s32 port_screen_in_ck(PLW *wk) {
    s32 x = M2C_FIELD(wk, s16 *, 0x3E), y = M2C_FIELD(wk, s16 *, 0x42);
    s32 sx = *(s16 *)&scroll_work[0x06], sy = *(s16 *)&scroll_work[0x0A];
    if (x + M2C_FIELD(wk, u8 *, 0xAA) < sx + *(s16 *)&scroll_work[0x34]) return 0;
    if (x - M2C_FIELD(wk, u8 *, 0xAB) > sx + *(s16 *)&scroll_work[0x36]) return 0;
    if (y + M2C_FIELD(wk, u8 *, 0xA8) > sy + 224 + *(s16 *)&scroll_work[0x38]) return 0;
    if (y - M2C_FIELD(wk, u8 *, 0xA9) < sy + *(s16 *)&scroll_work[0x3A]) return 0;
    return 1;
}
__attribute__((weak)) s32 screen_in_ck(PLW *wk) { return port_screen_in_ck(wk); }
__attribute__((weak)) void set02_ef_move(PLW *wk) {
    s8 *st = &M2C_FIELD(wk, s8 *, 0x04);
    f32 *spd = &M2C_FIELD(wk, f32 *, 0x54), *dec = &M2C_FIELD(wk, f32 *, 0x70);
    s16 *x = &M2C_FIELD(wk, s16 *, 0x3E), *t = &M2C_FIELD(wk, s16 *, 0x1C);
    PLW *own = wk->owner;
    s8 i;
    f32 b, d;
    s32 dx;
    switch (*st) {
    case 2: Push_work(wk); return;
    case 0:
        *st += 1; M2C_FIELD(wk, s8 *, 0x02) = 1;
        i = M2C_FIELD(wk, s8 *, 0x20);
        *spd = particle_data[i][0] + (f32)(Rnd() % 3);
        b = particle_data[i][1];
        d = b / 10.0f;
        *dec = d * (f32)(Rnd() % 6) + b;
        M2C_FIELD(wk, u16 *, 0xAC) = (u16)(Rnd() % 0x1800) -
                                     (u16)(0x1000 - (s16)(M2C_FIELD(own, u8 *, 0x18B) << 8));
        M2C_FIELD(wk, u8 *, 0xA4) = M2C_FIELD(own, u8 *, 0x1B6);
        return;
    case 1:
        *t += 1;
        i = M2C_FIELD(wk, s8 *, 0x20);
        if (!((f32)*t <= particle_data[i][2])) {
            *spd -= *dec;
            if (*spd < 1.0f) { *t = 0; M2C_FIELD(wk, s8 *, 0x02) = 0; *st += 1; return; }
            M2C_FIELD(wk, f32 *, 0x64) = M2C_FIELD(wk, f32 *, 0x6C) = M2C_FIELD(wk, f32 *, 0x68) = 1.0f - 1.0f / *spd;
        }
        if (M2C_FIELD(wk, s8 *, 0xA4) == 0) *x += fptosi(*spd);
        else *x -= fptosi(*spd);
        dx = M2C_FIELD(wk, s32 *, 0x90) - *x;
        if (dx < 0) dx = -dx;
        M2C_FIELD(wk, s16 *, 0x42) = M2C_FIELD(wk, s32 *, 0x94) +
            fptosi(flTan(3.1415927f * (f32)M2C_FIELD(wk, u16 *, 0xAC) / 180.0f) * (f32)dx);
        if (!screen_in_ck(wk)) { M2C_FIELD(wk, s8 *, 0x02) = 0; *st += 1; }
        return;
    }
}

/* Host name for the task loop step over all chains (the PS2 calls Work_move per chain from game_move_sub etc.). */
void port_work_step(void) {
    s32 c;
    for (c = 0; c < PORT_CHAINS; c++) Work_move(c);
}

/* Chain-only projection of game_move_sub (0x193D90), not a game frame.
   Caller supplies the gate bytes at their original evaluation points: Sys+0x124
   after player_move (0x193E04), player +0x1A4 after fog_move (0x193E44/4C).
   Snapshot gates once; callbacks cannot change this invocation's chosen path. */
void port_game_move_chains(u8 sys_gate, u8 player0_gate, u8 player1_gate) {
    if (!sys_gate) {
        if (!(player0_gate | player1_gate)) {
            Work_move(1);
            Work_move(4);
            Work_move(7);
        }
        Work_move(0);
        Work_move(3);
    }
    Work_move(2);
    Work_move(5);
    Work_move(6);
}

/* Move routines are still asm: the spawners store their addresses as opaque pointers (only an effect task loop
   would call them). model_work (0x49D6A0) is only taken by address. */
void set02_mv(PLW *wk);
void set02_ef_move(PLW *wk);
void ef_ikari_move(PLW *wk);
extern u8 model_work[];
extern u8 set02_set_tbl[];      /* 0x3958C0: 17 x 12 bytes {s8/s16 model, s8 +2, s8 +3, f32 sx, f32 sy} */
extern u16 particle_num[];      /* 0x395A20: [kind 0..2][i 0..2] particle counts */
extern f32 scale_tbl__243[];    /* 0x395A80: scale per particle size i */
extern u8 model_tbl__242[];     /* 0x3F1440: model per kind */
extern u8 set06_mdl_tbl[];      /* 0x3F1550: model per ikari part */

/* Common tail of the three spawners: +0x50/+0x64/+0x68/+0x6C = 1.0f, +0xAC = 0, +0x26 = 4, +0x27 = 1,
   +0x28 |= 0x440 (+0x28 was cleared first). */
static void ef_common_tail(PLW *ef) {
    M2C_FIELD(ef, f32 *, 0x50) = 1.0f;
    M2C_FIELD(ef, s16 *, 0xAC) = 0;
    ef->disp_flags |= 0x400;
    M2C_FIELD(ef, f32 *, 0x6C) = 1.0f;
    M2C_FIELD(ef, f32 *, 0x68) = 1.0f;
    M2C_FIELD(ef, f32 *, 0x64) = 1.0f;
    M2C_FIELD(ef, s8 *, 0x26) = 4;
    M2C_FIELD(ef, s8 *, 0x27) = 1;
    ef->disp_flags |= 0x40;
}

/* Header shared by the spawners: move, owner, +0x01 char id, +0x8C player slot, +0x28 = 0. */
static void ef_head(PLW *ef, PLW *wk, void (*mv)(PLW *)) {
    ef->move = mv;
    ef->owner = wk;
    ef->char_id = wk->char_id;
    ef->pl_slot = (s8)wk->slot;
    ef->disp_flags = 0;
}

/* 0x2C20B0 (ef_2C19E0): one hit spark. +0x23 = part, +0x20 = no (3 -> 1), from set02_set_tbl[no] (stride 12):
   +0x07 = (s8)byte 0, +0x88 = s16 at 0, +0x24 = byte 2, +0x8B = byte 3, +0x48/+0x4C = f32 at +4/+8;
   +0x2C = &model_work[0x20], +0x3E = x, +0x42 = y. */
void port_ef_hit_comn(PLW *wk, s16 x, s16 y, s32 part, s32 no) {
    PLW *ef = Pull_work(0, 3, 0);
    u8 *t;

    if (ef == NULL) return;
    t = &set02_set_tbl[no * 12];
    ef_head(ef, wk, set02_mv);
    ef->unk_023 = part;
    ef->unk_020 = no;
    if (ef->unk_020 == 3) ef->unk_020 = 1;
    ef->step = (s8)t[0];
    ef->model_id = *(s16 *)t;
    ef->model = &model_work[0x20];
    M2C_FIELD(ef, s8 *, 0x24) = (s8)t[2];
    M2C_FIELD(ef, s8 *, 0x8B) = (s8)t[3];
    M2C_FIELD(ef, s16 *, 0x3E) = x;
    M2C_FIELD(ef, s16 *, 0x42) = y;
    ef->scale_x = *(f32 *)(t + 4);
    M2C_FIELD(ef, f32 *, 0x4C) = *(f32 *)(t + 8);
    ef_common_tail(ef);
}

/* 0x2C2970: particle_num[kind][i]; at combo (+0x184, u8) >= 3 it is table - combo, at least 1. */
__attribute__((weak)) s32 hit_combo_check(PLW *wk, s32 kind, s32 i) {
    s32 combo = (u8)wk->combo_cnt;
    s32 n = particle_num[(u8)kind * 3 + (u8)i];

    if (combo < 3) return n;
    n -= combo;
    return n > 0 ? n : 1;
}

/* 0x2C27C0: kind = hit ATKBOX +0x13 (3 -> 1); for size i 0..2 spawns hit_combo_check(wk, kind, i) particles:
   +0x20 = i, +0x21 = j, +0x88 = model_tbl__242[kind], +0x24 = 5, +0x3E/+0x90 = x, +0x42/+0x94 = y,
   +0x48/+0x4C = scale_tbl__243[i], +0xA8..+0xAB = 0x10. A NULL Pull_work ends the whole spawn. */
void port_hit_efct_set(PLW *wk, s16 x, s16 y) {
    s32 kind = wk->hit_atk->kind;
    s32 i, j, n;
    PLW *ef;

    if (kind == 3) kind = 1;
    for (i = 0; i < 3; i++) {
        n = hit_combo_check(wk, kind, i);
        for (j = 0; j < n; j++) {
            if ((ef = Pull_work(0, 3, 0)) == NULL) return;
            ef_head(ef, wk, set02_ef_move);
            ef->unk_020 = i;
            ef->unk_021 = j;
            ef->model_id = model_tbl__242[kind];
            ef->model = &model_work[0x20];
            M2C_FIELD(ef, s8 *, 0x24) = 5;
            M2C_FIELD(ef, s16 *, 0x3E) = x;
            ef->vel_x = x;
            M2C_FIELD(ef, s16 *, 0x42) = y;
            ef->vel_y = y;
            ef->scale_x = scale_tbl__243[i];
            M2C_FIELD(ef, f32 *, 0x4C) = scale_tbl__243[i];
            ef_common_tail(ef);
            memset(ef->unk_0A8, 0x10, 4);
        }
    }
}

/* 0x2C5330: one ikari (rage) mark part: +0x20 = p, +0x21 = q, +0x88 = set06_mdl_tbl[p], +0x24 = 0,
   +0x90/+0x94 = a/b, +0x3E = wk+0x3E + a, +0x42 = wk+0x42 - b when wk+0xAC & 0x8000 else + b,
   +0x48/+0x4C = 1.0f, +0xA4 = wk+0xA4. */
__attribute__((weak)) void ef_mark_comn_002C5330(PLW *wk, s32 a, s32 b, s32 p, s32 q) {
    PLW *ef = Pull_work(0, 3, 0);
    s16 sa = a, sb = b;

    if (ef == NULL) return;
    ef_head(ef, wk, ef_ikari_move);
    ef->unk_020 = p;
    ef->unk_021 = q;
    ef->model_id = set06_mdl_tbl[ef->unk_020];
    ef->model = &model_work[0x20];
    M2C_FIELD(ef, s8 *, 0x24) = 0;
    ef->vel_x = sa;
    ef->vel_y = sb;
    M2C_FIELD(ef, s16 *, 0x3E) = M2C_FIELD(wk, s16 *, 0x3E) + sa;
    if (M2C_FIELD(wk, u16 *, 0xAC) & 0x8000) M2C_FIELD(ef, s16 *, 0x42) = M2C_FIELD(wk, s16 *, 0x42) - sb;
    else M2C_FIELD(ef, s16 *, 0x42) = M2C_FIELD(wk, s16 *, 0x42) + sb;
    ef->scale_x = 1.0f;
    M2C_FIELD(ef, f32 *, 0x4C) = 1.0f;
    ef->dir = wk->dir;
    ef_common_tail(ef);
}

/* 0x2C5250: seven parts, (p, q) = (0, 0..5) then (1, 0). */
void port_ef_ikari_set(PLW *wk, s32 a, s32 b) {
    s32 q;

    for (q = 0; q < 6; q++) ef_mark_comn_002C5330(wk, a, b, 0, q);
    ef_mark_comn_002C5330(wk, a, b, 1, 0);
}
__attribute__((weak)) void ef_hit_comn(PLW *wk, s16 x, s16 y, s32 part, s32 no) { port_ef_hit_comn(wk, x, y, part, no); }
__attribute__((weak)) void hit_efct_set(PLW *wk, s16 x, s16 y) { port_hit_efct_set(wk, x, y); }
__attribute__((weak)) void ef_ikari_set(PLW *wk, s32 a, s32 b) { port_ef_ikari_set(wk, a, b); }
