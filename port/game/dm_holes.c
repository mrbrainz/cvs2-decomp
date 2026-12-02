/* Host bodies for small src/dm.c functions that are still INCLUDE_ASM, transcribed from the asm
   (asm/nonmatchings/dm/<name>.s) so the native slice can run dm_data_set end to end.
   Weak: once the matching session matches a function in src/dm.c, the game C definition wins.
   Not matched C: offsets/branches follow the asm; names are the PLW.txt / ATKBOX field names. */
#include "common.h"
#include "plw.h"

s32 at_shl_ck(PLW *wk);

/* 0x147620: on guard (def +0x187 == -1) the attacker's +0x153 = -1; for a shell the owner's
   +0x194 = -2 (ATKBOX kind 2) or -1. */
__attribute__((weak)) void hit_flag_set(PLW *atk, PLW *def) {
    ATKBOX *ab = def->hit_atk;
    PLW *own = atk->owner;

    if (def->dm_kind != -1) return;
    atk->hit_flag = -1;
    if (at_shl_ck(atk) != 1) return;
    own->shl_hit = ab->kind == 2 ? -2 : -1;
}

/* 0x14AD20: defender side flag +0x185 (0 => pushback/launch x negated) from the attacker's dir and
   ATKBOX+0x0B: 4 = by position (and +0x18B = 5 when attacker +0x202 >= 25), 3 = by position inverted,
   >= 0 = xor with the value, < 0 = by position. */
__attribute__((weak)) void shock_set(PLW *atk, PLW *def) {
    s8 k;

    def->hit_dir = atk->dir;
    k = (s8)def->hit_atk->unk_0B[0];
    if (k == 4) {
        if (atk->target_dist >= 25) def->bound_kind = 5;
        def->hit_dir = def->pos_x < atk->pos_x ? 0 : 1;
    } else if (k == 3) {
        def->hit_dir = atk->pos_x < def->pos_x ? 0 : 1;
    } else if (k >= 0) {
        def->hit_dir ^= (u8)k;
    } else {
        def->hit_dir = def->pos_x < atk->pos_x ? 0 : 1;
    }
}

#include "m2c.h"
extern SYS *Sys;
extern PLW player_work[2];
void dm_cnt_calc(PLW *, PLW *);
void piyo_calc(PLW *);
void pl_counter_sd(PLW *);
void dm_calc_die(PLW *);
s8 na_check(void);
void CpSnd_na_vo_Req(s32, s32);
void slow_time_set(PLW *, s32);
void Vib_req(s32, s32);
void pl_all_stop(PLW *);
u32 Rnd(void);
void CpSnd_pl_vo_Req(PLW *, s32);
void pl_dm1_sd(PLW *);
/* 0x3814E0 / 0x3815B0: semantic dispatch tables, host function pointers. */
void dm_set_ashi(PLW *);
void dm_set_bbokki(PLW *);
void dm_set_body0(PLW *);
void dm_set_body1(PLW *);
void dm_set_body2(PLW *);
void dm_set_dkihon(PLW *);
void dm_set_down(PLW *);
void dm_set_edown(PLW *);
void dm_set_fdown(PLW *);
void dm_set_guru(PLW *);
void dm_set_hbokki(PLW *);
void dm_set_head0(PLW *);
void dm_set_head1(PLW *);
void dm_set_head2(PLW *);
void dm_set_kihon(PLW *);
void dm_set_kuzure(PLW *);
void dm_set_land(PLW *);
void dm_set_ne(PLW *);
void dm_set_nml(PLW *);
void dm_set_pdown(PLW *);
void dm_set_poidown(PLW *);
void dm_set_poison(PLW *);
void dm_set_ranbu(PLW *);
void dm_set_seiou(PLW *);
void dm_set_sit0(PLW *);
void dm_set_sit1(PLW *);
void dm_set_sit2(PLW *);
void dm_set_sleep(PLW *);
void dm_set_tobi(PLW *);
void dm_set_vec(PLW *);
static void (*const normal_reaction[50])(PLW *) = {
    dm_set_nml, dm_set_nml, dm_set_nml, dm_set_head0, dm_set_head1,
    dm_set_head2, dm_set_body0, dm_set_body1, dm_set_body2, dm_set_sit0,
    dm_set_sit1, dm_set_sit2, dm_set_tobi, dm_set_down, dm_set_ashi,
    dm_set_dkihon, dm_set_hbokki, dm_set_bbokki, dm_set_dkihon, dm_set_kihon,
    dm_set_kihon, dm_set_fdown, dm_set_kihon, dm_set_kihon, dm_set_pdown,
    dm_set_dkihon, dm_set_guru, dm_set_dkihon, dm_set_dkihon, dm_set_dkihon,
    dm_set_sleep, dm_set_dkihon, dm_set_ne, dm_set_kuzure, dm_set_kuzure,
    dm_set_kihon, dm_set_kihon, dm_set_poison, dm_set_nml, dm_set_ranbu,
    dm_set_kihon, dm_set_kihon, dm_set_poidown, dm_set_vec, dm_set_vec,
    dm_set_vec, dm_set_vec, dm_set_vec, dm_set_land, dm_set_seiou,
};
static void (*const air_reaction[50])(PLW *) = {
    dm_set_tobi, dm_set_tobi, dm_set_tobi, dm_set_tobi, dm_set_tobi,
    dm_set_tobi, dm_set_tobi, dm_set_tobi, dm_set_tobi, dm_set_tobi,
    dm_set_tobi, dm_set_tobi, dm_set_tobi, dm_set_down, dm_set_ashi,
    dm_set_down, dm_set_down, dm_set_down, dm_set_dkihon, dm_set_fdown,
    dm_set_fdown, dm_set_fdown, dm_set_pdown, dm_set_pdown, dm_set_pdown,
    dm_set_dkihon, dm_set_guru, dm_set_edown, dm_set_dkihon, dm_set_down,
    dm_set_sleep, dm_set_dkihon, dm_set_ne, dm_set_down, dm_set_down,
    dm_set_edown, dm_set_edown, dm_set_poison, dm_set_down, dm_set_ranbu,
    dm_set_poidown, dm_set_poidown, dm_set_poidown, dm_set_vec, dm_set_vec,
    dm_set_vec, dm_set_vec, dm_set_vec, dm_set_land, dm_set_guru,
};

