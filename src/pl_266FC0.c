#include "common.h"
#include "plw.h"
static void em_mv20(PLW *wk);
void pl_bdash_set(PLW *wk);
void pl_dm_to_clr(PLW *wk);
void psyco_set();
void poison_set();
void fire_set();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
void elec_set();
void sleep_param_set();
s32 pl_turn_ck();
void pl_sit_set();
void pl_mv110();
static void pl_mv0E3_exit_set();
void pl_mv022();
void pl_mv020();
void pl_dm23();
void pl_com_clr();
#include "m2c.h"
static void vit_rcv_sub(PLW *wk);
void sp_gauge_sub(PLW *wk);
void pl_type_set(PLW *wk);
void pl_range_ck(PLW *wk);
void pl_init(PLW *wk);
void pl_move_00267DC0(PLW *wk);
void sp_gauge_up_set(s32 arg0);
void pl_dm_init1(PLW *wk);
void dm_grd_init(PLW *wk);
s32 pl_jatck_set(PLW *arg0);
void pl_jump_set(PLW *arg0);
void pl_mv023(PLW *arg0);
void pl_mv021(PLW *arg0);
void pl_mv013(PLW *arg0);
void pl_mv011(PLW *arg0);
void pl_mv001(PLW *arg0);
void pl_mv002(PLW *arg0);
void nage_dir_set();
void dm_down0();
void pl_to_clr();
void pl_move21();
void pl_dm24();
void pl_to_normal();
static void em_mv22();
void pl_walk_rate();
void move1_exit_set();
void dm_chr_dir_set();
extern void (*dm0_jmp_tbl__2552[])();
void damage0();
s32 pl_swalk_ck();
s32 rate_escape0();
void pl_mv131();
s32 rate_dash();
void pl_mv09();
s32 pl_dm01();
void pl_dm00();
void dm_guru();
s32 dm_down_init();
void dm_goro();
void yoke_checker();
void plxx_lost3();
void pl_type_changer();
void pl_r_check();
void pl_mv08(void *arg0);
void pl_mv07();
void pl_to_ochi();
void pl_mv038();
void pl_mv003();
void joke_ck();
void dm_nage();
s32 dm_down();
void dm_ashi();

extern u8 dm_bound_tbl[];
extern s32 dm_vector_tbl[][4];

void sake_atck_set(PLW *wk);
void player_move_main();
void pl_lever_set(PLW *wk);
void chr_dir_sub(PLW *wk, PLW *pl);
void pl_yusen_set(PLW *wk);
void player_move(void);
void player_move(void) {
    chr_dir_sub(&player_work[0], &player_work[1]);
    chr_dir_sub(&player_work[1], &player_work[0]);
    player_work[0].unk_158[0] = player_work[0].air_flag;
    player_work[1].unk_158[0] = player_work[1].air_flag;
    player_work[0].reversal_flag = 0;
    player_work[1].reversal_flag = 0;
    if (Sys->unk_03B[0xE9] == 0) {
        pl_lever_set(&player_work[0]);
        pl_lever_set(&player_work[1]);
        player_move_main();
    }
    if (player_work[0].unk_1F2[3] != 0 || player_work[1].unk_1F2[3] != 0) {
        player_work[0].draw_prio = 0;
        player_work[1].draw_prio = 0;
        if (player_work[0].unk_1F2[3] != 0) {
            if (player_work[0].unk_1F2[3] < 0) {
                if (player_work[1].unk_1F2[3] < 0) {
                    player_work[1].draw_prio += 8;
                } else {
                    player_work[0].draw_prio += 8;
                }
            } else {
                player_work[1].draw_prio += 8;
            }
        } else if (player_work[1].unk_1F2[3] < 0) {
            player_work[1].draw_prio += 8;
        } else {
            player_work[0].draw_prio += 8;
        }
        if (player_work[0].draw_prio < player_work[1].draw_prio) {
            player_work[0].obj_prio = 3;
            player_work[1].obj_prio = 4;
        } else {
            player_work[0].obj_prio = 4;
            player_work[1].obj_prio = 3;
        }
    } else {
    pl_yusen_set(&player_work[0]);
    pl_yusen_set(&player_work[1]);
    if (player_work[0].catch_state == 0 && player_work[1].catch_state == 0) {
        if (player_work[0].draw_prio < player_work[1].draw_prio) {
            player_work[0].obj_prio = 3;
            player_work[1].obj_prio = 4;
        } else {
            player_work[0].obj_prio = 4;
            player_work[1].obj_prio = 3;
        }
    } else if (player_work[0].catch_state == 1) {
        if (player_work[1].unk_14F[3] == 0) {
            player_work[0].obj_prio = 4;
            player_work[1].obj_prio = 3;
        } else {
            player_work[0].obj_prio = 3;
            player_work[1].obj_prio = 4;
        }
    } else {
        if (player_work[0].unk_14F[3] == 0) {
            player_work[1].obj_prio = 4;
            player_work[0].obj_prio = 3;
        } else {
            player_work[1].obj_prio = 3;
            player_work[0].obj_prio = 4;
        }
    }
}
}

void pl_main();
void player_move_main(PLW *wk) {
    if ((player_work->catch_state != CATCH_NONE) || (player_work[1].catch_state != 0)) {
        if (player_work->catch_state > 0) {
            pl_main(player_work);
            pl_main(&player_work[1]);
            return;
        }
        pl_main(&player_work[1]);
        pl_main(player_work);
        return;
    }
    if (!(Rnd() & 1)) {
        pl_main(player_work);
        pl_main(&player_work[1]);
        if (player_work->catch_state < 0) {
            pl_main(player_work);
        }
    } else {
        pl_main(&player_work[1]);
        pl_main(player_work);
        if (player_work[1].catch_state < 0) {
            pl_main(&player_work[1]);
        }
    }
}

s32 pl_win_ck();
void pl_lever_set(PLW *wk) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_6;
    s8 temp_a0;

    if (wk->is_cpu == 0) {
        wk->raw_lever_old = wk->raw_lever;
        wk->raw_lever_trg_old = wk->raw_lever_trg;
        wk->raw_lever = *wk->lever_src;
        wk->raw_lever_trg = (s16) wk->raw_lever & ~(s16) wk->raw_lever_old;
        wk->raw_lever_rel = (s16) wk->raw_lever_old & ~(s16) wk->raw_lever;
        wk->raw_lever_chg = (s16) wk->raw_lever ^ (s16) wk->raw_lever_old;
        wk->lever_old = wk->lever;
        wk->lever_trg_old = wk->lever_trg;
        wk->lever = wk->raw_lever;
        wk->lever_trg = wk->raw_lever_trg;
        wk->lever_rel = wk->raw_lever_rel;
        if (wk->dir != 0) {
            temp_v0 = (u16) ((s16) wk->lever & LEVER_HORIZ_MASK);
            if ((temp_v0 != 0) && ((u16) temp_v0 != 0xC)) {
                wk->lever ^= LEVER_HORIZ_MASK;
            }
            temp_v0_2 = (u16) ((s16) wk->lever_trg & LEVER_HORIZ_MASK);
            if ((temp_v0_2 != 0) && ((u16) temp_v0_2 != 0xC)) {
                wk->lever_trg ^= LEVER_HORIZ_MASK;
            }
            temp_v0_3 = (u16) ((s16) wk->lever_rel & LEVER_HORIZ_MASK);
            if ((temp_v0_3 != 0) && ((u16) temp_v0_3 != 0xC)) {
                wk->lever_rel ^= LEVER_HORIZ_MASK;
            }
        }
        wk->lever_chg = (s16) wk->lever ^ (s16) wk->lever_old;
        wk->lever_act = wk->lever;
        wk->lever2_old = wk->lever2;
        wk->lever2_trg_old = wk->lever2_trg;
        wk->lever2 = wk->raw_lever;
        wk->lever2_trg = wk->raw_lever_trg;
        wk->lever2_rel = wk->raw_lever_rel;
        if (wk->opp_dir != 0) {
            temp_v0_4 = (u16) ((s16) wk->lever2 & LEVER_HORIZ_MASK);
            if ((temp_v0_4 != 0) && ((u16) temp_v0_4 != 0xC)) {
                wk->lever2 ^= LEVER_HORIZ_MASK;
            }
            temp_v0_5 = (u16) ((s16) wk->lever2_trg & LEVER_HORIZ_MASK);
            if ((temp_v0_5 != 0) && ((u16) temp_v0_5 != 0xC)) {
                wk->lever2_trg ^= LEVER_HORIZ_MASK;
            }
            temp_v0_6 = (u16) ((s16) wk->lever2_rel & LEVER_HORIZ_MASK);
            if ((temp_v0_6 != 0) && ((u16) temp_v0_6 != 0xC)) {
                wk->lever2_rel ^= LEVER_HORIZ_MASK;
            }
        }
        wk->lever2_chg = (s16) wk->lever2 ^ (s16) wk->lever2_old;
        if ((pl_win_ck(wk) == 1) && ((wk->lever_act = 0, temp_a0 = wk->routine_1, (temp_a0 != 4)) || (temp_a0 != 6))) {
            memset((s32) &wk->lever, 0, 0x24);
        }
    } else {
        memset((s32) &wk->lever, 0, 0x24);
    }
}

void chr_dir_sub(PLW *wk, PLW *pl) {
    s32 diff;
    u8 dir;

    diff = (s16)(*(s16 *)((u8 *)wk + 0x3E) - *(s16 *)((u8 *)pl + 0x3E));
    if (diff < 0) {
        dir = 1;
        diff = (s16)-diff;
    } else {
        dir = 0;
    }
    if ((s16)(diff + 8) > 0x10) {
        wk->opp_dir = dir;
    }
}

void pl_main();
void pl_main(PLW *wk) {
    if (wk->routine_0 == 0) {
        pl_init(wk);
        wk->disp_on = 1;
        wk->dir = wk->slot ^ 1;
        return;
    }
    pl_move_00267DC0(wk);
}

extern u8 pl_init_pos_tbl[];
extern u8 pl_action_flag[2];
extern s8 gp_guard_timer[2];
M2C_UNK oni_tbl_set();
extern s8 gp_hp_max[2];
extern s16 gp_hp_max_timer[2];
extern s8 gp_hp_min[2];
extern s16 gp_hp_min_timer[2];
extern s16 gp_jmark_timer[2];
extern s8 gp_penalty[2];
extern s16 gp_penalty_timer[2];
void pl_init(PLW *wk) {
    struct vec3 { f32 v[3]; };
    s16 temp_v0_2;
    s16 temp_v0_3;
    s32 var_v1;
    s8 temp_v1;

    land_pos_set(wk);
    pl_to_clr(wk);
    wk->work_status = 1;
    wk->routine_0 += 1;
    wk->routine_1 = PL_R1_INTRO;
    wk->routine_2 = PL_R2_STAND;
    wk->step = 0;
    pl_type_set(wk);
    oni_tbl_set();
    *(struct vec3 *)((u8 *)wk + 0x3C) = *(struct vec3 *)(pl_init_pos_tbl + wk->slot * 0xC);
    wk->ground_y = wk->pos_y;
    pl_action_flag[wk->slot] = 0;
    gp_guard_timer[wk->slot] = 0;
    gp_penalty[wk->slot] = 0;
    gp_hp_max[wk->slot] = 0;
    gp_hp_min[wk->slot] = 0;
    gp_jmark_timer[wk->slot] = M2C_FIELD(Sys, s16 *, 0x10C);
    gp_penalty_timer[wk->slot] = M2C_FIELD(Sys, s16 *, 0x10C);
    gp_hp_max_timer[wk->slot] = M2C_FIELD(Sys, s16 *, 0x10C);
    gp_hp_min_timer[wk->slot] = M2C_FIELD(Sys, s16 *, 0x10C);
    wk->dizzy_flag = 0;
    wk->combo_cnt = 0;
    wk->unk_17C[4] = 0;
    if (Sys->unk_03B[0xD6] == wk->slot) {
        wk->vital = M2C_FIELD(wk, s16 *, 0x536);
        wk->unk_146 = M2C_FIELD(wk, s16 *, 0x536);
    } else {
        wk->vital = wk->vital_max;
        wk->unk_146 = wk->vital_max;
    }
    if (Sys->unk_03B[0x13] == 1) {
        wk->vital = wk->vital_max;
        wk->unk_146 = wk->vital_max;
    }
    if (Sys->unk_03B[0xB] == 1) {
        if (wk->unk_54B[0] & 0x10) {
            wk->vital = M2C_FIELD(wk, s16 *, 0x536);
            wk->unk_146 = M2C_FIELD(wk, s16 *, 0x536);
        } else {
            wk->vital = wk->vital_max;
            wk->unk_146 = wk->vital_max;
        }
    }
    temp_v1 = Sys->unk_03B[0xB];
    if (((temp_v1 == 2) || (temp_v1 == 7)) && ((Sys->unk_03B[0xD6] != wk->slot) || (Sys->unk_126[4] != 0))) {
        temp_v0_2 = wk->vital_max;
        var_v1 = temp_v0_2 >> 3;
        if (temp_v0_2 < 0) {
            var_v1 = (s32) (temp_v0_2 + 7) >> 3;
        }
        temp_v0_3 = var_v1 * M2C_FIELD(wk->slot + (u32) Sys, s8 *, 0x160);
        wk->vital = temp_v0_3;
        wk->unk_146 = temp_v0_3;
        M2C_FIELD(wk, s16 *, 0x518) = (s16) wk->vital;
    }
    pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_STAND);
    if (Sys->unk_13C[1] != 0) {
        pl_to_normal(wk);
    }
}

void gc_init(PLW *wk);
void gc_init(PLW *wk) {
    s8 temp_a2;
    s8 temp_a2_2;

    wk->guard_delay = 0;
    wk->unk_1A8[0] = 0x30;
    if (wk->unk_1EA[1] == 1) {
        temp_a2 = wk->unk_1A8[0];
        wk->unk_1A8[0] = (temp_a2 * 0x50) / 100;
    }
    if (wk->unk_1EA[2] == 1) {
        temp_a2_2 = wk->unk_1A8[0];
        wk->unk_1A8[0] = (temp_a2_2 * 0x5A) / 100;
    }
    wk->guard_bar = wk->unk_1A8[0];
    wk->unk_1AA[0] = 0;
}

extern u8 pl_gc_sub_tbl[];
void gc_ctr_set(PLW *wk);
void gc_ctr_set(PLW *wk) {
    s8 temp_a1;
    s8 temp_a2;
    s32 half;

    if (wk->unk_1EA[1] != 0) {
        wk->unk_1AA[0] = 0x1F;
        return;
    }
    if (wk->unk_1EA[2] != 0) {
        wk->unk_1AA[0] = 0x1F;
        return;
    }
    temp_a1 = wk->unk_1A8[0];
    temp_a2 = wk->guard_bar;
    half = temp_a1 / 2;
    if (temp_a2 < half) {
        wk->unk_1AA[0] = ((u8 **)pl_gc_sub_tbl)[wk->char_id][temp_a2];
        return;
    }
    wk->unk_1AA[0] = 0x1F;
}

extern void (*pl_sp_clr_jmp[])();
void pl_com_all_clr(void *arg0);
void pl_com_all_clr(void *arg0) {
    s32 var_s0;
    u8 *var_s1;

    var_s0 = 0;
    var_s1 = arg0;
    do {
        pl_com_clr(var_s1 + 0x258);
        var_s0 += 1;
        var_s1 += 8;
    } while (var_s0 < 0xC);
    pl_sp_clr_jmp[M2C_FIELD(arg0, s8 *, 1)](arg0);
}

void pl_command_clr();
void pl_command_clr(s32 arg0) {
    s32 var_s0;
    s32 var_s1;

    var_s1 = arg0;
    var_s0 = 0;
    do {
        pl_com_clr(var_s1 + 0x2C0);
        var_s0 += 1;
        var_s1 += 8;
    } while (var_s0 < 0x18);
}

void pl_com_clr(PLW *wk) {
    wk->work_status = 0;
    wk->char_id = 0;
    M2C_FIELD(wk, s16 *, 6) = 0;
    wk->disp_on = 0;
    wk->chain_id = 0;
    wk->routine_0 = 0;
    wk->routine_1 = PL_R1_FREE;
}

void timer_dec_sub(PLW *wk);
void hit_type_clr();
void pl_special_ck(PLW *wk);
s32 em_eye_ck();
M2C_UNK slow_time_set(PLW *, M2C_UNK);
extern void (*pl_move_tbl[])();
void pl_move_2(PLW *wk);
void pl_move_2(PLW *wk) {
    PLW *temp_s0;
    u8 *s1p;
    s8 temp_v0;
    u8 temp_v1;

    temp_s0 = wk->opp;
    s1p = (u8 *)temp_s0->unk_3C0;
    temp_v1 = (u8) wk->super_freeze;
    if ((temp_v1 | (u8) temp_s0->super_freeze) == 0) {
        if (wk->is_cpu != 0) {
            if (em_eye_ck() == 1) {
                em_eye_set(wk);
            }
        } else {
            pl_special_ck(wk);
        }
        timer_dec_sub(wk);
        pl_move_tbl[wk->routine_1](wk);
    } else if (temp_v1 != 0) {
        if (wk->is_cpu != 0) {
            if (em_eye_ck() == 1) {
                em_eye_set(wk);
            }
        } else {
            pl_special_ck(wk);
        }
        timer_dec_sub(wk);
        pl_move_tbl[wk->routine_1](wk);
    }
    pl_r_check(wk);
    if (wk->ko_state == KO_GP_CHECKED) {
        wk->ko_state = KO_SLOWMO;
        wk->unk_212[0] = 3;
        slow_time_set(wk, 0);
    }
    if (wk->ko_state == KO_SLOWMO) {
        temp_v0 = wk->unk_212[0] - 1;
        wk->unk_212[0] = temp_v0;
        if ((s8) temp_v0 == 0) {
            wk->ko_state = KO_VOICE_DONE;
            if (wk->dm_kind != DM_KIND_KUZURE_KO) {
                if (temp_s0->char_id == CHAR_SGK) {
                    if (s1p[1] == 0) {
                        goto block_22;
                    }
                } else {
block_22:
                    CpSnd_pl_vo_Req(wk, 0);
                }
            } else {
                CpSnd_pl_vo_Req(wk, 0x17);
            }
        }
    }
    hit_type_clr(wk);
    pl_type_changer(wk);
    yoke_checker(wk);
}

void target_dist(PLW *wk);
void pl_move_00267DC0(PLW *wk) {
    PLW *temp_s1;
    s8 temp_a0;
    s8 temp_v0;

    temp_s1 = wk->opp;
    target_dist(wk);
    if ((((u8) wk->unk_1A3[1] == 0) | ((u8) temp_s1->unk_1A3[1] == 0)) != 0) {
        if (wk->routine_2 != PL_R2_SUPER) {
            sp_gauge_sub(wk);
        }
    }
    vit_rcv_sub(wk);
    temp_a0 = Sys->unk_158[wk->slot];
    switch (temp_a0) {
    case 0:
        temp_v0 = wk->unk_252[4];
        if ((temp_v0 != temp_a0) && (temp_v0 == 1)) {
            gc_init(wk);
        }
        break;
    case 2:
    case 3:
        break;
    case 1:
        if (wk->guard_bar > 0) {
            wk->guard_bar = 0;
        }
        break;
    }
    if (wk->unk_252[4] != Sys->unk_158[wk->slot]) {
        gc_ctr_set(wk);
        wk->unk_252[4] = Sys->unk_158[wk->slot];
    }
    pl_move_2(wk);
}

extern s8 vit_rcv_ok[4];
extern s16 vit_rcv_timer[4];
void vit_rcv_time_set(PLW *wk);
void vit_rcv_time_set(PLW *wk) {
    if ((Sys->unk_132[wk->slot] == 2) || (Sys->unk_132[wk->slot] == 1)) {
        vit_rcv_timer[wk->side] = 0x3C;
        vit_rcv_ok[wk->slot] = 0;
    }
}

static void vit_rcv_sub(PLW *wk) {
    if (wk->routine_1 != PL_R1_FREE || special_req_ck() == 1) {
        return;
    }
    switch (Sys->unk_132[wk->slot]) {
    case 2:
        break;
    case 1:
        if (wk->vital > wk->vital_low) {
            wk->vital = wk->vital_low;
            vit_rcv_ok[wk->slot] = 0;
        } else if (vit_rcv_ok[wk->slot] != 0) {
            wk->vital += 200;
            if (wk->vital > wk->vital_low) {
                wk->vital = wk->vital_low;
                vit_rcv_ok[wk->slot] = 0;
            }
        }
        break;
    case 0:
        return;
    case 3:
        return;
    }
    if (vit_rcv_ok[wk->slot] != 0) {
        if (Sys->unk_03B[0xB] == 2 || Sys->unk_03B[0xB] == 7) {
            if (wk->vital == *(s16 *)wk->unk_518) {
                vit_rcv_ok[wk->slot] = 0;
                return;
            }
            wk->vital += 200;
            if (wk->vital > *(s16 *)wk->unk_518) {
                wk->vital = *(s16 *)wk->unk_518;
            }
        } else {
            if (wk->vital == wk->vital_max) {
                vit_rcv_ok[wk->slot] = 0;
                return;
            }
            wk->vital += 200;
            if (wk->vital > wk->vital_max) {
                wk->vital = wk->vital_max;
            }
        }
    } else if (vit_rcv_timer[wk->slot] != 0) {
        if (--vit_rcv_timer[wk->slot] == 0) {
            vit_rcv_ok[wk->slot] = 1;
        }
    } else {
        vit_rcv_ok[wk->slot] = 1;
    }
}

void timer_dec_sub(PLW *wk) {
    s16 temp_v1_16;
    s16 temp_v1_23;
    s16 temp_v1_24;
    s16 var_v1;
    s8 temp_a0;
    s8 temp_v1;
    s8 temp_v1_10;
    s8 temp_v1_11;
    s8 temp_v1_12;
    s8 temp_v1_13;
    s8 temp_v1_14;
    s8 temp_v1_15;
    s8 temp_v1_17;
    s8 temp_v1_18;
    s8 temp_v1_19;
    s8 temp_v1_21;
    s8 temp_v1_25;
    s8 temp_v1_26;
    s8 temp_v1_27;
    s8 temp_v1_28;
    s8 temp_v1_2;
    s8 temp_v1_3;
    s8 temp_v1_4;
    s8 temp_v1_5;
    s8 temp_v1_6;
    s8 temp_v1_7;
    s8 temp_v1_8;
    s8 temp_v1_9;
    u8 temp_v1_20;
    u8 temp_v1_22;
    struct { s8 p[0x20c]; s16 v; } *wk20c = (void *)wk;

    if ((s32) wk->shell_cnt < 0) {
        wk->shell_cnt = 0;
    }
    if ((special_req_ck() == 0) && (wk->hitstop == 0) && (wk->hitstop2 == 0)) {
        temp_v1 = wk->unk_240[0xA];
        if (temp_v1 != 0) {
            wk->unk_240[0xA] = temp_v1 - 1;
        }
        temp_v1_2 = wk->unk_240[0xB];
        if (temp_v1_2 != 0) {
            wk->unk_240[0xB] = temp_v1_2 - 1;
        }
        temp_v1_3 = wk->unk_1B9[4];
        if (temp_v1_3 != 0) {
            wk->unk_1B9[4] = temp_v1_3 - 1;
        }
        temp_v1_4 = wk->unk_1B9[7];
        if (temp_v1_4 != 0) {
            wk->unk_1B9[7] = temp_v1_4 - 1;
        }
        temp_v1_5 = wk->unk_1B9[5];
        if (temp_v1_5 != 0) {
            wk->unk_1B9[5] = temp_v1_5 - 1;
        }
        temp_v1_6 = wk->unk_1B9[8];
        if (temp_v1_6 != 0) {
            wk->unk_1B9[8] = temp_v1_6 - 1;
        }
        temp_v1_7 = wk->unk_1B9[6];
        if (temp_v1_7 != 0) {
            wk->unk_1B9[6] = temp_v1_7 - 1;
        }
        temp_v1_8 = wk->unk_1B9[9];
        if (temp_v1_8 != 0) {
            wk->unk_1B9[9] = temp_v1_8 - 1;
        }
        temp_v1_9 = wk->unk_1B9[0x10];
        if (temp_v1_9 != 0) {
            wk->unk_1B9[0x10] = temp_v1_9 - 1;
        }
        temp_v1_10 = wk->unk_1B9[0xD];
        if (temp_v1_10 != 0) {
            wk->unk_1B9[0xD] = temp_v1_10 - 1;
        }
        temp_v1_11 = wk->unk_1B9[0x11];
        if (temp_v1_11 != 0) {
            wk->unk_1B9[0x11] = temp_v1_11 - 1;
        }
        temp_v1_12 = wk->unk_1B9[0xE];
        if (temp_v1_12 != 0) {
            wk->unk_1B9[0xE] = temp_v1_12 - 1;
        }
        temp_v1_13 = wk->unk_1B9[0x12];
        if (temp_v1_13 != 0) {
            wk->unk_1B9[0x12] = temp_v1_13 - 1;
        }
        temp_v1_14 = wk->unk_1B9[0xF];
        if (temp_v1_14 != 0) {
            wk->unk_1B9[0xF] = temp_v1_14 - 1;
        }
    }
    temp_v1_15 = wk->unk_1A3[0];
    if (temp_v1_15 != 0) {
        wk->unk_1A3[0] = temp_v1_15 - 1;
    }
    if (wk->oricom_timer != 0) {
        if ((wk->routine_1 == PL_R1_FREE) && (wk->routine_2 == PL_R2_SUPER)) {
            wk->sp_gauge = 0;
        } else {
            temp_v1_16 = wk->cc_drain_timer - 1;
            wk->cc_drain_timer = temp_v1_16;
            if ((s16) temp_v1_16 == 0) {
                ((struct { s8 p[0x23a]; s16 v; } *)wk)->v = 3;
                wk->oricom_timer -= 1;
                if (wk->oricom_timer <= 0) {
                    wk->atck_btn = 0;
                    wk->oricom_timer = 0;
                }
                wk->sp_gauge = wk->oricom_timer;
            }
        }
    }
    temp_v1_17 = wk->invuln_timer;
    if (temp_v1_17 != 0) {
        wk->invuln_timer = temp_v1_17 - 1;
    }
    temp_v1_18 = wk->unk_252[3];
    if (temp_v1_18 != 0) {
        wk->unk_252[3] = temp_v1_18 - 1;
    }
    temp_v1_19 = wk->unk_14F[0];
    if (temp_v1_19 != 0) {
        wk->unk_14F[0] = temp_v1_19 - 1;
    }
    temp_v1_20 = (u8) wk->reversal_timer;
    if (temp_v1_20 != 0) {
        wk->reversal_timer = temp_v1_20 - 1;
    }
    if ((wk->hitstop == 0) && (wk->hitstop2 == 0)) {
        temp_a0 = wk->gcrush_timer;
        if ((temp_a0 != 0) && (wk->air_flag == AIR_GROUND)) {
            wk->gcrush_timer = temp_a0 - 1;
            if (wk->gcrush_timer <= 0) {
                wk->gcrush_timer = 0;
                wk->guard_crush = 0;
            }
        }
        temp_v1_21 = wk->juggle_timer;
        if (temp_v1_21 != 0) {
            wk->juggle_timer = temp_v1_21 - 1;
        }
        temp_v1_22 = (u8) wk->unk_190[0];
        if (temp_v1_22 != 0) {
            wk->unk_190[0] = temp_v1_22 - 1;
        }
    }
    temp_v1_23 = wk->piyo_reset_timer;
    if (temp_v1_23 != 0) {
        temp_v1_24 = temp_v1_23 - 1;
        wk->piyo_reset_timer = temp_v1_24;
        if ((s16) temp_v1_24 <= 0) {
            wk->unk_19E[0] = 0;
        }
    }
    if ((Sys->unk_000[wk->slot + 0x158] == 0) && (wk->vital >= 0)) {
        temp_v1_25 = wk->guard_delay;
        if (temp_v1_25 != 0) {
            wk->guard_delay = temp_v1_25 - 1;
        } else {
            temp_v1_26 = wk->unk_1AA[0];
            if (temp_v1_26 != 0) {
                temp_v1_27 = temp_v1_26 - 1;
                wk->unk_1AA[0] = temp_v1_27;
                if ((s8) temp_v1_27 == 0) {
                    wk->guard_bar += 1;
                    if (wk->guard_bar < wk->unk_1A8[0]) {
                        gc_ctr_set(wk);
                    }
                }
            }
        }
    }
    wk20c->v = 0;
    temp_v1_28 = wk->unk_1DA[1];
    if (temp_v1_28 != 0) {
        wk->unk_1DA[1] = temp_v1_28 - 1;
        if (wk->unk_1DA[1] & 1) {
            wk20c->v = 1;
        } else {
            wk20c->v = -1;
        }
    }
}

void target_dist(PLW *wk) {
    HITBOX sp8;
    HITBOX *temp_a1;
    PLW *temp_t2;
    s16 var_a3;
    s16 var_a2;
    s16 var_v1;
    u8 temp_v1;

    temp_t2 = wk->opp;
    if (wk->work_status != 0) {
        temp_v1 = M2C_FIELD(temp_t2->hurt_idx, u8 *, 3);
        if (temp_v1 != 0) {
            temp_a1 = &temp_t2->box_tbl3[temp_v1 & 0xFF];
            sp8 = *temp_a1;
            var_a3 = sp8.x;
            var_a2 = -sp8.w;
            if (wk->opp_dir != 1) {
                var_a3 = -var_a3;
                var_a2 = -var_a2;
            }
            var_a3 = var_a3 + var_a2;
            var_a3 = var_a3 + temp_t2->pos_x;
            var_v1 = var_a3 - wk->pos_x;
            if (var_v1 < 0) {
                var_v1 = -var_v1;
            }
            wk->target_dist = var_v1;
        } else {
            var_v1 = temp_t2->pos_x - wk->pos_x;
            if (var_v1 < 0) {
                var_v1 = -var_v1;
            }
            wk->target_dist = var_v1;
        }
    }
}

void hit_type_clr(PLW *wk) {
    if ((wk->work_status != 0) && (wk->frame->atk_idx == 0)) {
        wk->opp->hit_id = 0;
    }
}

extern void (*pl_move0_tbl[])();
void pl_move0(PLW *wk);
void pl_move0(PLW *wk) {
    s8 temp_v0;
    s8 temp_v0_2;
    s8 temp_v1;
    s8 temp_v1_2;

    temp_v1 = wk->hitstop;
    if ((temp_v1 != 0) || (wk->hitstop2 != 0)) {
        temp_v0 = wk->hitstop2;
        if (temp_v0 != 0) {
            wk->hitstop2 = temp_v0 - 1;
            temp_v0_2 = wk->hitstop;
            if (temp_v0_2 != 0) {
                wk->hitstop = temp_v0_2 - 1;
            }
            hs_char_move2(wk);
        } else if (temp_v1 != 0) {
            wk->hitstop -= 1;
            hs_char_move(wk);
        }
        wk->atck_btn = (s16) wk->atck_btn | (s16) wk->lever_trg;
        goto block_21;
    }
    if ((wk->is_cpu != 0) && ((Sys->unk_13E == 0) || (Sys->unk_13B == 0) || (Sys->unk_032 == 0))) {
        temp_v1_2 = wk->routine_2;
        if ((temp_v1_2 != 9) && (temp_v1_2 != 0xA) && ((u32) (temp_v1_2 - 0xC) > 3U) && ((u32) (temp_v1_2 - 0x11) > 2U)) {
            enemy_read(wk);
            if ((wk->routine_0 == 1) && (wk->routine_1 == PL_R1_THROW)) {
                pl_move_2(wk);
                return;
            }
        }
    }
    pl_move0_tbl[wk->routine_2](wk);
block_21:
    pl_range_ck(wk);
}

void pl_r_check(PLW *wk) {

}

extern void (*pl_mv00_tbl__896[])();
void pl_mv00();
void pl_mv00(PLW *wk) {
    wk->unk_1DE[0] = 0;
    pl_mv00_tbl__896[wk->step]();
}

void pl_mv000();
void pl_mv000(PLW *wk) {
    wk->step += 1;
    wk->unk_1B4[0] = 0;
    if ((wk->is_cpu != 0) && (wk->crouch != 0)) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_CROUCH);
        pl_mv002(wk);
        return;
    }
    pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_STAND);
    pl_mv001(wk);
}

s32 pl_atck_ck();
void pl_atck_set(PLW *arg0);
void pl_win_set();
void pl_time_over();
s32 pl_guard_ck(PLW *wk);
s32 pl_nage_ck(PLW *arg0);
void pl_nage_set();
s32 pl_sit_ck();
void pl_swalk_set(PLW *wk);
void pl_turn_set();
s32 pl_escape_ck();
s32 pl_escape_set(PLW *arg0);
s32 sp_gauge_up_ck();
s32 pl_here_ck(PLW *arg0);
void pl_guard_set();
s32 pl_jump_ck();
s32 pl_fdash_ck();
s32 pl_bdash_ck();
s32 pl_walk_ck();
void pl_walk_set();
void pl_fdash_set(PLW *wk);
void pl_mv001(PLW *arg0) {
    arg0->crouch = 0;
    if (Sys->unk_13B != 0) {
        pl_time_over();
        return;
    }
    if (pl_win_ck() == 1) {
        pl_win_set(arg0);
        return;
    }
    if (pl_here_ck(arg0) == 1 || Sys->unk_13E != 0) {
        pl_char_move(arg0);
        return;
    }
    if (pl_turn_ck(arg0) == 1) {
        pl_turn_set(arg0);
        return;
    }
    if (arg0->is_cpu != 0) {
        pl_char_move(arg0);
        return;
    }
    if (pl_escape_ck(arg0) == 1) {
        pl_escape_set(arg0);
        return;
    }
    if (sp_gauge_up_ck(arg0) == 1) {
        sp_gauge_up_set((s32) arg0);
        return;
    }
    if (pl_nage_ck(arg0) == 1) {
        pl_nage_set(arg0);
        return;
    }
    if (pl_atck_ck(arg0) == 1) {
        pl_atck_set(arg0);
        return;
    }
    if (pl_swalk_ck(arg0) == 1) {
        pl_swalk_set(arg0);
        return;
    }
    if (pl_sit_ck(arg0) == 1) {
        pl_sit_set(arg0);
        return;
    }
    if (pl_jump_ck(arg0) == 1) {
        pl_jump_set(arg0);
        return;
    }
    if (pl_guard_ck(arg0) == 1) {
        pl_guard_set(arg0);
        return;
    }
    if (pl_walk_ck(arg0) == 1) {
        pl_walk_set(arg0);
        return;
    }
    if (pl_fdash_ck(arg0) == 1) {
        pl_fdash_set(arg0);
        return;
    }
    if (pl_bdash_ck(arg0) == 1) {
        pl_bdash_set(arg0);
        return;
    }
    pl_char_move(arg0);
}

void pl_stand_set();
void pl_mv002(PLW *arg0) {
    arg0->crouch = 1;
    if (Sys->unk_13B != 0) {
        pl_time_over();
        return;
    }
    if (pl_win_ck() == 1) {
        pl_win_set(arg0);
        return;
    }
    if (pl_here_ck(arg0) == 1) {
        pl_char_move(arg0);
        return;
    }
    if (pl_turn_ck(arg0) == 1) {
        pl_turn_set(arg0);
        return;
    }
    if (arg0->is_cpu != 0) {
        pl_char_move(arg0);
        return;
    }
    if (pl_escape_ck(arg0) == 1) {
        pl_escape_set(arg0);
        return;
    }
    if (sp_gauge_up_ck(arg0) == 1) {
        sp_gauge_up_set((s32) arg0);
        return;
    }
    if (pl_nage_ck(arg0) == 1) {
        pl_nage_set(arg0);
        return;
    }
    if (pl_atck_ck(arg0) == 1) {
        pl_atck_set(arg0);
        return;
    }
    if (pl_swalk_ck(arg0) == 1) {
        pl_swalk_set(arg0);
        return;
    }
    if (pl_sit_ck(arg0) == 0) {
        pl_stand_set(arg0);
        return;
    }
    if (pl_guard_ck(arg0) == 1) {
        pl_guard_set(arg0);
        return;
    }
    pl_char_move(arg0);
}

void pl_mv003(PLW *wk) {
    pl_char_move(wk);
}

extern void (*pl_mv01_tbl__1006[])();
void pl_mv01();
void pl_mv01(PLW *wk) {
    wk->unk_1DE[0] = 0;
    pl_mv01_tbl__1006[wk->step]();
}

void pl_mv010();
void pl_mv010(PLW *wk) {
    wk->step += 1;
    if (wk->is_cpu != 0) {
        pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_CROUCH_DOWN);
    }
    pl_mv011(wk);
}

void pl_to_sit();
void pl_mv011(PLW *arg0) {
    if (Sys->unk_13B != 0) {
        pl_time_over();
        return;
    }
    if (pl_win_ck() == 1) {
        pl_win_set(arg0);
        return;
    }
    if (arg0->is_cpu != 0) {
        if (pl_turn_ck(arg0) == 1) {
            pl_turn_set(arg0);
            return;
        }
        if ((s8) arg0->frm_flags < 0) {
            pl_to_sit(arg0);
            return;
        }
        pl_char_move(arg0);
        return;
    }
    if (pl_escape_ck(arg0) == 1) {
        pl_escape_set(arg0);
        return;
    }
    if (sp_gauge_up_ck(arg0) == 1) {
        sp_gauge_up_set((s32) arg0);
        return;
    }
    if (pl_nage_ck(arg0) == 1) {
        pl_nage_set(arg0);
        return;
    }
    if (pl_atck_ck(arg0) == 1) {
        pl_atck_set(arg0);
        return;
    }
    if (pl_jump_ck(arg0) == 1) {
        pl_jump_set(arg0);
        return;
    }
    if (pl_guard_ck(arg0) == 1) {
        pl_guard_set(arg0);
        return;
    }
    if (pl_swalk_ck(arg0) == 1) {
        pl_swalk_set(arg0);
        return;
    }
    if (pl_sit_ck(arg0) == 0) {
        if (pl_walk_ck(arg0) == 1) {
            pl_walk_set(arg0);
            return;
        }
        if (pl_fdash_ck(arg0) == 1) {
            pl_fdash_set(arg0);
            return;
        }
        if (pl_bdash_ck(arg0) == 1) {
            pl_bdash_set(arg0);
            return;
        }
        arg0->step += 1;
        pl_char_set(arg0, ANIM_KIND_SYS, (u8) arg0->frm_03 + 4);
        return;
    }
    if (pl_turn_ck(arg0) == 1) {
        pl_turn_set(arg0);
        return;
    }
    if ((s8) arg0->frm_flags < 0) {
        pl_to_sit(arg0);
        return;
    }
    pl_char_move(arg0);
}

void pl_mv012();
void pl_mv012(PLW *wk) {
    wk->step += 1;
    if (wk->is_cpu != 0) {
        pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_STAND_UP);
    }
    pl_mv013(wk);
}

void pl_mv013(PLW *arg0) {
    if (Sys->unk_13B != 0) {
        pl_time_over();
        return;
    }
    if (pl_win_ck() == 1) {
        pl_win_set(arg0);
        return;
    }
    if (arg0->is_cpu != 0) {
        if (pl_turn_ck(arg0) == 1) {
            pl_turn_set(arg0);
            return;
        }
        if ((s8) arg0->frm_flags < 0) {
            pl_to_normal(arg0);
            return;
        }
        pl_char_move(arg0);
        return;
    }
    if (pl_escape_ck(arg0) == 1) {
        pl_escape_set(arg0);
        return;
    }
    if (sp_gauge_up_ck(arg0) == 1) {
        sp_gauge_up_set((s32) arg0);
        return;
    }
    if (pl_nage_ck(arg0) == 1) {
        pl_nage_set(arg0);
        return;
    }
    if (pl_atck_ck(arg0) == 1) {
        pl_atck_set(arg0);
        return;
    }
    if (pl_jump_ck(arg0) == 1) {
        pl_jump_set(arg0);
        return;
    }
    if (pl_guard_ck(arg0) == 1) {
        pl_guard_set(arg0);
        return;
    }
    if (pl_sit_ck(arg0) == 1) {
        arg0->step = 0;
        pl_char_set(arg0, ANIM_KIND_SYS, (u8) arg0->frm_03 + 7);
        return;
    }
    if (pl_fdash_ck(arg0) == 1) {
        pl_fdash_set(arg0);
        return;
    }
    if (pl_bdash_ck(arg0) == 1) {
        pl_bdash_set(arg0);
        return;
    }
    if (pl_turn_ck(arg0) == 1) {
        pl_turn_set(arg0);
        return;
    }
    if ((s8) arg0->frm_flags < 0) {
        pl_to_normal(arg0);
        return;
    }
    pl_char_move(arg0);
}

extern void (*pl_mv02_tbl__1133[])();
void pl_mv02();
void pl_mv02(PLW *wk) {
    wk->unk_1DE[0] = 0;
    pl_mv02_tbl__1133[wk->step]();
}

void pl_mv020(PLW *wk) {
    wk->step += 1;
    wk->crouch = 0;
    em_mv20(wk);
}

static void em_mv20(PLW *wk) {
    wk->dir = (s8) wk->opp_dir;
    if (wk->unk_022 == 0) {
        pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_WALK_F);
    } else {
        pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_WALK_B);
    }
    pl_walk_rate(wk);
    pl_mv021(wk);
}

void pl_walk_sub();
void pl_mv021(PLW *arg0) {
    u8 temp_v1;

    if (Sys->unk_13B != 0) {
        pl_time_over();
        return;
    }
    if (pl_win_ck() == 1) {
        pl_win_set(arg0);
        return;
    }
    if (pl_here_ck(arg0) == 1) {
        pl_char_move(arg0);
        return;
    }
    if (arg0->is_cpu != 0) {
        if (pl_turn_ck(arg0) == 1) {
            em_mv20(arg0);
            return;
        }
        temp_v1 = (u8) arg0->unk_49C[5];
        if (temp_v1 != arg0->unk_022) {
            arg0->unk_022 = (s8) temp_v1;
            em_mv20(arg0);
            return;
        }
        arg0->pos_fx_x += arg0->vel_x;
        pl_char_move(arg0);
        return;
    }
    if (pl_escape_ck(arg0) == 1) {
        pl_escape_set(arg0);
        return;
    }
    if (sp_gauge_up_ck(arg0) == 1) {
        sp_gauge_up_set((s32) arg0);
        return;
    }
    if (pl_nage_ck(arg0) == 1) {
        pl_nage_set(arg0);
        return;
    }
    if (pl_atck_ck(arg0) == 1) {
        pl_atck_set(arg0);
        return;
    }
    if (pl_jump_ck(arg0) == 1) {
        pl_jump_set(arg0);
        return;
    }
    if (pl_guard_ck(arg0) == 1) {
        pl_guard_set(arg0);
        return;
    }
    if (pl_swalk_ck(arg0) == 1) {
        pl_swalk_set(arg0);
        return;
    }
    if (pl_sit_ck(arg0) == 1) {
        pl_sit_set(arg0);
        return;
    }
    if (pl_walk_ck(arg0) == 0) {
        pl_to_normal(arg0);
        return;
    }
    if (pl_fdash_ck(arg0) == 1) {
        pl_fdash_set(arg0);
        return;
    }
    if (pl_bdash_ck(arg0) == 1) {
        pl_bdash_set(arg0);
        return;
    }
    if (pl_turn_ck(arg0) == 1) {
        pl_turn_set(arg0);
        return;
    }
    pl_walk_sub(arg0);
    pl_char_move(arg0);
}

void pl_mv022(PLW *wk) {
    wk->step += 1;
    wk->crouch = 1;
    em_mv22(wk);
}

static void em_mv22(PLW *wk) {
    wk->dir = (s8) wk->opp_dir;
    pl_walk_rate(wk);
    pl_mv023(wk);
}

void pl_mv023(PLW *arg0) {
    u8 temp_v1;

    if (Sys->unk_13B != 0) {
        pl_time_over();
        return;
    }
    if (pl_win_ck() == 1) {
        pl_win_set(arg0);
        return;
    }
    if (pl_here_ck(arg0) == 1) {
        pl_char_move(arg0);
        return;
    }
    if (arg0->is_cpu != 0) {
        if (pl_turn_ck(arg0) == 1) {
            em_mv22(arg0);
            return;
        }
        temp_v1 = (u8) arg0->unk_49C[5];
        if (temp_v1 != arg0->unk_022) {
            arg0->unk_022 = (s8) temp_v1;
            em_mv22(arg0);
            return;
        }
        arg0->pos_fx_x += arg0->vel_x;
        pl_char_move(arg0);
        return;
    }
    if (pl_escape_ck(arg0) == 1) {
        pl_escape_set(arg0);
        return;
    }
    if (sp_gauge_up_ck(arg0) == 1) {
        sp_gauge_up_set((s32) arg0);
        return;
    }
    if (pl_nage_ck(arg0) == 1) {
        pl_nage_set(arg0);
        return;
    }
    if (pl_atck_ck(arg0) == 1) {
        pl_atck_set(arg0);
        return;
    }
    if (pl_jump_ck(arg0) == 1) {
        pl_jump_set(arg0);
        return;
    }
    if (pl_guard_ck(arg0) == 1) {
        pl_guard_set(arg0);
        return;
    }
    if (pl_swalk_ck(arg0) == 0) {
        pl_to_sit(arg0);
        return;
    }
    if (pl_sit_ck(arg0) == 0) {
        pl_stand_set(arg0);
        return;
    }
    if (pl_walk_ck(arg0) == 1) {
        pl_walk_set(arg0);
        return;
    }
    if (pl_fdash_ck(arg0) == 1) {
        pl_fdash_set(arg0);
        return;
    }
    if (pl_bdash_ck(arg0) == 1) {
        pl_bdash_set(arg0);
        return;
    }
    if (pl_turn_ck(arg0) == 1) {
        pl_turn_set(arg0);
        return;
    }
    pl_walk_sub(arg0);
    pl_char_move(arg0);
}

extern void (*pl_mv03_tbl__1275[])();
void pl_mv03();
void pl_mv03(PLW *wk) {
    wk->unk_1DE[0] = 0;
    pl_mv03_tbl__1275[wk->step]();
}

void pl_mv030(PLW *wk);
void pl_mv030(PLW *wk) {
    s16 temp_v0;
    s32 temp_a1;
    s8 temp_v1;

    temp_v0 = wk->wait_timer - 1;
    wk->wait_timer = temp_v0;
    if ((s16) temp_v0 <= 0) {
        wk->step += 1;
        wk->crouch = 0;
        wk->air_flag = AIR_AIRBORNE;
        wk->unk_190[0] = 0;
        wk->unk_1A3[0] = 0;
        if ((wk->unk_1EE[0] == 1) && (wk->is_cpu == 0) && !(wk->lever & LEVER_UP)) {
            temp_a1 = wk->vel_y;
            wk->vel_y = (temp_a1 * 0x4B) / 100;
            wk->wait_timer = 0;
            wk->jump_type = JUMP_SMALL;
        }
        temp_v1 = wk->unk_022;
        if (temp_v1 == 1) {
            pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_JUMP_F);
        } else if (temp_v1 == -1) {
            pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_JUMP_B);
        } else {
            pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_JUMP_N);
        }
        pl_jump_sd(wk);
        ef_jmp_set(wk);
    }
    pl_char_move(wk);
}

s32 pl_jump_sub();
s32 pl_jump_sub();
s32 pl_jump_sub();
s32 pl_jump_sub();
s32 pl_jump_sub();
s32 pl_delta_ck(void *arg0);
void pl_delta_set();
s32 pl_jump_sub();
s32 em_delta_ck(PLW *);
s32 em_jatck_ck(PLW *);
void pl_mv031(PLW *arg0);
void pl_mv031(PLW *arg0) {
    pl_jump_sub();
    if (arg0->ground_y > arg0->pos_y) {
        land_pos_set(arg0);
        arg0->air_flag = AIR_GROUND;
        arg0->atck_flag = 0;
        arg0->atck_btn = 0;
        arg0->unk_1DE[1] = 0;
        pl_com_clr((PLW *)&arg0->unk_258[0x10]);
        pl_to_clr(arg0);
        if (arg0->is_cpu == 0) {
            if (arg0->jump_type == JUMP_SMALL) {
                arg0->step += 1;
                arg0->jump_type = JUMP_NORMAL;
                arg0->wait_timer = 5;
                pl_char_set(arg0, ANIM_KIND_SYS, SYS_ANIM_LAND);
            } else {
                arg0->jump_type = JUMP_NORMAL;
                if (pl_nage_ck(arg0) == 1) {
                    pl_nage_set(arg0);
                } else if (pl_atck_ck(arg0) == 1) {
                    pl_atck_set(arg0);
                } else if (pl_guard_ck(arg0) == 1) {
                    pl_guard_set(arg0);
                } else if (pl_turn_ck(arg0) == 1) {
                    pl_turn_set(arg0);
                } else {
                    arg0->step += 1;
                    arg0->wait_timer = 0;
                    pl_char_set(arg0, ANIM_KIND_SYS, SYS_ANIM_LAND);
                }
            }
        } else {
            arg0->step += 1;
            if (arg0->jump_type == JUMP_SMALL) {
                arg0->jump_type = JUMP_NORMAL;
                arg0->wait_timer = 5;
                pl_char_set(arg0, ANIM_KIND_SYS, SYS_ANIM_LAND);
            } else {
                arg0->jump_type = JUMP_NORMAL;
                arg0->wait_timer = 0;
                pl_char_set(arg0, ANIM_KIND_SYS, SYS_ANIM_LAND);
            }
        }
        pl_land_sd(arg0);
        ef_gr_set(arg0, 0, 0);
        return;
    }
    if (arg0->is_cpu == 0) {
        if (pl_nage_ck(arg0) == 1) {
            pl_nage_set(arg0);
            return;
        }
        if (pl_atck_ck(arg0) == 1) {
            pl_jatck_set(arg0);
            return;
        }
        if (pl_guard_ck(arg0) == 1) {
            pl_guard_set(arg0);
            return;
        }
        if (pl_delta_ck(arg0) == 1) {
            pl_delta_set(arg0);
            return;
        }
        pl_char_move(arg0);
        return;
    }
    if (em_jatck_ck(arg0) != 1) {
        if (em_delta_ck(arg0) == 1) {
            pl_delta_set(arg0);
            return;
        }
        pl_char_move(arg0);
    }
}

void pl_mv032(PLW *arg0);
void pl_mv032(PLW *arg0) {
    s16 temp_v0;

    temp_v0 = arg0->wait_timer - 1;
    arg0->wait_timer = temp_v0;
    if ((s16) temp_v0 >= 0) {
        pl_char_move(arg0);
        return;
    }
    if (arg0->is_cpu != 0) {
        if ((s8) arg0->frm_flags < 0) {
            enemy_reset();
            pl_to_normal(arg0);
            return;
        }
        pl_char_move(arg0);
        return;
    }
    if (Sys->unk_13B != 0) {
        pl_time_over();
        return;
    }
    if (pl_win_ck() == 1) {
        pl_win_set(arg0);
        return;
    }
    if (pl_nage_ck(arg0) == 1) {
        pl_nage_set(arg0);
        return;
    }
    if (pl_atck_ck(arg0) == 1) {
        pl_atck_set(arg0);
        return;
    }
    if (pl_guard_ck(arg0) == 1) {
        pl_guard_set(arg0);
        return;
    }
    if (pl_turn_ck(arg0) == 1) {
        pl_turn_set(arg0);
        return;
    }
    if ((s8) arg0->frm_flags < 0) {
        if (pl_sit_ck(arg0) == 1) {
            pl_to_sit(arg0);
            return;
        }
        pl_to_normal(arg0);
        return;
    }
    pl_char_move(arg0);
}

M2C_UNK oricom_jatck_ck(PLW *);
s32 pl_touroku(PLW *);
M2C_UNK touroku_nando(PLW *);
void pl_mv033();
void pl_mv033(PLW *wk) {
    s8 temp_v0;
    s8 temp_v0_2;

    temp_v0 = wk->unk_1AA[1];
    if (temp_v0 != 0) {
        wk->unk_1AA[1] = temp_v0 - 1;
    }
    temp_v0_2 = wk->unk_1DA[0];
    if (temp_v0_2 != 0) {
        wk->unk_1DA[0] = temp_v0_2 - 1;
    }
    pl_jump_sub(wk);
    if (wk->ground_y > wk->pos_y) {
        if (wk->vel_y < 0) {
            wk->atck_flag = 0;
            land_pos_set(wk);
            wk->air_flag = AIR_GROUND;
            wk->atck_btn = 0;
            wk->unk_1DE[1] = 0;
            wk->step = 2;
            if (wk->jump_type == JUMP_SMALL) {
                wk->wait_timer = 7;
                pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_LAND);
            } else {
                wk->wait_timer = 1;
                pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_LAND);
            }
            wk->jump_type = JUMP_NORMAL;
            pl_land_sd(wk);
            ef_gr_set(wk, 0, 0);
            goto block_14;
        }
        goto block_12;
    }
block_12:
    if (pl_touroku(wk) == 1) {
        wk->chain_flag = 1;
        wk->unk_1DE[1] = 1;
        pl_jatck_set(wk);
        touroku_nando(wk);
        return;
    }
block_14:
    pl_char_move(wk);
    oricom_jatck_ck(wk);
}

M2C_UNK land_pos_ck();
M2C_UNK land_pos_ck(PLW *);
void pl_mv034(PLW *arg0);
void pl_mv034(PLW *arg0) {
    pl_jump_sub();
    if ((land_pos_ck(arg0) == 1) && (arg0->vel_y < 0)) {
        land_pos_set(arg0);
        arg0->air_flag = AIR_GROUND;
        M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
        if (arg0->is_cpu == 0) {
            if (pl_nage_ck(arg0) == 1) {
                pl_nage_set(arg0);
            } else if (pl_atck_ck(arg0) == 1) {
                pl_atck_set(arg0);
            } else if (pl_guard_ck(arg0) == 1) {
                pl_guard_set(arg0);
            } else if (pl_turn_ck(arg0) == 1) {
                pl_turn_set(arg0);
            } else {
                arg0->step = 2;
                arg0->wait_timer = 0;
                if (arg0->jump_type == JUMP_NORMAL) {
                    pl_char_set(arg0, ANIM_KIND_SYS, SYS_ANIM_LAND);
                } else {
                    pl_char_set(arg0, ANIM_KIND_SYS, SYS_ANIM_LAND);
                }
            }
        } else {
            arg0->step = 2;
            arg0->wait_timer = 0;
            if (arg0->jump_type == JUMP_NORMAL) {
                pl_char_set(arg0, ANIM_KIND_SYS, SYS_ANIM_LAND);
            } else {
                pl_char_set(arg0, ANIM_KIND_SYS, SYS_ANIM_LAND);
            }
        }
        pl_land_sd(arg0);
        ef_gr_set(arg0, 0, 0);
        return;
    }
    if (arg0->is_cpu == 0) {
        if (pl_nage_ck(arg0) == 1) {
            pl_nage_set(arg0);
            return;
        }
        if (pl_atck_ck(arg0) == 1) {
            pl_jatck_set(arg0);
            return;
        }
        if (pl_delta_ck((void *) arg0) == 1) {
            pl_delta_set(arg0);
            return;
        }
        pl_char_move(arg0);
        return;
    }
    pl_char_move(arg0);
}

void pl_mv035();
void pl_mv035(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step = 1;
        wk->jump_type = JUMP_NORMAL;
        wk->vel_x = M2C_FIELD(wk->rate_tbl, s32 *, 0x10);
        wk->vel_y = M2C_FIELD(wk->rate_tbl, s32 *, 0x14);
        wk->acc_x = M2C_FIELD(wk->rate_tbl, s32 *, 0x18);
        wk->acc_y = M2C_FIELD(wk->rate_tbl, s32 *, 0x1C);
        wk->dir ^= 1;
        if (wk->dir != 0) {
            wk->vel_x = -wk->vel_x;
            wk->acc_x = -wk->acc_x;
        }
        pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_JUMP_F);
        pl_trijump_sd(wk);
        return;
    }
    pl_char_move(wk);
}

void pl_mv036(PLW *arg0);
void pl_mv036(PLW *arg0) {
    s16 temp_v0;

    pl_jump_sub();
    if ((land_pos_ck(arg0) == 1) && (arg0->vel_y < 0)) {
        land_pos_set(arg0);
        arg0->air_flag = AIR_GROUND;
        M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
        if (arg0->is_cpu == 0) {
            if (pl_nage_ck(arg0) == 1) {
                pl_nage_set(arg0);
            } else if (pl_atck_ck(arg0) == 1) {
                pl_atck_set(arg0);
            } else if (pl_guard_ck(arg0) == 1) {
                pl_guard_set(arg0);
            } else if (pl_turn_ck(arg0) == 1) {
                pl_turn_set(arg0);
            } else {
                arg0->step = 2;
                arg0->wait_timer = 0;
                if (arg0->jump_type == JUMP_NORMAL) {
                    pl_char_set(arg0, ANIM_KIND_SYS, SYS_ANIM_LAND);
                } else {
                    pl_char_set(arg0, ANIM_KIND_SYS, SYS_ANIM_LAND);
                }
            }
        } else {
            arg0->step = 2;
            arg0->wait_timer = 0;
            if (arg0->jump_type == JUMP_NORMAL) {
                pl_char_set(arg0, ANIM_KIND_SYS, SYS_ANIM_LAND);
            } else {
                pl_char_set(arg0, ANIM_KIND_SYS, SYS_ANIM_LAND);
            }
        }
        pl_land_sd(arg0);
        ef_gr_set(arg0, 0, 0);
        return;
    }
    temp_v0 = arg0->timer - 1;
    arg0->timer = temp_v0;
    if ((s16) temp_v0 <= 0) {
        arg0->step = 1;
        M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
    }
    pl_char_move(arg0);
}

void pl_jump_rate();
void pl_mv037(PLW *wk);
void pl_mv037(PLW *wk) {
    s8 temp_v1;

    wk->step = 0;
    wk->dir = (s8) wk->opp_dir;
    wk->unk_4A6[0] = 0;
    wk->unk_022 = (s8) (*(u8 *)&wk->unk_49C[5]);
    wk->unk_190[0] = 8;
    wk->crouch = 0;
    if (wk->unk_1EE[0] == 1) {
        wk->wait_timer = 6;
    } else {
        temp_v1 = wk->char_id;
        if (temp_v1 == 4 || temp_v1 == 6 || temp_v1 == 0x18) {
            wk->wait_timer = 5;
        } else {
            wk->wait_timer = 2;
        }
    }
    pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_JUMP_START);
    pl_jump_rate(wk);
}

void pl_mv038(PLW *wk) {
    pl_to_ochi();
}

void pl_mv039(PLW *wk);
void pl_mv039(PLW *wk) {
    s16 temp_v0;
    s32 temp_a0;
    s32 temp_v1;
    s32 temp_v1_2;
    s8 temp_v1_3;

    temp_v0 = wk->wait_timer - 1;
    wk->wait_timer = temp_v0;
    if ((s16) temp_v0 <= 0) {
        wk->step = 1;
        wk->crouch = 0;
        wk->unk_190[0] = 0;
        wk->air_flag = AIR_AIRBORNE;
        wk->unk_1A3[0] = 0;
        temp_v1 = wk->vel_x;
        wk->vel_x = (temp_v1 * 0xF) / 10;
        temp_v1_2 = wk->acc_x;
        wk->acc_x = (temp_v1_2 * 0xF) / 10;
        if (wk->unk_022 == 0) {
            temp_a0 = wk->vel_y;
            wk->vel_y = (temp_a0 * 0x73) / 100;
        }
        temp_v1_3 = wk->unk_022;
        if (temp_v1_3 == 1) {
            pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_JUMP_F);
        } else if (temp_v1_3 == -1) {
            pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_JUMP_B);
        } else {
            pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_JUMP_N);
        }
        ef_zanzo_set((s32) wk, 1);
        pl_jump_sd(wk);
        ef_jmp_set(wk);
        return;
    }
    pl_char_move(wk);
}

void pl_mv03a(PLW *wk);
void pl_mv03a(PLW *wk) {
    s8 temp_v1;

    wk->step = 9;
    wk->dir = (s8) wk->opp_dir;
    wk->unk_4A6[0] = 0;
    wk->unk_022 = (s8) (*(u8 *)&wk->unk_49C[5]);
    wk->unk_190[0] = 8;
    wk->crouch = 0;
    wk->jump_type = JUMP_SUPER;
    if (wk->unk_1EE[0] == 1) {
        wk->wait_timer = 6;
    } else {
        temp_v1 = wk->char_id;
        if (temp_v1 == 4 || temp_v1 == 6 || temp_v1 == 0x18) {
            wk->wait_timer = 5;
        } else {
            wk->wait_timer = 2;
        }
    }
    pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_JUMP_START);
    pl_jump_rate(wk);
}

extern void (*pl_mv04_tbl__1528[2])();
void pl_mv04();
void pl_mv04(PLW *wk) {
    wk->unk_1DE[0] = 0;
    pl_mv04_tbl__1528[wk->step]();
}

void pl_mv040(PLW *arg0);
void pl_mv040(PLW *arg0) {
    if (arg0->is_cpu != 0) {
        if ((s8) arg0->frm_flags < 0) {
            if (arg0->crouch == 0) {
                pl_to_normal();
                return;
            }
            pl_to_sit();
            return;
        }
        pl_char_move(arg0);
        return;
    }
    if (pl_escape_ck() == 1) {
        pl_escape_set(arg0);
        return;
    }
    if (sp_gauge_up_ck(arg0) == 1) {
        sp_gauge_up_set((s32) arg0);
        return;
    }
    if (pl_nage_ck(arg0) == 1) {
        pl_nage_set(arg0);
        return;
    }
    if (pl_atck_ck(arg0) == 1) {
        pl_atck_set(arg0);
        return;
    }
    if (pl_jump_ck(arg0) == 1) {
        pl_jump_set(arg0);
        return;
    }
    if (pl_walk_ck(arg0) == 1) {
        pl_walk_set(arg0);
        return;
    }
    if (pl_fdash_ck(arg0) == 1) {
        pl_fdash_set(arg0);
        return;
    }
    if (pl_bdash_ck(arg0) == 1) {
        pl_bdash_set(arg0);
        return;
    }
    if (pl_swalk_ck(arg0) == 1) {
        pl_swalk_set(arg0);
        return;
    }
    if (pl_sit_ck(arg0) == 1) {
        arg0->step += 1;
        pl_char_set(arg0, ANIM_KIND_SYS, (u8) arg0->frm_03 + 0xD);
        return;
    }
    if (pl_guard_ck(arg0) == 1) {
        pl_guard_set(arg0);
        return;
    }
    if ((s8) arg0->frm_flags < 0) {
        pl_to_normal(arg0);
        return;
    }
    pl_char_move(arg0);
}