/* 0x1477E0..0x147BC0. M2C_FIELD keeps the documented PS2 offsets for fields whose
   generated PLW names are still opaque; typed PLW bases use the host offset map. */
__attribute__((weak)) void no_guard_set(PLW *atk, PLW *def) {
    ATKBOX *ab = def->hit_atk;
    PLW *own = at_shl_ck(atk) == 1 ? atk->owner : atk;
    s8 mode, reaction;
    if (!M2C_FIELD(Sys, s8 *, 0x115)) {
        M2C_FIELD(Sys, s8 *, 0x115) = def->side + 1;
        if (own->is_cpu) M2C_FIELD(own->opp, s8 *, 0x543)++;
    }
    dm_cnt_calc(own, def);
    M2C_FIELD(def, s8 *, 0x192) = 1;
    def->reversal_timer = 0;
    if (def->atck_flag && (s8)def->frame_attr[3] >= 0) {
        def->counter_hit = 1; M2C_FIELD(def, s8 *, 0x252) = 1;
        pl_counter_sd(def);
    }
    if (!def->prev_routine_1 && def->prev_routine_2 == 16) {
        def->counter_hit = 1; M2C_FIELD(def, s8 *, 0x252) = 1;
        pl_counter_sd(def);
    }
    if (!def->counter_hit) {
        mode = M2C_FIELD(Sys, s8 *, 0x14E + def->slot);
        if ((mode == 1 || (mode == 2 && !(Rnd() & 1))) &&
            def->prev_routine_1 != 1 && def->prev_routine_1 != 3) {
            def->counter_hit = 1; M2C_FIELD(def, s8 *, 0x252) = 1;
            pl_counter_sd(def);
        }
    }
    piyo_calc(def);
    if (def->vital < 0) { dm_calc_die(def); return; }
    if (M2C_FIELD(Sys, u32 *, 0x120) < 300 && !M2C_FIELD(Sys, s16 *, 0x150) &&
        (M2C_FIELD(ab, s8 *, 0x13) || atk->oricom_timer)) {
        M2C_FIELD(Sys, s16 *, 0x150) = 300;
        if (M2C_FIELD(Sys, s8 *, 0x30) != 64 && !player_work[0].ko_state &&
            !player_work[1].ko_state && na_check() == 1) CpSnd_na_vo_Req(141, 8);
    }
    M2C_FIELD(def, s8 *, 0x213) = M2C_FIELD(ab, s8 *, 0x17);
    if (M2C_FIELD(ab, s8 *, 0x1D)) slow_time_set(def, M2C_FIELD(ab, s8 *, 0x1D));
    mode = M2C_FIELD(ab, s8 *, 0x13);
    if (mode == 2) { M2C_FIELD(def, s8 *, 0x213) = 1; Vib_req(def->slot, 5); }
    if (mode == 1 || mode == 3) Vib_req(def->slot, 4);
    if (mode == 0) Vib_req(def->slot, 3);
    reaction = M2C_FIELD(ab, s8 *, 0x0D);
    /* Original table has 50 entries; invalid indices are a corrupt attack box. */
    if (def->dizzy_flag || def->air_flag) air_reaction[(u8)reaction](def);
    else normal_reaction[(u8)reaction](def);
    if (def->dm_kind == 12 || def->down_flag) {
        if (!def->ko_state) {
            pl_all_stop(def);
            CpSnd_pl_vo_Req(def, (Rnd() & 1) + 2);
        }
    } else pl_dm1_sd(def);
}