void pl_mv041(PLW *arg0);
void pl_mv041(PLW *arg0) {
    if (pl_escape_ck(arg0) == 1) {
        pl_escape_set(arg0);
        return;
    }
    if (sp_gauge_up_ck(arg0) == 1) {
        sp_gauge_up_set((s32) arg0);
        return;
    }
    if (pl_nage_ck(arg0) == 1) {
        pl_nage_set(arg0);
        return;
    }
    if (pl_atck_ck(arg0) == 1) {
        pl_atck_set(arg0);
        return;
    }
    if (pl_jump_ck(arg0) == 1) {
        pl_jump_set(arg0);
        return;
    }
    if (pl_guard_ck(arg0) == 1) {
        pl_guard_set(arg0);
        return;
    }
    if (pl_walk_ck(arg0) == 1) {
        pl_walk_set(arg0);
        return;
    }
    if (pl_fdash_ck(arg0) == 1) {
        pl_fdash_set(arg0);
        return;
    }
    if (pl_bdash_ck(arg0) == 1) {
        pl_bdash_set(arg0);
        return;
    }
    if (pl_swalk_ck(arg0) == 1) {
        pl_swalk_set(arg0);
        return;
    }
    if (pl_sit_ck(arg0) == 0) {
        arg0->step = 0;
        pl_char_set(arg0, ANIM_KIND_SYS, M2C_FIELD(arg0, u8 *, 0xB0) + 0xA);
        return;
    }
    if (M2C_FIELD(arg0, s8 *, 0xB3) < 0) {
        pl_to_sit(arg0);
        return;
    }
    pl_char_move(arg0);
}

extern void (*pl_mv05_jmp[])();
void pl_mv05(PLW *wk);
void pl_mv05(PLW *wk) {
    s8 temp_v0_2;
    s8 temp_v0_3;
    u8 temp_v0;

    wk->unk_1DE[0] = 0;
    temp_v0 = (u8) wk->unk_1B9[0x14];
    if (temp_v0 != 0) {
        wk->unk_1B9[0x14] = temp_v0 - 1;
        if (pl_escape_ck() == 1) {
            pl_escape_set(wk);
            return;
        }
        if (sp_gauge_up_ck(wk) == 1) {
            sp_gauge_up_set((s32) wk);
            return;
        }
        goto block_6;
    }
block_6:
    temp_v0_2 = wk->unk_1AA[1];
    if (temp_v0_2 != 0) {
        wk->unk_1AA[1] = temp_v0_2 - 1;
    }
    temp_v0_3 = wk->unk_1DA[0];
    if (temp_v0_3 != 0) {
        wk->unk_1DA[0] = temp_v0_3 - 1;
    }
    if (wk->air_flag == AIR_GROUND) {
        if (pl_touroku(wk) == 1) {
            wk->step = 0;
            wk->chain_flag = 1;
            wk->unk_1DE[1] = 1;
            pl_atck_set(wk);
            touroku_nando(wk);
        } else {
            pl_mv05_jmp[wk->char_id](wk);
        }
    } else if ((s32) (u8) wk->unk_1F8[0] >= 2) {
        if (pl_touroku(wk) == 1) {
            wk->chain_flag = 1;
            wk->unk_1DE[1] = 1;
            pl_jatck_set(wk);
            touroku_nando(wk);
        } else {
            pl_mv05_jmp[wk->char_id](wk);
        }
    } else {
        pl_mv05_jmp[wk->char_id](wk);
    }
    oricom_atck_ck(wk);
}

extern void (*pl_mv06_jmp__1687[])();
void pl_mv06();
void pl_mv06(PLW *wk) {
    wk->unk_1DE[0] = 0;
    pl_mv06_jmp__1687[wk->step]();
}

void pl_mv060(PLW *arg0);
void pl_mv060(PLW *arg0) {
    PLW *temp_s0;
    u8 temp_v1;

    temp_s0 = arg0->opp;
    if (Sys->unk_13B != 0) {
        pl_time_over();
        return;
    }
    if (pl_win_ck() == 1) {
        pl_win_set(arg0);
        return;
    }
    if (arg0->is_cpu != 0) {
        if (em_guard_ck(arg0) == 1) {
            if ((u8) temp_s0->unk_196[2] == 0) {
                if ((temp_s0->air_flag != AIR_GROUND) || (temp_s0->crouch == 0)) {
                    arg0->dir = (s8) arg0->opp_dir;
                    pl_char_move(arg0);
                    return;
                }
                goto block_11;
            }
block_11:
            arg0->step = 2;
            arg0->crouch = 1;
            arg0->dir = (s8) arg0->opp_dir;
            pl_char_set(arg0, ANIM_KIND_SYS, SYS_ANIM_GUARD_CROUCH_HOLD);
            return;
        }
        pl_to_normal(arg0);
        return;
    }
    if (pl_nage_ck(arg0) == 1) {
        pl_nage_set(arg0);
        return;
    }
    if (pl_atck_ck(arg0) == 1) {
        pl_atck_set(arg0);
        return;
    }
    if (pl_jump_ck(arg0) == 1) {
        pl_jump_set(arg0);
        return;
    }
    if (pl_guard_ck(arg0) == 0) {
        arg0->step += 1;
        temp_v1 = arg0->opp_dir;
        if (temp_v1 != arg0->dir) {
            arg0->dir = (s8) temp_v1;
        }
        pl_char_set(arg0, ANIM_KIND_SYS, SYS_ANIM_GUARD_STAND_END);
        return;
    }
    if (arg0->lever & LEVER_DOWN) {
        arg0->step = 2;
        arg0->crouch = 1;
        arg0->dir = (s8) arg0->opp_dir;
        pl_char_set(arg0, ANIM_KIND_SYS, SYS_ANIM_GUARD_CROUCH_HOLD);
        return;
    }
    arg0->dir = (s8) arg0->opp_dir;
    pl_char_move(arg0);
}

void pl_mv061(PLW *arg0);
void pl_mv061(PLW *arg0) {
    if (arg0->is_cpu != 0) {
        if ((s8) arg0->frm_flags < 0) {
            pl_to_normal();
            return;
        }
        arg0->dir = arg0->opp_dir;
        pl_char_move(arg0);
        return;
    }
    if (pl_nage_ck(arg0) == 1) {
        pl_nage_set(arg0);
        return;
    }
    if (pl_atck_ck(arg0) == 1) {
        pl_atck_set(arg0);
        return;
    }
    if (pl_jump_ck(arg0) == 1) {
        pl_jump_set(arg0);
        return;
    }
    if (pl_fdash_ck(arg0) == 1) {
        pl_fdash_set(arg0);
        return;
    }
    if (pl_bdash_ck(arg0) == 1) {
        pl_bdash_set(arg0);
        return;
    }
    if (pl_guard_ck(arg0) == 1) {
        arg0->step = 0;
        arg0->crouch = 0;
        arg0->dir = (s8) arg0->opp_dir;
        pl_char_set(arg0, ANIM_KIND_SYS, SYS_ANIM_GUARD_STAND_HOLD);
        return;
    }
    if (pl_walk_ck(arg0) == 1) {
        pl_walk_set(arg0);
        return;
    }
    if ((s8) arg0->frm_flags < 0) {
        pl_to_normal(arg0);
        return;
    }
    arg0->dir = (s8) arg0->opp_dir;
    pl_char_move(arg0);
}

void pl_mv062(PLW *arg0);
void pl_mv062(PLW *arg0) {
    PLW *temp_s0;
    u8 temp_v1;

    temp_s0 = arg0->opp;
    if (Sys->unk_13B != 0) {
        pl_time_over();
        return;
    }
    if (pl_win_ck() == 1) {
        pl_win_set(arg0);
        return;
    }
    if (arg0->is_cpu != 0) {
        if (em_guard_ck(arg0) == 1) {
            if ((u8) temp_s0->unk_196[2] != 0) {
                arg0->dir = (s8) arg0->opp_dir;
                pl_char_move(arg0);
                return;
            }
            if ((temp_s0->crouch != 0) && (temp_s0->air_flag == AIR_GROUND)) {
                arg0->dir = (s8) arg0->opp_dir;
                pl_char_move(arg0);
                return;
            }
            arg0->step = 0;
            arg0->crouch = 0;
            arg0->dir = (s8) arg0->opp_dir;
            pl_char_set(arg0, ANIM_KIND_SYS, SYS_ANIM_GUARD_STAND_HOLD);
            return;
        }
        pl_to_sit(arg0);
        return;
    }
    if (pl_nage_ck(arg0) == 1) {
        pl_nage_set(arg0);
        return;
    }
    if (pl_atck_ck(arg0) == 1) {
        pl_atck_set(arg0);
        return;
    }
    if (pl_jump_ck(arg0) == 1) {
        pl_jump_set(arg0);
        return;
    }
    if (pl_guard_ck(arg0) == 0) {
        arg0->step += 1;
        temp_v1 = arg0->opp_dir;
        if (temp_v1 != arg0->dir) {
            arg0->dir = (s8) temp_v1;
        }
        pl_char_set(arg0, ANIM_KIND_SYS, SYS_ANIM_GUARD_CROUCH_END);
        return;
    }
    if (pl_swalk_ck(arg0) == 1) {
        pl_swalk_set(arg0);
        return;
    }
    if (pl_sit_ck(arg0) == 0) {
        arg0->step = 0;
        arg0->crouch = 0;
        arg0->dir = (s8) arg0->opp_dir;
        pl_char_set(arg0, ANIM_KIND_SYS, SYS_ANIM_GUARD_STAND_HOLD);
        return;
    }
    arg0->dir = (s8) arg0->opp_dir;
    pl_char_move(arg0);
}

void pl_mv063(PLW *arg0);
void pl_mv063(PLW *arg0) {
    if (arg0->is_cpu != 0) {
        if ((s8) arg0->frm_flags < 0) {
            pl_to_sit();
            return;
        }
        arg0->dir = arg0->opp_dir;
        pl_char_move(arg0);
        return;
    }
    if (pl_nage_ck(arg0) == 1) {
        pl_nage_set(arg0);
        return;
    }
    if (pl_atck_ck(arg0) == 1) {
        pl_atck_set(arg0);
        return;
    }
    if (pl_jump_ck(arg0) == 1) {
        pl_jump_set(arg0);
        return;
    }
    if (pl_fdash_ck(arg0) == 1) {
        pl_fdash_set(arg0);
        return;
    }
    if (pl_bdash_ck(arg0) == 1) {
        pl_bdash_set(arg0);
        return;
    }
    if (pl_guard_ck(arg0) == 1) {
        arg0->step = 2;
        arg0->crouch = 1;
        arg0->dir = (s8) arg0->opp_dir;
        pl_char_set(arg0, ANIM_KIND_SYS, SYS_ANIM_GUARD_CROUCH_HOLD);
        return;
    }
    if (pl_walk_ck(arg0) == 1) {
        pl_walk_set(arg0);
        return;
    }
    if ((s8) arg0->frm_flags < 0) {
        pl_to_sit(arg0);
        return;
    }
    arg0->dir = (s8) arg0->opp_dir;
    pl_char_move(arg0);
}

void pl_mv064();
void pl_mv064(PLW *wk) {
    PLW *temp_v1;

    temp_v1 = wk->opp;
    wk->dir = (s8) wk->opp_dir;
    wk->crouch = 0;
    if ((u8) temp_v1->unk_196[2] != 0) {
        wk->crouch = 1;
        wk->step = 2;
        pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_GUARD_CROUCH);
        return;
    }
    if (temp_v1->air_flag == AIR_GROUND) {
        if (temp_v1->crouch != 0) {
            wk->step = 2;
            wk->crouch = 1;
            pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_GUARD_CROUCH);
            return;
        }
        goto block_6;
    }
block_6:
    wk->step = 0;
    pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_GUARD_STAND);
}

void pl_mv07(PLW *wk) {
    pl_mv08(wk);
}

extern void (*em_mv8_jmp[])();
extern void (*pl_mv08_jmp[])();
void pl_mv08(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0x1DE) = 1;
    M2C_FIELD(arg0, s8 *, 0x1B5) = 0;
    M2C_FIELD(arg0, s8 *, 0x192) = 0;
    if (M2C_FIELD(arg0, s8 *, 0x549) == 0) {
        pl_mv08_jmp[M2C_FIELD(arg0, s8 *, 1)]();
        oricom_atck_ck(arg0);
        return;
    }
    em_mv8_jmp[M2C_FIELD(arg0, s8 *, 1)]();
}

void pl_mv09(PLW *wk) {
    wk->unk_1DE[0] = 1;
    rate_dash();
}

void pl_mv0A();
void pl_mv0A(PLW *wk) {
    s8 temp_v0;
    s8 temp_v0_2;

    wk->opp->unk_19B[1] = 1;
    wk->unk_1DE[0] = 1;
    temp_v0 = wk->unk_1AA[1];
    if (temp_v0 != 0) {
        wk->unk_1AA[1] = temp_v0 - 1;
    }
    temp_v0_2 = wk->unk_1DA[0];
    if (temp_v0_2 != 0) {
        wk->unk_1DA[0] = temp_v0_2 - 1;
    }
    rate_escape();
}

extern void (*pl_mv0B_tbl__1877[])();
void pl_mv0B();
void pl_mv0B(PLW *wk) {
    wk->unk_1DE[0] = 1;
    pl_mv0B_tbl__1877[wk->step]();
}

s32 sp_gauge_up(PLW *arg0);
void pl_mv0B0();
void pl_mv0B0(PLW *wk) {
    if (((wk->lever & BTN_HH) != BTN_HH) || (Sys->unk_13B != 0) || (Sys->unk_13E != 0) || (Sys->unk_032 != 0) || (wk->unk_17C[4] != 0) || (sp_gauge_up(wk) == 1)) {
        wk->step += 1;
        wk->timer = 4;
    }
    pl_char_move(wk);
}

void pl_mv0B1();
void pl_mv0B1(PLW *wk) {
    s16 temp_v0;

    temp_v0 = wk->timer - 1;
    wk->timer = temp_v0;
    if ((s16) temp_v0 == 0) {
        pl_vc_stop();
        pl_kiai_off_sd(wk);
        pl_to_normal(wk);
        pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_CHARGE_END);
        wk->step += 1;
        return;
    }
    pl_char_move(wk);
}

void pl_mv0B2();
void pl_mv0B2(PLW *arg0) {
    if (sp_gauge_up(arg0) == 1) {
        arg0->step = 1;
        arg0->timer = 4;
        return;
    }
    pl_char_move(arg0);
}

extern void (*pl_mv0C_tbl__1908[])();
void pl_mv0C();
void pl_mv0C(PLW *wk) {
    wk->unk_1DE[0] = 1;
    pl_mv0C_tbl__1908[wk->step]();
}

void pl_mv0C0();
void pl_mv0C0(PLW *wk) {
    u8 temp_a1;

    pl_jump_sub();
    if (land_pos_ck(wk) == 1) {
        if (wk->vel_y < 0) {
            wk->step += 1;
            land_pos_set(wk);
            temp_a1 = wk->opp_dir;
            wk->dir = (s8) temp_a1;
            wk->down_flag = 0;
            wk->hb_active = 0;
            wk->unk_190[2] = 0;
            wk->elem_kind = ELEM_NONE;
            wk->air_flag = AIR_GROUND;
            wk->invuln_flag = 0;
            wk->invuln_timer = 0x10;
            wk->unk_190[3] = 1;
            wk->vel_x = -0x40000;
            wk->vel_y = 0;
            wk->acc_x = 0;
            wk->acc_y = 0;
            rate_x_dir(wk, temp_a1);
            pl_down_vc(wk);
            pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_SAFE_FALL);
        }
    }
    pl_char_move(wk);
}

void pl_mv0C1(PLW *wk);
void pl_mv0C1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->down_flag = 0;
        wk->hb_active = 0;
        wk->unk_190[2] = 0;
        wk->crouch = 0;
        wk->invuln_timer = 0;
        wk->invuln_flag = 0;
        wk->timer = 6;
        return;
    }
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->pos_fx_x += wk->vel_x;
        return;
    }
    if (wk->dir == 0) {
        wk->pos_x -= wk->frm_02;
    } else {
        wk->pos_x += wk->frm_02;
    }
    wk->frm_02 = 0;
}

void pl_mv0C2();
void pl_mv0C2(PLW *wk) {
    s16 temp_v1;

    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 <= 0) {
        move1_exit_set();
    }
}

extern void (*pl_mv0D_tbl__1940[2])();
void pl_mv0D();
void pl_mv0D(PLW *wk) {
    wk->unk_1DE[0] = 0;
    pl_mv0D_tbl__1940[wk->step]();
}

s32 block_nage_ck(PLW *arg0);
s32 block_atck_ck();
s32 cmd_LL_check();
s32 cmd_HH_check();
s32 cmd_HH_check();
void pl_mv0D0(PLW *wk);
void pl_mv0D0(PLW *wk) {
    s16 temp_v1;
    s8 temp_a1;
    s8 temp_s2;
    s8 temp_v0;
    u16 temp_s0;

    pl_char_move(wk);
    wk->unk_252[2] = 0;
    wk->atck_btn = ((s16) wk->lever & LEVER_DIR_MASK) | ((s16) wk->atck_btn | (s16) wk->lever_trg);
    cmd_PP_check(wk);
    cmd_KK_check(wk);
    cmd_PPP_check(wk);
    cmd_KKK_check(wk);
    cmd_LL_check(wk);
    cmd_MM_check(wk);
    cmd_HH_check(wk);
    temp_v1 = wk->wait_timer - 1;
    wk->wait_timer = temp_v1;
    if ((s16) temp_v1 <= 0) {
        temp_s0 = wk->atck_btn;
        if (wk->air_flag == AIR_GROUND) {
            temp_s2 = wk->jump_type;
            if (wk->crouch == 0) {
                pl_to_normal(wk);
            } else {
                pl_to_sit(wk);
            }
            wk->jump_type = temp_s2;
            pl_special_ck(wk);
            temp_v0 = wk->routine_2;
            if (temp_v0 != 0) {
                pl_move0_tbl[temp_v0](wk);
                return;
            }
            wk->atck_btn = temp_s0;
            if (pl_turn_ck(wk) == 1) {
                pl_turn_set(wk);
                return;
            }
            if (wk->is_cpu != 0) {
                pl_char_move(wk);
                return;
            }
            if (pl_escape_ck(wk) == 1) {
                pl_escape_set(wk);
                return;
            }
            if (sp_gauge_up_ck(wk) == 1) {
                sp_gauge_up_set((s32) wk);
                return;
            }
            if (block_nage_ck(wk) == 1) {
                pl_nage_set(wk);
                return;
            }
            if (block_atck_ck(wk) == 1) {
                pl_atck_set(wk);
                return;
            }
            if (pl_swalk_ck(wk) == 1) {
                pl_swalk_set(wk);
                return;
            }
            if (pl_sit_ck(wk) == 1) {
                pl_sit_set(wk);
                return;
            }
            if (pl_jump_ck(wk) == 1) {
                pl_jump_set(wk);
                return;
            }
            if (pl_guard_ck(wk) == 1) {
                pl_guard_set(wk);
                return;
            }
            if (pl_walk_ck(wk) == 1) {
                pl_walk_set(wk);
                return;
            }
            if (pl_fdash_ck(wk) == 1) {
                pl_fdash_set(wk);
                return;
            }
            if (pl_bdash_ck(wk) == 1) {
                pl_bdash_set(wk);
                return;
            }
            pl_char_move(wk);
            return;
        }
        pl_to_ochi(wk);
        wk->step = 1;
        if (wk->is_cpu == 0) {
            pl_special_ck(wk);
            temp_a1 = wk->routine_2;
            if ((temp_a1 != 3) || (wk->step != 1)) {
                pl_move0_tbl[temp_a1](wk);
                return;
            }
            wk->atck_btn = temp_s0;
            if (block_nage_ck(wk) == 1) {
                pl_nage_set(wk);
                return;
            }
            if (block_atck_ck(wk) == 1) {
                pl_jatck_set(wk);
                return;
            }
            if (pl_guard_ck(wk) == 1) {
                pl_guard_set(wk);
                return;
            }
            if (pl_delta_ck(wk) == 1) {
                pl_delta_set(wk);
                return;
            }
            pl_char_move(wk);
            return;
        }
        if (em_jatck_ck(wk) != 1) {
            if (em_delta_ck(wk) == 1) {
                pl_delta_set(wk);
                return;
            }
            pl_char_move(wk);
        }
    }
}

extern void (*pl_mv0E_tbl__2023[])();
void pl_mv0E();
void pl_mv0E(PLW *wk) {
    wk->unk_1DE[0] = 1;
    pl_mv0E_tbl__2023[wk->step]();
}

void pl_mv0E0();
void pl_mv0E0(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    struct { s8 p[0x1e]; s16 v; } *fa_wk_1E;
    s16 temp_v1;

    fa_wk_1E = (void *)wk;
    fa_wk_1C = (void *)wk;
    wk->unk_14F[0] = 3;
    if (wk->frm_03 == 0) {
        pl_char_move(wk);
    }
    temp_v1 = fa_wk_1C->v - 1;
    fa_wk_1C->v = temp_v1;
    if ((s16) temp_v1 <= 0) {
        wk->step += 1;
        fa_wk_1C->v = 0x1C;
        fa_wk_1E->v = 0xF;
    }
}

void pl_mv0E1();
void pl_mv0E1(PLW *wk) {
    s16 temp_v1;
    s16 temp_v1_2;

    wk->unk_14F[0] = 3;
    if (wk->frm_03 == 0) {
        pl_char_move(wk);
    }
    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 <= 0) {
        wk->step += 1;
        wk->timer = 0xA;
        pl_mv0E3_exit_set(wk);
        return;
    }
    temp_v1_2 = wk->timer2;
    if (temp_v1_2 == 0) {
        if (pl_atck_ck(wk) == 1) {
            sake_atck_set(wk);
        }
    } else {
        wk->timer2 = temp_v1_2 - 1;
        if (wk->timer2 == 0) {
            if (wk->is_cpu == 0) {
                if (pl_atck_ck(wk) == 1) {
                    sake_atck_set(wk);
                }
            } else if ((u32) (Rnd() & 0x3F) < (u8) wk->em_level) {
                sake_atck_set(wk);
            }
        }
    }
}

void pl_mv0E2();
void pl_mv0E2(PLW *wk) {
    s16 temp_v1;

    wk->unk_14F[0] = 3;
    if (wk->is_cpu != 0) {
        pl_mv0E3_exit_set();
        return;
    }
    if (wk->lever & BTN_LL) {
        temp_v1 = wk->timer - 1;
        wk->timer = temp_v1;
        if ((s16) temp_v1 <= 0) {
            pl_mv0E3_exit_set();
        }
    } else {
        pl_mv0E3_exit_set();
    }
}

void pl_mv0E3(PLW *arg0);
void pl_mv0E3(PLW *arg0) {
    s16 temp_v1;

    arg0->unk_14F[0] = 3;
    pl_char_move(arg0);
    temp_v1 = arg0->timer - 1;
    arg0->timer = temp_v1;
    if ((s16) temp_v1 <= 0) {
        arg0->unk_14F[0] = 0;
        if (arg0->is_cpu != 0) {
            if (em_guard_ck(arg0) == 1) {
                em_guard_set(arg0);
                return;
            }
            if (arg0->crouch == 0) {
                pl_to_normal(arg0);
                return;
            }
            pl_to_sit(arg0);
            return;
        }
        if (pl_escape_ck(arg0) == 1) {
            pl_escape_set(arg0);
            return;
        }
        if (sp_gauge_up_ck(arg0) == 1) {
            sp_gauge_up_set((s32) arg0);
            return;
        }
        if (pl_nage_ck(arg0) == 1) {
            pl_nage_set(arg0);
            return;
        }
        if (pl_atck_ck(arg0) == 1) {
            pl_atck_set(arg0);
            return;
        }
        if (pl_jump_ck(arg0) == 1) {
            pl_jump_set(arg0);
            return;
        }
        if (pl_guard_ck(arg0) == 1) {
            pl_guard_set(arg0);
            return;
        }
        if (pl_walk_ck(arg0) == 1) {
            pl_walk_set(arg0);
            return;
        }
        if (pl_fdash_ck(arg0) == 1) {
            pl_fdash_set(arg0);
            return;
        }
        if (pl_bdash_ck(arg0) == 1) {
            pl_bdash_set(arg0);
            return;
        }
        if (!(arg0->lever & LEVER_DOWN)) {
            pl_to_normal(arg0);
            return;
        }
        pl_to_sit(arg0);
    }
}

static void pl_mv0E3_exit_set(PLW *wk) {
    wk->step = 3;
    wk->frm_time = 1;
    wk->timer = 5;
    pl_mv0E3(wk);
}

extern void (*pl_mv0F_tbl__2120[])();
void pl_mv0F();
void pl_mv0F(PLW *wk) {
    wk->unk_1DE[0] = 1;
    pl_mv0F_tbl__2120[wk->step]();
}

void pl_mv0F0();
void pl_mv0F0(PLW *wk) {
    wk->step += 1;
    if (wk->air_flag == AIR_GROUND) {
        wk->dir = (s8) wk->opp_dir;
        pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_CC_START);
        return;
    }
    pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_CC_AIR_START);
}

M2C_UNK pl_oricom_ef(PLW *, M2C_UNK, M2C_UNK);
void pl_mv0F1();
void pl_mv0F1(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        wk->timer = 0x1C;
        pl_oricom_ef(wk, 0, 0x40);
        pl_sd_stop(wk);
    }
}

M2C_UNK super_calc(PLW *, M2C_UNK);
void pl_mv0F2(PLW *wk);
void pl_mv0F2(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    if (--wk->timer < 0) {
        if (wk->air_flag == AIR_GROUND) {
            pl_to_normal(wk);
        } else {
            pl_to_ochi(wk);
            wk->step = 1;
        }
        wk->unk_1A3[1] = 0;
        wk->unk_252[3] = 0xE;
        temp_s0->hitstop2 = 6;
        super_calc(wk, GROOVE_K_MAX);
        ef_zanzo_set(wk, 5);
        wk->oricom_timer = wk->sp_gauge;
        wk->cc_drain_timer = 3;
    }
}

void pl_mv10();
void pl_mv10(PLW *wk) {
    wk->unk_1DE[0] = 1;
    if (wk->char_id == CHAR_MOR) {
        rate0e_run();
        return;
    }
    rate_run();
}

extern void (*pl_mv11_tbl__2154[])();
void pl_mv11();
void pl_mv11(PLW *wk) {
    wk->unk_1DE[0] = 1;
    pl_mv11_tbl__2154[wk->step]();
}

void pl_mv110(PLW *wk) {
    wk->step += 1;
    wk->timer = 7;
    pl_char_move(wk);
}

M2C_UNK ef_power_max_set(PLW *, M2C_UNK, M2C_UNK);
void pl_mv111();
void pl_mv111(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    s16 temp_v1;

    fa_wk_1C = (void *)wk;
    pl_char_move(wk);
    temp_v1 = fa_wk_1C->v - 1;
    fa_wk_1C->v = temp_v1;
    if ((s16) temp_v1 <= 0) {
        wk->step += 1;
        fa_wk_1C->v = 0xC;
        pl_n_max_sd(wk);
        pl_adv_vc(wk);
        wk->max_timer = GROOVE_N_MAX_FRAMES;
        super_calc(wk, -0x48);
        ef_power_max_set(wk, 0, 0x30);
    }
}

void pl_mv112();
void pl_mv112(PLW *wk) {
    s16 temp_v1;

    pl_char_move(wk);
    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 <= 0) {
        pl_to_normal(wk);
        pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_MAX_END);
        wk->step += 1;
    }
}

extern void (*pl_mv12_tbl__2175[2])();
void pl_mv12();
void pl_mv12(PLW *wk) {
    wk->unk_1DE[0] = 0;
    wk->unk_190[0] = 6;
    pl_mv12_tbl__2175[wk->step]();
}

s32 hit_back_sub(PLW *wk, s32 arg1);
s32 pl_guard_ck2(PLW *wk);
extern void (*pl_move0_tbl[])();
void pl_mv120(PLW *arg0);
void pl_mv120(PLW *arg0) {
    s8 temp_a1;
    s8 temp_v0;

    pl_char_move(arg0);
    arg0->unk_1B9[0x10] = 0;
    arg0->unk_1B9[0x11] = 0;
    arg0->unk_1B9[0x12] = 0;
    if (arg0->air_flag == AIR_GROUND) {
        if (hit_back_sub(arg0, 1) == 1) {
            if (arg0->is_cpu != 0) {
                arg0->em_read_step = 0;
                arg0->em_act_group = 0;
                arg0->em_act_sub = 0;
                arg0->unk_190[2] = 0;
                arg0->invuln_flag = 0;
                if (M2C_FIELD(arg0, u16 *, 0x496) != 0) {
                    enemy_reset(arg0);
                }
                if (em_guard_ck(arg0) == 1) {
                    em_guard_set(arg0);
                } else if (arg0->crouch == 0) {
                    pl_to_normal(arg0);
                } else {
                    pl_to_sit(arg0);
                }
                return;
            }
            if (arg0->crouch == 0) {
                pl_to_normal(arg0);
            } else {
                pl_to_sit(arg0);
            }
            pl_special_ck(arg0);
            temp_v0 = arg0->routine_2;
            if (temp_v0 != 0) {
                pl_move0_tbl[temp_v0](arg0);
                return;
            }
            if (pl_nage_ck(arg0) == 1) {
                pl_nage_set(arg0);
                return;
            }
            if (pl_atck_ck(arg0) == 1) {
                pl_atck_set(arg0);
                return;
            }
            if (pl_guard_ck2(arg0) == 1) {
                pl_guard_set(arg0);
                return;
            }
            pl_char_move(arg0);
        }
    } else {
        pl_to_ochi(arg0);
        arg0->step = 1;
        if (arg0->is_cpu == 0) {
            pl_special_ck(arg0);
            temp_a1 = arg0->routine_2;
            if ((temp_a1 != 3) || (arg0->step != 1)) {
                pl_move0_tbl[temp_a1](arg0);
                return;
            }
            if (pl_nage_ck(arg0) == 1) {
                pl_nage_set(arg0);
                return;
            }
            if (pl_atck_ck(arg0) == 1) {
                pl_jatck_set(arg0);
                return;
            }
            if (pl_guard_ck(arg0) == 1) {
                pl_guard_set(arg0);
                return;
            }
            if (pl_delta_ck(arg0) == 1) {
                pl_delta_set(arg0);
                return;
            }
            pl_char_move(arg0);
            return;
        }
        if (em_jatck_ck(arg0) != 1) {
            if (em_delta_ck(arg0) == 1) {
                pl_delta_set(arg0);
                return;
            }
            pl_char_move(arg0);
        }
    }
}

extern void (*pl_mv13_tbl__2238[])();
void pl_mv13();
void pl_mv13(PLW *wk) {
    wk->unk_1DE[0] = 1;
    pl_mv13_tbl__2238[wk->step]();
}

void pl_mv130();
void pl_mv130(PLW *wk) {
    if (wk->unk_022 == -1) {
        pl_bdash_set(wk);
        ef_zanzo_set((s32) wk, 9);
        return;
    }
    wk->invuln_flag = 0;
    wk->step += 1;
    ef_zanzo_set((s32) wk, 0xA);
    wk->unk_14F[0] = 0x1B;
    pl_escape_vc(wk);
    pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_ESCAPE);
}

void pl_mv131(PLW *wk) {
    wk->opp->unk_19B[1] = 1;
    rate_escape0();
}

extern void (*pl_move1_jmp__2254[])();
void pl_move1();
void pl_move1(PLW *wk) {
    pl_move1_jmp__2254[wk->routine_2](wk);
    pl_range_ck(wk);
}

extern void (*pl_dm_init_jmp__2259[])();
void pl_move1_init();
void pl_move1_init(PLW *wk) {
    pl_dm_init_jmp__2259[wk->step]();
}

extern void (*pl_dm_init0_jmp__2264[])();
void pl_dm_init0();
void pl_dm_init0(PLW *wk) {
    s8 temp_v1;

    wk->step += 1;
    if (wk->char_id == CHAR_BAL) {
        wk->unk_3C2[0] = 1;
        wk->unk_3C2[1] = 1;
    }
    pl_dm_to_clr(wk);
    temp_v1 = wk->dm_kind;
    if (temp_v1 == -1) {
        dm_grd_init(wk);
        return;
    }
    pl_dm_init0_jmp__2264[temp_v1](wk);
}

extern u8 damage_tbl[];
void dm_normal();
void dm_normal(PLW *wk) {
    wk->unk_186[0] = 0;
    dm_chr_dir_set();
    pl_char_set(wk, ANIM_KIND_DM, (s32) *((u8 *)damage_tbl + wk->dm_kind));
    if ((wk->hitstop == 0) && (wk->hitstop2 == 0)) {
        pl_dm_init1(wk);
    }
}

void dm_seiou();
void dm_seiou(PLW *wk) {
    wk->unk_186[0] = 0;
    dm_chr_dir_set();
    pl_char_set(wk, ANIM_KIND_DM, DM_ANIM_HEAD_L);
    if ((wk->hitstop == 0) && (wk->hitstop2 == 0)) {
        pl_dm_init1(wk);
    }
}

void dm_tobi();
void dm_tobi(PLW *wk) {
    wk->elem_kind = ELEM_NONE;
    if (wk->vital < 0) {
        dm_down0(wk);
        return;
    }
    wk->unk_186[0] = 3;
    dm_chr_dir_set();
    dm_down_init(wk);
}


#include "common.h"
#include "plw.h"
extern u8 damage_tbl[];

s32 dm_down_init(arg0) PLW *arg0; {
    arg0->air_flag = AIR_HIT;
    arg0->juggle_cnt += 1;
    if (land_pos_ck(arg0) == 1) {
        land_pos_set(arg0);
    }
    pl_char_set(arg0, ANIM_KIND_DM, (s32) *((u8 *)damage_tbl + arg0->dm_kind));
}

void dm_ashi(PLW *wk) {
    dm_down();
}


#include "common.h"
#include "plw.h"

s32 dm_down(wk) PLW *wk; {
    wk->unk_186[0] = 4;
    dm_down_init(wk);
}

extern u8 dm_down0_tbl[];
void dm_down0(PLW *wk) {
    wk->unk_186[0] = 4;
    wk->air_flag = AIR_HIT;
    if ((s32) (u8) wk->bound_kind > 0xF) {
        dm_down_init();
        return;
    }
    if (land_pos_ck(wk) == 1) {
        land_pos_set(wk);
    }
    wk->juggle_cnt += 1;
    pl_char_set(wk, ANIM_KIND_DM, (s32) *((u8 *)dm_down0_tbl + (u8) wk->bound_kind));
}

void dm_vec0();
void dm_vec0(PLW *wk) {
    wk->unk_186[0] = 4;
    wk->air_flag = AIR_HIT;
    if (land_pos_ck(wk) == 1) {
        land_pos_set(wk);
    }
    wk->juggle_cnt += 1;
    pl_char_set(wk, ANIM_KIND_DM, DM_ANIM_VEC0);
}

void dm_vec1();
void dm_vec1(PLW *wk) {
    wk->unk_186[0] = 4;
    wk->air_flag = AIR_HIT;
    if (land_pos_ck(wk) == 1) {
        land_pos_set(wk);
    }
    wk->juggle_cnt += 1;
    pl_char_set(wk, ANIM_KIND_DM, DM_ANIM_VEC1);
}

void dm_vec2();
void dm_vec2(PLW *wk) {
    wk->unk_186[0] = 4;
    wk->air_flag = AIR_HIT;
    if (land_pos_ck(wk) == 1) {
        land_pos_set(wk);
    }
    wk->juggle_cnt += 1;
    pl_char_set(wk, ANIM_KIND_DM, DM_ANIM_VEC2);
}

void dm_vec3();
void dm_vec3(PLW *wk) {
    wk->unk_186[0] = 4;
    wk->air_flag = AIR_HIT;
    if (land_pos_ck(wk) == 1) {
        land_pos_set(wk);
    }
    wk->juggle_cnt += 1;
    pl_char_set(wk, ANIM_KIND_DM, DM_ANIM_VEC3);
}

void dm_vec4();
void dm_vec4(PLW *wk) {
    wk->unk_186[0] = 4;
    wk->air_flag = AIR_HIT;
    if (land_pos_ck(wk) == 1) {
        land_pos_set(wk);
    }
    wk->juggle_cnt += 1;
    pl_char_set(wk, ANIM_KIND_DM, DM_ANIM_VEC4);
}

void dm_land();
void dm_land(PLW *wk) {
    wk->unk_186[0] = 0;
    wk->air_flag = AIR_GROUND;
    land_pos_set(wk);
    dm_chr_dir_set(wk);
    pl_char_set(wk, ANIM_KIND_DM, (s32) damage_tbl[wk->dm_kind]);
    if ((wk->hitstop == 0) && (wk->hitstop2 == 0)) {
        pl_dm_init1(wk);
    }
}

void dm_nage(PLW *wk) {
    dm_down();
}

void fire_set(PLW *a0) {
    a0->elem_kind = ELEM_FIRE;
    ef_fire_set(a0, (void *)1);
}

void elec_set(PLW *a0) {
    a0->elem_kind = ELEM_ELEC;
    ef_fire_set(a0, (void *)3);
}

void psyco_set(PLW *a0) {
    a0->elem_kind = ELEM_PSYCHO;
    ef_fire_set(a0, (void *)2);
}

void poison_set(PLW *a0) {
    a0->elem_kind = ELEM_POISON;
    ef_fire_set(a0, (void *)3);
}

extern u8 damage_tbl[];
void dm_fire();
void dm_fire(PLW *wk) {
    wk->unk_186[0] = 0;
    dm_chr_dir_set();
    pl_char_set(wk, ANIM_KIND_DM, (s32) *((u8 *)damage_tbl + wk->dm_kind));
    fire_set(wk);
    if ((wk->hitstop == 0) && (wk->hitstop2 == 0)) {
        pl_dm_init1(wk);
    }
}


#include "common.h"
#include "plw.h"
void dm_dfire(PLW *wk) {
    wk->unk_186[0] = 4;
    fire_set(wk);
    dm_down_init(wk);
}

void dm_psy();
void dm_psy(PLW *wk) {
    wk->unk_186[0] = 0;
    dm_chr_dir_set();
    pl_char_set(wk, ANIM_KIND_DM, (s32) *((u8 *)damage_tbl + wk->dm_kind));
    psyco_set(wk);
    if ((wk->hitstop == 0) && (wk->hitstop2 == 0)) {
        pl_dm_init1(wk);
    }
}


#include "common.h"
#include "plw.h"
void dm_dpsy(PLW *wk) {
    wk->unk_186[0] = 4;
    psyco_set(wk);
    dm_down_init(wk);
}


#include "common.h"
#include "plw.h"
void dm_delec(PLW *wk) {
    wk->unk_186[0] = 4;
    elec_set(wk);
    dm_down_init(wk);
}

extern u8 damage_tbl[];
void dm_elec();
void dm_elec(PLW *wk) {
    wk->unk_186[0] = 0;
    dm_chr_dir_set();
    pl_char_set(wk, ANIM_KIND_DM, (s32) *((u8 *)damage_tbl + wk->dm_kind));
    elec_set(wk);
    if ((wk->hitstop == 0) && (wk->hitstop2 == 0)) {
        pl_dm_init1(wk);
    }
}


#include "common.h"
#include "plw.h"
void dm_dpois(PLW *wk) {
    wk->unk_186[0] = 4;
    poison_set(wk);
    dm_down_init(wk);
}

void dm_pois();
void dm_pois(PLW *wk) {
    wk->unk_186[0] = 0;
    dm_chr_dir_set();
    pl_char_set(wk, ANIM_KIND_DM, (s32) *((u8 *)damage_tbl + wk->dm_kind));
    poison_set(wk);
    if ((wk->hitstop == 0) && (wk->hitstop2 == 0)) {
        pl_dm_init1(wk);
    }
}

void dm_poison();
void dm_poison(PLW *wk) {
    wk->unk_186[0] = 9;
    dm_chr_dir_set();
    pl_char_set(wk, ANIM_KIND_DM, (s32) damage_tbl[wk->dm_kind]);
    psyco_set(wk);
    if ((wk->hitstop == 0) && (wk->hitstop2 == 0)) {
        pl_dm_init1(wk);
    }
}

void dm_goro(PLW *wk) {
    wk->unk_186[0] = 5;
    dm_down_init();
}

void dm_guru(PLW *wk) {
    wk->unk_186[0] = 4;
    dm_down_init();
}

void dm_kuzure();
void dm_kuzure(wk) PLW *wk; {
    wk->unk_186[0] = 8;
    wk->elem_kind = ELEM_NONE;
    dm_chr_dir_set();
    wk->hitstop = 0;
    wk->hitstop2 = 0;
    wk->invuln_flag = 1;
    pl_char_set(wk, ANIM_KIND_DM, DM_ANIM_KUZURE);
}

extern u8 damage_tbl[];
void dm_sleep();
void dm_sleep(PLW *wk) {
    wk->unk_186[0] = 7;
    wk->air_flag = AIR_GROUND;
    if (wk->vital > 0) {
        wk->unk_1D4[0] = 1;
    }
    pl_char_set(wk, ANIM_KIND_DM, (s32) *((u8 *)damage_tbl + wk->dm_kind));
}


#include "common.h"
#include "plw.h"
static void catch_range(PLW *wk);
void pl_atck_sub(PLW *arg0);
void pl_ukemi_set(PLW *wk);
void pl_move1_move(PLW *wk);
void pl_dm11(PLW *wk);
void dm_ranbu(PLW *wk) {
    PLW *temp_a1;

    temp_a1 = wk->opp;
    wk->unk_186[0] = 0;
    wk->elem_kind = ELEM_NONE;
    if ((temp_a1->routine_0 == 1) && (temp_a1->routine_1 == PL_R1_DAMAGE)) {
        wk->dm_kind = DM_KIND_DOWN;
        wk->down_flag = 1;
        dm_tobi(wk);
        return;
    }
    wk->air_flag = AIR_GROUND;
    if ((s32) (u16) wk->hit_dist[0] < (s32) (u16) wk->hit_dist[1]) {
        pl_char_set(wk, ANIM_KIND_DM, DM_ANIM_HEAD_L);
        return;
    }
    pl_char_set(wk, ANIM_KIND_DM, DM_ANIM_BODY_L);
}

void dm_grd_piyo();
void dm_grd_init(PLW *wk) {
    PLW *temp_s1;

    temp_s1 = wk->opp;
    wk->step = 2;
    dm_chr_dir_set();
    if (wk->air_flag == AIR_GROUND) {
        wk->unk_186[0] = 1;
        wk->timer = 0;
        wk->timer2 = 0;
        if (wk->guard_bar < 0) {
            dm_grd_piyo(wk);
            return;
        }
        if (wk->is_cpu == 0) {
            if (wk->crouch == 0) {
                pl_char_set(wk, ANIM_KIND_DM, DM_ANIM_GUARD_STAND);
                return;
            }
            pl_char_set(wk, ANIM_KIND_DM, DM_ANIM_GUARD_CROUCH);
            return;
        }
        if ((u8) temp_s1->unk_196[2] != 0) {
            wk->crouch = 1;
            pl_char_set(wk, ANIM_KIND_DM, DM_ANIM_GUARD_CROUCH);
        } else if ((temp_s1->air_flag != AIR_GROUND) || (temp_s1->crouch == 0)) {
            wk->crouch = 0;
            pl_char_set(wk, ANIM_KIND_DM, DM_ANIM_GUARD_STAND);
        } else {
            wk->crouch = 1;
            pl_char_set(wk, ANIM_KIND_DM, DM_ANIM_GUARD_CROUCH);
        }
        if ((wk->hitstop == 0) && (wk->hitstop2 == 0)) {
            pl_dm_init1(wk);
        }
    } else {
        wk->unk_186[0] = 2;
        wk->air_flag = AIR_HIT;
        wk->unk_190[0] = 0xA;
        if (wk->guard_bar < 0) {
            dm_grd_piyo(wk);
            return;
        }
        pl_char_set(wk, ANIM_KIND_DM, DM_ANIM_GUARD_AIR);
        if ((wk->hitstop == 0) && (wk->hitstop2 == 0)) {
            pl_dm_init1(wk);
        }
    }
}

void dm_grd_piyo(PLW *wk) {
    gc_init(wk);
    wk->unk_19E[0] = 0;
    wk->piyo_reset_timer = 0;
    wk->gcrush_timer = 0x3C;
    wk->timer = 0;
    if (wk->air_flag != AIR_GROUND) {
        pl_char_set(wk, ANIM_KIND_DM, DM_ANIM_GUARD_AIR);
        return;
    }
    if (wk->crouch == 0) {
        pl_char_set(wk, ANIM_KIND_DM, DM_ANIM_GUARD_STAND);
        return;
    }
    pl_char_set(wk, ANIM_KIND_DM, DM_ANIM_GUARD_CROUCH);
}

typedef struct {
    char pad[0x20C];
    s16 unk_20c;
} PLW_20C;
extern u8 pl_yure_tbl[];
void pl_dm_init1(PLW *wk) {
    s8 temp_a2;
    s8 temp_v1;
    s8 temp_v1_2;
    u8 temp_a1;
    PLW_20C *p = (PLW_20C *)wk;

    temp_v1 = wk->hitstop;
    if (temp_v1 > 0) {
        wk->hitstop = temp_v1 - 1;
    }
    temp_v1_2 = wk->hitstop2;
    if (temp_v1_2 > 0) {
        wk->hitstop2 = temp_v1_2 - 1;
    }
    temp_a2 = wk->hitstop;
    if ((temp_a2 <= 0) && (wk->hitstop2 <= 0)) {
        wk->routine_2 += 1;
        wk->step = 0;
        wk->hitstop = 0;
        wk->hitstop2 = 0;
        pl_move1_move(wk);
        return;
    }
    temp_a1 = wk->unk_186[0];
    if (temp_a1 != 1) {
        p->unk_20c = *(s16 *)(pl_yure_tbl + (temp_a2 * 2));
        if (wk->hit_dir == 0) {
            p->unk_20c = -p->unk_20c;
        }
        hs_char_move();
    }
}

extern u8 pl_yure_tbl[];
void pl_dm_init2(PLW *wk);
void pl_dm_init2(PLW *wk) {
    struct { s8 p[0x20c]; s16 v; } *fa_wk_20C;
    s8 temp_v1;
    s8 temp_v1_2;
    u8 temp_a1;

    fa_wk_20C = (void *)wk;

    temp_v1 = wk->hitstop - 1;
    wk->hitstop = temp_v1;
    if ((s8) temp_v1 < 0) {
        temp_v1_2 = wk->hitstop2 - 1;
        wk->hitstop2 = temp_v1_2;
        if ((s8) temp_v1_2 < 0) {
            wk->routine_2 += 1;
            wk->step = 0;
            wk->hitstop = 0;
            wk->hitstop2 = 0;
            pl_move1_move(wk);
            return;
        }
    }
    if (wk->hitstop < 0) {
        wk->hitstop = 0;
    }
    if (wk->hitstop2 < 0) {
        wk->hitstop2 = 0;
    }
    temp_a1 = (u8) wk->unk_186[0];
    if (temp_a1 != 1) {
        fa_wk_20C->v = (s16) (((s16 *)pl_yure_tbl)[wk->hitstop]);
        if (wk->hit_dir == 0) {
            fa_wk_20C->v = (s16) -fa_wk_20C->v;
        }
        hs_char_move();
    }
}

extern void (*damage_jmp_tbl__2537[])();
void pl_move1_move(PLW *wk) {
    s8 temp_a1;
    s8 temp_v1;

    temp_a1 = wk->hitstop;
    if ((temp_a1 != 0) || (wk->hitstop2 != 0)) {
        temp_v1 = wk->hitstop2;
        if (temp_v1 != 0) {
            wk->hitstop2 = temp_v1 - 1;
            return;
        }
        if (temp_a1 != 0) {
            hs_char_move(wk, temp_a1);
            wk->hitstop -= 1;
        }
    } else {
        damage_jmp_tbl__2537[(u8) wk->unk_186[0]](wk);
    }
}

void damage0(PLW *wk) {
    dm0_jmp_tbl__2552[wk->step]();
}

void pl_dm00(PLW *wk) {
    wk->step += 1;
    pl_dm01();
}

void dm_down0();

s32 pl_dm01(arg0) PLW *arg0; {
    pl_char_move(arg0);
    if (hit_back_sub(arg0, 0) == 1) {
        if (arg0->dm_kind == DM_KIND_SEIOU) {
            if (arg0->vital < 0) {
                arg0->step = 3;
                pl_char_set(arg0, ANIM_KIND_DM, DM_ANIM_KO_FALL);
            } else {
                dm_kuzure(arg0, 1);
            }
            return;
        }
        arg0->elem_kind = ELEM_NONE;
        if (arg0->pos_y != arg0->ground_y) {
            arg0->routine_0 = 1;
            arg0->routine_1 = PL_R1_DAMAGE;
            arg0->routine_2 = PL_R2_CROUCH;
            arg0->step = 0;
            arg0->dm_kind = DM_KIND_DOWN;
            dm_down0(arg0, 1);
            return;
        }
        arg0->step += 1;
        return;
    }
    if ((arg0->vital < 0) && (arg0->dm_kind == DM_KIND_KUZURE_KO)) {
        arg0->step = 3;
        pl_char_set(arg0, ANIM_KIND_DM, DM_ANIM_KO_FALL);
    }
}

void pl_sleep_set();
void pl_dm02();
void pl_dm02(PLW *wk) {
    if (wk->vital < 0) {
        pl_sleep_set(wk);
        return;
    }
    move1_exit_set();
    wk->down_flag = 0;
    wk->hb_active = 0;
    wk->unk_190[2] = 0;
}

void pl_dm03();
void pl_dm03(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        sleep_param_set(wk);
    }
}

extern void (*dm1_jmp_tbl__2593[])();
void damage1();
void damage1(PLW *wk) {
    dm1_jmp_tbl__2593[wk->step]();
}

void pl_dm13();
void pl_dm10();
void pl_dm10(PLW *wk) {
    wk->step += 1;
    wk->elem_kind = ELEM_NONE;
    if (wk->gcrush_timer == 0) {
        pl_dm11(wk);
        return;
    }
    wk->step = 3;
    wk->unk_1DE[0] = 1;
    if (wk->crouch == 0) {
        pl_char_set(wk, ANIM_KIND_DM, DM_ANIM_GCRUSH_STAND);
    } else {
        pl_char_set(wk, ANIM_KIND_DM, DM_ANIM_GCRUSH_CROUCH);
    }
    pl_dm13(wk);
}

void pl_dm12();
void pl_dm11(PLW *wk) {
    PLW *temp_s1;
    u16 temp_v1;

    temp_s1 = wk->opp;
    if (hit_back_sub(wk, 1) == 1) {
        wk->step += 1;
        wk->dir = ((s8) wk->hit_dir ^ 1) & 1;
        pl_dm12(wk, 1);
        return;
    }
    if (wk->vital < 0) {
        pl_char_move(wk);
        return;
    }
    if (wk->gcrush_timer != 0) {
        pl_char_move(wk);
        return;
    }
    if (wk->is_cpu != 0) {
        if ((u8) temp_s1->unk_196[2] != 0) {
            wk->crouch = 1;
            pl_char_set(wk, ANIM_KIND_DM, DM_ANIM_GUARD_CROUCH);
            return;
        }
        if ((temp_s1->air_flag != AIR_GROUND) || (temp_s1->crouch == 0)) {
            wk->crouch = 0;
            pl_char_set(wk, ANIM_KIND_DM, DM_ANIM_GUARD_STAND);
            return;
        }
        wk->crouch = 1;
        pl_char_set(wk, ANIM_KIND_DM, DM_ANIM_GUARD_CROUCH);
        return;
    }
    temp_v1 = wk->lever2;
    if (!(temp_v1 & 8)) {
        pl_char_move(wk);
        return;
    }
    if (!(temp_v1 & 2)) {
        wk->crouch = 0;
        pl_char_set(wk, ANIM_KIND_DM, DM_ANIM_GUARD_STAND);
        return;
    }
    wk->crouch = 1;
    pl_char_set(wk, ANIM_KIND_DM, DM_ANIM_GUARD_CROUCH);
}

void pl_dm12();
void pl_dm12(PLW *wk) {
    if (wk->vital < 0) {
        pl_sleep_set(wk);
        return;
    }
    move1_exit_set();
    wk->down_flag = 0;
    wk->hb_active = 0;
}

void pl_dm13();
void pl_dm13(PLW *wk) {
    if (wk->gcrush_timer == 0) {
        wk->step = 2;
        wk->hb_step = 0xA;
        return;
    }
    pl_char_move(wk);
}

void pl_dm14();
void pl_dm14(PLW *wk) {
    if (wk->gcrush_timer == 0) {
        wk->step = 2;
        wk->hb_step = 0xA;
        return;
    }
    pl_char_move(wk);
}

extern void (*dm2_jmp_tbl__2666[])();
void damage2();
void damage2(PLW *wk) {
    dm2_jmp_tbl__2666[wk->step]();
}

void pl_dm21(PLW *wk);
extern ATKBOX *hit_keeper[2];
void pl_dm20(PLW *wk);
void pl_dm20(PLW *wk) {
    ATKBOX *temp_a1;
    PLW *temp_a3;
    s8 temp_a2;
    u8 temp_v1;

    temp_a2 = wk->slot;
    temp_a3 = wk->opp;
    temp_a1 = hit_keeper[temp_a2];
    wk->step += 1;
    wk->elem_kind = ELEM_NONE;
    wk->unk_022 = -1;
    wk->air_flag = AIR_HIT;
    if (wk->gcrush_timer == 0) {
        if (temp_a1->kind == 0) {
            temp_v1 = temp_a3->strength;
            switch (temp_v1) {                      /* irregular */
            case 0:
                wk->timer = 0xB;
                wk->vel_x = -0x40000;
                wk->acc_x = 0;
                break;
            case 1:
                wk->timer = 0xF;
                wk->vel_x = -0x50000;
                wk->acc_x = 0;
                break;
            case 2:
                wk->timer = 0x13;
                wk->vel_x = -0x60000;
                wk->acc_x = 0;
                break;
            default:
                wk->timer = 0x13;
                wk->vel_x = -0x60000;
                wk->acc_x = 0;
                break;
            }
            rate_x_dir(wk);
        } else {
            wk->timer = 0x13;
            wk->vel_x = -0x60000;
            wk->acc_x = 0;
            rate_x_dir(wk);
        }
        wk->vel_y = 0x10000;
        wk->acc_y = -0x6800;
        pl_dm21(wk);
        return;
    }
    wk->step = 3;
    wk->timer = 0x13;
    wk->vel_x = -0x60000;
    wk->acc_x = 0;
    wk->vel_y = 0x10000;
    wk->acc_y = -0x6800;
    wk->unk_1DE[0] = 1;
    rate_x_dir(wk);
    pl_char_set(wk, ANIM_KIND_DM, DM_ANIM_AIR_GCRUSH);
    pl_dm23(wk);
}

void pl_dm22();
void pl_dm21(PLW *wk) {
    wk->hb_active = 0;
    if ((u8) wk->wall_edge != WALL_NONE) {
        if (hit_back_sub(wk, 1) == 1) {
            wk->step += 1;
        }
    }
    pl_dm22(wk);
}

void pl_dm22();
void pl_dm22(PLW *wk) {
    pl_jump_sub();
    if (land_pos_ck(wk) == 1) {
        if (wk->vel_y < 0) {
            wk->routine_0 = 1;
            wk->routine_1 = PL_R1_FREE;
            wk->routine_2 = PL_R2_AIR;
            wk->step = 2;
            land_pos_set(wk);
            wk->air_flag = AIR_GROUND;
            wk->atck_flag = 0;
            if (wk->jump_type == JUMP_NORMAL) {
                pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_LAND);
            } else {
                pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_LAND);
            }
            pl_land_sd(wk);
            ef_gr_set(wk, 0, 0);
            return;
        }
        goto block_8;
    }
block_8:
    pl_char_move(wk);
}

void pl_dm23(PLW *wk) {
    wk->step += 1;
    wk->hb_step = 0xA;
    pl_dm24(wk);
}

void pl_dm24(PLW *wk) {
    pl_jump_sub();
    if (land_pos_ck(wk) == 1) {
        if (wk->vel_y < 0) {
            wk->step = 3;
            wk->unk_186[0] = 1;
            wk->unk_1DE[0] = 1;
            land_pos_set(wk);
            pl_land_sd(wk);
            ef_gr_set(wk, 0, 0);
            wk->air_flag = AIR_GROUND;
            wk->atck_flag = 0;
            wk->crouch = 1;
            wk->gcrush_timer = 0x3C;
            wk->timer = 0;
            pl_char_set(wk, ANIM_KIND_DM, DM_ANIM_GCRUSH_LAND);
            pl_dm13(wk);
            return;
        }
        goto block_4;
    }
block_4:
    pl_char_move(wk);
}

extern void (*dm3_jmp_tbl__2717[2])();
void damage3();
void damage3(PLW *wk) {
    dm3_jmp_tbl__2717[wk->step]();
}

void pl_dm31();
void dm_rate_set();
void pl_dm30(PLW *wk);
void pl_dm30(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    wk->crouch = 0;
    wk->hb_active = 0;
    wk->elem_kind = ELEM_NONE;
    dm_rate_set(wk, 0);
    wk->air_flag = AIR_HIT;
    wk->frm_time = 1;
    pl_dm31(wk);
}

void pl_dm31(PLW *wk) {
    pl_jump_sub();
    if ((land_pos_ck(wk) == 1) && (wk->vel_y < 0)) {
        land_pos_set(wk);
        move1_exit_set(wk);
        wk->down_flag = 0;
        wk->hb_active = 0;
        wk->unk_190[2] = 0;
        wk->air_flag = AIR_GROUND;
        pl_land_sd(wk);
    }
    if (wk->vel_y < 0) {
        wk->invuln_flag = 1;
        wk->unk_190[0] = 2;
        pl_char_move(wk);
    }
}

extern void (*dm4_jmp_tbl__2736[])();
void damage4();
void damage4(PLW *wk) {
    dm4_jmp_tbl__2736[wk->step]();
}

void pl_dm41();
M2C_UNK ef_piyo_set(PLW *);
void pl_dm40(PLW *wk);
void pl_dm40(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    wk->crouch = 0;
    wk->hb_active = 0;
    dm_rate_set(wk, 0);
    wk->air_flag = AIR_HIT;
    if (wk->dizzy_flag != 0) {
        if (wk->vital >= 0) {
            wk->unk_1DE[0] = 1;
            wk->unk_212[1] = 1;
            ef_piyo_set(wk);
        }
    }
    pl_dm41(wk);
}

void pl_dm41(PLW *wk) {
    pl_jump_sub();
    if (land_pos_ck(wk) == 1) {
        if (wk->vel_y < 0) {
            wk->step += 1;
            wk->timer = 6;
            land_pos_set(wk);
            wk->down_flag = 0;
            wk->hb_active = 0;
            wk->unk_190[2] = 0;
            wk->elem_kind = ELEM_NONE;
            wk->air_flag = AIR_GROUND;
            if (wk->vital > 0) {
                wk->unk_1D4[0] = 1;
            }
            pl_dm0_sd(wk);
            ef_gr_hit_set(wk, 0, 0);
            cam_shake_set(0U);
            pl_down1_sd(wk);
            pl_char_set(wk, ANIM_KIND_DM, DM_ANIM_DOWN_BOUND);
        }
    }
    pl_char_move(wk);
}

static void down_esc_set();
static s32 down_esc_ck();

void pl_dm42(PLW *arg0) {
    s16 temp_v1;

    if (down_esc_ck() == 1) {
        down_esc_set(arg0);
        return;
    }
    pl_char_move(arg0);
    temp_v1 = arg0->timer - 1;
    arg0->timer = temp_v1;
    if ((s16) temp_v1 == 0) {
        arg0->step += 1;
        arg0->air_flag = AIR_HIT;
        dm_rate_set(arg0, 1);
        pl_char_set(arg0, ANIM_KIND_DM, DM_ANIM_DOWN_BOUNCE);
    }
}

void pl_dm43(PLW *wk);
void pl_dm43(PLW *wk) {
    s8 temp_v0;
    u16 temp_a0;

    pl_jump_sub();
    if (land_pos_ck(wk) == 1) {
        if (wk->vel_y < 0) {
            wk->step += 1;
            if ((wk->vital >= 0) && (wk->dizzy_flag == 0) && (wk->unk_1E4[3] == 1)) {
                { struct LocalSys { s8 all[0x202]; } *sys = (void *)Sys; s8 idx = wk->slot; temp_v0 = sys->all[idx + 0x182]; }
                switch (temp_v0) {
                case 1:
                case 2:
                    break;
                case 0:
                    if (wk->is_cpu == 0) {
                        temp_a0 = wk->lever;
                        if (((temp_a0 & BTN_LP_MP) == BTN_LP_MP) || ((temp_a0 & BTN_LP_HP) == BTN_LP_HP) || ((temp_a0 & BTN_MP_HP) == BTN_MP_HP)) {
                            wk->down_timer += 0xF;
                            ef_zanzo_set((s32) wk, 4);
                        }
                    } else if (((u32) (Rnd() & 0x3F) < (u8) wk->em_level) && !(Rnd() & 1)) {
                        wk->down_timer += 0xF;
                        ef_zanzo_set((s32) wk, 4);
                    }
                    break;
                case 3:
                    wk->down_timer += 0xF;
                    ef_zanzo_set((s32) wk, 4);
                    break;
                case 4:
                case 5:
                    if (Rnd() & 1) {
                        wk->down_timer += 0xF;
                        ef_zanzo_set((s32) wk, 4);
                    }
                    break;
                }
            }
            wk->down_timer += 8;
            land_pos_set(wk);
            wk->air_flag = AIR_GROUND;
            pl_down2_sd(wk);
            pl_char_set(wk, ANIM_KIND_DM, DM_ANIM_DOWN_LIE);
        }
    }
    pl_char_move(wk);
}

void pl_dm44();
void pl_dm44(PLW *wk) {
    s8 temp_v0;

    temp_v0 = wk->down_timer - 1;
    wk->down_timer = temp_v0;
    if ((s8) temp_v0 <= 0) {
        if (wk->vital < 0) {
            pl_sleep_set();
            return;
        }
        wk->step += 1;
        wk->unk_1D4[0] = 0;
        pl_char_set(wk, ANIM_KIND_DM, DM_ANIM_GETUP);
        return;
    }
    pl_char_move(wk);
}

M2C_UNK pl_piyo_stop(PLW *);
extern u8 pl_piyo_time_tbl[];
extern u8 pl_piyori_tbl__2814[];
void pl_dm45(PLW *wk);
void pl_dm45(PLW *wk) {
    s8 temp_v1;

    if ((s8) wk->frm_flags < 0) {
        if (wk->dizzy_flag != 0) {
            wk->unk_186[0] = 6;
            wk->step = 0;
            wk->piyo_reset_timer = 0;
            wk->unk_19E[0] = 0;
            wk->dizzy_flag = 0;
            wk->crouch = 0;
            wk->juggle_cnt = 0;
            wk->invuln_flag = 0;
            wk->unk_1DE[0] = 1;
            wk->wait_timer = *(volatile s16 *)((u8 *)pl_piyori_tbl__2814 + ((Rnd() & 0xF) * 2));
            wk->wait_timer += *(volatile s16 *)((u8 *)pl_piyo_time_tbl + (wk->char_id * 2));
            pl_char_set(wk, ANIM_KIND_DM, DM_ANIM_DIZZY);
            pl_piyo_sd(wk);
            temp_v1 = wk->char_id;
            if ((temp_v1 == 0xF) || (temp_v1 == 0x1F) || ((u32) (temp_v1 - 0x2D) < 2U)) {
                if (wk->is_cpu != 0) {
                    move1_exit_set(wk);
                    wk->crouch = 0;
                    wk->invuln_flag = 0;
                    wk->down_flag = 0;
                    wk->juggle_cnt = 0;
                    wk->hb_active = 0;
                    wk->unk_190[2] = 0;
                    wk->wait_timer = 0;
                    wk->elem_kind = ELEM_NONE;
                    pl_piyo_stop(wk);
                }
            }
        } else {
            move1_exit_set();
            wk->down_flag = 0;
            wk->hb_active = 0;
            wk->unk_190[2] = 0;
            wk->crouch = 0;
            wk->invuln_flag = 0;
        }
    }
    pl_char_move(wk);
}