/* 0x148380..0x1484E8: byte-sized dizzy accumulation, including wrap before
   the unsigned threshold comparison and threshold growth before the 150 cap. */
__attribute__((weak)) void piyo_calc(PLW *def) {
    ATKBOX *ab = def->hit_atk;
    PLW *opp = def->opp;
    u8 amount = M2C_FIELD(ab, u8 *, 0x0C);
    s8 mode;
    if ((s8)amount == -1 || def->vital < 0) return;
    if (!amount && !(ab->level & 0x80)) {
        mode = M2C_FIELD(ab, s8 *, 0x13);
        if (mode == 0 || mode == 1) amount = ab->level & 0x7F;
        else if (mode == 2 || mode == 3) amount = 0;
    }
    if (def->counter_hit) amount = amount * 120 / 100;
    if (opp->oricom_timer || M2C_FIELD(opp, s8 *, 0x1F6) || M2C_FIELD(opp, u8 *, 0x1AE) ||
        M2C_FIELD(def, s8 *, 0x18C)) return;
    M2C_FIELD(def, u8 *, 0x19E) += (s8)amount;
    if (M2C_FIELD(def, u8 *, 0x19E) < M2C_FIELD(def, u8 *, 0x19F)) return;
    def->dizzy_flag = 1;
    M2C_FIELD(def, u8 *, 0x19F) += 3;
    if (M2C_FIELD(def, u8 *, 0x19F) > 150) M2C_FIELD(def, u8 *, 0x19F) = 150;
    M2C_FIELD(def, s16 *, 0x20A) = 0;
    M2C_FIELD(def, u8 *, 0x19E) = 0;
    M2C_FIELD(def, s8 *, 0x1DE) = 1;
    M2C_FIELD(def, s8 *, 0x213) = 1;
    M2C_FIELD(def, s8 *, 0x18C) = 1;
}

void combo_nando(PLW *);
extern s16 vital_total[2];
/* 0x1484F0..0x148610: combo count saturates only at exactly 100; record
   announcement requires a new maximum >= 5 and elapsed time strictly > 300. */
__attribute__((weak)) void dm_cnt_calc(PLW *atk, PLW *def) {
    if (def->combo_cnt == 100) return;
    if (!def->combo_cnt || def->dm_kind == -1) vital_total[def->slot] = 0;
    def->combo_cnt++;
    combo_nando(def);
    if (M2C_FIELD(atk, u8 *, 0x191) >= def->combo_cnt) return;
    M2C_FIELD(atk, u8 *, 0x191) = def->combo_cnt;
    if (def->combo_cnt < 5 || M2C_FIELD(Sys, s16 *, 0x150) ||
        M2C_FIELD(Sys, u32 *, 0x120) <= 300) return;
    M2C_FIELD(Sys, s16 *, 0x150) = 300;
    if (M2C_FIELD(Sys, s8 *, 0x30) == 64 || player_work[0].ko_state ||
        player_work[1].ko_state) return;
    if (na_check() == 1) CpSnd_na_vo_Req(143, 8);
}

/* get_2d_pan (src/rank.c) is real C but is not linked into this slice, and its callers in src/pl_2BD270.c
   (pl_oricom_sd, pl_n_stock_sd, pl_k_stock_sd) call it with no argument (m2c lost the live a0), so the real body
   would read an undefined pointer. Slice-only host body: the on-screen centre (0xC0 of 0..0x17F). Pan only feeds
   the sound request and is not observed here. Weak: unused once a build links rank.c. */
__attribute__((weak)) s32 get_2d_pan(void) { return 0xC0; }