extern void (*dm5_jmp_tbl__2832[])();
void damage5();
void damage5(PLW *wk) {
    dm5_jmp_tbl__2832[wk->step]();
}

void pl_dm51();
void pl_dm51(PLW *wk) {

    pl_jump_sub();
    if ((land_pos_ck(wk) == 1) && (wk->vel_y < 0)) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = AIR_GROUND;
        wk->timer = 4;
        wk->invuln_flag = 1;
        if (wk->vel_x < 0) {
            wk->dir = 1;
            wk->vel_x = -0x60000;
        } else {
            wk->dir = 0;
            wk->vel_x = 0x60000;
        }
        pl_char_set(wk, ANIM_KIND_DM, DM_ANIM_ROLL_LAND);
        return;
    }
    if (wk->vel_y < 0) {
        pl_char_move(wk);
    }
}

void pl_dm52();
void pl_dm52(PLW *wk) {
    s16 temp_v0;

    wk->pos_fx_x = (s32) (wk->pos_fx_x + wk->vel_x);
    if ((s8) wk->frm_flags < 0) {
        temp_v0 = wk->timer - 1;
        wk->timer = temp_v0;
        if ((s16) temp_v0 == 0) {
            if (wk->vital < 0) {
                pl_sleep_set();
                return;
            }
            if (wk->dizzy_flag != 0) {
                wk->unk_186[0] = 4;
                wk->step = 5;
                pl_char_set(wk, ANIM_KIND_DM, DM_ANIM_GETUP);
                return;
            }
            move1_exit_set();
            wk->down_flag = 0;
            wk->hb_active = 0;
            wk->unk_190[2] = 0;
            dm_chr_dir_set(wk);
            wk->crouch = 1;
            return;
        }
        pl_char_move(wk);
        return;
    }
    pl_char_move(wk);
}

s32 lever_gacha_ck(PLW *arg0);
void damage6();
void damage6(PLW *arg0) {
    s16 temp_v0_2;
    s32 temp_v0;

    if ((Sys->unk_13B == 0) || (pl_win_ck() == 0)) {
        temp_v0 = lever_gacha_ck(arg0);
        switch (temp_v0) {                          /* irregular */
        case 2:
            pl_char_move(arg0);
            /* fallthrough */
        case 1:
            pl_char_move(arg0);
            break;
        case 3:
            arg0->frm_time = 1;
            pl_char_move(arg0);
            break;
        }
        arg0->wait_timer -= temp_v0;
    }
    temp_v0_2 = arg0->wait_timer - 1;
    arg0->wait_timer = temp_v0_2;
    if ((s16) temp_v0_2 < 0) {
        move1_exit_set(arg0);
        arg0->down_flag = 0;
        arg0->juggle_cnt = 0;
        arg0->hb_active = 0;
        arg0->unk_190[2] = 0;
        arg0->wait_timer = 0;
        arg0->elem_kind = ELEM_NONE;
        pl_piyo_stop(arg0);
        return;
    }
    pl_char_move(arg0);
}

s32 lever_gacha_ck(PLW *arg0) {
    u8 var_v1;

    var_v1 = 0;
    if (arg0->lever_chg & LEVER_DIR_MASK) {
        var_v1 += 2;
    }
    if (arg0->lever_trg & BTN_ALL) {
        var_v1 += 1;
    }
    return var_v1;
}

extern void (*dm7_jmp_tbl__2888[2])();
void damage7();
void damage7(PLW *wk) {
    dm7_jmp_tbl__2888[wk->step]();
}

void pl_dm70(PLW *wk);
void pl_dm70(PLW *wk) {
    wk->step++;
    wk->timer = 0x1E;
    if ((wk->dizzy_flag != 0) && (wk->vital >= 0)) {
        ef_piyo_set(wk);
    }
}

void pl_dm71();
void pl_dm71(PLW *wk) {
    s16 temp_v0;

    temp_v0 = wk->timer - 1;
    wk->timer = temp_v0;
    if ((s16) temp_v0 == 0) {
        if (wk->vital >= 0) {
            land_pos_set(wk);
            wk->unk_186[0] = 4;
            if (wk->dizzy_flag == 0) {
                wk->step = 4;
                wk->down_timer += 8;
                pl_char_set(wk, ANIM_KIND_DM, DM_ANIM_KO_LIE);
                return;
            }
            wk->step = 5;
            pl_char_set(wk, ANIM_KIND_DM, DM_ANIM_GETUP);
            return;
        }
        pl_sleep_set();
        return;
    }
    pl_char_move(wk);
}

void damage8();
void damage8(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        move1_exit_set();
        wk->down_flag = 0;
        wk->juggle_cnt = 0;
        wk->hb_active = 0;
        wk->unk_190[2] = 0;
        wk->wait_timer = 0;
        wk->elem_kind = ELEM_NONE;
        return;
    }
    pl_char_move(wk);
}

extern void (*dm9_jmp_tbl__2921[2])();
void damage9();
void damage9(PLW *wk) {
    dm9_jmp_tbl__2921[wk->step]();
}

void pl_dm90(PLW *wk);
void pl_dm90(PLW *wk) {
    if (hit_back_sub(wk, 0) == 1) {
        wk->step += 1;
        wk->timer = 0x3C;
    }
    pl_char_move(wk);
}

void pl_dm91(PLW *wk);
void pl_dm91(PLW *wk) {
    PLW *temp_s0;
    s16 temp_v0;
    s16 temp_v0_2;

    temp_s0 = wk->opp;
    if (wk->is_cpu != 0) {
        wk->unk_1DA[1] = 2;
        if ((u32) (Rnd() & 0x3F) < (u8) wk->em_level) {
            wk->timer -= 3;
        }
        if ((u32) (Rnd() & 0x3F) < (u8) wk->em_level) {
            wk->timer = wk->timer - 1;
            goto block_10;
        }
    } else if (wk->lever_chg != 0) {
        wk->unk_1DA[1] = 2;
        if (wk->lever_chg & LEVER_DIR_MASK) {
            wk->timer -= 3;
        }
        if (wk->lever_chg & BTN_ALL) {
            wk->timer = wk->timer - 1;
block_10:;
        }
    }
    temp_v0 = wk->timer - 1;
    wk->timer = temp_v0;
    if ((s16) temp_v0 <= 0) {
        wk->timer = 0x3C;
        catch_dm_calc(temp_s0, (s32) (u8) wk->unk_189[0]);
        if ((Sys->unk_136 != 0) && (wk->vital < 0)) {
            wk->vital = 0;
        }
        if ((wk->vital < 0) || (Sys->unk_13B != 0) || (pl_win_ck(wk) == 1) || (temp_v0_2 = wk->timer2 - 1, wk->timer2 = temp_v0_2, ((s16) temp_v0_2 == 0))) {
            if (wk->vital < 0) {
                wk->vital = -1;
            }
            wk->poison_flag = 0;
            wk->elem_kind = ELEM_NONE;
            wk->routine_0 = 1;
            wk->routine_1 = PL_R1_DAMAGE;
            wk->routine_2 = PL_R2_CROUCH;
            wk->step = 0;
            wk->dm_kind = DM_KIND_PSY_DOWN;
            dm_down0(wk);
        }
    }
    pl_char_move(wk);
}

void move1_exit_set(PLW *wk) {
    wk->routine_0 = 1;
    wk->routine_1 = PL_R1_DAMAGE;
    wk->routine_2 = PL_R2_WALK;
    wk->step = 0;
    wk->reversal_timer = 1;
}

void vit_rcv_time_set(PLW *wk);
void pl_move1_exit(PLW *arg0);
void pl_move1_exit(PLW *arg0) {
    arg0->unk_190[0] = 6;
    arg0->elem_kind = ELEM_NONE;
    arg0->unk_18C[0] = 0;
    arg0->combo_cnt = 0;
    arg0->hitstop = 0;
    arg0->hitstop2 = 0;
    arg0->hb_skip = 0;
    arg0->invuln_flag = 0;
    arg0->unk_18F = 0;
    arg0->unk_190[2] = 0;
    arg0->dizzy_flag = 0;
    arg0->poison_flag = 0;
    dm_chr_dir_set();
    vit_rcv_time_set(arg0);
    auto_grd_time_set(arg0);
    land_pos_set(arg0);
    pl_to_clr(arg0);
    if (arg0->is_cpu != 0) {
        arg0->em_read_step = 0;
        arg0->em_act_group = 0;
        arg0->em_act_sub = 0;
        arg0->unk_190[2] = 0;
        arg0->invuln_flag = 0;
        arg0->reversal_timer = 0;
        if (M2C_FIELD(arg0, u16 *, 0x496) != 0) {
            enemy_reset(arg0);
        }
        if (em_guard_ck(arg0) == 1) {
            em_guard_set(arg0);
        } else if (arg0->crouch == 0) {
            pl_to_normal(arg0);
        } else {
            pl_to_sit(arg0);
        }
        return;
    }
    arg0->reversal_timer = 1;
    if (pl_escape_ck(arg0) == 1) {
        pl_escape_set(arg0);
        return;
    }
    if (sp_gauge_up_ck(arg0) == 1) {
        sp_gauge_up_set((s32) arg0);
        return;
    }
    arg0->reversal_timer = 0;
    if (pl_nage_ck(arg0) == 1) {
        pl_nage_set(arg0);
        return;
    }
    if (pl_atck_ck(arg0) == 1) {
        pl_atck_set(arg0);
        return;
    }
    if (pl_guard_ck2(arg0) == 1) {
        pl_guard_set(arg0);
        return;
    }
    if (!(arg0->lever & LEVER_DOWN)) {
        pl_to_normal(arg0);
        return;
    }
    pl_to_sit(arg0);
}

void dm_chr_dir_set(PLW *wk) {
    if ((u8) wk->opp->unk_18C[1] == 0) {
        wk->dir = (s8) wk->opp_dir;
    }
}

void dm_rate_set(PLW *wk, s32 kind) {
    s32 *v = dm_vector_tbl[(dm_bound_tbl + kind)[(u8)wk->bound_kind * 2]];

    if (wk->hit_dir == 0) {
        wk->vel_x = -v[0];
        wk->acc_x = -v[1];
    } else {
        wk->vel_x = v[0];
        wk->acc_x = v[1];
    }
    wk->vel_y = v[2];
    wk->acc_y = v[3];
}

void pl_sleep_set();
void pl_sleep_set(PLW *wk) {
    sleep_param_set();
    pl_char_set(wk, ANIM_KIND_DM, DM_ANIM_KO_LIE);
}

void sleep_param_set(PLW *wk) {
    wk->routine_0 = 1;
    wk->routine_1 = PL_R1_KO;
    wk->routine_2 = PL_R2_STAND;
    wk->step = 0;
    wk->unk_1D4[0] = 1;
}

void ef_back_dust_set(PLW *wk);
extern s8 hit_back_kind[];
extern s16 *hit_back_tbl[];
s32 hit_back_sub(PLW *wk, s32 arg1) {
    ATKBOX *hk;
    PLW *em;
    s8 a;
    s16 x;

    a = arg1;
    em = wk->opp;
    hk = hit_keeper[wk->slot];

    wk->hb_active = 0;
    x = *(s16 *)((u8 *)hit_back_tbl[hit_back_kind[(s8)(a + wk->hb_kind * 2)]] + wk->hb_step * 2);
    if (em->oricom_timer != 0 && em->air_flag == AIR_GROUND && hk->kind == 0 && x >= 0) {
        x = x / 2;
    }
    if (x >= 0) {
        if (x != 0 && !(wk->hb_step & 3) && wk->air_flag == AIR_GROUND) {
            ef_back_dust_set(wk);
        }
        wk->hb_step++;
        wk->hb_active = 1;
        if (wk->hit_dir == 0) {
            x = -x;
        }
        if (wk->vital < 0) {
            x = x * 2;
        }
        if (wk->hb_skip == 0) {
            wk->pos_x += x;
        } else {
            wk->hb_skip--;
        }
        return 0;
    }
    return 1;
}

void pl_dm_to_clr(PLW *wk) {
    if (wk->oricom_timer != 0) {
        wk->sp_gauge = wk->oricom_timer / 2;
        wk->oricom_timer = 0;
    }
    wk->alpha = 1.0f;
    vit_rcv_time_set(wk);
    wk->atck_flag = 0;
    wk->hb_active = 0;
    wk->hb_step = 0;
    wk->hb_skip = 0;
    wk->unk_196[1] = 0;
    wk->unk_196[2] = 0;
    if (wk->unk_240[9] == 0) {
        wk->invuln_flag = 0;
        wk->invuln_timer = 0;
        wk->unk_14F[0] = 0;
        wk->unk_252[3] = 0;
    }
    wk->unk_240[9] = 0;
    wk->unk_1A3[2] = 0;
    wk->unk_1B1[1] = 0;
    wk->unk_190[3] = 0;
    wk->no_atk_flag = 0;
    wk->unk_1B1[0] = 0;
    wk->unk_19E[2] = 0;
    wk->vel_x = 0;
    wk->vel_y = 0;
    wk->acc_x = 0;
    wk->acc_y = 0;
    wk->unk_1DE[1] = 0;
    wk->gcrush_timer = 0;
    wk->guard_crush = 0;
    wk->chain_flag = 0;
    wk->unk_1EE[7] = 0;
    wk->unk_18C[1] = 0;
    wk->atck_btn = 0;
    wk->unk_1EE[6] = 0;
    wk->no_atemi = 0;
    wk->unk_240[5] = 0;
    wk->unk_240[4] = 0;
    wk->unk_17C[1] = 0;
    if (wk->char_id == CHAR_DHA) {
        wk->unk_3C2[1] = 0;
    }
}

extern void (*pl_mv02_jmp__3064[])();
void pl_move2();
void pl_move2(PLW *wk) {
    pl_mv02_jmp__3064[wk->routine_2](wk);
    if (wk->catch_state == CATCH_NONE) {
        pl_range_ck(wk);
    }
}

void pl_move23();
void pl_move20();
void pl_move20(PLW *wk) {
    if ((u8) wk->unk_1F8[0] == 0) {
        wk->routine_2 += 1;
        if (wk->unk_1DA[2] == 0) {
            wk->timer = 3;
            pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_THROW_P_START);
        } else {
            wk->timer = 5;
            pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_THROW_K_START);
        }
        pl_move21(wk);
        return;
    }
    wk->routine_2 = 3;
    wk->unk_1DE[0] = 1;
    pl_catch_sd(wk);
    wk->strength = STR_LIGHT;
    pl_move23(wk);
}

void pl_move21(PLW *wk) {
    s16 temp_v0;

    temp_v0 = wk->timer - 1;
    wk->timer = temp_v0;
    if ((s16) temp_v0 <= 0) {
        wk->routine_2 += 1;
        if (wk->unk_1DA[2] == 0) {
            if (catch_check(wk, (s32) (u8) wk->unk_1B9[0]) == 1) {
                wk->routine_2 = 3;
                nage_dir_set(wk);
                wk->strength = STR_LIGHT;
                pl_move23(wk);
                return;
            }
            pl_suka_vc(wk);
            pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_THROW_P_WHIFF);
            return;
        }
        if (catch_check(wk, (s32) (u8) wk->unk_1B9[1]) == 1) {
            wk->routine_2 = 3;
            nage_dir_set(wk);
            wk->strength = STR_LIGHT;
            pl_move23(wk);
            return;
        }
        pl_suka_vc(wk);
        pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_THROW_K_WHIFF);
        return;
    }
    pl_char_move(wk);
}

void pl_move22();
void pl_move22(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
    }
    pl_char_move(wk);
}

extern void (*pl_move2_jmp[])();
void pl_move23();
void pl_move23(PLW *wk) {
    pl_move2_jmp[wk->char_id]();
}

extern s16 scroll_work[];
extern s16 chr_dir_buff;
extern s16 em_x_buff;
extern s16 pl_x_buff;
void nage_dir_set(PLW *wk) {
    u16 temp_v1;
    PLW *hp_opp = wk->opp;

    chr_dir_buff = (s16) wk->dir;
    pl_x_buff = wk->pos_x;
    em_x_buff = hp_opp->pos_x;
    if (wk->is_cpu == 0) {
        temp_v1 = wk->raw_lever;
        if (temp_v1 & 0xC) {
            if (temp_v1 & 4) {
                wk->dir = 0;
            } else {
                wk->dir = 1;
                goto block_9;
            }
        }
    } else if (scroll_work[0x3] > 0) {
        wk->dir = 0;
    } else {
        wk->dir = 1;
block_9:;
    }
    pl_catch_sd(wk);
    ok_catch(wk);
}

extern void (*pl_move3_jmp__3123[])();
void pl_move3();
void pl_move3(PLW *wk) {
    pl_move3_jmp__3123[wk->step](wk);
    catch_range(wk);
}

void pl_move31();
void pl_move30(PLW *wk);
void pl_move30(PLW *wk) {
    __typeof__(wk->opp) opp = wk->opp;

    wk->step += 1;
    wk->invuln_flag = 0;
    wk->invuln_timer = 0;
    wk->unk_14F[0] = 0;
    wk->elem_kind = ELEM_NONE;
    if (opp->unk_1DA[2] == 0) {
        wk->timer = 7;
    } else {
        wk->timer = 3;
    }
    pl_move31(wk);
}

void pl_move31(PLW *wk) {
    PLW *temp_a1;
    s16 temp_v1;

    temp_a1 = wk->opp;
    if ((wk->unk_1DE[0] == 0) && (wk->vital >= 0) && (temp_v1 = wk->timer, (temp_v1 != 0)) && (wk->timer = temp_v1 - 1, ((u8) temp_a1->unk_1F8[0] == 0)) && (temp_a1->routine_0 == 1) && (temp_a1->routine_1 == PL_R1_THROW)) {
        if (wk->is_cpu == 0) {
            if ((wk->lever & LEVER_HORIZ_MASK) && (wk->lever_trg & BTN_HH)) {
                pl_ukemi_set(wk);
            }
        } else if ((wk->timer == 1) && ((u32) (Rnd() & 0x3F) < (u8) wk->em_level)) {
            pl_ukemi_set(wk);
        }
    }
}

void pl_move32();
void pl_move32(PLW *wk) {
    s16 temp_v0;
    s16 temp_v0_2;

    temp_v0 = wk->timer2 - 1;
    wk->timer2 = temp_v0;
    if ((s16) temp_v0 == 0) {
        move1_exit_set(wk);
        wk->down_flag = 0;
        wk->juggle_cnt = 0;
        wk->hb_active = 0;
        wk->unk_190[2] = 0;
        wk->wait_timer = 0;
        wk->elem_kind = ELEM_NONE;
        wk->unk_190[0] = 6;
        return;
    }
    temp_v0_2 = wk->timer - 1;
    wk->timer = temp_v0_2;
    if ((s16) temp_v0_2 != 0) {
        wk->pos_fx_x -= wk->vel_x;
    }
    pl_char_move(wk);
}

s64 abs(s32);
void pl_ukemi_set(PLW *wk) {
    PLW *temp_s0;
    s32 temp_v0;
    s32 var_a0;
    s32 var_v0;

    temp_s0 = wk->opp;
    wk->unk_17C[5] = 1;
    wk->unk_1DE[0] = 1;
    temp_s0->unk_1DE[0] = 1;
    wk->combo_cnt = 0;
    temp_s0->combo_cnt = 0;
    wk->routine_0 = 1;
    wk->routine_1 = PL_R1_THROWN;
    wk->routine_2 = PL_R2_STAND;
    wk->step = 2;
    temp_s0->routine_0 = 1;
    temp_s0->routine_1 = PL_R1_THROWN;
    temp_s0->routine_2 = PL_R2_STAND;
    temp_s0->step = 2;
    wk->air_flag = AIR_GROUND;
    temp_s0->air_flag = AIR_GROUND;
    land_pos_set(wk);
    land_pos_set(temp_s0);
    wk->timer2 = 0x20;
    temp_s0->timer2 = 0x20;
    temp_s0->dir = chr_dir_buff;
    wk->dir = temp_s0->dir ^ 1;
    wk->pos_x = em_x_buff;
    temp_s0->pos_x = pl_x_buff;
    if (wk->dir != 0) {
        var_v0 = -0x20000;
        wk->pos_x += 0x20;
        temp_s0->pos_x -= 0x20;
        wk->vel_x = 0x20000;
        temp_s0->vel_x = var_v0;
    } else {
        var_v0 = 0x20000;
        wk->pos_x -= 0x20;
        temp_s0->pos_x += 0x20;
        wk->vel_x = -0x20000;
        temp_s0->vel_x = var_v0;
    }
    wk->timer = 0x1E;
    temp_s0->timer = 0x1E;
    M2C_FIELD(wk, s16 *, 0x380) = 0;
    M2C_FIELD(temp_s0, s16 *, 0x380) = 0;
    wk->ang_z = 0;
    temp_s0->ang_z = 0;
    pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_UKEMI_DEF);
    pl_char_set(temp_s0, ANIM_KIND_SYS, SYS_ANIM_UKEMI_ATK);
    pl_nuke_sd(wk);
    temp_v0 = wk->pos_x - temp_s0->pos_x;
    var_a0 = temp_v0 >> 1;
    if (temp_v0 < 0) {
        var_a0 = (s32) (temp_v0 + 1) >> 1;
    }
    ef_nagenuke_set(wk, (s16) abs(var_a0), 0x30);
}

extern void (*pl_mv04_jmp__3177[])();
void pl_move4();
void pl_move4(PLW *wk) {
    pl_mv04_jmp__3177[wk->routine_2]();
}

void pl_move40();
void pl_move40(PLW *wk) {
    wk->routine_2 += 1;
    wk->timer = 0xA;
    if ((wk->groove == GROOVE_A) && (wk->oricom_timer != 0)) {
        wk->sp_gauge = 0;
        wk->oricom_timer = 0;
    }
    if (wk->groove == GROOVE_N) {
        wk->max_timer = 0;
    }
    if ((wk->groove == GROOVE_K) && (wk->max_timer != 0)) {
        wk->max_timer = 0;
        wk->sp_gauge = 0;
    }
    if (wk->groove == GROOVE_S) {
        wk->sp_gauge = 0;
        wk->max_timer = 0;
        wk->gauge_delay = 0;
    }
    pl_char_move(wk);
}

void pl_move41();
void pl_move41(PLW *wk) {
    s16 temp_v0;

    temp_v0 = wk->timer - 1;
    wk->timer = temp_v0;
    if ((s16) temp_v0 == 0) {
        wk->routine_2 += 1;
        wk->unk_252[1] = 0xA;
    }
    pl_char_move(wk);
}

extern void (*pl_move4_jmp[])();
void pl_move42();
void pl_move42(PLW *wk) {
    s8 temp_v0;

    temp_v0 = wk->unk_252[1] - 1;
    wk->unk_252[1] = temp_v0;
    if ((s8) temp_v0 == 0) {
        wk->routine_2 += 1;
    }
    pl_move4_jmp[wk->char_id]();
}

void pl_move43();
void pl_move43(PLW *wk) {
    s8 temp_v1;
    PLW *hp_opp = wk->opp;

    if ((wk->is_cpu == 0) && (wk->lever_trg & BTN_ALL)) {
        temp_v1 = hp_opp->routine_1;
        if (temp_v1 != 4) {
            if ((u32) (temp_v1 - 5) < 2U) {
                goto block_5;
            }
        } else {
block_5:
            score_wait_set(wk);
        }
    }
    pl_move4_jmp[wk->char_id](wk);
}

extern void (*pl_move5_jmp[])();
void pl_move5();
void pl_move5(PLW *wk) {
    pl_move5_jmp[wk->char_id]();
}

extern void (*plxx_lost_tbl__3227[])();
void plxx_lost();
void plxx_lost(PLW *wk) {
    plxx_lost_tbl__3227[wk->step]();
}

void plxx_lost0();
void plxx_lost0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->opp_dir;
    if ((wk->groove == GROOVE_A) && (wk->oricom_timer != 0)) {
        wk->sp_gauge = 0;
        wk->oricom_timer = 0;
    }
    if (wk->groove == GROOVE_N) {
        wk->max_timer = 0;
    }
    if ((wk->groove == GROOVE_K) && (wk->max_timer != 0)) {
        wk->max_timer = 0;
        wk->sp_gauge = 0;
    }
    if (wk->groove == GROOVE_S) {
        wk->sp_gauge = 0;
        wk->max_timer = 0;
        wk->gauge_delay = 0;
    }
    pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_STAND);
}

void plxx_lost1();
void plxx_lost1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void plxx_lost2();
void plxx_lost2(PLW *wk) {
    wk->step += 1;
    if (wk->unk_17C[4] == 2) {
        pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_TIME_LOSE_ALT);
        return;
    }
    pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_TIME_LOSE);
}

void plxx_lost3(PLW *wk) {
    score_wait_wait(wk);
}

extern void (*pl_move6_jmp__3265[2])();
void pl_move6();
void pl_move6(PLW *wk) {
    pl_move6_jmp__3265[wk->routine_2]();
}

void pl_move60();
void pl_move60(PLW *wk) {
    wk->routine_2 += 1;
    wk->timer = 0xA;
    if ((wk->groove == GROOVE_A) && (wk->oricom_timer != 0)) {
        wk->sp_gauge = 0;
        wk->oricom_timer = 0;
    }
    if (wk->groove == GROOVE_N) {
        wk->max_timer = 0;
    }
    if ((wk->groove == GROOVE_K) && (wk->max_timer != 0)) {
        wk->max_timer = 0;
        wk->sp_gauge = 0;
    }
    if (wk->groove == GROOVE_S) {
        wk->sp_gauge = 0;
        wk->max_timer = 0;
        wk->gauge_delay = 0;
    }
}

void pl_move61();
void pl_move61(PLW *wk) {
    PLW *temp_s0;
    s16 temp_v0;
    s8 temp_v1;

    temp_v0 = wk->timer;
    temp_s0 = wk->opp;
    if (temp_v0 == 0) {
        score_wait_set();
        if (wk->is_cpu == 0) {
            temp_v1 = temp_s0->routine_1;
            if (((temp_v1 == 4) || ((u32) (temp_v1 - 5) < 2U)) && (wk->lever_trg & BTN_ALL)) {
                score_wait_set(temp_s0);
            }
        }
    } else {
        wk->timer = temp_v0 - 1;
    }
    pl_char_move(wk);
    pl_range_ck(wk);
}

extern void (*pl_move7_jmp__3302[])();
void pl_move7();
void pl_move7(PLW *wk) {
    pl_move7_jmp__3302[wk->routine_2]();
}

extern void (*pl_move7_jmp[])();
void pl_move72(PLW *wk);
void pl_move70(PLW *wk);
void pl_move70(PLW *wk) {
    PLW *temp_a1;
    s8 temp_a2;
    s8 temp_v1;
    s8 temp_v1_2;

    temp_a1 = wk->opp;
    wk->routine_2 += 1;
    temp_v1 = temp_a1->char_id;
    if (((temp_v1 == 0x2E) || (temp_v1 == 0x2D)) && (temp_a1->is_cpu != 0)) {
        wk->routine_2 = 2;
        pl_move72(wk);
        return;
    }
    temp_v1_2 = wk->is_cpu;
    if ((temp_v1_2 != 0) && (temp_a1->is_cpu != 0)) {
        wk->routine_2 = 2;
        pl_move72(wk);
    } else {
        temp_a2 = wk->char_id;
        if (((temp_a2 == 0x2E) || (temp_a2 == 0x2D)) && (temp_v1_2 != 0)) {
            if ((Sys->unk_03B[0xB] == 1) || ((Sys->unk_03B[0x13] & 1) && (Sys->unk_03B[0xC6] != 0))) {
                wk->routine_2 = 2;
                pl_move72(wk);
            } else {
                pl_move7_jmp[temp_a2]();
            }
            return;
        }
        if (((temp_v1_2 == 0) && (wk->lever2 & 0x8000)) || ((temp_a1->is_cpu == 0) && (temp_a1->lever2 & 0x8000))) {
            wk->routine_2 = 2;
            pl_move72(wk);
        } else if ((Sys->unk_03B[0xB] == 1) || ((Sys->unk_03B[0x13] & 1) && (Sys->unk_03B[0xC6] != 0))) {
            wk->routine_2 = 2;
            pl_move72(wk);
        } else {
            pl_move7_jmp[temp_a2]();
        }
    }
}

extern void (*pl_move7_jmp[])();
void pl_move71();
void pl_move71(PLW *wk) {
    pl_move7_jmp[wk->char_id]();
}

extern u8 pl_init_pos_tbl[];
void pl_move72(PLW *wk) {
    struct vec3 { f32 v[3]; };
    s8 i = wk->slot;
    *(struct vec3 *)((u8 *)wk + 0x3C) = *(struct vec3 *)(pl_init_pos_tbl + i * 0xC);
    wk->ground_y = wk->pos_y;
    pl_to_normal(wk);
}

s32 pl_turn_ck(void *arg0) {
    return M2C_FIELD(arg0, s8 *, 0xA4) != M2C_FIELD(arg0, u8 *, 0x1B6);
}

void pl_turn_set(PLW *wk) {
    wk->routine_0 = 1;
    wk->routine_1 = PL_R1_FREE;
    wk->routine_2 = PL_R2_TURN;
    wk->dir = (s8) wk->opp_dir;
    if (wk->crouch == 0) {
        wk->step = 0;
        pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_TURN_STAND);
        return;
    }
    wk->step = 1;
    pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_TURN_CROUCH);
}

s32 pl_sit_ck(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0x549) == 0) {
        if (M2C_FIELD(arg0, u16 *, 0x4F4) & LEVER_DOWN) {
            return 1;
        }
    }
    return 0;
}

void pl_sit_set(PLW *wk) {
    wk->routine_0 = 1;
    wk->routine_1 = PL_R1_FREE;
    wk->routine_2 = PL_R2_CROUCH;
    wk->step = 0;
    pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_CROUCH_DOWN);
}

void pl_stand_set(PLW *wk) {
    wk->routine_0 = 1;
    wk->routine_1 = PL_R1_FREE;
    wk->routine_2 = PL_R2_CROUCH;
    wk->step = 2;
    pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_STAND_UP);
}

s32 pl_jump_ck(PLW *arg0) {
    if ((arg0->is_cpu == 0) || (Sys->unk_13E == 0) || (Sys->unk_032 == 0) || (Sys->unk_13B == 0)) {
        if (arg0->lever & LEVER_UP) {
            return 1;
        }
    }
    return 0;
}

void pl_jump_set(PLW *arg0) {
    s16 var_v0;
    s8 temp_v1_2;
    u16 temp_v1;

    arg0->routine_0 = 1;
    arg0->routine_1 = PL_R1_FREE;
    arg0->routine_2 = PL_R2_AIR;
    arg0->crouch = 0;
    arg0->unk_190[0] = 8;
    arg0->atck_btn = 0;
    arg0->hit_flag = HIT_NONE;
    arg0->shl_hit = 0;
    arg0->unk_1DE[1] = 0;
    if (arg0->jump_type == JUMP_SUPER) {
        arg0->step = 9;
    } else {
        arg0->step = 0;
    }
    pl_com_clr((PLW *)&arg0->unk_258[0x10]);
    temp_v1 = arg0->lever2;
    if (temp_v1 & 4) {
        arg0->unk_022 = 1;
    } else if (temp_v1 & 8) {
        arg0->unk_022 = -1;
    } else {
        arg0->unk_022 = 0;
    }
    if (arg0->unk_1EE[0] == 1) {
        arg0->wait_timer = 6;
    } else {
        s8 v = arg0->char_id;
        if (v == 4 || v == 6 || v == 0x18) {
            arg0->wait_timer = 5;
        } else {
            arg0->wait_timer = 2;
        }
    }
    pl_char_set(arg0, ANIM_KIND_SYS, SYS_ANIM_JUMP_START);
    pl_jump_rate(arg0);
}

void pl_jump_rate(PLW *wk) {
    s8 temp_a1;

    temp_a1 = wk->unk_022;
    switch (temp_a1) {                              /* irregular */
    case 0:
        wk->vel_x = M2C_FIELD(wk->rate_tbl, s32 *, 0);
        wk->vel_y = M2C_FIELD(wk->rate_tbl, s32 *, 4);
        wk->acc_x = M2C_FIELD(wk->rate_tbl, s32 *, 8);
        wk->acc_y = M2C_FIELD(wk->rate_tbl, s32 *, 0xC);
block_7:
        break;
    case 1:
        wk->vel_x = M2C_FIELD(wk->rate_tbl, s32 *, 0x10);
        wk->vel_y = M2C_FIELD(wk->rate_tbl, s32 *, 0x14);
        wk->acc_x = M2C_FIELD(wk->rate_tbl, s32 *, 0x18);
        wk->acc_y = M2C_FIELD(wk->rate_tbl, s32 *, 0x1C);
        goto block_7;
    case -1:
        wk->vel_x = M2C_FIELD(wk->rate_tbl, s32 *, 0x20);
        wk->vel_y = M2C_FIELD(wk->rate_tbl, s32 *, 0x24);
        wk->acc_x = M2C_FIELD(wk->rate_tbl, s32 *, 0x28);
        wk->acc_y = M2C_FIELD(wk->rate_tbl, s32 *, 0x2C);
        goto block_7;
    }
    if (wk->dir != 0) {
        wk->vel_x = -wk->vel_x;
        wk->acc_x = -wk->acc_x;
    }
}


s32 pl_land_set(PLW *arg0) {
    arg0->routine_0 = 1;
    arg0->routine_1 = PL_R1_FREE;
    arg0->routine_2 = PL_R2_AIR;
    arg0->step = 2;
    arg0->crouch = 0;
    land_pos_set(arg0);
    arg0->air_flag = AIR_GROUND;
    arg0->atck_flag = 0;
    M2C_FIELD(arg0, s16 *, 0x204) = 0;
    arg0->unk_1DE[1] = 0;
    pl_com_clr((PLW *)&arg0->unk_258[0x10]);
    if (arg0->jump_type == JUMP_SMALL) {
        arg0->jump_type = JUMP_NORMAL;
        arg0->wait_timer = 7;
        pl_char_set(arg0, ANIM_KIND_SYS, SYS_ANIM_LAND);
    } else {
        arg0->jump_type = JUMP_NORMAL;
        arg0->wait_timer = 0;
        pl_char_set(arg0, ANIM_KIND_SYS, SYS_ANIM_LAND);
    }
    pl_to_clr(arg0);
}

s32 pl_nage_on(PLW *arg0);
s32 pl_nage_ck(PLW *arg0)
{
  s32 temp_v0;
  s32 temp_v1;
  u16 temp_a1;
  if (arg0->is_cpu != 0 || Sys->unk_13E != 0 || Sys->unk_13B != 0 || Sys->unk_032 != 0)
  {
    return 0;
  }
  if (arg0->air_flag != AIR_GROUND)
  {
    temp_v0 = arg0->lever & LEVER_DIR_MASK;
    if ((temp_v0 != 0) && (temp_v0 != 1))
    {
      temp_a1 = arg0->lever_trg;
      if ((temp_a1 & 0x400) == 0x400)
      {
        *((s8 *) (((s8 *) arg0) + 0x1DC)) = 0;
      }
      else if ((temp_a1 & 0x40) == 0x40)
      {
        *((s8 *) (((s8 *) arg0) + 0x1DC)) = 1;
      }
      else
      {
        return 0;
      }
      return pl_nage_on(arg0);
    }
  }
  else
  {
    temp_v1 = arg0->lever & LEVER_DIR_MASK;
    if ((temp_v1 == 8) || (temp_v1 == 4))
    {
      temp_a1 = arg0->lever_trg;
      if ((temp_a1 & 0x400) == 0x400)
      {
        *((s8 *) (((s8 *) arg0) + 0x1DC)) = 0;
      }
      else if ((temp_a1 & 0x40) == 0x40)
      {
        *((s8 *) (((s8 *) arg0) + 0x1DC)) = 1;
      }
      else
      {
        return 0;
      }
      return pl_nage_on(arg0);
    }
  }
  return 0;
}

s32 block_nage_ck(PLW *arg0)
{
  u16 temp_a2;
  s32 temp_v0;
  if (arg0->is_cpu != 0 || Sys->unk_13E != 0 || Sys->unk_13B != 0 || Sys->unk_032 != 0)
    return 0;
  {
    if (arg0->air_flag != AIR_GROUND)
    {
      temp_a2 = arg0->atck_btn;
      temp_v0 = temp_a2 & 0xF;
      if ((temp_v0 != 0) && (temp_v0 != 1))
      {
        if ((temp_a2 & 0x400) == 0x400)
        {
          *((s8 *) (((s8 *) arg0) + 0x1DC)) = 0;
        }
        else
          if ((temp_a2 & 0x40) == 0x40)
        {
          *((s8 *) (((s8 *) arg0) + 0x1DC)) = 1;
        }
        else
        {
          return 0;
        }
        return pl_nage_on(arg0);
      }
    }
    else
    {
      temp_a2 = arg0->atck_btn;
      temp_v0 = temp_a2 & 0xF;
      if ((temp_v0 == 8) || (temp_v0 == 4))
      {
        if ((temp_a2 & 0x400) == 0x400)
        {
          *((s8 *) (((s8 *) arg0) + 0x1DC)) = 0;
        }
        else
          if ((temp_a2 & 0x40) == 0x40)
        {
          *((s8 *) (((s8 *) arg0) + 0x1DC)) = 1;
        }
        else
        {
          return 0;
        }
        return pl_nage_on(arg0);
      }
    }
  }
  return 0;
}

s32 pl_nage_on(PLW *arg0) {
    u8 temp_a1;
    u8 temp_a1_2;
    u8 temp_a1_3;
    u8 temp_a1_4;

    if (arg0->air_flag == AIR_GROUND) {
        if (arg0->unk_1DA[2] == 0) {
            temp_a1_2 = arg0->unk_1B9[0];
            if (temp_a1_2 != 0) {
                return catch_check(arg0, (s32) temp_a1_2);
            }
            goto block_13;
        }
        temp_a1 = (u8) arg0->unk_1B9[1];
        if (temp_a1 != 0) {
            return catch_check(arg0, (s32) temp_a1);
        }
        goto block_13;
    }
    if (arg0->unk_1DA[2] == 0) {
        temp_a1_3 = (u8) arg0->unk_1B9[2];
        if ((temp_a1_3 != 0) && (jp_catch_check(arg0, (s32) temp_a1_3) == 1)) {
            pl_char_set(arg0, ANIM_KIND_SYS, SYS_ANIM_THROW_P_HIT);
            ok_catch(arg0);
            return 1;
        }
        goto block_13;
    }
    temp_a1_4 = (u8) arg0->unk_1B9[3];
    if ((temp_a1_4 != 0) && (jp_catch_check(arg0, (s32) temp_a1_4) == 1)) {
        pl_char_set(arg0, ANIM_KIND_SYS, SYS_ANIM_THROW_K_HIT);
        ok_catch(arg0);
        return 1;
    }
block_13:
    return 0;
}


extern u8 pl_action_flag[2];

void pl_nage_set(PLW *wk) {
    pl_action_flag[wk->slot] = 1;
    wk->routine_0 = 1;
    wk->routine_1 = PL_R1_THROW;
    wk->routine_2 = PL_R2_STAND;
    wk->step = 0;
    wk->dir = (s8) wk->opp_dir;
    wk->disp_flags = 0;
    wk->alpha = 1.0f;
    super_add(wk, 5);
    if (wk->air_flag == AIR_GROUND) {
        wk->unk_1F8[0] = 0;
    } else {
        wk->unk_1F8[0] = 1;
        pl_move2(wk);
    }
    nage_nando(wk);
}

s32 pl_atck_ck(PLW *arg0) {
    struct { s8 p[0x204]; u16 v; } *fa_arg0_204;
    u16 temp_a2;

    fa_arg0_204 = (void *)arg0;
    if (arg0->is_cpu == 0) {
        temp_a2 = arg0->lever_trg;
        if (temp_a2 & BTN_ALL) {
            fa_arg0_204->v = temp_a2;
            return 1;
        }
        if ((arg0->unk_1EA[0] == 1) && (arg0->routine_0 == 1) && (arg0->routine_1 == PL_R1_FREE) && (arg0->routine_2 == PL_R2_ATCK) && (fa_arg0_204->v & 0x770)) {
            fa_arg0_204->v = temp_a2;
            return 1;
        }
        if ((arg0->unk_1F2[1] == 1) && (arg0->routine_0 == 1) && (arg0->routine_1 == PL_R1_FREE) && (arg0->routine_2 == PL_R2_AIR) && (fa_arg0_204->v & 0x770)) {
            fa_arg0_204->v = temp_a2;
            return 1;
        }
    }
    return 0;
}

s32 block_atck_ck(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0x549) == 0) {
        if (M2C_FIELD(arg0, u16 *, 0x204) & 0x770) {
            return 1;
        }
    }
    return 0;
}

void cancel_time_set(PLW *);
void pl_atck_set(PLW *arg0) {
    pl_action_flag[arg0->slot] = 1;
    cancel_time_set(arg0);
    arg0->routine_0 = 1;
    arg0->routine_1 = PL_R1_FREE;
    arg0->routine_2 = PL_R2_ATCK;
    arg0->step = 0;
    if (arg0->char_id == CHAR_BLA) {
        pl_sd_stop(arg0);
    }
    arg0->hit_flag = HIT_NONE;
    arg0->shl_hit = 0;
    arg0->atck_flag = 1;
    arg0->dir = (s8) arg0->opp_dir;
    arg0->unk_196[2] = 0;
    arg0->no_atemi = 0;
    arg0->unk_190[0] = 0;
    arg0->no_atk_flag = 0;
    arg0->disp_flags = 0;
    arg0->alpha = 1.0f;
    pl_atck_sub(arg0);
    if (pl_sit_ck(arg0) == 0) {
        arg0->crouch = 0;
        arg0->unk_1F8[0] = 0;
    } else {
        arg0->crouch = 1;
        arg0->unk_1F8[0] = 1;
    }
    pl_mv05(arg0);
}

void sake_atck_set(PLW *wk) {
    s8 temp_a2;
    u8 *temp_a1;

    temp_a2 = wk->slot;
    temp_a1 = &pl_action_flag[temp_a2];
    *temp_a1 = 1;
    wk->routine_0 = 1;
    wk->routine_1 = PL_R1_FREE;
    wk->routine_2 = PL_R2_DODGE;
    wk->step = 4;
    if (wk->char_id == CHAR_BLA) {
        pl_sd_stop();
    }
    wk->unk_1AA[1] = 0;
    wk->unk_1DA[0] = 0;
    wk->unk_1B9[0x14] = 0;
    wk->hit_flag = HIT_NONE;
    wk->shl_hit = 0;
    wk->atck_flag = 1;
    wk->unk_14F[0] = 0;
    wk->dir = (s8) wk->opp_dir;
    wk->unk_196[2] = 0;
    wk->no_atemi = 0;
    wk->unk_190[0] = 0;
    wk->no_atk_flag = 0;
    wk->disp_flags = 0;
    wk->alpha = 1.0f;
    pl_atck_sub(wk);
    wk->crouch = 0;
    wk->unk_1F8[0] = 0;
    wk->strength = STR_HEAVY;
    if (wk->is_cpu == 0) {
        if (wk->lever_trg & BTN_PUNCH) {
            pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_DODGE_ATCK_P);
        } else {
            pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_DODGE_ATCK_K);
        }
    } else if (Rnd() & 1) {
        pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_DODGE_ATCK_P);
    } else {
        pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_DODGE_ATCK_K);
    }
    wk->unk_1AA[1] = 0;
    wk->unk_1DA[0] = 0;
    wk->unk_1B9[0x14] = 0;
}

extern void (*pl_jatck_jmp[])();
s32 pl_jatck_set(PLW *arg0) {
    s8 temp_a2;
    u8 *temp_a1;

    temp_a2 = arg0->slot;
    temp_a1 = &pl_action_flag[temp_a2];
    *temp_a1 = 1;
    arg0->routine_0 = 1;
    arg0->routine_1 = PL_R1_FREE;
    arg0->routine_2 = PL_R2_AIR;
    if (arg0->char_id == CHAR_BLA) {
        pl_sd_stop(arg0);
    }
    cancel_time_set(arg0);
    arg0->hit_flag = HIT_NONE;
    arg0->shl_hit = 0;
    arg0->atck_flag = 1;
    arg0->unk_212[1] = 0;
    arg0->unk_196[2] = 0;
    arg0->no_atemi = 0;
    arg0->unk_190[0] = 0;
    arg0->no_atk_flag = 0;
    arg0->disp_flags = 0;
    arg0->alpha = 1.0f;
    pl_atck_sub(arg0);
    arg0->atck_btn = 0;
    return ((s32 (*)(PLW *))pl_jatck_jmp[arg0->char_id])(arg0);
}

void pl_atck_sub(PLW *arg0) {
    s16 temp_a1;
    s16 var_v1;
    s8 temp_v1_2;
    u16 temp_v1;
    u8 temp_a2;

    if (arg0->is_cpu == 0) {
        temp_v1 = arg0->atck_btn;
        if (temp_v1 != 0) {
            var_v1 = (s16)(temp_v1 & BTN_ALL);
            arg0->atck_btn = 0;
        } else {
            var_v1 = (s16)(arg0->lever_trg & BTN_ALL);
        }
        temp_a1 = var_v1;
        if (temp_a1 != 0) {
            if (temp_a1 & 0x40) {
                arg0->strength = STR_HEAVY;
                arg0->is_kick = 1;
            } else {
                if (temp_a1 & 0x400) {
                    arg0->strength = STR_HEAVY;
                    arg0->is_kick = 0;
                } else if (temp_a1 & 0x20) {
                    arg0->strength = STR_MEDIUM;
                    arg0->is_kick = 1;
                } else {
                    if (temp_a1 & 0x200) {
                        arg0->strength = STR_MEDIUM;
                        arg0->is_kick = 0;
                    } else if (temp_a1 & 0x10) {
                        arg0->strength = STR_LIGHT;
                        arg0->is_kick = 1;
                    } else if (temp_a1 & 0x100) {
                        arg0->strength = STR_LIGHT;
                        arg0->is_kick = 0;
                    }
                }
            }
        }
        temp_v1_2 = arg0->groove;
        switch (temp_v1_2) {
        case GROOVE_NONE:
        case GROOVE_S:
        case GROOVE_K:
            break;
        case GROOVE_C:
        case GROOVE_A:
        case GROOVE_P:
        case GROOVE_N:
            temp_a2 = arg0->strength;
            if (temp_a2 != 0) {
                switch (temp_a2) {
                case 1:
                    super_calc(arg0, 1);
                    return;
                case 2:
                    super_calc(arg0, 1);
                    break;
                }
            }
            break;
        }
    }
}

s32 pl_fdash_ck(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0x549) == 0) {
        if (M2C_FIELD(arg0, s8 *, 0x1E5) != 0) {
            return M2C_FIELD(arg0, u8 *, 0x1AC);
        }
    }
    return 0;
}


#include "common.h"
#include "plw.h"
void pl_ism_set(PLW *wk);
void pl_gc_roll_set(PLW *wk);
void pl_fdash_set(PLW *wk) {
    if (wk->unk_1E4[1] == GROOVE_RUN) {
        wk->routine_0 = 1;
        wk->routine_1 = PL_R1_FREE;
        wk->routine_2 = PL_R2_RUN;
        wk->step = 0;
    } else {
        wk->routine_0 = 1;
        wk->routine_1 = PL_R1_FREE;
        wk->routine_2 = PL_R2_DASH;
        wk->step = 0;
    }
    wk->crouch = 0;
    wk->unk_022 = 1;
    pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_FDASH);
    pl_com_clr((PLW *)wk->unk_258);
    ef_smoke_dash_set(wk, (u8) wk->dir);
}

s32 pl_bdash_ck(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0x549) == 0) {
        if (M2C_FIELD(arg0, s8 *, 0x1E5) != 0) {
            return M2C_FIELD(arg0, u8 *, 0x1AD);
        }
    }
    return 0U;
}

void pl_bdash_set(PLW *wk) {
    wk->routine_0 = 1;
    wk->routine_1 = PL_R1_FREE;
    wk->routine_2 = PL_R2_DASH;
    wk->step = 0;
    wk->crouch = 0;
    ef_smoke_dash_set(wk, (wk->dir ^ 1) & 0xFF);
    wk->unk_022 = -1;
    pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_BDASH);
    pl_com_clr((PLW *)&wk->unk_258[8]);
}

s32 pl_escape_ck(PLW *arg0) {
    if (arg0->unk_1E4[4] != 0) {
        if ((arg0->is_cpu == 0) && (arg0->air_flag == AIR_GROUND)) {
            return cmd_LL_check();
        }
    }
    return 0;
}

s32 pl_escape_set(PLW *arg0) {
    if ((u8)arg0->reversal_timer != 0) {
        arg0->unk_1A3[2] = 1;
        arg0->reversal_timer = 0;
    }
    arg0->unk_190[0] = 0;
    arg0->invuln_timer = 0;
    arg0->invuln_flag = 0;
    arg0->unk_14F[0] = 0;
    arg0->crouch = 0;
    if (arg0->unk_1E4[4] == GROOVE_ROLL) {
        arg0->routine_0 = 1;
        arg0->routine_1 = PL_R1_FREE;
        arg0->routine_2 = PL_R2_ESCAPE;
        arg0->step = 0;
        arg0->crouch = 0;
        arg0->unk_19B[1] = 1;
        arg0->unk_1B9[0x14] = 0;
        arg0->unk_1AA[1] = 3;
        arg0->unk_1DA[0] = 3;
        arg0->unk_14F[0] = 0x1B;
        arg0->unk_022 = 1;
        pl_escape_vc(arg0);
        pl_char_set(arg0, ANIM_KIND_SYS, SYS_ANIM_ESCAPE);
        return ef_zanzo_set((s32) arg0, 2);
    }
    arg0->routine_0 = 1;
    arg0->routine_1 = PL_R1_FREE;
    arg0->routine_2 = PL_R2_DODGE;
    arg0->step = 0;
    arg0->crouch = 0;
    arg0->unk_19B[1] = 1;
    arg0->unk_1B9[0x14] = 0;
    arg0->unk_1AA[1] = 0;
    arg0->unk_1DA[0] = 0;
    arg0->timer = 3;
    arg0->unk_022 = 1;
    pl_sake_vc(arg0);
    pl_char_set(arg0, ANIM_KIND_SYS, SYS_ANIM_DODGE);
    return ef_zanzo_set((s32) arg0, 7);
}

static s32 down_esc_ck(arg0)
PLW *arg0;
{
    s8 temp_v1;
    s32 result;

    if ((arg0->unk_1E4[2] == 1) && (arg0->vital >= 0) && (arg0->pos_y < (arg0->ground_y + 0x10)) && (arg0->dizzy_flag == 0) && (arg0->unk_212[1] == 0)) {
        { struct LocalSys { s8 all[0x202]; } *sys = (void *)Sys; s8 idx = arg0->slot; temp_v1 = sys->all[idx + 0x182]; }
        switch (temp_v1) {
        case 0:
            if (arg0->is_cpu == 0) {
                return cmd_PP_check(arg0);
            }
            if ((arg0->timer == 1) && ((u32) (Rnd() & 0x3F) < (u8) arg0->em_level) && !(Rnd() & 1)) {
                return 1;
            }
            goto block_19;
        case 3:
        case 4:
            result = 0; goto done;
        case 1:
            return 1;
        case 2:
            result = (Rnd() & 1) != 0; goto done;
        case 5:
            if (arg0->unk_1E4[3] == 0) {
                return 1;
            }
            result = (Rnd() & 1) != 0;
            goto done;
        default:
            break;
        }
    }
block_19:
    return 0;
done:
    return result;
}

static void down_esc_set();
static void down_esc_set(PLW *wk) {
    wk->routine_0 = 1;
    wk->routine_1 = PL_R1_FREE;
    wk->routine_2 = PL_R2_DOWN_ESC;
    wk->step = 0;
    pl_to_clr(wk);
    wk->elem_kind = ELEM_NONE;
    wk->combo_cnt = 0;
    wk->hitstop = 0;
    wk->hitstop2 = 0;
    wk->hb_skip = 0;
    wk->invuln_flag = 1;
    wk->unk_18F = 0;
    wk->unk_190[2] = 0;
    wk->dizzy_flag = 0;
    wk->poison_flag = 0;
    wk->unk_17C[5] = 1;
    pl_dm_stop(wk);
    auto_grd_time_set(wk);
}

s32 sp_gauge_up_ck(PLW *arg0) {
    if (arg0->is_cpu == 0) {
        if (arg0->groove == GROOVE_S) {
            if ((cmd_HH_check() == 1) && (arg0->air_flag == AIR_GROUND) && (arg0->max_timer == 0)) {
                return 1;
            }
        }
    }
    return 0;
}

M2C_UNK ef_tame_set(s32);
extern u8 sp_gauge_tbl[];
extern u8 sp_gauge_tbl2[];
void sp_gauge_up_set(s32 arg0) {
    struct { s8 p[0x1a5]; s8 v; } *fa_arg0_1A5;
    struct { s8 p[0x1a6]; u8 v; } *fa_arg0_1A6;
    struct { s8 p[0x1b7]; s8 v; } *fa_arg0_1B7;
    struct { s8 p[0x1e4]; s8 v; } *fa_arg0_1E4;
    struct { s8 p[0x248]; u8 v; } *fa_arg0_248;
    struct { s8 p[0xa4]; u8 v; } *fa_arg0_A4;
    struct { s8 p[0x4]; s8 v; } *fa_arg0_4;
    struct { s8 p[0x5]; s8 v; } *fa_arg0_5;
    struct { s8 p[0x6]; s8 v; } *fa_arg0_6;
    struct { s8 p[0x7]; s8 v; } *fa_arg0_7;

    fa_arg0_7 = (void *)arg0;
    fa_arg0_6 = (void *)arg0;
    fa_arg0_5 = (void *)arg0;
    fa_arg0_4 = (void *)arg0;
    fa_arg0_A4 = (void *)arg0;
    fa_arg0_248 = (void *)arg0;
    fa_arg0_1E4 = (void *)arg0;
    fa_arg0_1B7 = (void *)arg0;
    fa_arg0_1A6 = (void *)arg0;
    fa_arg0_1A5 = (void *)arg0;
    if (fa_arg0_1A6->v != 0) {
        fa_arg0_1A5->v = 1;
        fa_arg0_1A6->v = 0U;
    }
    fa_arg0_4->v = 1;
    fa_arg0_5->v = 0;
    fa_arg0_6->v = 0xB;
    fa_arg0_7->v = 0;
    fa_arg0_A4->v = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
    fa_arg0_1B7->v = 0;
    fa_arg0_1E4->v = 0;
    if (M2C_FIELD(arg0, s16 *, 0x144) <= M2C_FIELD(arg0, s16 *, 0x246)) {
        fa_arg0_248->v = *((u8 *)sp_gauge_tbl2 + fa_arg0_1E4->v);
    } else {
        fa_arg0_248->v = *((u8 *)sp_gauge_tbl + fa_arg0_1E4->v);
    }
    pl_kiai_sd(arg0);
    pl_kiai_vc(arg0);
    pl_char_set((PLW *) arg0, ANIM_KIND_SYS, SYS_ANIM_CHARGE);
    ef_tame_set(arg0);
}

void sp_gauge_up_sub(PLW *arg0);
s32 sp_gauge_up(PLW *arg0) {
    s8 temp_v0;

    if (arg0->groove == GROOVE_S) {
        sp_gauge_up_sub(arg0);
        if (arg0->max_timer == 0) {
            temp_v0 = arg0->unk_240[8] - 1;
            arg0->unk_240[8] = temp_v0;
            if ((s8) temp_v0 == 0) {
                super_calc(arg0, 1);
                arg0->unk_1E4[0] += 1;
                if (arg0->unk_1E4[0] == 0x10) {
                    arg0->unk_1E4[0] = 0xF;
                }
                if (!(arg0->vital > M2C_FIELD(arg0, s16 *, 0x246))) {
                    arg0->unk_240[8] = sp_gauge_tbl2[arg0->unk_1E4[0]];
                } else {
                    arg0->unk_240[8] = sp_gauge_tbl[arg0->unk_1E4[0]];
                }
            }
            sp_gauge_up_sub(arg0);
            if (arg0->max_timer != 0) {
                return 1;
            }
        } else {
            return 1;
        }
    } else if (arg0->groove == GROOVE_K) {
        sp_gauge_up_sub(arg0);
    }
    return 0;
}

void ef_ikari_set(s32, s32, s32);
void pl_gauge_max_sd(s32);
void sp_gauge_up_sub(PLW *arg0) {
    s8 temp_a1;
    s8 temp_a1_2;

    temp_a1 = arg0->groove;
    if (temp_a1 == 3) {
        if ((arg0->max_timer == 0) && (arg0->sp_gauge >= GROOVE_S_MAX)) {
            arg0->sp_gauge = GROOVE_S_MAX;
            arg0->unk_240[8] = GROOVE_S_MAX_DRAIN_INT;
            arg0->max_timer = 1;
            temp_a1_2 = Sys->unk_030;
            if (temp_a1_2 != 0x40) {
                pl_gauge_max_sd((s32) arg0);
                return;
            }
        }
    } else if (temp_a1 == 5) {
        if ((arg0->max_timer == 0) && (arg0->sp_gauge >= GROOVE_K_MAX)) {
            arg0->sp_gauge = 0;
            if (arg0->vital >= 0) {
                ef_ikari_set((s32) arg0, 0, 0x40);
                pl_dm_stop(arg0);
                if (Sys->unk_030 != 0x40) {
                    pl_gauge_max_sd((s32) arg0);
                }
                arg0->max_timer = GROOVE_K_RAGE_FRAMES;
            }
        }
    }
}


void sp_gauge_sub(PLW *wk) {
    s32 temp_a1;
    s8 temp_v1;
    s8 temp_v1_2;
    PLW *hp_opp = wk->opp;

    if (Sys->unk_03B[0xCC] != 0 || (temp_a1 = wk->max_timer) == 0 || (u8)wk->super_freeze != 0 || (u8)hp_opp->super_freeze != 0) {
        return;
    }
    temp_v1 = wk->groove;
    if (temp_v1 == 3) {
        temp_v1_2 = wk->unk_240[8] - 1;
        wk->unk_240[8] = temp_v1_2;
        if ((s8) temp_v1_2 == 0) {
            wk->unk_240[8] = GROOVE_S_MAX_DRAIN_INT;
            if (Sys->unk_130[wk->slot] != 3) {
                super_calc(wk, -1);
            }
            if (wk->sp_gauge == 0) {
                wk->max_timer = 0;
                wk->gauge_delay = 0;
            }
        }
    } else if (((u32) (temp_v1 - 4) < 2U) && (temp_a1 != 0)) {
        if (Sys->unk_130[wk->slot] != 3) {
            wk->max_timer = temp_a1 - 1;
        }
        if ((wk->max_timer == 0) && (wk->groove == GROOVE_K)) {
            wk->sp_gauge = 0;
        }
    }
}

extern u8 pl_delta_tbl[];
s32 pl_delta_ck(void *arg0) {
    s32 temp_v1;
    u8 temp_a1;

    if ((*((u8 *)pl_delta_tbl + M2C_FIELD(arg0, s8 *, 1)) == 1) && (M2C_FIELD(arg0, s16 *, 0x42) > (M2C_FIELD(arg0, s16 *, 0x20E) + 0x20)) && (M2C_FIELD(arg0, s8 *, 0x22) != 0) && (M2C_FIELD(arg0, u16 *, 0x4F4) & LEVER_UP)) {
        temp_a1 = M2C_FIELD(arg0, u8 *, 0x1E0);
        if (temp_a1 != 0) {
            temp_v1 = M2C_FIELD(arg0, s32 *, 0x90);
            if (temp_v1 > 0) {
                if ((temp_a1 == 2) && (M2C_FIELD(arg0, u16 *, 0x50C) & LEVER_FWD)) {
                    return 1;
                }
                goto block_13;
            }
            if ((temp_v1 < 0) && (temp_a1 == 1) && (M2C_FIELD(arg0, u16 *, 0x50C) & LEVER_BACK)) {
                return 1;
            }
            goto block_13;
        }
    }
block_13:
    return 0;
}

void pl_delta_set(PLW *wk) {
    wk->routine_0 = 1;
    wk->routine_1 = PL_R1_FREE;
    wk->routine_2 = PL_R2_AIR;
    wk->step = 5;
    wk->unk_022 = 1;
    if ((u8) wk->wall_edge == WALL_LEFT) {
        wk->dir = 0;
    } else {
        wk->dir = 1;
    }
    pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_DELTA_JUMP);
}

extern void *Hitck_chain_top;
extern s8 gp_guard_timer[2];
s32 pl_guard_ck(PLW *wk) {
    s8 temp_a2;
    PLW *temp_v1;
    void *var_a3;

    temp_v1 = wk->opp;
    if (wk->gcrush_timer != 0) {
        return 0;
    }
    if (wk->oricom_timer != 0) {
        return 0;
    }
    temp_a2 = wk->slot;
    if (Sys->unk_12E[temp_a2] == 0xD) {
        return 0;
    }
    if (wk->is_cpu == 0) {
        if (wk->lever2 & LEVER_BACK) {
            if (gp_guard_timer[temp_a2] < 0x28) {
                gp_guard_timer[temp_a2]++;
            }
            if (wk->air_flag != AIR_GROUND) {
                return 0;
            }
            for (var_a3 = Hitck_chain_top; var_a3 != 0; var_a3 = M2C_FIELD(var_a3, void **, 0xC)) {
                if ((M2C_FIELD(var_a3, s8 *, 2) != 0) && (M2C_FIELD(var_a3, s8 *, 0) == 1) && (M2C_FIELD(var_a3, u8 *, 0x14C) == 0) && (M2C_FIELD(var_a3, s8 *, 0xAF) != wk->side) && (M2C_FIELD(M2C_FIELD(var_a3, void **, 0xB8), u8 *, 9) != 0)) {
                    return 1;
                }
            }
            if ((temp_v1->atck_flag != 0) && (M2C_FIELD(M2C_FIELD(temp_v1, void **, 0x3A4), s8 *, 3) >= 0)) {
                return 1;
            }
        } else {
            gp_guard_timer[temp_a2] = 0;
        }
    }
    return 0;
}

s32 pl_guard_ck2(PLW *wk) {
    s8 temp_a2;
    PLW *temp_v1;
    void *var_a3;

    temp_v1 = wk->opp;
    if (wk->gcrush_timer != 0) {
        return 0;
    }
    if (wk->oricom_timer != 0) {
        return 0;
    }
    temp_a2 = wk->slot;
    if (Sys->unk_12E[temp_a2] == 0xD) {
        return 0;
    }
    if (wk->is_cpu == 0) {
        if (wk->lever2 & LEVER_BACK) {
            if (gp_guard_timer[temp_a2] < 0x28) {
                gp_guard_timer[temp_a2]++;
            }
            if (wk->air_flag != AIR_GROUND) {
                return 0;
            }
            for (var_a3 = Hitck_chain_top; var_a3 != 0; var_a3 = M2C_FIELD(var_a3, void **, 0xC)) {
                if ((M2C_FIELD(var_a3, s8 *, 2) != 0) && (M2C_FIELD(var_a3, s8 *, 0) == 1) && (M2C_FIELD(var_a3, u8 *, 0x14C) == 0) && (M2C_FIELD(var_a3, s8 *, 0xAF) != wk->side) && (M2C_FIELD(M2C_FIELD(var_a3, void **, 0xB8), u8 *, 9) != 0)) {
                    return 1;
                }
            }
            if ((temp_v1->atck_flag != 0) && (M2C_FIELD(M2C_FIELD(temp_v1, void **, 0x3A4), s8 *, 3) >= 0)) {
                return 1;
            }
        } else {
            gp_guard_timer[temp_a2] = 0;
        }
    }
    return 0;
}


extern u8 pl_action_flag[2];

void pl_guard_set(PLW *wk) {
    pl_action_flag[wk->slot] = 1;
    if (wk->air_flag == AIR_GROUND) {
        wk->dir = (s8) wk->opp_dir;
        wk->routine_0 = 1;
        wk->routine_1 = PL_R1_FREE;
        wk->routine_2 = PL_R2_GUARD;
        if (!(wk->lever & LEVER_DOWN)) {
            wk->crouch = 0;
            wk->step = 0;
            pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_GUARD_STAND);
            return;
        }
        wk->crouch = 1;
        wk->step = 2;
        pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_GUARD_CROUCH);
        return;
    }
    wk->routine_0 = 1;
    wk->routine_1 = PL_R1_FREE;
    wk->routine_2 = PL_R2_AIR;
    wk->step = 4;
    pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_GUARD_AIR);
}

s32 pl_walk_ck(void *arg0) {
    u16 temp_v1;

    if (M2C_FIELD(arg0, s8 *, 0x549) == 0) {
        temp_v1 = M2C_FIELD(arg0, u16 *, 0x4F4);
        if (!(temp_v1 & 3) && (temp_v1 & 0xC)) {
            return 1;
        }
    }
    return 0;
}

void pl_walk_set(PLW *wk) {
    wk->routine_0 = 1;
    wk->routine_1 = PL_R1_FREE;
    wk->routine_2 = PL_R2_WALK;
    wk->step = 1;
    wk->crouch = 0;
    if (wk->lever2 & LEVER_FWD) {
        wk->unk_022 = 0;
        pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_WALK_F);
    } else {
        wk->unk_022 = 1;
        pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_WALK_B);
    }
    pl_walk_rate(wk);
}

void pl_walk_rate(PLW *wk) {

    if (wk->unk_022 == 0) {
        wk->vel_x = M2C_FIELD(wk->walk_rate, s32 *, 0);
    } else {
        wk->vel_x = M2C_FIELD(wk->walk_rate, s32 *, 4);
    }
    if (wk->dir != 0) {
        wk->vel_x = -wk->vel_x;
    }
}

s32 pl_swalk_ck(void) {
    return 0;
}

void pl_swalk_set(PLW *wk) {
    wk->routine_0 = 1;
    wk->routine_1 = PL_R1_FREE;
    wk->routine_2 = PL_R2_WALK;
    wk->step = 3;
    wk->crouch = 1;
    wk->unk_022 = 0;
    pl_walk_rate(wk);
    wk->vel_x = wk->vel_x / 3;
    pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_CROUCH_WALK);
}

s32 pl_win_ck(wk)
PLW *wk;
{
    PLW *opp;

    opp = wk->opp;
    if (((opp->routine_0 == 1) && (opp->routine_1 == PL_R1_KO) && (opp->routine_2 == PL_R2_CROUCH)) || (Sys->unk_13B != 0)) {
        return 1;
    }
    return 0;
}

void pl_win_set(PLW *wk) {
    if (wk->oricom_timer != 0) {
        wk->oricom_timer = 0;
        wk->sp_gauge = 0;
    }
    if ((wk->routine_0 != 1) || (wk->routine_1 != PL_R1_FREE) || (wk->routine_2 != PL_R2_STAND) || (wk->step != 1)) {
        pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_STAND);
    }
    if (wk->unk_17C[4] == 1) {
        wk->routine_0 = 1;
        wk->routine_1 = PL_R1_WIN;
        wk->routine_2 = PL_R2_STAND;
        wk->step = 0;
        wk->invuln_flag = 1;
        wk->dir = (s8) wk->opp_dir;
        wk->win_pose = (u8) (Rnd() % 6U);
        return;
    }
    wk->routine_0 = 1;
    wk->routine_1 = PL_R1_LOSE;
    wk->routine_2 = PL_R2_STAND;
    wk->step = 0;
    wk->invuln_flag = 1;
    wk->dir = (s8) wk->opp_dir;
}

s32 pl_here_ck(PLW *arg0) {
    if (Sys->unk_032 != 0) {
        arg0->routine_0 = 1;
        arg0->routine_1 = PL_R1_FREE;
        arg0->routine_2 = PL_R2_STAND;
        arg0->step = 3;
        arg0->invuln_flag = 1;
        pl_char_set(arg0, ANIM_KIND_SYS, SYS_ANIM_TIME_LOSE);
        return 1;
    }
    return 0;
}

void pl_time_over(PLW *wk) {
    if (Sys->unk_03B[0xD6] == wk->slot) {
        wk->routine_0 = 1;
        wk->routine_1 = PL_R1_WIN;
        wk->routine_2 = PL_R2_STAND;
        wk->step = 0;
    } else {
        wk->routine_0 = 1;
        wk->routine_1 = PL_R1_LOSE;
        wk->routine_2 = PL_R2_STAND;
        wk->step = 0;
    }
    if (wk->is_cpu == 0) {
        wk->unk_518[0x2D] |= 1;
    }
    wk->invuln_flag = 1;
    wk->dir = (s8) wk->opp_dir;
    pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_STAND);
}

void pl_to_normal(PLW *arg0) {
    arg0->routine_0 = 1;
    arg0->routine_1 = PL_R1_FREE;
    arg0->routine_2 = PL_R2_STAND;
    arg0->step = 0;
    land_pos_set(arg0);
    pl_to_clr(arg0);
    arg0->crouch = 0;
    pl_char_set(arg0, ANIM_KIND_SYS, SYS_ANIM_STAND);
}

void pl_to_sit(PLW *arg0) {
    arg0->routine_0 = 1;
    arg0->routine_1 = PL_R1_FREE;
    arg0->routine_2 = PL_R2_STAND;
    arg0->step = 2;
    land_pos_set(arg0);
    pl_to_clr(arg0);
    arg0->crouch = 1;
    pl_char_set(arg0, ANIM_KIND_SYS, SYS_ANIM_CROUCH);
}

void pl_to_ochi(PLW *arg0) {
    PLW *temp_s0;

    temp_s0 = arg0->opp;
    arg0->routine_0 = 1;
    arg0->routine_1 = PL_R1_FREE;
    arg0->routine_2 = PL_R2_AIR;
    arg0->step = 3;
    arg0->hb_skip = 0;
    arg0->unk_1AA[2] = 0;
    arg0->unk_1AA[3] = 0;
    arg0->jump_type = JUMP_NORMAL;
    arg0->down_flag = 0;
    arg0->super_freeze = 0;
    arg0->unk_196[3] = 0;
    arg0->shl_hit = 0;
    arg0->hit_flag = HIT_NONE;
    arg0->hb_active = 0;
    arg0->unk_1AA[1] = 0;
    arg0->unk_1DA[0] = 0;
    arg0->unk_1B9[0x14] = 0;
    arg0->unk_1B4[1] = 0;
    arg0->chain_flag = 0;
    arg0->hb_skip = 0;
    arg0->invuln_flag = 0;
    arg0->invuln_timer = 0;
    arg0->unk_14F[0] = 0;
    arg0->unk_1B1[1] = 0;
    arg0->unk_190[2] = 0;
    arg0->no_atk_flag = 0;
    arg0->unk_190[3] = 0;
    arg0->unk_1B1[0] = 0;
    arg0->unk_18F = 0;
    arg0->shake_x = 0;
    arg0->unk_196[2] = 0;
    arg0->unk_19E[2] = 0;
    arg0->unk_1B4[0] = 0;
    arg0->atck_flag = 0;
    arg0->unk_1DE[1] = 0;
    arg0->atck_btn = 0;
    arg0->juggle_cnt = 0;
    arg0->unk_1DE[0] = 0;
    arg0->unk_212[1] = 0;
    arg0->catch_state = CATCH_NONE;
    arg0->gcrush_timer = 0;
    arg0->guard_crush = 0;
    arg0->poison_flag = 0;
    arg0->reversal_timer = 0;
    arg0->no_atemi = 0;
    arg0->unk_240[4] = 0;
    arg0->unk_240[5] = 0;
    arg0->unk_17C[1] = 0;
    if (temp_s0->catch_state != CATCH_NONE) {
        temp_s0->catch_state = CATCH_NONE;
        pl_to_ochi(temp_s0);
        temp_s0->unk_022 = 0;
        temp_s0->vel_x = 0;
        temp_s0->acc_x = 0;
        temp_s0->vel_y = 0;
        temp_s0->acc_y = -0x5000;
    }
    arg0->crouch = 0;
    pl_char_set(arg0, ANIM_KIND_SYS, SYS_ANIM_FALL);
}

void pl_to_clr(PLW *arg0) {
    PLW *temp_s0;

    temp_s0 = arg0->opp;
    arg0->unk_1AA[2] = 0;
    arg0->unk_1AA[3] = 0;
    arg0->jump_type = JUMP_NORMAL;
    arg0->air_flag = AIR_GROUND;
    arg0->down_flag = 0;
    arg0->super_freeze = 0;
    arg0->unk_196[3] = 0;
    arg0->hit_flag = HIT_NONE;
    arg0->shl_hit = 0;
    arg0->hb_active = 0;
    arg0->hb_skip = 0;
    arg0->unk_1AA[1] = 0;
    arg0->unk_1DA[0] = 0;
    arg0->unk_1B9[0x14] = 0;
    arg0->unk_1B4[1] = 0;
    arg0->chain_flag = 0;
    arg0->hb_skip = 0;
    arg0->invuln_flag = 0;
    arg0->invuln_timer = 0;
    arg0->unk_14F[0] = 0;
    arg0->unk_1B1[1] = 0;
    arg0->unk_190[2] = 0;
    arg0->no_atk_flag = 0;
    arg0->unk_190[3] = 0;
    arg0->unk_1B1[0] = 0;
    arg0->unk_18F = 0;
    arg0->shake_x = 0;
    arg0->unk_196[1] = 0;
    arg0->unk_196[2] = 0;
    arg0->unk_19E[2] = 0;
    arg0->unk_1B4[0] = 0;
    arg0->atck_flag = 0;
    arg0->unk_1DE[1] = 0;
    arg0->juggle_cnt = 0;
    arg0->unk_212[1] = 0;
    arg0->unk_1DE[0] = 0;
    arg0->catch_state = CATCH_NONE;
    arg0->gcrush_timer = 0;
    arg0->guard_crush = 0;
    arg0->ignore_def_attr = 0;
    arg0->unk_1B9[0x13] = 0;
    arg0->elem_kind = ELEM_NONE;
    arg0->poison_flag = 0;
    arg0->unk_1F2[4] = 0;
    arg0->reversal_timer = 0;
    arg0->unk_1F2[3] = 0;
    arg0->unk_18C[1] = 0;
    M2C_FIELD(arg0, s16 *, 0x204) = 0;
    arg0->unk_1F2[2] = 0;
    arg0->no_atemi = 0;
    arg0->unk_240[4] = 0;
    arg0->unk_240[5] = 0;
    arg0->unk_17C[1] = 0;
    if (temp_s0->catch_state != CATCH_NONE) {
        temp_s0->catch_state = CATCH_NONE;
        pl_to_normal(temp_s0);
        land_pos_set(temp_s0);
    }
    if (arg0->char_id == CHAR_BAL) {
        arg0->unk_3C2[0] = 0;
        arg0->unk_3C2[1] = 0;
    }
    if (arg0->char_id == CHAR_DHA) {
        arg0->unk_3C2[1] = 0;
    }
}

extern void (*pl_sp_ck_jmp[])();
extern s8 keep_p1[6];
extern s8 keep_p2[6];
extern s32 dash_rate_tbl[];
extern s32 escape_rate_tbl[];
extern s32 jump_rate_tbl[];
extern u8 nage_no_tbl[];
extern void (*pl_init_jmp[])();
extern u8 pl_piyo_tbl[];
extern u8 pl_sex_tbl[];
extern u8 pl_square_tbl[];
extern s16 pl_vital_tbl[];
extern s32 run_rate_tbl[];
extern s32 walk_rate_tbl[];
void pl_type_set(PLW *wk) {
    s16 temp_a0;
    s16 temp_a0_2;
    s16 temp_a0_3;
    s16 temp_a0_5;
    s16 temp_a0_6;
    s16 temp_a0_7;
    s16 temp_a0_8;
    s16 temp_a1;
    s16 var_v0;
    s32 temp_a1_2;
    s32 temp_a2;
    s32 temp_a3;
    s8 temp_v0_2;
    s8 temp_v0_3;
    s8 temp_v0_4;
    s8 temp_v1_2;
    u8 *temp_t5;
    u8 *temp_v0;
    u8 *temp_v1;
    u8 temp_a0_4;

    wk->unk_1D7[0] = wk->unk_518[0x14];
    wk->ratio = (u8) wk->unk_558[0xD];
    temp_v1 = wk->cd->hit;
    temp_v0 = &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)];
    wk->hurt_tbl[0] = (HITBOX *) &temp_v1[M2C_FIELD(temp_v0, s32 *, 0)];
    wk->hurt_tbl[1] = (HITBOX *) &wk->cd->hit[M2C_FIELD(temp_v0, s32 *, 4)];
    wk->hurt_tbl[2] = (HITBOX *) &wk->cd->hit[M2C_FIELD(temp_v0, s32 *, 8)];
    wk->box_tbl3 = (HITBOX *) &wk->cd->hit[M2C_FIELD(temp_v0, s32 *, 0xC)];
    wk->atk_tbl = (ATKBOX *) &wk->cd->hit[M2C_FIELD(temp_v0, s32 *, 0x10)];
    wk->hurt_sets = &wk->cd->hit[M2C_FIELD(temp_v1, s32 *, 4)];
    wk->hurt_idx = &wk->cd->hit[M2C_FIELD(temp_v1, s32 *, 4)];
    temp_t5 = wk->cd->anim;
    wk->anim_kinds = (u32 *) &temp_t5[*(s32 *)temp_t5];
    wk->is_square = (s8) *((u8 *)pl_square_tbl + wk->char_id);
    wk->scale_z = 1.0f;
    wk->scale_y = 1.0f;
    wk->scale_x = 1.0f;
    wk->rate_tbl = (void *) jump_rate_tbl[wk->char_id];
    M2C_FIELD(wk, s32 *, 0x388) = (s32) walk_rate_tbl[wk->char_id];
    M2C_FIELD(wk, s32 *, 0x38C) = (s32) dash_rate_tbl[wk->char_id];
    M2C_FIELD(wk, s32 *, 0x390) = (s32) escape_rate_tbl[wk->char_id];
    M2C_FIELD(wk, s32 *, 0x394) = (s32) run_rate_tbl[wk->char_id];
    wk->frame_attr_tbl = &wk->cd->hit[M2C_FIELD(temp_v1, s32 *, 0)];
    wk->frame_attr = &wk->cd->hit[M2C_FIELD(temp_v1, s32 *, 0)];
    wk->hit_atk = 0;
    hit_keeper[wk->slot] = wk->atk_tbl;
    wk->em_mode = 0;
    wk->em_mode_step = 0;
    wk->em_read_step = 0;
    wk->em_act_group = 0;
    wk->em_act_sub = 0;
    if (wk->slot == 0) {
        keep_p1[0] = 0;
        keep_p1[1] = 0;
        keep_p1[2] = 0;
        keep_p1[3] = 0;
        keep_p1[4] = 0;
        keep_p1[5] = 0;
    } else {
        keep_p2[0] = 0;
        keep_p2[1] = 0;
        keep_p2[2] = 0;
        keep_p2[3] = 0;
        keep_p2[4] = 0;
        keep_p2[5] = 0;
    }
    wk->em_taiki_ptr = (s32) wk->cd->unk_20[0];
    wk->em_atack_ptr = (s32) wk->cd->unk_20[1];
    wk->em_yoke_ptr = (s32) wk->cd->unk_20[2];
    wk->em_eye_ptr = (s32) wk->cd->unk_20[3];
    land_pos_set(wk);
    pl_to_clr(wk);
    wk->unk_196[0] = 0;
    wk->ko_state = KO_ALIVE;
    wk->unk_212[0] = 0;
    wk->crouch = 0;
    M2C_FIELD(wk, s16 *, 0x380) = 0;
    wk->pl_slot = wk->slot;
    wk->side = wk->slot;
    wk->opp_dir = wk->slot ^ 1;
    wk->dir = (s8) wk->opp_dir;
    wk->unk_0A5[0] = 1;
    wk->unk_1F8[0] = 0;
    wk->strength = STR_LIGHT;
    wk->is_kick = 0;
    wk->lever_act = 0;
    wk->anim_no = 0;
    wk->anim_kind = 0;
    wk->unk_252[4] = 0;
    wk->ang_z = 0;
    wk->disp_flags = 9;
    wk->color_b = 1.0f;
    wk->color_g = 1.0f;
    wk->color_r = 1.0f;
    wk->alpha = 1.0f;
    pl_com_all_clr((void *)((s32) wk));
    wk->unk_1AA[2] = 0;
    wk->unk_1AA[3] = 0;
    wk->jump_type = JUMP_NORMAL;
    pl_ism_set(wk);
    switch (wk->groove) {
    case GROOVE_C:
    case GROOVE_A:
    case GROOVE_P:
    case GROOVE_N:
        wk->sp_gauge = M2C_FIELD(wk, s16 *, 0x534);
        break;
    case GROOVE_S:
        if (Sys->unk_03B[0xD6] != wk->slot) {
            wk->sp_gauge = 0;
        } else {
            wk->sp_gauge = M2C_FIELD(wk, s16 *, 0x534);
        }
        break;
    case GROOVE_K:
        if (Sys->unk_03B[0xD6] != wk->slot) {
            if (Sys->unk_03B[0x13] & 1) {
                wk->sp_gauge = M2C_FIELD(wk, s16 *, 0x534);
            } else if (Sys->unk_03B[0xB] == 1) {
                wk->sp_gauge = M2C_FIELD(wk, s16 *, 0x534);
            } else {
                wk->sp_gauge = 0;
            }
        } else {
            wk->sp_gauge = M2C_FIELD(wk, s16 *, 0x534);
        }
        break;
    case GROOVE_NONE:
        wk->sp_gauge = 0;
        break;
    }
    wk->max_timer = 0;
    if (Sys->unk_130[wk->slot] == 1) {
        temp_v0_3 = wk->groove;
        switch (temp_v0_3) {
        case GROOVE_NONE:
            break;
        case GROOVE_C:                                     /* switch 2 */
            super_calc(wk, GROOVE_C_MAX);
            break;
        case GROOVE_A:                                     /* switch 2 */
            super_calc(wk, GROOVE_A_MAX);
            break;
        case GROOVE_P:                                     /* switch 2 */
            super_calc(wk, GROOVE_P_MAX);
            break;
        case GROOVE_S:                                     /* switch 2 */
            if (wk->sp_gauge != GROOVE_S_MAX) {
                super_calc(wk, GROOVE_S_MAX);
                sp_gauge_up_sub(wk);
            }
            break;
        case GROOVE_N:                                     /* switch 2 */
            if (wk->max_timer != 0) {
                if (wk->sp_gauge < GROOVE_N_MAX) {
                    wk->sp_gauge = GROOVE_N_MAX;
                    pl_gauge_max_sd((s32) wk);
                    pl_n_stock_sd(wk);
                }
            } else {
                super_calc(wk, GROOVE_N_MAX);
            }
            break;
        case GROOVE_K:                                     /* switch 2 */
            if (wk->sp_gauge != GROOVE_K_MAX) {
                super_calc(wk, GROOVE_K_MAX);
                sp_gauge_up_sub(wk);
            }
            break;
        }
    }
    wk->elem_kind = ELEM_NONE;
    wk->unk_189[1] = 0;
    wk->reversal_timer = 0;
    wk->reversal_flag = 0;
    if (Sys->unk_030 == 0x40) {
        temp_v0_4 = wk->groove;
        switch (temp_v0_4) {
        case GROOVE_NONE:
            break;
        case GROOVE_C:                                     /* switch 3 */
            super_calc(wk, GROOVE_C_MAX);
            break;
        case GROOVE_A:                                     /* switch 3 */
            super_calc(wk, GROOVE_A_MAX);
            break;
        case GROOVE_P:                                     /* switch 3 */
            super_calc(wk, GROOVE_P_MAX);
            break;
        case GROOVE_S:                                     /* switch 3 */
            if (wk->sp_gauge != GROOVE_S_MAX) {
                super_calc(wk, GROOVE_S_MAX);
                sp_gauge_up_sub(wk);
            }
            break;
        case GROOVE_N:                                     /* switch 3 */
            if (wk->max_timer != 0) {
                if (wk->sp_gauge < GROOVE_N_MAX) {
                    wk->sp_gauge = GROOVE_N_MAX;
                    pl_gauge_max_sd((s32) wk);
                    pl_n_stock_sd(wk);
                }
            } else {
                super_calc(wk, GROOVE_N_MAX);
            }
            break;
        case GROOVE_K:                                     /* switch 3 */
            if (wk->sp_gauge != GROOVE_K_MAX) {
                super_calc(wk, GROOVE_K_MAX);
                sp_gauge_up_sub(wk);
            }
            break;
        }
    }
    gc_init(wk);
    wk->unk_1B4[0] = 1;
    wk->unk_19E[1] = (s8) *((u8 *)pl_piyo_tbl + wk->char_id);
    wk->unk_1E1[0] = (s8) *((u8 *)pl_sex_tbl + wk->char_id);
    wk->vital_max = pl_vital_tbl[wk->char_id];
    if (wk->is_cpu == 0) {
        if (wk->char_id == CHAR_SGK) {
            temp_a0 = wk->vital_max;
            wk->vital_max = ((temp_a0 * 0x32) / 100);
        }
        if (wk->char_id == CHAR_GOD) {
            temp_a0_2 = wk->vital_max;
            wk->vital_max = ((temp_a0_2 * 0x3C) / 100);
        }
        temp_v1_2 = wk->char_id;
        if ((temp_v1_2 == 0xF) || (temp_v1_2 == 0x1F)) {
            temp_a0_3 = wk->vital_max;
            wk->vital_max = ((temp_a0_3 * 0x50) / 100);
        }
    }
    switch (wk->ratio) {
    case 0:
        temp_a0_5 = wk->vital_max;
        wk->vital_max = (temp_a0_5 * 0x50) / 100;
        break;
    case 1:
        if (Sys->unk_03B[0x13] == 2) {
            temp_a0_6 = wk->vital_max;
            wk->vital_max = (temp_a0_6 * 0x50) / 100;
        } else {
            temp_a0_6 = wk->vital_max;
            wk->vital_max = temp_a0_6;
        }
        break;
    case 2:
        temp_a0_7 = wk->vital_max;
        wk->vital_max = (temp_a0_7 * 0x75) / 100;
        break;
    case 3:
        temp_a0_8 = wk->vital_max;
        wk->vital_max = (temp_a0_8 * 0x8C) / 100;
        break;
    }
    temp_a1 = wk->vital_max;
    wk->vital_low = (s16) (((temp_a1 * 0x1E) / 100));
    if (Sys->unk_030 == 0x40) {
        wk->vital = wk->vital_low;
    }
    wk->unk_1DE[1] = 0;
    wk->unk_1B9[0] = (s8) *((u8 *)nage_no_tbl + (wk->char_id * 4));
    wk->unk_1B9[1] = (s8) (&nage_no_tbl[1])[wk->char_id * 4];
    wk->unk_1B9[2] = (s8) (&nage_no_tbl[2])[wk->char_id * 4];
    wk->unk_1B9[3] = (s8) (&nage_no_tbl[3])[wk->char_id * 4];
    wk->unk_1B8 = 0;
    wk->shell_cnt = 0;
    pl_init_jmp[wk->char_id](wk);
}

void pl_ism_set(PLW *wk) {
    s32 m;
    u8 n;
    s8 c;
    s16 t;

    m = (u8)wk->unk_1D7[0];
    switch (m) {
    case GROOVE_C:
        wk->groove = GROOVE_C;
        break;
    case GROOVE_A:
        wk->groove = GROOVE_A;
        break;
    case GROOVE_P:
        wk->groove = GROOVE_P;
        break;
    case GROOVE_S:
        wk->groove = GROOVE_S;
        break;
    case GROOVE_N:
        wk->groove = GROOVE_N;
        break;
    case GROOVE_K:
        wk->groove = GROOVE_K;
        break;
    case GROOVE_CUSTOM_1:
    case GROOVE_CUSTOM_2:
        c = *(s8 *)(m + ((wk->slot << 1) + (s32)Sys) + 0x1D6);
        if (c == 6) {
            wk->groove = GROOVE_NONE;
        } else {
            wk->groove = c;
        }
        break;
    }
    n = wk->unk_1D7[0];
    switch (n) {
    case GROOVE_C:
        wk->unk_1E4[1] = GROOVE_DASH;
        break;
    case GROOVE_A:
        wk->unk_1E4[1] = GROOVE_DASH;
        break;
    case GROOVE_P:
        wk->unk_1E4[1] = GROOVE_DASH;
        break;
    case GROOVE_S:
        wk->unk_1E4[1] = GROOVE_RUN;
        break;
    case GROOVE_N:
        wk->unk_1E4[1] = GROOVE_RUN;
        break;
    case GROOVE_K:
        wk->unk_1E4[1] = GROOVE_RUN;
        break;
    case GROOVE_CUSTOM_1:
    case GROOVE_CUSTOM_2:
        t = *(s16 *)(n * 2 + ((wk->slot << 2) + (s32)Sys) + 0x1C8);
        if (t & GROOVE_BIT_DASH) {
            wk->unk_1E4[1] = GROOVE_DASH;
        } else if (t & GROOVE_BIT_RUN) {
            wk->unk_1E4[1] = GROOVE_RUN;
        } else {
            wk->unk_1E4[1] = 0;
        }
        break;
    }
    n = wk->unk_1D7[0];
    switch (n) {
    case GROOVE_C:
        wk->unk_1EE[0] = 0;
        break;
    case GROOVE_A:
        wk->unk_1EE[0] = 0;
        break;
    case GROOVE_P:
        wk->unk_1EE[0] = 1;
        break;
    case GROOVE_S:
        wk->unk_1EE[0] = 1;
        break;
    case GROOVE_N:
        wk->unk_1EE[0] = 1;
        break;
    case GROOVE_K:
        wk->unk_1EE[0] = 1;
        break;
    case GROOVE_CUSTOM_1:
    case GROOVE_CUSTOM_2:
        if (*(s16 *)(n * 2 + ((wk->slot << 2) + (s32)Sys) + 0x1C8) & GROOVE_BIT_SMALL_JUMP) {
            wk->unk_1EE[0] = 1;
        } else {
            wk->unk_1EE[0] = 0;
        }
        break;
    }
    n = wk->unk_1D7[0];
    switch (n) {
    case GROOVE_C:
        wk->can_air_guard = 1;
        break;
    case GROOVE_A:
        wk->can_air_guard = 0;
        break;
    case GROOVE_P:
        wk->can_air_guard = 0;
        break;
    case GROOVE_S:
        wk->can_air_guard = 0;
        break;
    case GROOVE_N:
        wk->can_air_guard = 0;
        break;
    case GROOVE_K:
        wk->can_air_guard = 0;
        break;
    case GROOVE_CUSTOM_1:
    case GROOVE_CUSTOM_2:
        if (*(s16 *)(n * 2 + ((wk->slot << 2) + (s32)Sys) + 0x1C8) & GROOVE_BIT_AIR_GUARD) {
            wk->can_air_guard = 1;
        } else {
            wk->can_air_guard = 0;
        }
        break;
    }
    n = wk->unk_1D7[0];
    switch (n) {
    case GROOVE_C:
        wk->unk_1E4[2] = 0;
        break;
    case GROOVE_A:
        wk->unk_1E4[2] = 1;
        break;
    case GROOVE_P:
        wk->unk_1E4[2] = 0;
        break;
    case GROOVE_S:
        wk->unk_1E4[2] = 0;
        break;
    case GROOVE_N:
        wk->unk_1E4[2] = 1;
        break;
    case GROOVE_K:
        wk->unk_1E4[2] = 1;
        break;
    case GROOVE_CUSTOM_1:
    case GROOVE_CUSTOM_2:
        if (*(s16 *)(n * 2 + ((wk->slot << 2) + (s32)Sys) + 0x1C8) & GROOVE_BIT_SAFE_FALL) {
            wk->unk_1E4[2] = 1;
        } else {
            wk->unk_1E4[2] = 0;
        }
        break;
    }
    n = wk->unk_1D7[0];
    switch (n) {
    case GROOVE_C:
        wk->unk_1E4[3] = 1;
        break;
    case GROOVE_A:
        wk->unk_1E4[3] = 0;
        break;
    case GROOVE_P:
        wk->unk_1E4[3] = 1;
        break;
    case GROOVE_S:
        wk->unk_1E4[3] = 1;
        break;
    case GROOVE_N:
        wk->unk_1E4[3] = 0;
        break;
    case GROOVE_K:
        wk->unk_1E4[3] = 0;
        break;
    case GROOVE_CUSTOM_1:
    case GROOVE_CUSTOM_2:
        if (*(s16 *)(n * 2 + ((wk->slot << 2) + (s32)Sys) + 0x1C8) & GROOVE_BIT_TACTICAL_REC) {
            wk->unk_1E4[3] = 1;
        } else {
            wk->unk_1E4[3] = 0;
        }
        break;
    }
    n = wk->unk_1D7[0];
    switch (n) {
    case GROOVE_C:
        wk->unk_1E4[4] = GROOVE_ROLL;
        break;
    case GROOVE_A:
        wk->unk_1E4[4] = GROOVE_ROLL;
        break;
    case GROOVE_P:
        wk->unk_1E4[4] = 0;
        break;
    case GROOVE_S:
        wk->unk_1E4[4] = GROOVE_DODGE;
        break;
    case GROOVE_N:
        wk->unk_1E4[4] = GROOVE_ROLL;
        break;
    case GROOVE_K:
        wk->unk_1E4[4] = 0;
        break;
    case GROOVE_CUSTOM_1:
    case GROOVE_CUSTOM_2:
        t = *(s16 *)(n * 2 + ((wk->slot << 2) + (s32)Sys) + 0x1C8);
        if (t & GROOVE_BIT_ROLL) {
            wk->unk_1E4[4] = GROOVE_ROLL;
        } else if (t & GROOVE_BIT_DODGE) {
            wk->unk_1E4[4] = GROOVE_DODGE;
        } else {
            wk->unk_1E4[4] = 0;
        }
        break;
    }
    n = wk->unk_1D7[0];
    switch (n) {
    case GROOVE_C:
        wk->unk_1EA[0] = 0;
        break;
    case GROOVE_A:
        wk->unk_1EA[0] = 0;
        break;
    case GROOVE_P:
        wk->unk_1EA[0] = 0;
        break;
    case GROOVE_S:
        wk->unk_1EA[0] = 0;
        break;
    case GROOVE_N:
        wk->unk_1EA[0] = 0;
        break;
    case GROOVE_K:
        wk->unk_1EA[0] = 0;
        break;
    case GROOVE_CUSTOM_1:
    case GROOVE_CUSTOM_2:
        if (*(s16 *)(n * 2 + ((wk->slot << 2) + (s32)Sys) + 0x1C8) & GROOVE_BIT_CHAIN_GND) {
            wk->unk_1EA[0] = 1;
        } else {
            wk->unk_1EA[0] = 0;
        }
        break;
    }
    if (wk->char_id == CHAR_MOR) {
        switch ((u8)wk->unk_1D7[0]) {
        case GROOVE_C:
        case GROOVE_A:
        case GROOVE_P:
        case GROOVE_S:
        case GROOVE_N:
        case GROOVE_K:
            wk->unk_1EA[0] = 1;
            break;
        case GROOVE_CUSTOM_1:
        case GROOVE_CUSTOM_2:
            break;
        }
    }
    n = wk->unk_1D7[0];
    switch (n) {
    case GROOVE_C:
        wk->unk_1F2[1] = 0;
        break;
    case GROOVE_A:
        wk->unk_1F2[1] = 0;
        break;
    case GROOVE_P:
        wk->unk_1F2[1] = 0;
        break;
    case GROOVE_S:
        wk->unk_1F2[1] = 0;
        break;
    case GROOVE_N:
        wk->unk_1F2[1] = 0;
        break;
    case GROOVE_K:
        wk->unk_1F2[1] = 0;
        break;
    case GROOVE_CUSTOM_1:
    case GROOVE_CUSTOM_2:
        if (*(s16 *)(n * 2 + ((wk->slot << 2) + (s32)Sys) + 0x1C8) & GROOVE_BIT_CHAIN_AIR) {
            wk->unk_1F2[1] = 1;
        } else {
            wk->unk_1F2[1] = 0;
        }
        break;
    }
    n = wk->unk_1D7[0];
    switch (n) {
    case GROOVE_C:
        wk->unk_1EA[1] = 0;
        break;
    case GROOVE_A:
        wk->unk_1EA[1] = 0;
        break;
    case GROOVE_P:
        wk->unk_1EA[1] = 1;
        break;
    case GROOVE_S:
        wk->unk_1EA[1] = 0;
        break;
    case GROOVE_N:
        wk->unk_1EA[1] = 0;
        break;
    case GROOVE_K:
        wk->unk_1EA[1] = 0;
        break;
    case GROOVE_CUSTOM_1:
    case GROOVE_CUSTOM_2:
        if (*(s16 *)(n * 2 + ((wk->slot << 2) + (s32)Sys) + 0x1C8) & GROOVE_BIT_PARRY) {
            wk->unk_1EA[1] = 1;
        } else {
            wk->unk_1EA[1] = 0;
        }
        break;
    }
    n = wk->unk_1D7[0];
    switch (n) {
    case GROOVE_C:
        wk->unk_1EA[2] = 0;
        break;
    case GROOVE_A:
        wk->unk_1EA[2] = 0;
        break;
    case GROOVE_P:
        wk->unk_1EA[2] = 0;
        break;
    case GROOVE_S:
        wk->unk_1EA[2] = 0;
        break;
    case GROOVE_N:
        wk->unk_1EA[2] = 0;
        break;
    case GROOVE_K:
        wk->unk_1EA[2] = 1;
        break;
    case GROOVE_CUSTOM_1:
    case GROOVE_CUSTOM_2:
        if (*(s16 *)(n * 2 + ((wk->slot << 2) + (s32)Sys) + 0x1C8) & GROOVE_BIT_JUST_DEF) {
            wk->unk_1EA[2] = 1;
        } else {
            wk->unk_1EA[2] = 0;
        }
        break;
    }
    n = wk->unk_1D7[0];
    switch (n) {
    case GROOVE_C:
        wk->unk_1EE[1] = 0;
        break;
    case GROOVE_A:
        wk->unk_1EE[1] = 0;
        break;
    case GROOVE_P:
        wk->unk_1EE[1] = 0;
        break;
    case GROOVE_S:
        wk->unk_1EE[1] = 0;
        break;
    case GROOVE_N:
        wk->unk_1EE[1] = 0;
        break;
    case GROOVE_K:
        wk->unk_1EE[1] = 0;
        break;
    case GROOVE_CUSTOM_1:
    case GROOVE_CUSTOM_2:
        if (*(s16 *)(n * 2 + ((wk->slot << 2) + (s32)Sys) + 0x1C8) & GROOVE_BIT_CANCEL_1EF) {
            wk->unk_1EE[1] = 1;
        } else {
            wk->unk_1EE[1] = 0;
        }
        break;
    }
    n = wk->unk_1D7[0];
    switch (n) {
    case GROOVE_C:
        wk->unk_1EE[2] = 0;
        break;
    case GROOVE_A:
        wk->unk_1EE[2] = 0;
        break;
    case GROOVE_P:
        wk->unk_1EE[2] = 0;
        break;
    case GROOVE_S:
        wk->unk_1EE[2] = 0;
        break;
    case GROOVE_N:
        wk->unk_1EE[2] = 0;
        break;
    case GROOVE_K:
        wk->unk_1EE[2] = 0;
        break;
    case GROOVE_CUSTOM_1:
    case GROOVE_CUSTOM_2:
        if (*(s16 *)(n * 2 + ((wk->slot << 2) + (s32)Sys) + 0x1C8) & GROOVE_BIT_CANCEL_1F0) {
            wk->unk_1EE[2] = 1;
        } else {
            wk->unk_1EE[2] = 0;
        }
        break;
    }
    n = wk->unk_1D7[0];
    switch (n) {
    case GROOVE_C:
        wk->can_gc_atck = 1;
        break;
    case GROOVE_A:
        wk->can_gc_atck = 1;
        break;
    case GROOVE_P:
        wk->can_gc_atck = 0;
        break;
    case GROOVE_S:
        wk->can_gc_atck = 1;
        break;
    case GROOVE_N:
        wk->can_gc_atck = 1;
        break;
    case GROOVE_K:
        wk->can_gc_atck = 0;
        break;
    case GROOVE_CUSTOM_1:
    case GROOVE_CUSTOM_2:
        if (*(s16 *)(n * 2 + ((wk->slot << 2) + (s32)Sys) + 0x1C8) & GROOVE_BIT_GC_ATCK) {
            wk->can_gc_atck = 1;
        } else {
            wk->can_gc_atck = 0;
        }
        break;
    }
    n = wk->unk_1D7[0];
    switch (n) {
    case GROOVE_C:
        wk->unk_1F2[0] = 0;
        break;
    case GROOVE_A:
        wk->unk_1F2[0] = 0;
        break;
    case GROOVE_P:
        wk->unk_1F2[0] = 0;
        break;
    case GROOVE_S:
        wk->unk_1F2[0] = 0;
        break;
    case GROOVE_N:
        wk->unk_1F2[0] = 1;
        break;
    case GROOVE_K:
        wk->unk_1F2[0] = 0;
        break;
    case GROOVE_CUSTOM_1:
    case GROOVE_CUSTOM_2:
        if (*(s16 *)(n * 2 + ((wk->slot << 2) + (s32)Sys) + 0x1C8) & GROOVE_BIT_GC_ROLL) {
            wk->unk_1F2[0] = 1;
        } else {
            wk->unk_1F2[0] = 0;
        }
        break;
    }
}

void pl_walk_sub(PLW *wk) {
    if (wk->unk_022 == 0) {
        if (wk->lever2 & LEVER_BACK) {
            pl_walk_set(wk);
        }
    } else if (wk->lever2 & LEVER_FWD) {
        pl_walk_set(wk);
    }
    wk->pos_fx_x = (s32) (wk->pos_fx_x + wk->vel_x);
}

M2C_UNK pl_rate_add();
s32 pl_jump_sub(PLW *wk) {
    pl_rate_add();
    return land_pos_ck(wk);
}

s32 oricom_ck();
void pl_oricom_set();
s32 max_start_ck();
void max_start_set();
void blocking_ck(PLW *wk);
void jd_ck();
s32 pl_gc_roll_ck();
s32 bdash_check();
s32 fdash_check();
s32 sjump_check();
void pl_special_ck(PLW *wk) {
    if (wk->is_cpu == 0) {
        pl_sp_ck_jmp[wk->char_id]();
        joke_ck(wk);
        if (special_req_ck() == 0) {
            if ((wk->hitstop == 0) && (wk->hitstop2 == 0)) {
                if (oricom_ck(wk) == 1) {
                    pl_oricom_set(wk);
                    return;
                }
                if (max_start_ck(wk) == 1) {
                    max_start_set(wk);
                    return;
                }
                blocking_ck(wk);
                jd_ck(wk);
            }
        }
        if (pl_gc_roll_ck(wk) == 1) {
            pl_gc_roll_set(wk);
            return;
        }
        if (fdash_check(wk) == 1) {
            wk->unk_1AA[2] = 1;
        } else {
            wk->unk_1AA[2] = 0;
        }
        if (bdash_check(wk) == 1) {
            wk->unk_1AA[3] = 1;
        } else {
            wk->unk_1AA[3] = 0;
        }
        if (sjump_check(wk) == 1) {
            pl_com_clr((PLW *)&wk->unk_258[0x10]);
            if ((wk->routine_1 != PL_R1_FREE) || (wk->routine_2 != PL_R2_AIR)) {
                wk->jump_type = JUMP_SUPER;
            }
        }
    }
}

void joke_ck(PLW *wk) {

}

s32 oricom_ck(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0x1E9) == GROOVE_A) {
        if (M2C_FIELD(arg0, s8 *, 0x549) == 0) {
            if ((cmd_HH_check() == 1) && (M2C_FIELD(arg0, s16 *, 0x1E2) == 0x90)) {
                return oricom_ok_ck(arg0);
            }
        }
    }
    return 0;
}

void pl_oricom_set(PLW *wk) {
    wk->routine_0 = 1;
    wk->routine_1 = PL_R1_FREE;
    wk->routine_2 = PL_R2_CC;
    wk->step = 0;
    wk->crouch = 0;
    wk->unk_19B[1] = 1;
    wk->atck_flag = 1;
}

s32 max_start_ck(PLW *arg0) {
    if (arg0->groove == GROOVE_N) {
        if (arg0->is_cpu == 0) {
            if ((arg0->max_timer == 0) && (cmd_HH_check() == 1) && (arg0->sp_gauge >= GROOVE_K_MAX)) {
                return max_start_ok_ck(arg0);
            }
        }
    }
    return 0;
}

void max_start_set(PLW *wk) {
    wk->routine_0 = 1;
    wk->routine_1 = PL_R1_FREE;
    wk->routine_2 = PL_R2_MAX;
    wk->step = 0;
    wk->crouch = 0;
    wk->unk_19B[1] = 1;
    wk->unk_022 = 1;
    pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_MAX_START);
}

void blocking_ck(PLW *wk) {
    s32 temp_a1_2;
    s32 temp_a1_4;
    s32 temp_a1_6;
    s8 temp_a3;
    s8 temp_a3_2;
    s8 temp_a3_3;
    u16 temp_a1;
    u16 temp_a1_3;
    u16 temp_a1_5;

    if (wk->unk_1EA[1] == 0) {
        wk->unk_1B9[4] = 0;
        wk->unk_1B9[5] = 0;
        wk->unk_1B9[6] = 0;
        goto block_49;
    }
    if (!(wk->lever2_chg & BTN_ALL)) {
        if (wk->unk_1B9[7] == 0) {
            if ((wk->unk_1B9[4] == 0) && ((wk->lever2_trg & BTN_DIR_BTN_MASK) == LEVER_FWD) && !(wk->lever2_old & BTN_DIR_BTN_MASK)) {
                wk->unk_1B9[4] = 6;
                wk->unk_1B9[7] = 0x18;
            }
        } else {
            temp_a3 = wk->unk_1B9[4];
            if (temp_a3 != 0) {
                if (((wk->lever2_trg & BTN_DIR_BTN_MASK) == LEVER_FWD) || (temp_a1 = wk->lever2, ((temp_a1 & 8) != 0))) {
                    wk->unk_1B9[4] = 0;
                } else if (((wk->lever2_rel & BTN_DIR_BTN_MASK) == LEVER_FWD) && !(temp_a1 & BTN_DIR_BTN_MASK)) {
                    wk->unk_1B9[4] = temp_a3 + 5;
                }
                temp_a1_2 = wk->lever2 & LEVER_DIR_MASK;
                if ((temp_a1_2 != 0) && (temp_a1_2 != 4)) {
                    wk->unk_1B9[4] = 0;
                }
            }
        }
        if (wk->unk_1B9[8] == 0) {
            if ((wk->unk_1B9[5] == 0) && ((wk->lever2_trg & BTN_DIR_BTN_MASK) == LEVER_DOWN) && !(wk->lever2_old & BTN_DIR_BTN_MASK)) {
                wk->unk_1B9[5] = 6;
                wk->unk_1B9[8] = 0x18;
            }
        } else {
            temp_a3_2 = wk->unk_1B9[5];
            if (temp_a3_2 != 0) {
                if (((wk->lever2_trg & BTN_DIR_BTN_MASK) == LEVER_DOWN) || (temp_a1_3 = wk->lever2, ((temp_a1_3 & 8) != 0))) {
                    wk->unk_1B9[5] = 0;
                } else if (((wk->lever2_rel & BTN_DIR_BTN_MASK) == LEVER_DOWN) && !(temp_a1_3 & 0x77F)) {
                    wk->unk_1B9[5] = temp_a3_2 + 5;
                }
                temp_a1_4 = wk->lever2 & LEVER_DIR_MASK;
                if ((temp_a1_4 != 0) && (temp_a1_4 != 2)) {
                    wk->unk_1B9[5] = 0;
                }
            }
        }
        if (wk->unk_1B9[9] == 0) {
            if ((wk->unk_1B9[6] == 0) && ((wk->lever2_trg & BTN_DIR_BTN_MASK) == LEVER_FWD) && !(wk->lever2_old & BTN_DIR_BTN_MASK)) {
                wk->unk_1B9[6] = 6;
                wk->unk_1B9[9] = 0x18;
            }
        } else {
            temp_a3_3 = wk->unk_1B9[6];
            if (temp_a3_3 != 0) {
                if (((wk->lever2_trg & BTN_DIR_BTN_MASK) == LEVER_FWD) || (temp_a1_5 = wk->lever2, ((temp_a1_5 & 8) != 0))) {
                    wk->unk_1B9[6] = 0;
                } else if (((wk->lever2_rel & BTN_DIR_BTN_MASK) == LEVER_FWD) && !(temp_a1_5 & 0x77F)) {
                    wk->unk_1B9[6] = temp_a3_3 + 3;
                }
                temp_a1_6 = wk->lever2 & LEVER_DIR_MASK;
                if ((temp_a1_6 != 0) && (temp_a1_6 != 4)) {
                    wk->unk_1B9[6] = 0;
                    goto block_49;
                }
            }
        }
    } else {
        wk->unk_1B9[4] = 0;
        wk->unk_1B9[5] = 0;
        wk->unk_1B9[6] = 0;
block_49:;
    }
}

void jd_ck(PLW *wk) {
    s32 temp_a1;
    s8 temp_a2;
    s8 temp_a2_2;

    if (wk->unk_1EA[2] == 0) {
        wk->unk_1B9[0xD] = 0;
        wk->unk_1B9[0xE] = 0;
        wk->unk_1B9[0xF] = 0;
        goto block_26;
    }
    if (!(wk->lever2_chg & BTN_ALL)) {
        temp_a2 = wk->unk_1B9[0xD];
        if (temp_a2 == 0) {
            if ((wk->unk_1B9[0x10] == 0) && ((wk->lever2_trg & BTN_DIR_BTN_MASK) == LEVER_BACK) && !(wk->lever2_old & BTN_DIR_BTN_MASK)) {
                wk->unk_1B9[0xD] = 8;
            }
        } else if ((wk->lever2 & BTN_DIR_BTN_MASK) == LEVER_DOWN_BACK) {
            wk->unk_1B9[0xE] = temp_a2;
            wk->unk_1B9[0xD] = 0;
        }
        temp_a2_2 = wk->unk_1B9[0xE];
        if (temp_a2_2 == 0) {
            if ((wk->unk_1B9[0x11] == 0) && ((wk->lever2_trg & BTN_DIR_BTN_MASK) == LEVER_DOWN_BACK) && !(wk->lever2_old & BTN_DIR_BTN_MASK)) {
                wk->unk_1B9[0xE] = 8;
            }
        } else if ((wk->lever2 & BTN_DIR_BTN_MASK) == LEVER_BACK) {
            wk->unk_1B9[0xD] = temp_a2_2;
            wk->unk_1B9[0xE] = 0;
        }
        if ((wk->unk_1B9[0xF] == 0) && (wk->unk_1B9[0x12] == 0) && ((temp_a1 = wk->lever2_trg & BTN_DIR_BTN_MASK, (temp_a1 == LEVER_BACK)) || (temp_a1 == LEVER_DOWN_BACK)) && !(wk->lever2_old & BTN_DIR_BTN_MASK)) {
            wk->unk_1B9[0xF] = 8;
        }
        if (wk->lever2_rel & LEVER_BACK) {
            wk->unk_1B9[0xD] = 0;
            wk->unk_1B9[0xE] = 0;
            wk->unk_1B9[0xF] = 0;
            wk->unk_1B9[0x10] = 8;
            wk->unk_1B9[0x11] = 8;
            wk->unk_1B9[0x12] = 8;
        }
    } else {
        wk->unk_1B9[0xD] = 0;
        wk->unk_1B9[0xE] = 0;
        wk->unk_1B9[0xF] = 0;
block_26:;
    }
}

void pl_special_set(PLW *arg0);
void pl_special_set(PLW *arg0) {
    PLW *opp;
    s8 temp_a2;
    u8 *temp_a1;

    temp_a2 = arg0->slot;
    temp_a1 = &pl_action_flag[temp_a2];
    opp = arg0->opp;
    *temp_a1 = 1;
    arg0->routine_0 = 1;
    arg0->routine_1 = PL_R1_FREE;
    arg0->routine_2 = PL_R2_SP;
    arg0->step = 0;
    arg0->reversal_timer = 0;
    arg0->no_atemi = 0;
    arg0->unk_190[0] = 0;
    arg0->no_atk_flag = 0;
    arg0->disp_flags = 0;
    arg0->alpha = 1.0f;
    arg0->hit_flag = HIT_NONE;
    arg0->shl_hit = 0;
    arg0->atck_btn = 0;
    arg0->crouch = 0;
    arg0->atck_flag = 1;
    arg0->unk_1B1[0] = 0;
    if (arg0->unk_1EE[6] != 0) {
        opp->juggle_cnt = 0;
        pl_all_stop(arg0);
        pl_sd_stop(arg0);
    }
    if (arg0->char_id == CHAR_BLA) {
        pl_sd_stop(arg0);
    }
    special_nando(arg0);
}

M2C_UNK super_nando(PLW *);
void pl_super_set(PLW *wk);
void pl_super_set(PLW *wk) {
    s8 temp_a2;
    u8 *temp_a1;
    u8 *opp;

    temp_a2 = wk->slot;
    temp_a1 = &pl_action_flag[temp_a2];
    opp = (u8 *)wk->opp;
    *temp_a1 = 1;
    wk->routine_0 = 1;
    wk->routine_1 = PL_R1_FREE;
    wk->routine_2 = PL_R2_SUPER;
    wk->step = 0;
    wk->reversal_timer = 0;
    wk->no_atemi = 0;
    wk->unk_190[0] = 0;
    wk->no_atk_flag = 0;
    wk->unk_240[5] = 1;
    wk->disp_flags = 0;
    wk->alpha = 1.0f;
    wk->hit_flag = HIT_NONE;
    wk->shl_hit = 0;
    wk->atck_btn = 0;
    wk->crouch = 0;
    wk->atck_flag = 1;
    wk->unk_1B1[0] = 0;
    if (wk->unk_1EE[6] != 0) {
        opp[0x183] = 0;
        pl_all_stop();
        pl_sd_stop(wk);
    }
    if (wk->char_id == CHAR_BLA) {
        pl_sd_stop(wk);
    }
    super_nando(wk);
}

M2C_UNK gc_calc(s32);
void pl_gc_set(PLW *wk);
void pl_gc_set(PLW *wk) {
    PLW *opp = wk->opp;

    pl_action_flag[wk->slot] = 1;
    M2C_FIELD(wk, s8 *, 0x1D5) = 1;
    switch (Sys->unk_158[wk->slot]) {
    case 0:
        wk->guard_bar -= 0xF;
        if (wk->guard_bar < 0) {
            wk->guard_bar = 0;
        }
        break;
    case 1:
        wk->guard_bar = 0;
        break;
    case 2:
    case 3:
        break;
    }
    wk->routine_0 = 1;
    wk->routine_1 = PL_R1_FREE;
    wk->routine_2 = PL_R2_SP;
    wk->step = 0;
    wk->invuln_timer = 0x12;
    wk->reversal_timer = 0;
    wk->no_atemi = 0;
    M2C_FIELD(wk, s8 *, 0x190) = 0;
    wk->no_atk_flag = 0;
    wk->hit_flag = HIT_NONE;
    wk->shl_hit = 0;
    wk->crouch = 0;
    wk->atck_btn = 0;
    wk->atck_flag = 1;
    M2C_FIELD(wk, s8 *, 0x1B1) = 0;
    atemi_nando(wk);
    wk->hitstop2 = 0x10;
    opp->hitstop2 = 8;
    gc_calc((s32) wk);
    ef_gcancel_set(wk);
}

s32 cmd_gc_r_check();
s32 pl_sp_ok_ck3(void *);
s32 pl_gc_roll_ck(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0x1F2) == 1) {
        if (cmd_gc_r_check() == 1) {
            if (pl_sp_ok_ck3(arg0) == 1) {
                return 1;
            }
        }
    }
    return 0;
}

void pl_gc_roll_set(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_action_flag[wk->slot] = 1;
    wk->unk_1D4[1] = 1;
    switch (Sys->unk_158[wk->slot]) {
    case 0:
        wk->guard_bar -= 0xA;
        if (wk->guard_bar < 0) {
            wk->guard_bar = 0;
        }
        break;
    case 1:
        wk->guard_bar = 0;
        break;
    case 2:
    case 3:
        break;
    }
    wk->routine_0 = 1;
    wk->routine_1 = PL_R1_FREE;
    wk->routine_2 = PL_R2_GC_ROLL;
    wk->step = 0;
    if (wk->is_cpu == 0) {
        wk->unk_022 = 0;
        switch (Sys->unk_12E[wk->slot]) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 13:
            break;
        case 10:
            wk->unk_022 = 1;
            break;
        case 11:
            wk->unk_022 = -1;
            break;
        case 12:
            if (Rnd() & 1) {
                wk->unk_022 = -1;
            } else {
                wk->unk_022 = 1;
            }
            break;
        }
        if (wk->unk_022 == 0) {
            if (wk->lever2 & LEVER_BACK) {
                wk->unk_022 = -1;
            } else {
                wk->unk_022 = 1;
            }
        }
    } else {
        if (Rnd() & 1) {
            wk->unk_022 = -1;
        } else {
            wk->unk_022 = 1;
        }
    }
    wk->crouch = 0;
    wk->unk_19B[1] = 1;
    wk->unk_1B9[0x14] = 0;
    wk->unk_1AA[1] = 0;
    wk->unk_1DA[0] = 0;
    wk->unk_14F[0] = 0x1B;
    wk->hitstop2 = 0x10;
    temp_s0->hitstop2 = 0x10;
    gc_calc((s32) wk);
    ef_gcancel_set(wk);
}

void pl_range_ck(PLW *wk) {
    PLW *opp = wk->opp;
    s16 pos_x;
    s16 diff;
    s32 min_x;
    s32 max_x;
    s32 sw;
    s8 unk5;
    s32 opp_1E0;

    if ((u8) wk->unk_1B1[0] == 0) {
        pl_screen_ck();
        wk->wall_edge = WALL_NONE;
        sw = scroll_work[3];
        pos_x = wk->pos_x;
        min_x = sw - 0xA0;
        if (pos_x <= min_x) {
            diff = pos_x - min_x;
            if (wk->catch_state > 0) {
                opp->pos_x -= diff;
            }
            wk->pos_x -= diff;
            wk->wall_edge = WALL_LEFT;
        } else {
            max_x = sw + 0xA0;
            if (pos_x >= max_x) {
                diff = pos_x - max_x;
                if (wk->catch_state > 0) {
                    opp->pos_x -= diff;
                }
                wk->pos_x -= diff;
                wk->wall_edge = WALL_RIGHT;
            } else {
                return;
            }
        }
        if ((wk->routine_0 == 1)
            && ((unk5 = wk->routine_1, unk5 == 1) || ((unk5 == 0) && (wk->routine_2 == PL_R2_JD)))
            && (wk->shl_hit == 0)
            && ((wk->air_flag == AIR_GROUND) || ((u8) wk->unk_19E[2] != 0))
            && (((u8) wk->unk_190[3] == 0) || ((u8) opp->unk_190[3] == 0))
            && ((opp_1E0 = (u8) opp->wall_edge, opp_1E0 == 0) || ((u8) wk->wall_edge == (u8) opp_1E0))) {
            opp->pos_x -= diff;
        }
    }
}

static void catch_range(PLW *wk) {
    s16 d;
    PLW *em;
    s32 lim;
    PLW *rw;
    PLW *lw;

    em = wk->opp;
    if (wk->pos_x < em->pos_x) {
        lw = wk;
        rw = em;
    } else {
        lw = em;
        rw = wk;
    }
    if ((u8)wk->unk_1B1[0] == 0) {
        lw->wall_edge = WALL_NONE;
        rw->wall_edge = WALL_NONE;
        if (lw->pos_x <= scroll_work[3] - 0xA0) {
            d = lw->pos_x - (scroll_work[3] - 0xA0);
            wk->pos_x -= d;
            em->pos_x -= d;
            lw->wall_edge = WALL_LEFT;
        }
        lim = scroll_work[3] + 0xA0;
        if (!(rw->pos_x < lim)) {
            d = rw->pos_x - lim;
            wk->pos_x -= d;
            em->pos_x -= d;
            rw->wall_edge = WALL_RIGHT;
        }
    }
}

void yoke_checker(PLW *wk) {

}

void pl_type_changer(PLW *wk) {

}

void pl_yusen_set(PLW *wk) {
    if (wk->unk_1B9[0x13] != 0) {
        return;
    }
    switch (wk->routine_1) {
    case 0:
        switch (wk->routine_2) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 9:
        case 16:
            if (wk->air_flag == AIR_GROUND) {
                if (wk->crouch == 0) {
                    wk->draw_prio = 0xD000;
                } else {
                    wk->draw_prio = 0xC000;
                }
            } else {
                wk->draw_prio = 0xB000;
            }
            break;
        case 5:
            if (wk->air_flag == AIR_GROUND) {
                if (wk->crouch == 0) {
                    wk->draw_prio = 0xA000;
                } else {
                    wk->draw_prio = 0x9000;
                }
            } else {
                wk->draw_prio = 0x8000;
            }
            break;
        case 6:
        case 18:
        case 19:
            wk->draw_prio = 0xE000;
            break;
        case 13:
            wk->draw_prio = 0x1000;
            break;
        case 10:
        case 12:
            wk->draw_prio = 0;
            break;
        case 8:
        case 15:
        case 17:
            if (wk->air_flag == AIR_GROUND) {
                if (wk->crouch == 0) {
                    wk->draw_prio = 0x4000;
                } else {
                    wk->draw_prio = 0x3000;
                }
            } else {
                wk->draw_prio = 0x2000;
            }
            break;
        case 14:
            if (wk->step != 4) {
                wk->draw_prio = 0xF000;
                break;
            }
            if (wk->air_flag == AIR_GROUND) {
                if (wk->crouch == 0) {
                    wk->draw_prio = 0xA000;
                } else {
                    wk->draw_prio = 0x9000;
                }
            } else {
                wk->draw_prio = 0x8000;
            }
            break;
        case 7:
        case 11:
            if (wk->air_flag == AIR_GROUND) {
                if (wk->crouch == 0) {
                    wk->draw_prio = 0x7000;
                } else {
                    wk->draw_prio = 0x6000;
                }
            } else {
                wk->draw_prio = 0x5000;
            }
            break;
        }
        break;
    case 4:
    case 7:
        if (wk->air_flag == AIR_GROUND) {
            if (wk->crouch == 0) {
                wk->draw_prio = 0xD000;
            } else {
                wk->draw_prio = 0xC000;
            }
        } else {
            wk->draw_prio = 0xB000;
        }
        break;
    case 1:
    case 5:
    case 6:
        wk->draw_prio = 0xE000;
        break;
    }
    switch (wk->char_id) {
    case CHAR_YUR:
        wk->draw_prio += 0x10;
        break;
    case CHAR_ATH:
        wk->draw_prio += 0x20;
        break;
    case CHAR_MAI:
        wk->draw_prio += 0x30;
        break;
    case CHAR_CAM:
        wk->draw_prio += 0x40;
        break;
    case CHAR_SAK:
        wk->draw_prio += 0x50;
        break;
    case CHAR_HIB:
        wk->draw_prio += 0x60;
        break;
    case CHAR_CHU:
        wk->draw_prio += 0x70;
        break;
    case CHAR_MOR:
        wk->draw_prio += 0x80;
        break;
    case CHAR_MAK:
        wk->draw_prio += 0x90;
        break;
    case CHAR_YUN:
        wk->draw_prio += 0xA0;
        break;
    case CHAR_DAN:
        wk->draw_prio += 0xB0;
        break;
    case CHAR_ROL:
        wk->draw_prio += 0xC0;
        break;
    case CHAR_KIN:
        wk->draw_prio += 0xD0;
        break;
    case CHAR_VIC:
        wk->draw_prio += 0xE0;
        break;
    case CHAR_IO2:
        wk->draw_prio += 0xF0;
        break;
    case CHAR_RY2:
        wk->draw_prio += 0x100;
        break;
    case CHAR_JOE:
        wk->draw_prio += 0x110;
        break;
    case CHAR_SGK:
        wk->draw_prio += 0x120;
        break;
    case CHAR_GOU:
        wk->draw_prio += 0x130;
        break;
    case CHAR_KYO:
        wk->draw_prio += 0x140;
        break;
    case CHAR_KEN:
        wk->draw_prio += 0x150;
        break;
    case CHAR_RYU:
        wk->draw_prio += 0x160;
        break;
    case CHAR_IOR:
        wk->draw_prio += 0x170;
        break;
    case CHAR_GUI:
        wk->draw_prio += 0x180;
        break;
    case CHAR_ROK:
        wk->draw_prio += 0x190;
        break;
    case CHAR_HAO:
        wk->draw_prio += 0x1A0;
        break;
    case CHAR_BEN:
        wk->draw_prio += 0x1B0;
        break;
    case CHAR_RYO:
        wk->draw_prio += 0x1C0;
        break;
    case CHAR_KIM:
        wk->draw_prio += 0x1D0;
        break;
    case CHAR_TER:
        wk->draw_prio += 0x1E0;
        break;
    case CHAR_BIS:
        wk->draw_prio += 0x1F0;
        break;
    case CHAR_KSK:
        wk->draw_prio += 0x200;
        break;
    case CHAR_DHA:
        wk->draw_prio += 0x210;
        break;
    case CHAR_VEG:
        wk->draw_prio += 0x220;
        break;
    case CHAR_BAL:
        wk->draw_prio += 0x230;
        break;
    case CHAR_TOD:
        wk->draw_prio += 0x240;
        break;
    case CHAR_EAG:
        wk->draw_prio += 0x250;
        break;
    case CHAR_BLA:
        wk->draw_prio += 0x260;
        break;
    case CHAR_GEE:
        wk->draw_prio += 0x270;
        break;
    case CHAR_HON:
        wk->draw_prio += 0x280;
        break;
    case CHAR_YAM:
        wk->draw_prio += 0x290;
        break;
    case CHAR_GOD:
        wk->draw_prio += 0x2A0;
        break;
    case CHAR_RUG:
        wk->draw_prio += 0x2B0;
        break;
    case CHAR_SAG:
        wk->draw_prio += 0x2C0;
        break;
    case CHAR_ZAN:
        wk->draw_prio += 0x2D0;
        break;
    case CHAR_RAI:
        wk->draw_prio += 0x2E0;
        break;
    case CHAR_CHA:
        wk->draw_prio += 0x2F0;
        break;
    case CHAR_NAK:
        break;
    default:
        wk->draw_prio += 0x100;
        break;
    }
    if (wk->slot != 0) {
        wk->draw_prio += 8;
    }
}
