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
    player_work[0].unk_158[0] = player_work[0].unk_157;
    player_work[1].unk_158[0] = player_work[1].unk_157;
    player_work[0].unk_1A5 = 0;
    player_work[1].unk_1A5 = 0;
    if (Sys->unk_03B[0xE9] == 0) {
        pl_lever_set(&player_work[0]);
        pl_lever_set(&player_work[1]);
        player_move_main();
    }
    if (player_work[0].unk_1F2[3] != 0 || player_work[1].unk_1F2[3] != 0) {
        player_work[0].unk_1FE = 0;
        player_work[1].unk_1FE = 0;
        if (player_work[0].unk_1F2[3] != 0) {
            if (player_work[0].unk_1F2[3] < 0) {
                if (player_work[1].unk_1F2[3] < 0) {
                    player_work[1].unk_1FE += 8;
                } else {
                    player_work[0].unk_1FE += 8;
                }
            } else {
                player_work[1].unk_1FE += 8;
            }
        } else if (player_work[1].unk_1F2[3] < 0) {
            player_work[1].unk_1FE += 8;
        } else {
            player_work[0].unk_1FE += 8;
        }
        if (player_work[0].unk_1FE < player_work[1].unk_1FE) {
            player_work[0].unk_024 = 3;
            player_work[1].unk_024 = 4;
        } else {
            player_work[0].unk_024 = 4;
            player_work[1].unk_024 = 3;
        }
    } else {
    pl_yusen_set(&player_work[0]);
    pl_yusen_set(&player_work[1]);
    if (player_work[0].unk_15E == 0 && player_work[1].unk_15E == 0) {
        if (player_work[0].unk_1FE < player_work[1].unk_1FE) {
            player_work[0].unk_024 = 3;
            player_work[1].unk_024 = 4;
        } else {
            player_work[0].unk_024 = 4;
            player_work[1].unk_024 = 3;
        }
    } else if (player_work[0].unk_15E == 1) {
        if (player_work[1].unk_14F[3] == 0) {
            player_work[0].unk_024 = 4;
            player_work[1].unk_024 = 3;
        } else {
            player_work[0].unk_024 = 3;
            player_work[1].unk_024 = 4;
        }
    } else {
        if (player_work[0].unk_14F[3] == 0) {
            player_work[1].unk_024 = 4;
            player_work[0].unk_024 = 3;
        } else {
            player_work[1].unk_024 = 3;
            player_work[0].unk_024 = 4;
        }
    }
}
}

void pl_main();
void player_move_main(PLW *wk) {
    if ((player_work->unk_15E != 0) || (player_work[1].unk_15E != 0)) {
        if (player_work->unk_15E > 0) {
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
        if (player_work->unk_15E < 0) {
            pl_main(player_work);
        }
    } else {
        pl_main(&player_work[1]);
        pl_main(player_work);
        if (player_work[1].unk_15E < 0) {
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

    if (wk->unk_549 == 0) {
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
            temp_v0 = (u16) ((s16) wk->lever & 0xC);
            if ((temp_v0 != 0) && ((u16) temp_v0 != 0xC)) {
                wk->lever ^= 0xC;
            }
            temp_v0_2 = (u16) ((s16) wk->lever_trg & 0xC);
            if ((temp_v0_2 != 0) && ((u16) temp_v0_2 != 0xC)) {
                wk->lever_trg ^= 0xC;
            }
            temp_v0_3 = (u16) ((s16) wk->lever_rel & 0xC);
            if ((temp_v0_3 != 0) && ((u16) temp_v0_3 != 0xC)) {
                wk->lever_rel ^= 0xC;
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
            temp_v0_4 = (u16) ((s16) wk->lever2 & 0xC);
            if ((temp_v0_4 != 0) && ((u16) temp_v0_4 != 0xC)) {
                wk->lever2 ^= 0xC;
            }
            temp_v0_5 = (u16) ((s16) wk->lever2_trg & 0xC);
            if ((temp_v0_5 != 0) && ((u16) temp_v0_5 != 0xC)) {
                wk->lever2_trg ^= 0xC;
            }
            temp_v0_6 = (u16) ((s16) wk->lever2_rel & 0xC);
            if ((temp_v0_6 != 0) && ((u16) temp_v0_6 != 0xC)) {
                wk->lever2_rel ^= 0xC;
            }
        }
        wk->lever2_chg = (s16) wk->lever2 ^ (s16) wk->lever2_old;
        if ((pl_win_ck(wk) == 1) && ((wk->lever_act = 0, temp_a0 = wk->unk_005, (temp_a0 != 4)) || (temp_a0 != 6))) {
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
    if (wk->unk_004 == 0) {
        pl_init(wk);
        wk->unk_002 = 1;
        wk->dir = wk->unk_548 ^ 1;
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
    wk->unk_000 = 1;
    wk->unk_004 += 1;
    wk->unk_005 = 7;
    wk->unk_006 = 0;
    wk->step = 0;
    pl_type_set(wk);
    oni_tbl_set();
    *(struct vec3 *)((u8 *)wk + 0x3C) = *(struct vec3 *)(pl_init_pos_tbl + wk->unk_548 * 0xC);
    wk->ground_y = wk->pos_y;
    pl_action_flag[wk->unk_548] = 0;
    gp_guard_timer[wk->unk_548] = 0;
    gp_penalty[wk->unk_548] = 0;
    gp_hp_max[wk->unk_548] = 0;
    gp_hp_min[wk->unk_548] = 0;
    gp_jmark_timer[wk->unk_548] = M2C_FIELD(Sys, s16 *, 0x10C);
    gp_penalty_timer[wk->unk_548] = M2C_FIELD(Sys, s16 *, 0x10C);
    gp_hp_max_timer[wk->unk_548] = M2C_FIELD(Sys, s16 *, 0x10C);
    gp_hp_min_timer[wk->unk_548] = M2C_FIELD(Sys, s16 *, 0x10C);
    wk->unk_19A = 0;
    wk->unk_184 = 0;
    wk->unk_17C[4] = 0;
    if (Sys->unk_03B[0xD6] == wk->unk_548) {
        wk->unk_144 = M2C_FIELD(wk, s16 *, 0x536);
        wk->unk_146 = M2C_FIELD(wk, s16 *, 0x536);
    } else {
        wk->unk_144 = wk->unk_148;
        wk->unk_146 = wk->unk_148;
    }
    if (Sys->unk_03B[0x13] == 1) {
        wk->unk_144 = wk->unk_148;
        wk->unk_146 = wk->unk_148;
    }
    if (Sys->unk_03B[0xB] == 1) {
        if (wk->unk_54B[0] & 0x10) {
            wk->unk_144 = M2C_FIELD(wk, s16 *, 0x536);
            wk->unk_146 = M2C_FIELD(wk, s16 *, 0x536);
        } else {
            wk->unk_144 = wk->unk_148;
            wk->unk_146 = wk->unk_148;
        }
    }
    temp_v1 = Sys->unk_03B[0xB];
    if (((temp_v1 == 2) || (temp_v1 == 7)) && ((Sys->unk_03B[0xD6] != wk->unk_548) || (Sys->unk_126[4] != 0))) {
        temp_v0_2 = wk->unk_148;
        var_v1 = temp_v0_2 >> 3;
        if (temp_v0_2 < 0) {
            var_v1 = (s32) (temp_v0_2 + 7) >> 3;
        }
        temp_v0_3 = var_v1 * M2C_FIELD(wk->unk_548 + (u32) Sys, s8 *, 0x160);
        wk->unk_144 = temp_v0_3;
        wk->unk_146 = temp_v0_3;
        M2C_FIELD(wk, s16 *, 0x518) = (s16) wk->unk_144;
    }
    pl_char_set(wk, 0, 0);
    if (Sys->unk_13C[1] != 0) {
        pl_to_normal(wk);
    }
}

void gc_init(PLW *wk);
void gc_init(PLW *wk) {
    s8 temp_a2;
    s8 temp_a2_2;

    wk->unk_1A7 = 0;
    wk->unk_1A8[0] = 0x30;
    if (wk->unk_1EA[1] == 1) {
        temp_a2 = wk->unk_1A8[0];
        wk->unk_1A8[0] = (temp_a2 * 0x50) / 100;
    }
    if (wk->unk_1EA[2] == 1) {
        temp_a2_2 = wk->unk_1A8[0];
        wk->unk_1A8[0] = (temp_a2_2 * 0x5A) / 100;
    }
    wk->unk_1A9 = wk->unk_1A8[0];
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
    temp_a2 = wk->unk_1A9;
    half = temp_a1 / 2;
    if (temp_a2 < half) {
        wk->unk_1AA[0] = ((u8 **)pl_gc_sub_tbl)[wk->unk_001][temp_a2];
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
    wk->unk_000 = 0;
    wk->unk_001 = 0;
    M2C_FIELD(wk, s16 *, 6) = 0;
    wk->unk_002 = 0;
    wk->unk_003 = 0;
    wk->unk_004 = 0;
    wk->unk_005 = 0;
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
    temp_v1 = (u8) wk->unk_1A4;
    if ((temp_v1 | (u8) temp_s0->unk_1A4) == 0) {
        if (wk->unk_549 != 0) {
            if (em_eye_ck() == 1) {
                em_eye_set(wk);
            }
        } else {
            pl_special_ck(wk);
        }
        timer_dec_sub(wk);
        pl_move_tbl[wk->unk_005](wk);
    } else if (temp_v1 != 0) {
        if (wk->unk_549 != 0) {
            if (em_eye_ck() == 1) {
                em_eye_set(wk);
            }
        } else {
            pl_special_ck(wk);
        }
        timer_dec_sub(wk);
        pl_move_tbl[wk->unk_005](wk);
    }
    pl_r_check(wk);
    if (wk->unk_1F7 == 2) {
        wk->unk_1F7 = 3;
        wk->unk_212[0] = 3;
        slow_time_set(wk, 0);
    }
    if (wk->unk_1F7 == 3) {
        temp_v0 = wk->unk_212[0] - 1;
        wk->unk_212[0] = temp_v0;
        if ((s8) temp_v0 == 0) {
            wk->unk_1F7 = 4;
            if (wk->unk_187 != 0x22) {
                if (temp_s0->unk_001 == 0x2D) {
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
        if (wk->unk_006 != 8) {
            sp_gauge_sub(wk);
        }
    }
    vit_rcv_sub(wk);
    temp_a0 = Sys->unk_158[wk->unk_548];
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
        if (wk->unk_1A9 > 0) {
            wk->unk_1A9 = 0;
        }
        break;
    }
    if (wk->unk_252[4] != Sys->unk_158[wk->unk_548]) {
        gc_ctr_set(wk);
        wk->unk_252[4] = Sys->unk_158[wk->unk_548];
    }
    pl_move_2(wk);
}

extern s8 vit_rcv_ok[4];
extern s16 vit_rcv_timer[4];
void vit_rcv_time_set(PLW *wk);
void vit_rcv_time_set(PLW *wk) {
    if ((Sys->unk_132[wk->unk_548] == 2) || (Sys->unk_132[wk->unk_548] == 1)) {
        vit_rcv_timer[wk->unk_0AF] = 0x3C;
        vit_rcv_ok[wk->unk_548] = 0;
    }
}

static void vit_rcv_sub(PLW *wk) {
    if (wk->unk_005 != 0 || special_req_ck() == 1) {
        return;
    }
    switch (Sys->unk_132[wk->unk_548]) {
    case 2:
        break;
    case 1:
        if (wk->unk_144 > wk->unk_246) {
            wk->unk_144 = wk->unk_246;
            vit_rcv_ok[wk->unk_548] = 0;
        } else if (vit_rcv_ok[wk->unk_548] != 0) {
            wk->unk_144 += 200;
            if (wk->unk_144 > wk->unk_246) {
                wk->unk_144 = wk->unk_246;
                vit_rcv_ok[wk->unk_548] = 0;
            }
        }
        break;
    case 0:
        return;
    case 3:
        return;
    }
    if (vit_rcv_ok[wk->unk_548] != 0) {
        if (Sys->unk_03B[0xB] == 2 || Sys->unk_03B[0xB] == 7) {
            if (wk->unk_144 == *(s16 *)wk->unk_518) {
                vit_rcv_ok[wk->unk_548] = 0;
                return;
            }
            wk->unk_144 += 200;
            if (wk->unk_144 > *(s16 *)wk->unk_518) {
                wk->unk_144 = *(s16 *)wk->unk_518;
            }
        } else {
            if (wk->unk_144 == wk->unk_148) {
                vit_rcv_ok[wk->unk_548] = 0;
                return;
            }
            wk->unk_144 += 200;
            if (wk->unk_144 > wk->unk_148) {
                wk->unk_144 = wk->unk_148;
            }
        }
    } else if (vit_rcv_timer[wk->unk_548] != 0) {
        if (--vit_rcv_timer[wk->unk_548] == 0) {
            vit_rcv_ok[wk->unk_548] = 1;
        }
    } else {
        vit_rcv_ok[wk->unk_548] = 1;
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

    if ((s32) wk->unk_1D6 < 0) {
        wk->unk_1D6 = 0;
    }
    if ((special_req_ck() == 0) && (wk->hitstop == 0) && (wk->unk_14E == 0)) {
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
    if (wk->unk_15A != 0) {
        if ((wk->unk_005 == 0) && (wk->unk_006 == 8)) {
            wk->unk_1E2 = 0;
        } else {
            temp_v1_16 = wk->unk_23A - 1;
            wk->unk_23A = temp_v1_16;
            if ((s16) temp_v1_16 == 0) {
                ((struct { s8 p[0x23a]; s16 v; } *)wk)->v = 3;
                wk->unk_15A -= 1;
                if (wk->unk_15A <= 0) {
                    wk->atck_btn = 0;
                    wk->unk_15A = 0;
                }
                wk->unk_1E2 = wk->unk_15A;
            }
        }
    }
    temp_v1_17 = wk->unk_141;
    if (temp_v1_17 != 0) {
        wk->unk_141 = temp_v1_17 - 1;
    }
    temp_v1_18 = wk->unk_252[3];
    if (temp_v1_18 != 0) {
        wk->unk_252[3] = temp_v1_18 - 1;
    }
    temp_v1_19 = wk->unk_14F[0];
    if (temp_v1_19 != 0) {
        wk->unk_14F[0] = temp_v1_19 - 1;
    }
    temp_v1_20 = (u8) wk->unk_1A6;
    if (temp_v1_20 != 0) {
        wk->unk_1A6 = temp_v1_20 - 1;
    }
    if ((wk->hitstop == 0) && (wk->unk_14E == 0)) {
        temp_a0 = wk->unk_1A2;
        if ((temp_a0 != 0) && (wk->unk_157 == 0)) {
            wk->unk_1A2 = temp_a0 - 1;
            if (wk->unk_1A2 <= 0) {
                wk->unk_1A2 = 0;
                wk->unk_1A1 = 0;
            }
        }
        temp_v1_21 = wk->unk_1CE;
        if (temp_v1_21 != 0) {
            wk->unk_1CE = temp_v1_21 - 1;
        }
        temp_v1_22 = (u8) wk->unk_190[0];
        if (temp_v1_22 != 0) {
            wk->unk_190[0] = temp_v1_22 - 1;
        }
    }
    temp_v1_23 = wk->unk_20A;
    if (temp_v1_23 != 0) {
        temp_v1_24 = temp_v1_23 - 1;
        wk->unk_20A = temp_v1_24;
        if ((s16) temp_v1_24 <= 0) {
            wk->unk_19E[0] = 0;
        }
    }
    if ((Sys->unk_000[wk->unk_548 + 0x158] == 0) && (wk->unk_144 >= 0)) {
        temp_v1_25 = wk->unk_1A7;
        if (temp_v1_25 != 0) {
            wk->unk_1A7 = temp_v1_25 - 1;
        } else {
            temp_v1_26 = wk->unk_1AA[0];
            if (temp_v1_26 != 0) {
                temp_v1_27 = temp_v1_26 - 1;
                wk->unk_1AA[0] = temp_v1_27;
                if ((s8) temp_v1_27 == 0) {
                    wk->unk_1A9 += 1;
                    if (wk->unk_1A9 < wk->unk_1A8[0]) {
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
    if (wk->unk_000 != 0) {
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
            wk->unk_202 = var_v1;
        } else {
            var_v1 = temp_t2->pos_x - wk->pos_x;
            if (var_v1 < 0) {
                var_v1 = -var_v1;
            }
            wk->unk_202 = var_v1;
        }
    }
}

void hit_type_clr(PLW *wk) {
    if ((wk->unk_000 != 0) && (wk->frame->atk_idx == 0)) {
        wk->opp->unk_19D = 0;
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
    if ((temp_v1 != 0) || (wk->unk_14E != 0)) {
        temp_v0 = wk->unk_14E;
        if (temp_v0 != 0) {
            wk->unk_14E = temp_v0 - 1;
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
    if ((wk->unk_549 != 0) && ((Sys->unk_13E == 0) || (Sys->unk_13B == 0) || (Sys->unk_032 == 0))) {
        temp_v1_2 = wk->unk_006;
        if ((temp_v1_2 != 9) && (temp_v1_2 != 0xA) && ((u32) (temp_v1_2 - 0xC) > 3U) && ((u32) (temp_v1_2 - 0x11) > 2U)) {
            enemy_read(wk);
            if ((wk->unk_004 == 1) && (wk->unk_005 == 2)) {
                pl_move_2(wk);
                return;
            }
        }
    }
    pl_move0_tbl[wk->unk_006](wk);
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
    if ((wk->unk_549 != 0) && (wk->unk_1B7 != 0)) {
        wk->step += 1;
        pl_char_set(wk, 0, 1);
        pl_mv002(wk);
        return;
    }
    pl_char_set(wk, 0, 0);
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
    arg0->unk_1B7 = 0;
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
    if (arg0->unk_549 != 0) {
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
    arg0->unk_1B7 = 1;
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
    if (arg0->unk_549 != 0) {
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
    if (wk->unk_549 != 0) {
        pl_char_set(wk, 0, 7);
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
    if (arg0->unk_549 != 0) {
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
        pl_char_set(arg0, 0, (u8) arg0->frm_03 + 4);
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
    if (wk->unk_549 != 0) {
        pl_char_set(wk, 0, 4);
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
    if (arg0->unk_549 != 0) {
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
        pl_char_set(arg0, 0, (u8) arg0->frm_03 + 7);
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
    wk->unk_1B7 = 0;
    em_mv20(wk);
}

static void em_mv20(PLW *wk) {
    wk->dir = (s8) wk->opp_dir;
    if (wk->unk_022 == 0) {
        pl_char_set(wk, 0, 2);
    } else {
        pl_char_set(wk, 0, 3);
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
    if (arg0->unk_549 != 0) {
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
    wk->unk_1B7 = 1;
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
    if (arg0->unk_549 != 0) {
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
        wk->unk_1B7 = 0;
        wk->unk_157 = 1;
        wk->unk_190[0] = 0;
        wk->unk_1A3[0] = 0;
        if ((wk->unk_1EE[0] == 1) && (wk->unk_549 == 0) && !(wk->lever & 1)) {
            temp_a1 = wk->vel_y;
            wk->vel_y = (temp_a1 * 0x4B) / 100;
            wk->wait_timer = 0;
            wk->unk_159 = -1;
        }
        temp_v1 = wk->unk_022;
        if (temp_v1 == 1) {
            pl_char_set(wk, 0, 0x13);
        } else if (temp_v1 == -1) {
            pl_char_set(wk, 0, 0x14);
        } else {
            pl_char_set(wk, 0, 0x12);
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
        arg0->unk_157 = 0;
        arg0->unk_1AF = 0;
        arg0->atck_btn = 0;
        arg0->unk_1DE[1] = 0;
        pl_com_clr((PLW *)&arg0->unk_258[0x10]);
        pl_to_clr(arg0);
        if (arg0->unk_549 == 0) {
            if (arg0->unk_159 == -1) {
                arg0->step += 1;
                arg0->unk_159 = 0;
                arg0->wait_timer = 5;
                pl_char_set(arg0, 0, 0x11);
            } else {
                arg0->unk_159 = 0;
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
                    pl_char_set(arg0, 0, 0x11);
                }
            }
        } else {
            arg0->step += 1;
            if (arg0->unk_159 == -1) {
                arg0->unk_159 = 0;
                arg0->wait_timer = 5;
                pl_char_set(arg0, 0, 0x11);
            } else {
                arg0->unk_159 = 0;
                arg0->wait_timer = 0;
                pl_char_set(arg0, 0, 0x11);
            }
        }
        pl_land_sd(arg0);
        ef_gr_set(arg0, 0, 0);
        return;
    }
    if (arg0->unk_549 == 0) {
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
    if (arg0->unk_549 != 0) {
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
            wk->unk_1AF = 0;
            land_pos_set(wk);
            wk->unk_157 = 0;
            wk->atck_btn = 0;
            wk->unk_1DE[1] = 0;
            wk->step = 2;
            if (wk->unk_159 == -1) {
                wk->wait_timer = 7;
                pl_char_set(wk, 0, 0x11);
            } else {
                wk->wait_timer = 1;
                pl_char_set(wk, 0, 0x11);
            }
            wk->unk_159 = 0;
            pl_land_sd(wk);
            ef_gr_set(wk, 0, 0);
            goto block_14;
        }
        goto block_12;
    }
block_12:
    if (pl_touroku(wk) == 1) {
        wk->unk_1AE = 1;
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
        arg0->unk_157 = 0;
        M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
        if (arg0->unk_549 == 0) {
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
                if (arg0->unk_159 == 0) {
                    pl_char_set(arg0, 0, 0x11);
                } else {
                    pl_char_set(arg0, 0, 0x11);
                }
            }
        } else {
            arg0->step = 2;
            arg0->wait_timer = 0;
            if (arg0->unk_159 == 0) {
                pl_char_set(arg0, 0, 0x11);
            } else {
                pl_char_set(arg0, 0, 0x11);
            }
        }
        pl_land_sd(arg0);
        ef_gr_set(arg0, 0, 0);
        return;
    }
    if (arg0->unk_549 == 0) {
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
        wk->unk_159 = 0;
        wk->vel_x = M2C_FIELD(wk->rate_tbl, s32 *, 0x10);
        wk->vel_y = M2C_FIELD(wk->rate_tbl, s32 *, 0x14);
        wk->acc_x = M2C_FIELD(wk->rate_tbl, s32 *, 0x18);
        wk->acc_y = M2C_FIELD(wk->rate_tbl, s32 *, 0x1C);
        wk->dir ^= 1;
        if (wk->dir != 0) {
            wk->vel_x = -wk->vel_x;
            wk->acc_x = -wk->acc_x;
        }
        pl_char_set(wk, 0, 0x13);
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
        arg0->unk_157 = 0;
        M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
        if (arg0->unk_549 == 0) {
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
                if (arg0->unk_159 == 0) {
                    pl_char_set(arg0, 0, 0x11);
                } else {
                    pl_char_set(arg0, 0, 0x11);
                }
            }
        } else {
            arg0->step = 2;
            arg0->wait_timer = 0;
            if (arg0->unk_159 == 0) {
                pl_char_set(arg0, 0, 0x11);
            } else {
                pl_char_set(arg0, 0, 0x11);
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
    wk->unk_1B7 = 0;
    if (wk->unk_1EE[0] == 1) {
        wk->wait_timer = 6;
    } else {
        temp_v1 = wk->unk_001;
        if (temp_v1 == 4 || temp_v1 == 6 || temp_v1 == 0x18) {
            wk->wait_timer = 5;
        } else {
            wk->wait_timer = 2;
        }
    }
    pl_char_set(wk, 0, 0x10);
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
        wk->unk_1B7 = 0;
        wk->unk_190[0] = 0;
        wk->unk_157 = 1;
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
            pl_char_set(wk, 0, 0x13);
        } else if (temp_v1_3 == -1) {
            pl_char_set(wk, 0, 0x14);
        } else {
            pl_char_set(wk, 0, 0x12);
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
    wk->unk_1B7 = 0;
    wk->unk_159 = 1;
    if (wk->unk_1EE[0] == 1) {
        wk->wait_timer = 6;
    } else {
        temp_v1 = wk->unk_001;
        if (temp_v1 == 4 || temp_v1 == 6 || temp_v1 == 0x18) {
            wk->wait_timer = 5;
        } else {
            wk->wait_timer = 2;
        }
    }
    pl_char_set(wk, 0, 0x10);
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
    if (arg0->unk_549 != 0) {
        if ((s8) arg0->frm_flags < 0) {
            if (arg0->unk_1B7 == 0) {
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
        pl_char_set(arg0, 0, (u8) arg0->frm_03 + 0xD);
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
        pl_char_set(arg0, 0, M2C_FIELD(arg0, u8 *, 0xB0) + 0xA);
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
    if (wk->unk_157 == 0) {
        if (pl_touroku(wk) == 1) {
            wk->step = 0;
            wk->unk_1AE = 1;
            wk->unk_1DE[1] = 1;
            pl_atck_set(wk);
            touroku_nando(wk);
        } else {
            pl_mv05_jmp[wk->unk_001](wk);
        }
    } else if ((s32) (u8) wk->unk_1F8[0] >= 2) {
        if (pl_touroku(wk) == 1) {
            wk->unk_1AE = 1;
            wk->unk_1DE[1] = 1;
            pl_jatck_set(wk);
            touroku_nando(wk);
        } else {
            pl_mv05_jmp[wk->unk_001](wk);
        }
    } else {
        pl_mv05_jmp[wk->unk_001](wk);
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
    if (arg0->unk_549 != 0) {
        if (em_guard_ck(arg0) == 1) {
            if ((u8) temp_s0->unk_196[2] == 0) {
                if ((temp_s0->unk_157 != 0) || (temp_s0->unk_1B7 == 0)) {
                    arg0->dir = (s8) arg0->opp_dir;
                    pl_char_move(arg0);
                    return;
                }
                goto block_11;
            }
block_11:
            arg0->step = 2;
            arg0->unk_1B7 = 1;
            arg0->dir = (s8) arg0->opp_dir;
            pl_char_set(arg0, 0, 0x19);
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
        pl_char_set(arg0, 0, 0x17);
        return;
    }
    if (arg0->lever & 2) {
        arg0->step = 2;
        arg0->unk_1B7 = 1;
        arg0->dir = (s8) arg0->opp_dir;
        pl_char_set(arg0, 0, 0x19);
        return;
    }
    arg0->dir = (s8) arg0->opp_dir;
    pl_char_move(arg0);
}

void pl_mv061(PLW *arg0);
void pl_mv061(PLW *arg0) {
    if (arg0->unk_549 != 0) {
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
        arg0->unk_1B7 = 0;
        arg0->dir = (s8) arg0->opp_dir;
        pl_char_set(arg0, 0, 0x16);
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
    if (arg0->unk_549 != 0) {
        if (em_guard_ck(arg0) == 1) {
            if ((u8) temp_s0->unk_196[2] != 0) {
                arg0->dir = (s8) arg0->opp_dir;
                pl_char_move(arg0);
                return;
            }
            if ((temp_s0->unk_1B7 != 0) && (temp_s0->unk_157 == 0)) {
                arg0->dir = (s8) arg0->opp_dir;
                pl_char_move(arg0);
                return;
            }
            arg0->step = 0;
            arg0->unk_1B7 = 0;
            arg0->dir = (s8) arg0->opp_dir;
            pl_char_set(arg0, 0, 0x16);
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
        pl_char_set(arg0, 0, 0x1A);
        return;
    }
    if (pl_swalk_ck(arg0) == 1) {
        pl_swalk_set(arg0);
        return;
    }
    if (pl_sit_ck(arg0) == 0) {
        arg0->step = 0;
        arg0->unk_1B7 = 0;
        arg0->dir = (s8) arg0->opp_dir;
        pl_char_set(arg0, 0, 0x16);
        return;
    }
    arg0->dir = (s8) arg0->opp_dir;
    pl_char_move(arg0);
}

void pl_mv063(PLW *arg0);
void pl_mv063(PLW *arg0) {
    if (arg0->unk_549 != 0) {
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
        arg0->unk_1B7 = 1;
        arg0->dir = (s8) arg0->opp_dir;
        pl_char_set(arg0, 0, 0x19);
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
    wk->unk_1B7 = 0;
    if ((u8) temp_v1->unk_196[2] != 0) {
        wk->unk_1B7 = 1;
        wk->step = 2;
        pl_char_set(wk, 0, 0x18);
        return;
    }
    if (temp_v1->unk_157 == 0) {
        if (temp_v1->unk_1B7 != 0) {
            wk->step = 2;
            wk->unk_1B7 = 1;
            pl_char_set(wk, 0, 0x18);
            return;
        }
        goto block_6;
    }
block_6:
    wk->step = 0;
    pl_char_set(wk, 0, 0x15);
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
    if (((wk->lever & 0x440) != 0x440) || (Sys->unk_13B != 0) || (Sys->unk_13E != 0) || (Sys->unk_032 != 0) || (wk->unk_17C[4] != 0) || (sp_gauge_up(wk) == 1)) {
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
        pl_char_set(wk, 0, 0x28);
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
            wk->unk_1D2 = 0;
            wk->unk_1D3 = 0;
            wk->unk_190[2] = 0;
            wk->unk_195 = 0;
            wk->unk_157 = 0;
            wk->unk_140 = 0;
            wk->unk_141 = 0x10;
            wk->unk_190[3] = 1;
            wk->vel_x = -0x40000;
            wk->vel_y = 0;
            wk->acc_x = 0;
            wk->acc_y = 0;
            rate_x_dir(wk, temp_a1);
            pl_down_vc(wk);
            pl_char_set(wk, 0, 0x3E);
        }
    }
    pl_char_move(wk);
}

void pl_mv0C1(PLW *wk);
void pl_mv0C1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->unk_1D2 = 0;
        wk->unk_1D3 = 0;
        wk->unk_190[2] = 0;
        wk->unk_1B7 = 0;
        wk->unk_141 = 0;
        wk->unk_140 = 0;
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
    wk->atck_btn = ((s16) wk->lever & 0xF) | ((s16) wk->atck_btn | (s16) wk->lever_trg);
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
        if (wk->unk_157 == 0) {
            temp_s2 = wk->unk_159;
            if (wk->unk_1B7 == 0) {
                pl_to_normal(wk);
            } else {
                pl_to_sit(wk);
            }
            wk->unk_159 = temp_s2;
            pl_special_ck(wk);
            temp_v0 = wk->unk_006;
            if (temp_v0 != 0) {
                pl_move0_tbl[temp_v0](wk);
                return;
            }
            wk->atck_btn = temp_s0;
            if (pl_turn_ck(wk) == 1) {
                pl_turn_set(wk);
                return;
            }
            if (wk->unk_549 != 0) {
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
        if (wk->unk_549 == 0) {
            pl_special_ck(wk);
            temp_a1 = wk->unk_006;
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
            if (wk->unk_549 == 0) {
                if (pl_atck_ck(wk) == 1) {
                    sake_atck_set(wk);
                }
            } else if ((u32) (Rnd() & 0x3F) < (u8) wk->unk_1DD) {
                sake_atck_set(wk);
            }
        }
    }
}

void pl_mv0E2();
void pl_mv0E2(PLW *wk) {
    s16 temp_v1;

    wk->unk_14F[0] = 3;
    if (wk->unk_549 != 0) {
        pl_mv0E3_exit_set();
        return;
    }
    if (wk->lever & 0x110) {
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
        if (arg0->unk_549 != 0) {
            if (em_guard_ck(arg0) == 1) {
                em_guard_set(arg0);
                return;
            }
            if (arg0->unk_1B7 == 0) {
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
        if (!(arg0->lever & 2)) {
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
    if (wk->unk_157 == 0) {
        wk->dir = (s8) wk->opp_dir;
        pl_char_set(wk, 0, 0x43);
        return;
    }
    pl_char_set(wk, 0, 0x44);
}

M2C_UNK pl_oricom_ef(PLW *, M2C_UNK, M2C_UNK);
void pl_mv0F1();
void pl_mv0F1(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->unk_1A4 = 1;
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
        if (wk->unk_157 == 0) {
            pl_to_normal(wk);
        } else {
            pl_to_ochi(wk);
            wk->step = 1;
        }
        wk->unk_1A3[1] = 0;
        wk->unk_252[3] = 0xE;
        temp_s0->unk_14E = 6;
        super_calc(wk, 0x48);
        ef_zanzo_set(wk, 5);
        wk->unk_15A = wk->unk_1E2;
        wk->unk_23A = 3;
    }
}

void pl_mv10();
void pl_mv10(PLW *wk) {
    wk->unk_1DE[0] = 1;
    if (wk->unk_001 == 0xE) {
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
        wk->unk_208 = 0x384;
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
        pl_char_set(wk, 0, 0x46);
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
    if (arg0->unk_157 == 0) {
        if (hit_back_sub(arg0, 1) == 1) {
            if (arg0->unk_549 != 0) {
                arg0->unk_491 = 0;
                arg0->unk_492 = 0;
                arg0->unk_493 = 0;
                arg0->unk_190[2] = 0;
                arg0->unk_140 = 0;
                if (M2C_FIELD(arg0, u16 *, 0x496) != 0) {
                    enemy_reset(arg0);
                }
                if (em_guard_ck(arg0) == 1) {
                    em_guard_set(arg0);
                } else if (arg0->unk_1B7 == 0) {
                    pl_to_normal(arg0);
                } else {
                    pl_to_sit(arg0);
                }
                return;
            }
            if (arg0->unk_1B7 == 0) {
                pl_to_normal(arg0);
            } else {
                pl_to_sit(arg0);
            }
            pl_special_ck(arg0);
            temp_v0 = arg0->unk_006;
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
        if (arg0->unk_549 == 0) {
            pl_special_ck(arg0);
            temp_a1 = arg0->unk_006;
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
    wk->unk_140 = 0;
    wk->step += 1;
    ef_zanzo_set((s32) wk, 0xA);
    wk->unk_14F[0] = 0x1B;
    pl_escape_vc(wk);
    pl_char_set(wk, 0, 0x1E);
}

void pl_mv131(PLW *wk) {
    wk->opp->unk_19B[1] = 1;
    rate_escape0();
}

extern void (*pl_move1_jmp__2254[])();
void pl_move1();
void pl_move1(PLW *wk) {
    pl_move1_jmp__2254[wk->unk_006](wk);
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
    if (wk->unk_001 == 8) {
        wk->unk_3C2[0] = 1;
        wk->unk_3C2[1] = 1;
    }
    pl_dm_to_clr(wk);
    temp_v1 = wk->unk_187;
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
    pl_char_set(wk, 1, (s32) *((u8 *)damage_tbl + wk->unk_187));
    if ((wk->hitstop == 0) && (wk->unk_14E == 0)) {
        pl_dm_init1(wk);
    }
}

void dm_seiou();
void dm_seiou(PLW *wk) {
    wk->unk_186[0] = 0;
    dm_chr_dir_set();
    pl_char_set(wk, 1, 3);
    if ((wk->hitstop == 0) && (wk->unk_14E == 0)) {
        pl_dm_init1(wk);
    }
}

void dm_tobi();
void dm_tobi(PLW *wk) {
    wk->unk_195 = 0;
    if (wk->unk_144 < 0) {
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
    arg0->unk_157 = -1;
    arg0->unk_183 += 1;
    if (land_pos_ck(arg0) == 1) {
        land_pos_set(arg0);
    }
    pl_char_set(arg0, 1, (s32) *((u8 *)damage_tbl + arg0->unk_187));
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
    wk->unk_157 = -1;
    if ((s32) (u8) wk->unk_18B > 0xF) {
        dm_down_init();
        return;
    }
    if (land_pos_ck(wk) == 1) {
        land_pos_set(wk);
    }
    wk->unk_183 += 1;
    pl_char_set(wk, 1, (s32) *((u8 *)dm_down0_tbl + (u8) wk->unk_18B));
}

void dm_vec0();
void dm_vec0(PLW *wk) {
    wk->unk_186[0] = 4;
    wk->unk_157 = -1;
    if (land_pos_ck(wk) == 1) {
        land_pos_set(wk);
    }
    wk->unk_183 += 1;
    pl_char_set(wk, 1, 0x24);
}

void dm_vec1();
void dm_vec1(PLW *wk) {
    wk->unk_186[0] = 4;
    wk->unk_157 = -1;
    if (land_pos_ck(wk) == 1) {
        land_pos_set(wk);
    }
    wk->unk_183 += 1;
    pl_char_set(wk, 1, 0x25);
}

void dm_vec2();
void dm_vec2(PLW *wk) {
    wk->unk_186[0] = 4;
    wk->unk_157 = -1;
    if (land_pos_ck(wk) == 1) {
        land_pos_set(wk);
    }
    wk->unk_183 += 1;
    pl_char_set(wk, 1, 0x27);
}

void dm_vec3();
void dm_vec3(PLW *wk) {
    wk->unk_186[0] = 4;
    wk->unk_157 = -1;
    if (land_pos_ck(wk) == 1) {
        land_pos_set(wk);
    }
    wk->unk_183 += 1;
    pl_char_set(wk, 1, 0x29);
}

void dm_vec4();
void dm_vec4(PLW *wk) {
    wk->unk_186[0] = 4;
    wk->unk_157 = -1;
    if (land_pos_ck(wk) == 1) {
        land_pos_set(wk);
    }
    wk->unk_183 += 1;
    pl_char_set(wk, 1, 0x2A);
}

void dm_land();
void dm_land(PLW *wk) {
    wk->unk_186[0] = 0;
    wk->unk_157 = 0;
    land_pos_set(wk);
    dm_chr_dir_set(wk);
    pl_char_set(wk, 1, (s32) damage_tbl[wk->unk_187]);
    if ((wk->hitstop == 0) && (wk->unk_14E == 0)) {
        pl_dm_init1(wk);
    }
}

void dm_nage(PLW *wk) {
    dm_down();
}

void fire_set(PLW *a0) {
    a0->unk_195 = 1;
    ef_fire_set(a0, (void *)1);
}

void elec_set(PLW *a0) {
    a0->unk_195 = 3;
    ef_fire_set(a0, (void *)3);
}

void psyco_set(PLW *a0) {
    a0->unk_195 = 2;
    ef_fire_set(a0, (void *)2);
}

void poison_set(PLW *a0) {
    a0->unk_195 = 4;
    ef_fire_set(a0, (void *)3);
}

extern u8 damage_tbl[];
void dm_fire();
void dm_fire(PLW *wk) {
    wk->unk_186[0] = 0;
    dm_chr_dir_set();
    pl_char_set(wk, 1, (s32) *((u8 *)damage_tbl + wk->unk_187));
    fire_set(wk);
    if ((wk->hitstop == 0) && (wk->unk_14E == 0)) {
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
    pl_char_set(wk, 1, (s32) *((u8 *)damage_tbl + wk->unk_187));
    psyco_set(wk);
    if ((wk->hitstop == 0) && (wk->unk_14E == 0)) {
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
    pl_char_set(wk, 1, (s32) *((u8 *)damage_tbl + wk->unk_187));
    elec_set(wk);
    if ((wk->hitstop == 0) && (wk->unk_14E == 0)) {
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
    pl_char_set(wk, 1, (s32) *((u8 *)damage_tbl + wk->unk_187));
    poison_set(wk);
    if ((wk->hitstop == 0) && (wk->unk_14E == 0)) {
        pl_dm_init1(wk);
    }
}

void dm_poison();
void dm_poison(PLW *wk) {
    wk->unk_186[0] = 9;
    dm_chr_dir_set();
    pl_char_set(wk, 1, (s32) damage_tbl[wk->unk_187]);
    psyco_set(wk);
    if ((wk->hitstop == 0) && (wk->unk_14E == 0)) {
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
    wk->unk_195 = 0;
    dm_chr_dir_set();
    wk->hitstop = 0;
    wk->unk_14E = 0;
    wk->unk_140 = 1;
    pl_char_set(wk, 1, 0x2F);
}

extern u8 damage_tbl[];
void dm_sleep();
void dm_sleep(PLW *wk) {
    wk->unk_186[0] = 7;
    wk->unk_157 = 0;
    if (wk->unk_144 > 0) {
        wk->unk_1D4[0] = 1;
    }
    pl_char_set(wk, 1, (s32) *((u8 *)damage_tbl + wk->unk_187));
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
    wk->unk_195 = 0;
    if ((temp_a1->unk_004 == 1) && (temp_a1->unk_005 == 1)) {
        wk->unk_187 = 0xD;
        wk->unk_1D2 = 1;
        dm_tobi(wk);
        return;
    }
    wk->unk_157 = 0;
    if ((s32) (u16) wk->hit_dist[0] < (s32) (u16) wk->hit_dist[1]) {
        pl_char_set(wk, 1, 3);
        return;
    }
    pl_char_set(wk, 1, 6);
}

void dm_grd_piyo();
void dm_grd_init(PLW *wk) {
    PLW *temp_s1;

    temp_s1 = wk->opp;
    wk->step = 2;
    dm_chr_dir_set();
    if (wk->unk_157 == 0) {
        wk->unk_186[0] = 1;
        wk->timer = 0;
        wk->timer2 = 0;
        if (wk->unk_1A9 < 0) {
            dm_grd_piyo(wk);
            return;
        }
        if (wk->unk_549 == 0) {
            if (wk->unk_1B7 == 0) {
                pl_char_set(wk, 1, 0xC);
                return;
            }
            pl_char_set(wk, 1, 0xF);
            return;
        }
        if ((u8) temp_s1->unk_196[2] != 0) {
            wk->unk_1B7 = 1;
            pl_char_set(wk, 1, 0xF);
        } else if ((temp_s1->unk_157 != 0) || (temp_s1->unk_1B7 == 0)) {
            wk->unk_1B7 = 0;
            pl_char_set(wk, 1, 0xC);
        } else {
            wk->unk_1B7 = 1;
            pl_char_set(wk, 1, 0xF);
        }
        if ((wk->hitstop == 0) && (wk->unk_14E == 0)) {
            pl_dm_init1(wk);
        }
    } else {
        wk->unk_186[0] = 2;
        wk->unk_157 = -1;
        wk->unk_190[0] = 0xA;
        if (wk->unk_1A9 < 0) {
            dm_grd_piyo(wk);
            return;
        }
        pl_char_set(wk, 1, 0x12);
        if ((wk->hitstop == 0) && (wk->unk_14E == 0)) {
            pl_dm_init1(wk);
        }
    }
}

void dm_grd_piyo(PLW *wk) {
    gc_init(wk);
    wk->unk_19E[0] = 0;
    wk->unk_20A = 0;
    wk->unk_1A2 = 0x3C;
    wk->timer = 0;
    if (wk->unk_157 != 0) {
        pl_char_set(wk, 1, 0x12);
        return;
    }
    if (wk->unk_1B7 == 0) {
        pl_char_set(wk, 1, 0xC);
        return;
    }
    pl_char_set(wk, 1, 0xF);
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
    temp_v1_2 = wk->unk_14E;
    if (temp_v1_2 > 0) {
        wk->unk_14E = temp_v1_2 - 1;
    }
    temp_a2 = wk->hitstop;
    if ((temp_a2 <= 0) && (wk->unk_14E <= 0)) {
        wk->unk_006 += 1;
        wk->step = 0;
        wk->hitstop = 0;
        wk->unk_14E = 0;
        pl_move1_move(wk);
        return;
    }
    temp_a1 = wk->unk_186[0];
    if (temp_a1 != 1) {
        p->unk_20c = *(s16 *)(pl_yure_tbl + (temp_a2 * 2));
        if (wk->unk_185 == 0) {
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
        temp_v1_2 = wk->unk_14E - 1;
        wk->unk_14E = temp_v1_2;
        if ((s8) temp_v1_2 < 0) {
            wk->unk_006 += 1;
            wk->step = 0;
            wk->hitstop = 0;
            wk->unk_14E = 0;
            pl_move1_move(wk);
            return;
        }
    }
    if (wk->hitstop < 0) {
        wk->hitstop = 0;
    }
    if (wk->unk_14E < 0) {
        wk->unk_14E = 0;
    }
    temp_a1 = (u8) wk->unk_186[0];
    if (temp_a1 != 1) {
        fa_wk_20C->v = (s16) (((s16 *)pl_yure_tbl)[wk->hitstop]);
        if (wk->unk_185 == 0) {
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
    if ((temp_a1 != 0) || (wk->unk_14E != 0)) {
        temp_v1 = wk->unk_14E;
        if (temp_v1 != 0) {
            wk->unk_14E = temp_v1 - 1;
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
        if (arg0->unk_187 == 0x31) {
            if (arg0->unk_144 < 0) {
                arg0->step = 3;
                pl_char_set(arg0, 1, 0x30);
            } else {
                dm_kuzure(arg0, 1);
            }
            return;
        }
        arg0->unk_195 = 0;
        if (arg0->pos_y != arg0->ground_y) {
            arg0->unk_004 = 1;
            arg0->unk_005 = 1;
            arg0->unk_006 = 1;
            arg0->step = 0;
            arg0->unk_187 = 0xD;
            dm_down0(arg0, 1);
            return;
        }
        arg0->step += 1;
        return;
    }
    if ((arg0->unk_144 < 0) && (arg0->unk_187 == 0x22)) {
        arg0->step = 3;
        pl_char_set(arg0, 1, 0x30);
    }
}

void pl_sleep_set();
void pl_dm02();
void pl_dm02(PLW *wk) {
    if (wk->unk_144 < 0) {
        pl_sleep_set(wk);
        return;
    }
    move1_exit_set();
    wk->unk_1D2 = 0;
    wk->unk_1D3 = 0;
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
    wk->unk_195 = 0;
    if (wk->unk_1A2 == 0) {
        pl_dm11(wk);
        return;
    }
    wk->step = 3;
    wk->unk_1DE[0] = 1;
    if (wk->unk_1B7 == 0) {
        pl_char_set(wk, 1, 0x2B);
    } else {
        pl_char_set(wk, 1, 0x2C);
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
        wk->dir = ((s8) wk->unk_185 ^ 1) & 1;
        pl_dm12(wk, 1);
        return;
    }
    if (wk->unk_144 < 0) {
        pl_char_move(wk);
        return;
    }
    if (wk->unk_1A2 != 0) {
        pl_char_move(wk);
        return;
    }
    if (wk->unk_549 != 0) {
        if ((u8) temp_s1->unk_196[2] != 0) {
            wk->unk_1B7 = 1;
            pl_char_set(wk, 1, 0xF);
            return;
        }
        if ((temp_s1->unk_157 != 0) || (temp_s1->unk_1B7 == 0)) {
            wk->unk_1B7 = 0;
            pl_char_set(wk, 1, 0xC);
            return;
        }
        wk->unk_1B7 = 1;
        pl_char_set(wk, 1, 0xF);
        return;
    }
    temp_v1 = wk->lever2;
    if (!(temp_v1 & 8)) {
        pl_char_move(wk);
        return;
    }
    if (!(temp_v1 & 2)) {
        wk->unk_1B7 = 0;
        pl_char_set(wk, 1, 0xC);
        return;
    }
    wk->unk_1B7 = 1;
    pl_char_set(wk, 1, 0xF);
}

void pl_dm12();
void pl_dm12(PLW *wk) {
    if (wk->unk_144 < 0) {
        pl_sleep_set(wk);
        return;
    }
    move1_exit_set();
    wk->unk_1D2 = 0;
    wk->unk_1D3 = 0;
}

void pl_dm13();
void pl_dm13(PLW *wk) {
    if (wk->unk_1A2 == 0) {
        wk->step = 2;
        wk->hb_step = 0xA;
        return;
    }
    pl_char_move(wk);
}

void pl_dm14();
void pl_dm14(PLW *wk) {
    if (wk->unk_1A2 == 0) {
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

    temp_a2 = wk->unk_548;
    temp_a3 = wk->opp;
    temp_a1 = hit_keeper[temp_a2];
    wk->step += 1;
    wk->unk_195 = 0;
    wk->unk_022 = -1;
    wk->unk_157 = -1;
    if (wk->unk_1A2 == 0) {
        if (temp_a1->kind == 0) {
            temp_v1 = temp_a3->unk_142;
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
    pl_char_set(wk, 1, 0x2D);
    pl_dm23(wk);
}

void pl_dm22();
void pl_dm21(PLW *wk) {
    wk->unk_1D3 = 0;
    if ((u8) wk->unk_1E0 != 0) {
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
            wk->unk_004 = 1;
            wk->unk_005 = 0;
            wk->unk_006 = 3;
            wk->step = 2;
            land_pos_set(wk);
            wk->unk_157 = 0;
            wk->unk_1AF = 0;
            if (wk->unk_159 == 0) {
                pl_char_set(wk, 0, 0x11);
            } else {
                pl_char_set(wk, 0, 0x11);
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
            wk->unk_157 = 0;
            wk->unk_1AF = 0;
            wk->unk_1B7 = 1;
            wk->unk_1A2 = 0x3C;
            wk->timer = 0;
            pl_char_set(wk, 1, 0x23);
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
    wk->unk_1AF = 0;
    wk->unk_1B7 = 0;
    wk->unk_1D3 = 0;
    wk->unk_195 = 0;
    dm_rate_set(wk, 0);
    wk->unk_157 = -1;
    wk->frm_time = 1;
    pl_dm31(wk);
}

void pl_dm31(PLW *wk) {
    pl_jump_sub();
    if ((land_pos_ck(wk) == 1) && (wk->vel_y < 0)) {
        land_pos_set(wk);
        move1_exit_set(wk);
        wk->unk_1D2 = 0;
        wk->unk_1D3 = 0;
        wk->unk_190[2] = 0;
        wk->unk_157 = 0;
        pl_land_sd(wk);
    }
    if (wk->vel_y < 0) {
        wk->unk_140 = 1;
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
    wk->unk_1AF = 0;
    wk->unk_1B7 = 0;
    wk->unk_1D3 = 0;
    dm_rate_set(wk, 0);
    wk->unk_157 = -1;
    if (wk->unk_19A != 0) {
        if (wk->unk_144 >= 0) {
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
            wk->unk_1D2 = 0;
            wk->unk_1D3 = 0;
            wk->unk_190[2] = 0;
            wk->unk_195 = 0;
            wk->unk_157 = 0;
            if (wk->unk_144 > 0) {
                wk->unk_1D4[0] = 1;
            }
            pl_dm0_sd(wk);
            ef_gr_hit_set(wk, 0, 0);
            cam_shake_set(0U);
            pl_down1_sd(wk);
            pl_char_set(wk, 1, 0x14);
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
        arg0->unk_157 = -1;
        dm_rate_set(arg0, 1);
        pl_char_set(arg0, 1, 0x15);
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
            if ((wk->unk_144 >= 0) && (wk->unk_19A == 0) && (wk->unk_1E4[3] == 1)) {
                { struct LocalSys { s8 all[0x202]; } *sys = (void *)Sys; s8 idx = wk->unk_548; temp_v0 = sys->all[idx + 0x182]; }
                switch (temp_v0) {
                case 1:
                case 2:
                    break;
                case 0:
                    if (wk->unk_549 == 0) {
                        temp_a0 = wk->lever;
                        if (((temp_a0 & 0x300) == 0x300) || ((temp_a0 & 0x500) == 0x500) || ((temp_a0 & 0x600) == 0x600)) {
                            wk->unk_1B0 += 0xF;
                            ef_zanzo_set((s32) wk, 4);
                        }
                    } else if (((u32) (Rnd() & 0x3F) < (u8) wk->unk_1DD) && !(Rnd() & 1)) {
                        wk->unk_1B0 += 0xF;
                        ef_zanzo_set((s32) wk, 4);
                    }
                    break;
                case 3:
                    wk->unk_1B0 += 0xF;
                    ef_zanzo_set((s32) wk, 4);
                    break;
                case 4:
                case 5:
                    if (Rnd() & 1) {
                        wk->unk_1B0 += 0xF;
                        ef_zanzo_set((s32) wk, 4);
                    }
                    break;
                }
            }
            wk->unk_1B0 += 8;
            land_pos_set(wk);
            wk->unk_157 = 0;
            pl_down2_sd(wk);
            pl_char_set(wk, 1, 0x16);
        }
    }
    pl_char_move(wk);
}

void pl_dm44();
void pl_dm44(PLW *wk) {
    s8 temp_v0;

    temp_v0 = wk->unk_1B0 - 1;
    wk->unk_1B0 = temp_v0;
    if ((s8) temp_v0 <= 0) {
        if (wk->unk_144 < 0) {
            pl_sleep_set();
            return;
        }
        wk->step += 1;
        wk->unk_1D4[0] = 0;
        pl_char_set(wk, 1, 0x19);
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
        if (wk->unk_19A != 0) {
            wk->unk_186[0] = 6;
            wk->step = 0;
            wk->unk_20A = 0;
            wk->unk_19E[0] = 0;
            wk->unk_19A = 0;
            wk->unk_1B7 = 0;
            wk->unk_183 = 0;
            wk->unk_140 = 0;
            wk->unk_1DE[0] = 1;
            wk->wait_timer = *(volatile s16 *)((u8 *)pl_piyori_tbl__2814 + ((Rnd() & 0xF) * 2));
            wk->wait_timer += *(volatile s16 *)((u8 *)pl_piyo_time_tbl + (wk->unk_001 * 2));
            pl_char_set(wk, 1, 0x1A);
            pl_piyo_sd(wk);
            temp_v1 = wk->unk_001;
            if ((temp_v1 == 0xF) || (temp_v1 == 0x1F) || ((u32) (temp_v1 - 0x2D) < 2U)) {
                if (wk->unk_549 != 0) {
                    move1_exit_set(wk);
                    wk->unk_1B7 = 0;
                    wk->unk_140 = 0;
                    wk->unk_1D2 = 0;
                    wk->unk_183 = 0;
                    wk->unk_1D3 = 0;
                    wk->unk_190[2] = 0;
                    wk->wait_timer = 0;
                    wk->unk_195 = 0;
                    pl_piyo_stop(wk);
                }
            }
        } else {
            move1_exit_set();
            wk->unk_1D2 = 0;
            wk->unk_1D3 = 0;
            wk->unk_190[2] = 0;
            wk->unk_1B7 = 0;
            wk->unk_140 = 0;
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
        wk->unk_157 = 0;
        wk->timer = 4;
        wk->unk_140 = 1;
        if (wk->vel_x < 0) {
            wk->dir = 1;
            wk->vel_x = -0x60000;
        } else {
            wk->dir = 0;
            wk->vel_x = 0x60000;
        }
        pl_char_set(wk, 1, 0x1F);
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
            if (wk->unk_144 < 0) {
                pl_sleep_set();
                return;
            }
            if (wk->unk_19A != 0) {
                wk->unk_186[0] = 4;
                wk->step = 5;
                pl_char_set(wk, 1, 0x19);
                return;
            }
            move1_exit_set();
            wk->unk_1D2 = 0;
            wk->unk_1D3 = 0;
            wk->unk_190[2] = 0;
            dm_chr_dir_set(wk);
            wk->unk_1B7 = 1;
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
        arg0->unk_1D2 = 0;
        arg0->unk_183 = 0;
        arg0->unk_1D3 = 0;
        arg0->unk_190[2] = 0;
        arg0->wait_timer = 0;
        arg0->unk_195 = 0;
        pl_piyo_stop(arg0);
        return;
    }
    pl_char_move(arg0);
}

s32 lever_gacha_ck(PLW *arg0) {
    u8 var_v1;

    var_v1 = 0;
    if (arg0->lever_chg & 0xF) {
        var_v1 += 2;
    }
    if (arg0->lever_trg & 0x770) {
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
    if ((wk->unk_19A != 0) && (wk->unk_144 >= 0)) {
        ef_piyo_set(wk);
    }
}

void pl_dm71();
void pl_dm71(PLW *wk) {
    s16 temp_v0;

    temp_v0 = wk->timer - 1;
    wk->timer = temp_v0;
    if ((s16) temp_v0 == 0) {
        if (wk->unk_144 >= 0) {
            land_pos_set(wk);
            wk->unk_186[0] = 4;
            if (wk->unk_19A == 0) {
                wk->step = 4;
                wk->unk_1B0 += 8;
                pl_char_set(wk, 1, 0x1B);
                return;
            }
            wk->step = 5;
            pl_char_set(wk, 1, 0x19);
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
        wk->unk_1D2 = 0;
        wk->unk_183 = 0;
        wk->unk_1D3 = 0;
        wk->unk_190[2] = 0;
        wk->wait_timer = 0;
        wk->unk_195 = 0;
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
    if (wk->unk_549 != 0) {
        wk->unk_1DA[1] = 2;
        if ((u32) (Rnd() & 0x3F) < (u8) wk->unk_1DD) {
            wk->timer -= 3;
        }
        if ((u32) (Rnd() & 0x3F) < (u8) wk->unk_1DD) {
            wk->timer = wk->timer - 1;
            goto block_10;
        }
    } else if (wk->lever_chg != 0) {
        wk->unk_1DA[1] = 2;
        if (wk->lever_chg & 0xF) {
            wk->timer -= 3;
        }
        if (wk->lever_chg & 0x770) {
            wk->timer = wk->timer - 1;
block_10:;
        }
    }
    temp_v0 = wk->timer - 1;
    wk->timer = temp_v0;
    if ((s16) temp_v0 <= 0) {
        wk->timer = 0x3C;
        catch_dm_calc(temp_s0, (s32) (u8) wk->unk_189[0]);
        if ((Sys->unk_136 != 0) && (wk->unk_144 < 0)) {
            wk->unk_144 = 0;
        }
        if ((wk->unk_144 < 0) || (Sys->unk_13B != 0) || (pl_win_ck(wk) == 1) || (temp_v0_2 = wk->timer2 - 1, wk->timer2 = temp_v0_2, ((s16) temp_v0_2 == 0))) {
            if (wk->unk_144 < 0) {
                wk->unk_144 = -1;
            }
            wk->unk_14B = 0;
            wk->unk_195 = 0;
            wk->unk_004 = 1;
            wk->unk_005 = 1;
            wk->unk_006 = 1;
            wk->step = 0;
            wk->unk_187 = 0x18;
            dm_down0(wk);
        }
    }
    pl_char_move(wk);
}

void move1_exit_set(PLW *wk) {
    wk->unk_004 = 1;
    wk->unk_005 = 1;
    wk->unk_006 = 2;
    wk->step = 0;
    wk->unk_1A6 = 1;
}

void vit_rcv_time_set(PLW *wk);
void pl_move1_exit(PLW *arg0);
void pl_move1_exit(PLW *arg0) {
    arg0->unk_190[0] = 6;
    arg0->unk_195 = 0;
    arg0->unk_18C[0] = 0;
    arg0->unk_184 = 0;
    arg0->hitstop = 0;
    arg0->unk_14E = 0;
    arg0->unk_1FA = 0;
    arg0->unk_140 = 0;
    arg0->unk_18F = 0;
    arg0->unk_190[2] = 0;
    arg0->unk_19A = 0;
    arg0->unk_14B = 0;
    dm_chr_dir_set();
    vit_rcv_time_set(arg0);
    auto_grd_time_set(arg0);
    land_pos_set(arg0);
    pl_to_clr(arg0);
    if (arg0->unk_549 != 0) {
        arg0->unk_491 = 0;
        arg0->unk_492 = 0;
        arg0->unk_493 = 0;
        arg0->unk_190[2] = 0;
        arg0->unk_140 = 0;
        arg0->unk_1A6 = 0;
        if (M2C_FIELD(arg0, u16 *, 0x496) != 0) {
            enemy_reset(arg0);
        }
        if (em_guard_ck(arg0) == 1) {
            em_guard_set(arg0);
        } else if (arg0->unk_1B7 == 0) {
            pl_to_normal(arg0);
        } else {
            pl_to_sit(arg0);
        }
        return;
    }
    arg0->unk_1A6 = 1;
    if (pl_escape_ck(arg0) == 1) {
        pl_escape_set(arg0);
        return;
    }
    if (sp_gauge_up_ck(arg0) == 1) {
        sp_gauge_up_set((s32) arg0);
        return;
    }
    arg0->unk_1A6 = 0;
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
    if (!(arg0->lever & 2)) {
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
    s32 *v = dm_vector_tbl[(dm_bound_tbl + kind)[(u8)wk->unk_18B * 2]];

    if (wk->unk_185 == 0) {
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
    pl_char_set(wk, 1, 0x1B);
}

void sleep_param_set(PLW *wk) {
    wk->unk_004 = 1;
    wk->unk_005 = 6;
    wk->unk_006 = 0;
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
    hk = hit_keeper[wk->unk_548];

    wk->unk_1D3 = 0;
    x = *(s16 *)((u8 *)hit_back_tbl[hit_back_kind[(s8)(a + wk->unk_188 * 2)]] + wk->hb_step * 2);
    if (em->unk_15A != 0 && em->unk_157 == 0 && hk->kind == 0 && x >= 0) {
        x = x / 2;
    }
    if (x >= 0) {
        if (x != 0 && !(wk->hb_step & 3) && wk->unk_157 == 0) {
            ef_back_dust_set(wk);
        }
        wk->hb_step++;
        wk->unk_1D3 = 1;
        if (wk->unk_185 == 0) {
            x = -x;
        }
        if (wk->unk_144 < 0) {
            x = x * 2;
        }
        if (wk->unk_1FA == 0) {
            wk->pos_x += x;
        } else {
            wk->unk_1FA--;
        }
        return 0;
    }
    return 1;
}

void pl_dm_to_clr(PLW *wk) {
    if (wk->unk_15A != 0) {
        wk->unk_1E2 = wk->unk_15A / 2;
        wk->unk_15A = 0;
    }
    wk->alpha = 1.0f;
    vit_rcv_time_set(wk);
    wk->unk_1AF = 0;
    wk->unk_1D3 = 0;
    wk->hb_step = 0;
    wk->unk_1FA = 0;
    wk->unk_196[1] = 0;
    wk->unk_196[2] = 0;
    if (wk->unk_240[9] == 0) {
        wk->unk_140 = 0;
        wk->unk_141 = 0;
        wk->unk_14F[0] = 0;
        wk->unk_252[3] = 0;
    }
    wk->unk_240[9] = 0;
    wk->unk_1A3[2] = 0;
    wk->unk_1B1[1] = 0;
    wk->unk_190[3] = 0;
    wk->unk_14C = 0;
    wk->unk_1B1[0] = 0;
    wk->unk_19E[2] = 0;
    wk->vel_x = 0;
    wk->vel_y = 0;
    wk->acc_x = 0;
    wk->acc_y = 0;
    wk->unk_1DE[1] = 0;
    wk->unk_1A2 = 0;
    wk->unk_1A1 = 0;
    wk->unk_1AE = 0;
    wk->unk_1EE[7] = 0;
    wk->unk_18C[1] = 0;
    wk->atck_btn = 0;
    wk->unk_1EE[6] = 0;
    wk->unk_1FB = 0;
    wk->unk_240[5] = 0;
    wk->unk_240[4] = 0;
    wk->unk_17C[1] = 0;
    if (wk->unk_001 == 5) {
        wk->unk_3C2[1] = 0;
    }
}

extern void (*pl_mv02_jmp__3064[])();
void pl_move2();
void pl_move2(PLW *wk) {
    pl_mv02_jmp__3064[wk->unk_006](wk);
    if (wk->unk_15E == 0) {
        pl_range_ck(wk);
    }
}

void pl_move23();
void pl_move20();
void pl_move20(PLW *wk) {
    if ((u8) wk->unk_1F8[0] == 0) {
        wk->unk_006 += 1;
        if (wk->unk_1DA[2] == 0) {
            wk->timer = 3;
            pl_char_set(wk, 0, 0x36);
        } else {
            wk->timer = 5;
            pl_char_set(wk, 0, 0x37);
        }
        pl_move21(wk);
        return;
    }
    wk->unk_006 = 3;
    wk->unk_1DE[0] = 1;
    pl_catch_sd(wk);
    wk->unk_142 = 0;
    pl_move23(wk);
}

void pl_move21(PLW *wk) {
    s16 temp_v0;

    temp_v0 = wk->timer - 1;
    wk->timer = temp_v0;
    if ((s16) temp_v0 <= 0) {
        wk->unk_006 += 1;
        if (wk->unk_1DA[2] == 0) {
            if (catch_check(wk, (s32) (u8) wk->unk_1B9[0]) == 1) {
                wk->unk_006 = 3;
                nage_dir_set(wk);
                wk->unk_142 = 0;
                pl_move23(wk);
                return;
            }
            pl_suka_vc(wk);
            pl_char_set(wk, 0, 0x38);
            return;
        }
        if (catch_check(wk, (s32) (u8) wk->unk_1B9[1]) == 1) {
            wk->unk_006 = 3;
            nage_dir_set(wk);
            wk->unk_142 = 0;
            pl_move23(wk);
            return;
        }
        pl_suka_vc(wk);
        pl_char_set(wk, 0, 0x39);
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
    pl_move2_jmp[wk->unk_001]();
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
    if (wk->unk_549 == 0) {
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
    wk->unk_140 = 0;
    wk->unk_141 = 0;
    wk->unk_14F[0] = 0;
    wk->unk_195 = 0;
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
    if ((wk->unk_1DE[0] == 0) && (wk->unk_144 >= 0) && (temp_v1 = wk->timer, (temp_v1 != 0)) && (wk->timer = temp_v1 - 1, ((u8) temp_a1->unk_1F8[0] == 0)) && (temp_a1->unk_004 == 1) && (temp_a1->unk_005 == 2)) {
        if (wk->unk_549 == 0) {
            if ((wk->lever & 0xC) && (wk->lever_trg & 0x440)) {
                pl_ukemi_set(wk);
            }
        } else if ((wk->timer == 1) && ((u32) (Rnd() & 0x3F) < (u8) wk->unk_1DD)) {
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
        wk->unk_1D2 = 0;
        wk->unk_183 = 0;
        wk->unk_1D3 = 0;
        wk->unk_190[2] = 0;
        wk->wait_timer = 0;
        wk->unk_195 = 0;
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
    wk->unk_184 = 0;
    temp_s0->unk_184 = 0;
    wk->unk_004 = 1;
    wk->unk_005 = 3;
    wk->unk_006 = 0;
    wk->step = 2;
    temp_s0->unk_004 = 1;
    temp_s0->unk_005 = 3;
    temp_s0->unk_006 = 0;
    temp_s0->step = 2;
    wk->unk_157 = 0;
    temp_s0->unk_157 = 0;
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
    wk->unk_0AC = 0;
    temp_s0->unk_0AC = 0;
    pl_char_set(wk, 0, 0x34);
    pl_char_set(temp_s0, 0, 0x35);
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
    pl_mv04_jmp__3177[wk->unk_006]();
}

void pl_move40();
void pl_move40(PLW *wk) {
    wk->unk_006 += 1;
    wk->timer = 0xA;
    if ((wk->unk_1E9 == 1) && (wk->unk_15A != 0)) {
        wk->unk_1E2 = 0;
        wk->unk_15A = 0;
    }
    if (wk->unk_1E9 == 4) {
        wk->unk_208 = 0;
    }
    if ((wk->unk_1E9 == 5) && (wk->unk_208 != 0)) {
        wk->unk_208 = 0;
        wk->unk_1E2 = 0;
    }
    if (wk->unk_1E9 == 3) {
        wk->unk_1E2 = 0;
        wk->unk_208 = 0;
        wk->unk_556 = 0;
    }
    pl_char_move(wk);
}

void pl_move41();
void pl_move41(PLW *wk) {
    s16 temp_v0;

    temp_v0 = wk->timer - 1;
    wk->timer = temp_v0;
    if ((s16) temp_v0 == 0) {
        wk->unk_006 += 1;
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
        wk->unk_006 += 1;
    }
    pl_move4_jmp[wk->unk_001]();
}

void pl_move43();
void pl_move43(PLW *wk) {
    s8 temp_v1;
    PLW *hp_opp = wk->opp;

    if ((wk->unk_549 == 0) && (wk->lever_trg & 0x770)) {
        temp_v1 = hp_opp->unk_005;
        if (temp_v1 != 4) {
            if ((u32) (temp_v1 - 5) < 2U) {
                goto block_5;
            }
        } else {
block_5:
            score_wait_set(wk);
        }
    }
    pl_move4_jmp[wk->unk_001](wk);
}

extern void (*pl_move5_jmp[])();
void pl_move5();
void pl_move5(PLW *wk) {
    pl_move5_jmp[wk->unk_001]();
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
    if ((wk->unk_1E9 == 1) && (wk->unk_15A != 0)) {
        wk->unk_1E2 = 0;
        wk->unk_15A = 0;
    }
    if (wk->unk_1E9 == 4) {
        wk->unk_208 = 0;
    }
    if ((wk->unk_1E9 == 5) && (wk->unk_208 != 0)) {
        wk->unk_208 = 0;
        wk->unk_1E2 = 0;
    }
    if (wk->unk_1E9 == 3) {
        wk->unk_1E2 = 0;
        wk->unk_208 = 0;
        wk->unk_556 = 0;
    }
    pl_char_set(wk, 0, 0);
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
        pl_char_set(wk, 0, 0x2B);
        return;
    }
    pl_char_set(wk, 0, 0x2A);
}

void plxx_lost3(PLW *wk) {
    score_wait_wait(wk);
}

extern void (*pl_move6_jmp__3265[2])();
void pl_move6();
void pl_move6(PLW *wk) {
    pl_move6_jmp__3265[wk->unk_006]();
}

void pl_move60();
void pl_move60(PLW *wk) {
    wk->unk_006 += 1;
    wk->timer = 0xA;
    if ((wk->unk_1E9 == 1) && (wk->unk_15A != 0)) {
        wk->unk_1E2 = 0;
        wk->unk_15A = 0;
    }
    if (wk->unk_1E9 == 4) {
        wk->unk_208 = 0;
    }
    if ((wk->unk_1E9 == 5) && (wk->unk_208 != 0)) {
        wk->unk_208 = 0;
        wk->unk_1E2 = 0;
    }
    if (wk->unk_1E9 == 3) {
        wk->unk_1E2 = 0;
        wk->unk_208 = 0;
        wk->unk_556 = 0;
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
        if (wk->unk_549 == 0) {
            temp_v1 = temp_s0->unk_005;
            if (((temp_v1 == 4) || ((u32) (temp_v1 - 5) < 2U)) && (wk->lever_trg & 0x770)) {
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
    pl_move7_jmp__3302[wk->unk_006]();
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
    wk->unk_006 += 1;
    temp_v1 = temp_a1->unk_001;
    if (((temp_v1 == 0x2E) || (temp_v1 == 0x2D)) && (temp_a1->unk_549 != 0)) {
        wk->unk_006 = 2;
        pl_move72(wk);
        return;
    }
    temp_v1_2 = wk->unk_549;
    if ((temp_v1_2 != 0) && (temp_a1->unk_549 != 0)) {
        wk->unk_006 = 2;
        pl_move72(wk);
    } else {
        temp_a2 = wk->unk_001;
        if (((temp_a2 == 0x2E) || (temp_a2 == 0x2D)) && (temp_v1_2 != 0)) {
            if ((Sys->unk_03B[0xB] == 1) || ((Sys->unk_03B[0x13] & 1) && (Sys->unk_03B[0xC6] != 0))) {
                wk->unk_006 = 2;
                pl_move72(wk);
            } else {
                pl_move7_jmp[temp_a2]();
            }
            return;
        }
        if (((temp_v1_2 == 0) && (wk->lever2 & 0x8000)) || ((temp_a1->unk_549 == 0) && (temp_a1->lever2 & 0x8000))) {
            wk->unk_006 = 2;
            pl_move72(wk);
        } else if ((Sys->unk_03B[0xB] == 1) || ((Sys->unk_03B[0x13] & 1) && (Sys->unk_03B[0xC6] != 0))) {
            wk->unk_006 = 2;
            pl_move72(wk);
        } else {
            pl_move7_jmp[temp_a2]();
        }
    }
}

extern void (*pl_move7_jmp[])();
void pl_move71();
void pl_move71(PLW *wk) {
    pl_move7_jmp[wk->unk_001]();
}

extern u8 pl_init_pos_tbl[];
void pl_move72(PLW *wk) {
    struct vec3 { f32 v[3]; };
    s8 i = wk->unk_548;
    *(struct vec3 *)((u8 *)wk + 0x3C) = *(struct vec3 *)(pl_init_pos_tbl + i * 0xC);
    wk->ground_y = wk->pos_y;
    pl_to_normal(wk);
}

s32 pl_turn_ck(void *arg0) {
    return M2C_FIELD(arg0, s8 *, 0xA4) != M2C_FIELD(arg0, u8 *, 0x1B6);
}

void pl_turn_set(PLW *wk) {
    wk->unk_004 = 1;
    wk->unk_005 = 0;
    wk->unk_006 = 4;
    wk->dir = (s8) wk->opp_dir;
    if (wk->unk_1B7 == 0) {
        wk->step = 0;
        pl_char_set(wk, 0, 0xA);
        return;
    }
    wk->step = 1;
    pl_char_set(wk, 0, 0xD);
}

s32 pl_sit_ck(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0x549) == 0) {
        if (M2C_FIELD(arg0, u16 *, 0x4F4) & 2) {
            return 1;
        }
    }
    return 0;
}

void pl_sit_set(PLW *wk) {
    wk->unk_004 = 1;
    wk->unk_005 = 0;
    wk->unk_006 = 1;
    wk->step = 0;
    pl_char_set(wk, 0, 7);
}

void pl_stand_set(PLW *wk) {
    wk->unk_004 = 1;
    wk->unk_005 = 0;
    wk->unk_006 = 1;
    wk->step = 2;
    pl_char_set(wk, 0, 4);
}

s32 pl_jump_ck(PLW *arg0) {
    if ((arg0->unk_549 == 0) || (Sys->unk_13E == 0) || (Sys->unk_032 == 0) || (Sys->unk_13B == 0)) {
        if (arg0->lever & 1) {
            return 1;
        }
    }
    return 0;
}

void pl_jump_set(PLW *arg0) {
    s16 var_v0;
    s8 temp_v1_2;
    u16 temp_v1;

    arg0->unk_004 = 1;
    arg0->unk_005 = 0;
    arg0->unk_006 = 3;
    arg0->unk_1B7 = 0;
    arg0->unk_190[0] = 8;
    arg0->atck_btn = 0;
    arg0->unk_153 = 0;
    arg0->unk_194 = 0;
    arg0->unk_1DE[1] = 0;
    if (arg0->unk_159 == 1) {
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
        s8 v = arg0->unk_001;
        if (v == 4 || v == 6 || v == 0x18) {
            arg0->wait_timer = 5;
        } else {
            arg0->wait_timer = 2;
        }
    }
    pl_char_set(arg0, 0, 0x10);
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
    arg0->unk_004 = 1;
    arg0->unk_005 = 0;
    arg0->unk_006 = 3;
    arg0->step = 2;
    arg0->unk_1B7 = 0;
    land_pos_set(arg0);
    arg0->unk_157 = 0;
    arg0->unk_1AF = 0;
    M2C_FIELD(arg0, s16 *, 0x204) = 0;
    arg0->unk_1DE[1] = 0;
    pl_com_clr((PLW *)&arg0->unk_258[0x10]);
    if (arg0->unk_159 == -1) {
        arg0->unk_159 = 0;
        arg0->wait_timer = 7;
        pl_char_set(arg0, 0, 0x11);
    } else {
        arg0->unk_159 = 0;
        arg0->wait_timer = 0;
        pl_char_set(arg0, 0, 0x11);
    }
    pl_to_clr(arg0);
}

s32 pl_nage_on(PLW *arg0);
s32 pl_nage_ck(PLW *arg0)
{
  s32 temp_v0;
  s32 temp_v1;
  u16 temp_a1;
  if (arg0->unk_549 != 0 || Sys->unk_13E != 0 || Sys->unk_13B != 0 || Sys->unk_032 != 0)
  {
    return 0;
  }
  if (arg0->unk_157 != 0)
  {
    temp_v0 = arg0->lever & 0xF;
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
    temp_v1 = arg0->lever & 0xF;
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
  if (arg0->unk_549 != 0 || Sys->unk_13E != 0 || Sys->unk_13B != 0 || Sys->unk_032 != 0)
    return 0;
  {
    if (arg0->unk_157 != 0)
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

    if (arg0->unk_157 == 0) {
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
            pl_char_set(arg0, 0, 0x3A);
            ok_catch(arg0);
            return 1;
        }
        goto block_13;
    }
    temp_a1_4 = (u8) arg0->unk_1B9[3];
    if ((temp_a1_4 != 0) && (jp_catch_check(arg0, (s32) temp_a1_4) == 1)) {
        pl_char_set(arg0, 0, 0x3B);
        ok_catch(arg0);
        return 1;
    }
block_13:
    return 0;
}


extern u8 pl_action_flag[2];

void pl_nage_set(PLW *wk) {
    pl_action_flag[wk->unk_548] = 1;
    wk->unk_004 = 1;
    wk->unk_005 = 2;
    wk->unk_006 = 0;
    wk->step = 0;
    wk->dir = (s8) wk->opp_dir;
    wk->disp_flags = 0;
    wk->alpha = 1.0f;
    super_add(wk, 5);
    if (wk->unk_157 == 0) {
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
    if (arg0->unk_549 == 0) {
        temp_a2 = arg0->lever_trg;
        if (temp_a2 & 0x770) {
            fa_arg0_204->v = temp_a2;
            return 1;
        }
        if ((arg0->unk_1EA[0] == 1) && (arg0->unk_004 == 1) && (arg0->unk_005 == 0) && (arg0->unk_006 == 5) && (fa_arg0_204->v & 0x770)) {
            fa_arg0_204->v = temp_a2;
            return 1;
        }
        if ((arg0->unk_1F2[1] == 1) && (arg0->unk_004 == 1) && (arg0->unk_005 == 0) && (arg0->unk_006 == 3) && (fa_arg0_204->v & 0x770)) {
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
    pl_action_flag[arg0->unk_548] = 1;
    cancel_time_set(arg0);
    arg0->unk_004 = 1;
    arg0->unk_005 = 0;
    arg0->unk_006 = 5;
    arg0->step = 0;
    if (arg0->unk_001 == 7) {
        pl_sd_stop(arg0);
    }
    arg0->unk_153 = 0;
    arg0->unk_194 = 0;
    arg0->unk_1AF = 1;
    arg0->dir = (s8) arg0->opp_dir;
    arg0->unk_196[2] = 0;
    arg0->unk_1FB = 0;
    arg0->unk_190[0] = 0;
    arg0->unk_14C = 0;
    arg0->disp_flags = 0;
    arg0->alpha = 1.0f;
    pl_atck_sub(arg0);
    if (pl_sit_ck(arg0) == 0) {
        arg0->unk_1B7 = 0;
        arg0->unk_1F8[0] = 0;
    } else {
        arg0->unk_1B7 = 1;
        arg0->unk_1F8[0] = 1;
    }
    pl_mv05(arg0);
}

void sake_atck_set(PLW *wk) {
    s8 temp_a2;
    u8 *temp_a1;

    temp_a2 = wk->unk_548;
    temp_a1 = &pl_action_flag[temp_a2];
    *temp_a1 = 1;
    wk->unk_004 = 1;
    wk->unk_005 = 0;
    wk->unk_006 = 0xE;
    wk->step = 4;
    if (wk->unk_001 == 7) {
        pl_sd_stop();
    }
    wk->unk_1AA[1] = 0;
    wk->unk_1DA[0] = 0;
    wk->unk_1B9[0x14] = 0;
    wk->unk_153 = 0;
    wk->unk_194 = 0;
    wk->unk_1AF = 1;
    wk->unk_14F[0] = 0;
    wk->dir = (s8) wk->opp_dir;
    wk->unk_196[2] = 0;
    wk->unk_1FB = 0;
    wk->unk_190[0] = 0;
    wk->unk_14C = 0;
    wk->disp_flags = 0;
    wk->alpha = 1.0f;
    pl_atck_sub(wk);
    wk->unk_1B7 = 0;
    wk->unk_1F8[0] = 0;
    wk->unk_142 = 2;
    if (wk->unk_549 == 0) {
        if (wk->lever_trg & 0x700) {
            pl_char_set(wk, 0, 0x47);
        } else {
            pl_char_set(wk, 0, 0x48);
        }
    } else if (Rnd() & 1) {
        pl_char_set(wk, 0, 0x47);
    } else {
        pl_char_set(wk, 0, 0x48);
    }
    wk->unk_1AA[1] = 0;
    wk->unk_1DA[0] = 0;
    wk->unk_1B9[0x14] = 0;
}

extern void (*pl_jatck_jmp[])();
s32 pl_jatck_set(PLW *arg0) {
    s8 temp_a2;
    u8 *temp_a1;

    temp_a2 = arg0->unk_548;
    temp_a1 = &pl_action_flag[temp_a2];
    *temp_a1 = 1;
    arg0->unk_004 = 1;
    arg0->unk_005 = 0;
    arg0->unk_006 = 3;
    if (arg0->unk_001 == 7) {
        pl_sd_stop(arg0);
    }
    cancel_time_set(arg0);
    arg0->unk_153 = 0;
    arg0->unk_194 = 0;
    arg0->unk_1AF = 1;
    arg0->unk_212[1] = 0;
    arg0->unk_196[2] = 0;
    arg0->unk_1FB = 0;
    arg0->unk_190[0] = 0;
    arg0->unk_14C = 0;
    arg0->disp_flags = 0;
    arg0->alpha = 1.0f;
    pl_atck_sub(arg0);
    arg0->atck_btn = 0;
    return ((s32 (*)(PLW *))pl_jatck_jmp[arg0->unk_001])(arg0);
}

void pl_atck_sub(PLW *arg0) {
    s16 temp_a1;
    s16 var_v1;
    s8 temp_v1_2;
    u16 temp_v1;
    u8 temp_a2;

    if (arg0->unk_549 == 0) {
        temp_v1 = arg0->atck_btn;
        if (temp_v1 != 0) {
            var_v1 = (s16)(temp_v1 & 0x770);
            arg0->atck_btn = 0;
        } else {
            var_v1 = (s16)(arg0->lever_trg & 0x770);
        }
        temp_a1 = var_v1;
        if (temp_a1 != 0) {
            if (temp_a1 & 0x40) {
                arg0->unk_142 = 2;
                arg0->unk_1F9 = 1;
            } else {
                if (temp_a1 & 0x400) {
                    arg0->unk_142 = 2;
                    arg0->unk_1F9 = 0;
                } else if (temp_a1 & 0x20) {
                    arg0->unk_142 = 1;
                    arg0->unk_1F9 = 1;
                } else {
                    if (temp_a1 & 0x200) {
                        arg0->unk_142 = 1;
                        arg0->unk_1F9 = 0;
                    } else if (temp_a1 & 0x10) {
                        arg0->unk_142 = 0;
                        arg0->unk_1F9 = 1;
                    } else if (temp_a1 & 0x100) {
                        arg0->unk_142 = 0;
                        arg0->unk_1F9 = 0;
                    }
                }
            }
        }
        temp_v1_2 = arg0->unk_1E9;
        switch (temp_v1_2) {
        case -1:
        case 3:
        case 5:
            break;
        case 0:
        case 1:
        case 2:
        case 4:
            temp_a2 = arg0->unk_142;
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
    if (wk->unk_1E4[1] == -1) {
        wk->unk_004 = 1;
        wk->unk_005 = 0;
        wk->unk_006 = 0x10;
        wk->step = 0;
    } else {
        wk->unk_004 = 1;
        wk->unk_005 = 0;
        wk->unk_006 = 9;
        wk->step = 0;
    }
    wk->unk_1B7 = 0;
    wk->unk_022 = 1;
    pl_char_set(wk, 0, 0x20);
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
    wk->unk_004 = 1;
    wk->unk_005 = 0;
    wk->unk_006 = 9;
    wk->step = 0;
    wk->unk_1B7 = 0;
    ef_smoke_dash_set(wk, (wk->dir ^ 1) & 0xFF);
    wk->unk_022 = -1;
    pl_char_set(wk, 0, 0x21);
    pl_com_clr((PLW *)&wk->unk_258[8]);
}

s32 pl_escape_ck(PLW *arg0) {
    if (arg0->unk_1E4[4] != 0) {
        if ((arg0->unk_549 == 0) && (arg0->unk_157 == 0)) {
            return cmd_LL_check();
        }
    }
    return 0;
}

s32 pl_escape_set(PLW *arg0) {
    if ((u8)arg0->unk_1A6 != 0) {
        arg0->unk_1A3[2] = 1;
        arg0->unk_1A6 = 0;
    }
    arg0->unk_190[0] = 0;
    arg0->unk_141 = 0;
    arg0->unk_140 = 0;
    arg0->unk_14F[0] = 0;
    arg0->unk_1B7 = 0;
    if (arg0->unk_1E4[4] == 1) {
        arg0->unk_004 = 1;
        arg0->unk_005 = 0;
        arg0->unk_006 = 0xA;
        arg0->step = 0;
        arg0->unk_1B7 = 0;
        arg0->unk_19B[1] = 1;
        arg0->unk_1B9[0x14] = 0;
        arg0->unk_1AA[1] = 3;
        arg0->unk_1DA[0] = 3;
        arg0->unk_14F[0] = 0x1B;
        arg0->unk_022 = 1;
        pl_escape_vc(arg0);
        pl_char_set(arg0, 0, 0x1E);
        return ef_zanzo_set((s32) arg0, 2);
    }
    arg0->unk_004 = 1;
    arg0->unk_005 = 0;
    arg0->unk_006 = 0xE;
    arg0->step = 0;
    arg0->unk_1B7 = 0;
    arg0->unk_19B[1] = 1;
    arg0->unk_1B9[0x14] = 0;
    arg0->unk_1AA[1] = 0;
    arg0->unk_1DA[0] = 0;
    arg0->timer = 3;
    arg0->unk_022 = 1;
    pl_sake_vc(arg0);
    pl_char_set(arg0, 0, 0x3D);
    return ef_zanzo_set((s32) arg0, 7);
}

static s32 down_esc_ck(arg0)
PLW *arg0;
{
    s8 temp_v1;
    s32 result;

    if ((arg0->unk_1E4[2] == 1) && (arg0->unk_144 >= 0) && (arg0->pos_y < (arg0->ground_y + 0x10)) && (arg0->unk_19A == 0) && (arg0->unk_212[1] == 0)) {
        { struct LocalSys { s8 all[0x202]; } *sys = (void *)Sys; s8 idx = arg0->unk_548; temp_v1 = sys->all[idx + 0x182]; }
        switch (temp_v1) {
        case 0:
            if (arg0->unk_549 == 0) {
                return cmd_PP_check(arg0);
            }
            if ((arg0->timer == 1) && ((u32) (Rnd() & 0x3F) < (u8) arg0->unk_1DD) && !(Rnd() & 1)) {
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
    wk->unk_004 = 1;
    wk->unk_005 = 0;
    wk->unk_006 = 0xC;
    wk->step = 0;
    pl_to_clr(wk);
    wk->unk_195 = 0;
    wk->unk_184 = 0;
    wk->hitstop = 0;
    wk->unk_14E = 0;
    wk->unk_1FA = 0;
    wk->unk_140 = 1;
    wk->unk_18F = 0;
    wk->unk_190[2] = 0;
    wk->unk_19A = 0;
    wk->unk_14B = 0;
    wk->unk_17C[5] = 1;
    pl_dm_stop(wk);
    auto_grd_time_set(wk);
}

s32 sp_gauge_up_ck(PLW *arg0) {
    if (arg0->unk_549 == 0) {
        if (arg0->unk_1E9 == 3) {
            if ((cmd_HH_check() == 1) && (arg0->unk_157 == 0) && (arg0->unk_208 == 0)) {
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
    pl_char_set((PLW *) arg0, 0, 0x27);
    ef_tame_set(arg0);
}

void sp_gauge_up_sub(PLW *arg0);
s32 sp_gauge_up(PLW *arg0) {
    s8 temp_v0;

    if (arg0->unk_1E9 == 3) {
        sp_gauge_up_sub(arg0);
        if (arg0->unk_208 == 0) {
            temp_v0 = arg0->unk_240[8] - 1;
            arg0->unk_240[8] = temp_v0;
            if ((s8) temp_v0 == 0) {
                super_calc(arg0, 1);
                arg0->unk_1E4[0] += 1;
                if (arg0->unk_1E4[0] == 0x10) {
                    arg0->unk_1E4[0] = 0xF;
                }
                if (!(arg0->unk_144 > M2C_FIELD(arg0, s16 *, 0x246))) {
                    arg0->unk_240[8] = sp_gauge_tbl2[arg0->unk_1E4[0]];
                } else {
                    arg0->unk_240[8] = sp_gauge_tbl[arg0->unk_1E4[0]];
                }
            }
            sp_gauge_up_sub(arg0);
            if (arg0->unk_208 != 0) {
                return 1;
            }
        } else {
            return 1;
        }
    } else if (arg0->unk_1E9 == 5) {
        sp_gauge_up_sub(arg0);
    }
    return 0;
}

void ef_ikari_set(s32, s32, s32);
void pl_gauge_max_sd(s32);
void sp_gauge_up_sub(PLW *arg0) {
    s8 temp_a1;
    s8 temp_a1_2;

    temp_a1 = arg0->unk_1E9;
    if (temp_a1 == 3) {
        if ((arg0->unk_208 == 0) && (arg0->unk_1E2 >= 0x64)) {
            arg0->unk_1E2 = 0x64;
            arg0->unk_240[8] = 0xA;
            arg0->unk_208 = 1;
            temp_a1_2 = Sys->unk_030;
            if (temp_a1_2 != 0x40) {
                pl_gauge_max_sd((s32) arg0);
                return;
            }
        }
    } else if (temp_a1 == 5) {
        if ((arg0->unk_208 == 0) && (arg0->unk_1E2 >= 0x48)) {
            arg0->unk_1E2 = 0;
            if (arg0->unk_144 >= 0) {
                ef_ikari_set((s32) arg0, 0, 0x40);
                pl_dm_stop(arg0);
                if (Sys->unk_030 != 0x40) {
                    pl_gauge_max_sd((s32) arg0);
                }
                arg0->unk_208 = 0x438;
            }
        }
    }
}


void sp_gauge_sub(PLW *wk) {
    s32 temp_a1;
    s8 temp_v1;
    s8 temp_v1_2;
    PLW *hp_opp = wk->opp;

    if (Sys->unk_03B[0xCC] != 0 || (temp_a1 = wk->unk_208) == 0 || (u8)wk->unk_1A4 != 0 || (u8)hp_opp->unk_1A4 != 0) {
        return;
    }
    temp_v1 = wk->unk_1E9;
    if (temp_v1 == 3) {
        temp_v1_2 = wk->unk_240[8] - 1;
        wk->unk_240[8] = temp_v1_2;
        if ((s8) temp_v1_2 == 0) {
            wk->unk_240[8] = 0xA;
            if (Sys->unk_130[wk->unk_548] != 3) {
                super_calc(wk, -1);
            }
            if (wk->unk_1E2 == 0) {
                wk->unk_208 = 0;
                wk->unk_556 = 0;
            }
        }
    } else if (((u32) (temp_v1 - 4) < 2U) && (temp_a1 != 0)) {
        if (Sys->unk_130[wk->unk_548] != 3) {
            wk->unk_208 = temp_a1 - 1;
        }
        if ((wk->unk_208 == 0) && (wk->unk_1E9 == 5)) {
            wk->unk_1E2 = 0;
        }
    }
}

extern u8 pl_delta_tbl[];
s32 pl_delta_ck(void *arg0) {
    s32 temp_v1;
    u8 temp_a1;

    if ((*((u8 *)pl_delta_tbl + M2C_FIELD(arg0, s8 *, 1)) == 1) && (M2C_FIELD(arg0, s16 *, 0x42) > (M2C_FIELD(arg0, s16 *, 0x20E) + 0x20)) && (M2C_FIELD(arg0, s8 *, 0x22) != 0) && (M2C_FIELD(arg0, u16 *, 0x4F4) & 1)) {
        temp_a1 = M2C_FIELD(arg0, u8 *, 0x1E0);
        if (temp_a1 != 0) {
            temp_v1 = M2C_FIELD(arg0, s32 *, 0x90);
            if (temp_v1 > 0) {
                if ((temp_a1 == 2) && (M2C_FIELD(arg0, u16 *, 0x50C) & 4)) {
                    return 1;
                }
                goto block_13;
            }
            if ((temp_v1 < 0) && (temp_a1 == 1) && (M2C_FIELD(arg0, u16 *, 0x50C) & 8)) {
                return 1;
            }
            goto block_13;
        }
    }
block_13:
    return 0;
}

void pl_delta_set(PLW *wk) {
    wk->unk_004 = 1;
    wk->unk_005 = 0;
    wk->unk_006 = 3;
    wk->step = 5;
    wk->unk_022 = 1;
    if ((u8) wk->unk_1E0 == 1) {
        wk->dir = 0;
    } else {
        wk->dir = 1;
    }
    pl_char_set(wk, 0, 0x3C);
}

extern void *Hitck_chain_top;
extern s8 gp_guard_timer[2];
s32 pl_guard_ck(PLW *wk) {
    s8 temp_a2;
    PLW *temp_v1;
    void *var_a3;

    temp_v1 = wk->opp;
    if (wk->unk_1A2 != 0) {
        return 0;
    }
    if (wk->unk_15A != 0) {
        return 0;
    }
    temp_a2 = wk->unk_548;
    if (Sys->unk_12E[temp_a2] == 0xD) {
        return 0;
    }
    if (wk->unk_549 == 0) {
        if (wk->lever2 & 8) {
            if (gp_guard_timer[temp_a2] < 0x28) {
                gp_guard_timer[temp_a2]++;
            }
            if (wk->unk_157 != 0) {
                return 0;
            }
            for (var_a3 = Hitck_chain_top; var_a3 != 0; var_a3 = M2C_FIELD(var_a3, void **, 0xC)) {
                if ((M2C_FIELD(var_a3, s8 *, 2) != 0) && (M2C_FIELD(var_a3, s8 *, 0) == 1) && (M2C_FIELD(var_a3, u8 *, 0x14C) == 0) && (M2C_FIELD(var_a3, s8 *, 0xAF) != wk->unk_0AF) && (M2C_FIELD(M2C_FIELD(var_a3, void **, 0xB8), u8 *, 9) != 0)) {
                    return 1;
                }
            }
            if ((temp_v1->unk_1AF != 0) && (M2C_FIELD(M2C_FIELD(temp_v1, void **, 0x3A4), s8 *, 3) >= 0)) {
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
    if (wk->unk_1A2 != 0) {
        return 0;
    }
    if (wk->unk_15A != 0) {
        return 0;
    }
    temp_a2 = wk->unk_548;
    if (Sys->unk_12E[temp_a2] == 0xD) {
        return 0;
    }
    if (wk->unk_549 == 0) {
        if (wk->lever2 & 8) {
            if (gp_guard_timer[temp_a2] < 0x28) {
                gp_guard_timer[temp_a2]++;
            }
            if (wk->unk_157 != 0) {
                return 0;
            }
            for (var_a3 = Hitck_chain_top; var_a3 != 0; var_a3 = M2C_FIELD(var_a3, void **, 0xC)) {
                if ((M2C_FIELD(var_a3, s8 *, 2) != 0) && (M2C_FIELD(var_a3, s8 *, 0) == 1) && (M2C_FIELD(var_a3, u8 *, 0x14C) == 0) && (M2C_FIELD(var_a3, s8 *, 0xAF) != wk->unk_0AF) && (M2C_FIELD(M2C_FIELD(var_a3, void **, 0xB8), u8 *, 9) != 0)) {
                    return 1;
                }
            }
            if ((temp_v1->unk_1AF != 0) && (M2C_FIELD(M2C_FIELD(temp_v1, void **, 0x3A4), s8 *, 3) >= 0)) {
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
    pl_action_flag[wk->unk_548] = 1;
    if (wk->unk_157 == 0) {
        wk->dir = (s8) wk->opp_dir;
        wk->unk_004 = 1;
        wk->unk_005 = 0;
        wk->unk_006 = 6;
        if (!(wk->lever & 2)) {
            wk->unk_1B7 = 0;
            wk->step = 0;
            pl_char_set(wk, 0, 0x15);
            return;
        }
        wk->unk_1B7 = 1;
        wk->step = 2;
        pl_char_set(wk, 0, 0x18);
        return;
    }
    wk->unk_004 = 1;
    wk->unk_005 = 0;
    wk->unk_006 = 3;
    wk->step = 4;
    pl_char_set(wk, 0, 0x1B);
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
    wk->unk_004 = 1;
    wk->unk_005 = 0;
    wk->unk_006 = 2;
    wk->step = 1;
    wk->unk_1B7 = 0;
    if (wk->lever2 & 4) {
        wk->unk_022 = 0;
        pl_char_set(wk, 0, 2);
    } else {
        wk->unk_022 = 1;
        pl_char_set(wk, 0, 3);
    }
    pl_walk_rate(wk);
}

void pl_walk_rate(PLW *wk) {

    if (wk->unk_022 == 0) {
        wk->vel_x = M2C_FIELD(wk->unk_388, s32 *, 0);
    } else {
        wk->vel_x = M2C_FIELD(wk->unk_388, s32 *, 4);
    }
    if (wk->dir != 0) {
        wk->vel_x = -wk->vel_x;
    }
}

s32 pl_swalk_ck(void) {
    return 0;
}

void pl_swalk_set(PLW *wk) {
    wk->unk_004 = 1;
    wk->unk_005 = 0;
    wk->unk_006 = 2;
    wk->step = 3;
    wk->unk_1B7 = 1;
    wk->unk_022 = 0;
    pl_walk_rate(wk);
    wk->vel_x = wk->vel_x / 3;
    pl_char_set(wk, 0, 0x29);
}

s32 pl_win_ck(wk)
PLW *wk;
{
    PLW *opp;

    opp = wk->opp;
    if (((opp->unk_004 == 1) && (opp->unk_005 == 6) && (opp->unk_006 == 1)) || (Sys->unk_13B != 0)) {
        return 1;
    }
    return 0;
}

void pl_win_set(PLW *wk) {
    if (wk->unk_15A != 0) {
        wk->unk_15A = 0;
        wk->unk_1E2 = 0;
    }
    if ((wk->unk_004 != 1) || (wk->unk_005 != 0) || (wk->unk_006 != 0) || (wk->step != 1)) {
        pl_char_set(wk, 0, 0);
    }
    if (wk->unk_17C[4] == 1) {
        wk->unk_004 = 1;
        wk->unk_005 = 4;
        wk->unk_006 = 0;
        wk->step = 0;
        wk->unk_140 = 1;
        wk->dir = (s8) wk->opp_dir;
        wk->unk_1D9 = (u8) (Rnd() % 6U);
        return;
    }
    wk->unk_004 = 1;
    wk->unk_005 = 5;
    wk->unk_006 = 0;
    wk->step = 0;
    wk->unk_140 = 1;
    wk->dir = (s8) wk->opp_dir;
}

s32 pl_here_ck(PLW *arg0) {
    if (Sys->unk_032 != 0) {
        arg0->unk_004 = 1;
        arg0->unk_005 = 0;
        arg0->unk_006 = 0;
        arg0->step = 3;
        arg0->unk_140 = 1;
        pl_char_set(arg0, 0, 0x2A);
        return 1;
    }
    return 0;
}

void pl_time_over(PLW *wk) {
    if (Sys->unk_03B[0xD6] == wk->unk_548) {
        wk->unk_004 = 1;
        wk->unk_005 = 4;
        wk->unk_006 = 0;
        wk->step = 0;
    } else {
        wk->unk_004 = 1;
        wk->unk_005 = 5;
        wk->unk_006 = 0;
        wk->step = 0;
    }
    if (wk->unk_549 == 0) {
        wk->unk_518[0x2D] |= 1;
    }
    wk->unk_140 = 1;
    wk->dir = (s8) wk->opp_dir;
    pl_char_set(wk, 0, 0);
}

void pl_to_normal(PLW *arg0) {
    arg0->unk_004 = 1;
    arg0->unk_005 = 0;
    arg0->unk_006 = 0;
    arg0->step = 0;
    land_pos_set(arg0);
    pl_to_clr(arg0);
    arg0->unk_1B7 = 0;
    pl_char_set(arg0, 0, 0);
}

void pl_to_sit(PLW *arg0) {
    arg0->unk_004 = 1;
    arg0->unk_005 = 0;
    arg0->unk_006 = 0;
    arg0->step = 2;
    land_pos_set(arg0);
    pl_to_clr(arg0);
    arg0->unk_1B7 = 1;
    pl_char_set(arg0, 0, 1);
}

void pl_to_ochi(PLW *arg0) {
    PLW *temp_s0;

    temp_s0 = arg0->opp;
    arg0->unk_004 = 1;
    arg0->unk_005 = 0;
    arg0->unk_006 = 3;
    arg0->step = 3;
    arg0->unk_1FA = 0;
    arg0->unk_1AA[2] = 0;
    arg0->unk_1AA[3] = 0;
    arg0->unk_159 = 0;
    arg0->unk_1D2 = 0;
    arg0->unk_1A4 = 0;
    arg0->unk_196[3] = 0;
    arg0->unk_194 = 0;
    arg0->unk_153 = 0;
    arg0->unk_1D3 = 0;
    arg0->unk_1AA[1] = 0;
    arg0->unk_1DA[0] = 0;
    arg0->unk_1B9[0x14] = 0;
    arg0->unk_1B4[1] = 0;
    arg0->unk_1AE = 0;
    arg0->unk_1FA = 0;
    arg0->unk_140 = 0;
    arg0->unk_141 = 0;
    arg0->unk_14F[0] = 0;
    arg0->unk_1B1[1] = 0;
    arg0->unk_190[2] = 0;
    arg0->unk_14C = 0;
    arg0->unk_190[3] = 0;
    arg0->unk_1B1[0] = 0;
    arg0->unk_18F = 0;
    arg0->unk_20C = 0;
    arg0->unk_196[2] = 0;
    arg0->unk_19E[2] = 0;
    arg0->unk_1B4[0] = 0;
    arg0->unk_1AF = 0;
    arg0->unk_1DE[1] = 0;
    arg0->atck_btn = 0;
    arg0->unk_183 = 0;
    arg0->unk_1DE[0] = 0;
    arg0->unk_212[1] = 0;
    arg0->unk_15E = 0;
    arg0->unk_1A2 = 0;
    arg0->unk_1A1 = 0;
    arg0->unk_14B = 0;
    arg0->unk_1A6 = 0;
    arg0->unk_1FB = 0;
    arg0->unk_240[4] = 0;
    arg0->unk_240[5] = 0;
    arg0->unk_17C[1] = 0;
    if (temp_s0->unk_15E != 0) {
        temp_s0->unk_15E = 0;
        pl_to_ochi(temp_s0);
        temp_s0->unk_022 = 0;
        temp_s0->vel_x = 0;
        temp_s0->acc_x = 0;
        temp_s0->vel_y = 0;
        temp_s0->acc_y = -0x5000;
    }
    arg0->unk_1B7 = 0;
    pl_char_set(arg0, 0, 0x33);
}

void pl_to_clr(PLW *arg0) {
    PLW *temp_s0;

    temp_s0 = arg0->opp;
    arg0->unk_1AA[2] = 0;
    arg0->unk_1AA[3] = 0;
    arg0->unk_159 = 0;
    arg0->unk_157 = 0;
    arg0->unk_1D2 = 0;
    arg0->unk_1A4 = 0;
    arg0->unk_196[3] = 0;
    arg0->unk_153 = 0;
    arg0->unk_194 = 0;
    arg0->unk_1D3 = 0;
    arg0->unk_1FA = 0;
    arg0->unk_1AA[1] = 0;
    arg0->unk_1DA[0] = 0;
    arg0->unk_1B9[0x14] = 0;
    arg0->unk_1B4[1] = 0;
    arg0->unk_1AE = 0;
    arg0->unk_1FA = 0;
    arg0->unk_140 = 0;
    arg0->unk_141 = 0;
    arg0->unk_14F[0] = 0;
    arg0->unk_1B1[1] = 0;
    arg0->unk_190[2] = 0;
    arg0->unk_14C = 0;
    arg0->unk_190[3] = 0;
    arg0->unk_1B1[0] = 0;
    arg0->unk_18F = 0;
    arg0->unk_20C = 0;
    arg0->unk_196[1] = 0;
    arg0->unk_196[2] = 0;
    arg0->unk_19E[2] = 0;
    arg0->unk_1B4[0] = 0;
    arg0->unk_1AF = 0;
    arg0->unk_1DE[1] = 0;
    arg0->unk_183 = 0;
    arg0->unk_212[1] = 0;
    arg0->unk_1DE[0] = 0;
    arg0->unk_15E = 0;
    arg0->unk_1A2 = 0;
    arg0->unk_1A1 = 0;
    arg0->unk_15D = 0;
    arg0->unk_1B9[0x13] = 0;
    arg0->unk_195 = 0;
    arg0->unk_14B = 0;
    arg0->unk_1F2[4] = 0;
    arg0->unk_1A6 = 0;
    arg0->unk_1F2[3] = 0;
    arg0->unk_18C[1] = 0;
    M2C_FIELD(arg0, s16 *, 0x204) = 0;
    arg0->unk_1F2[2] = 0;
    arg0->unk_1FB = 0;
    arg0->unk_240[4] = 0;
    arg0->unk_240[5] = 0;
    arg0->unk_17C[1] = 0;
    if (temp_s0->unk_15E != 0) {
        temp_s0->unk_15E = 0;
        pl_to_normal(temp_s0);
        land_pos_set(temp_s0);
    }
    if (arg0->unk_001 == 8) {
        arg0->unk_3C2[0] = 0;
        arg0->unk_3C2[1] = 0;
    }
    if (arg0->unk_001 == 5) {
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
    wk->unk_15C = (u8) wk->unk_558[0xD];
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
    wk->unk_08E = (s8) *((u8 *)pl_square_tbl + wk->unk_001);
    wk->unk_050 = 1.0f;
    wk->unk_04C = 1.0f;
    wk->unk_048 = 1.0f;
    wk->rate_tbl = (void *) jump_rate_tbl[wk->unk_001];
    M2C_FIELD(wk, s32 *, 0x388) = (s32) walk_rate_tbl[wk->unk_001];
    M2C_FIELD(wk, s32 *, 0x38C) = (s32) dash_rate_tbl[wk->unk_001];
    M2C_FIELD(wk, s32 *, 0x390) = (s32) escape_rate_tbl[wk->unk_001];
    M2C_FIELD(wk, s32 *, 0x394) = (s32) run_rate_tbl[wk->unk_001];
    wk->unk_3A8 = &wk->cd->hit[M2C_FIELD(temp_v1, s32 *, 0)];
    wk->unk_3A4 = &wk->cd->hit[M2C_FIELD(temp_v1, s32 *, 0)];
    wk->hit_atk = 0;
    hit_keeper[wk->unk_548] = wk->atk_tbl;
    wk->unk_494 = 0;
    wk->unk_490 = 0;
    wk->unk_491 = 0;
    wk->unk_492 = 0;
    wk->unk_493 = 0;
    if (wk->unk_548 == 0) {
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
    wk->unk_4B4 = (s32) wk->cd->unk_20[0];
    wk->unk_4B8 = (s32) wk->cd->unk_20[1];
    wk->unk_4BC = (s32) wk->cd->unk_20[2];
    wk->unk_4C0 = (s32) wk->cd->unk_20[3];
    land_pos_set(wk);
    pl_to_clr(wk);
    wk->unk_196[0] = 0;
    wk->unk_1F7 = 0;
    wk->unk_212[0] = 0;
    wk->unk_1B7 = 0;
    M2C_FIELD(wk, s16 *, 0x380) = 0;
    wk->unk_08C = wk->unk_548;
    wk->unk_0AF = wk->unk_548;
    wk->opp_dir = wk->unk_548 ^ 1;
    wk->dir = (s8) wk->opp_dir;
    wk->unk_0A5[0] = 1;
    wk->unk_1F8[0] = 0;
    wk->unk_142 = 0;
    wk->unk_1F9 = 0;
    wk->lever_act = 0;
    wk->anim_no = 0;
    wk->anim_kind = 0;
    wk->unk_252[4] = 0;
    wk->unk_0AC = 0;
    wk->disp_flags = 9;
    wk->scale_z = 1.0f;
    wk->scale_y = 1.0f;
    wk->scale_x = 1.0f;
    wk->alpha = 1.0f;
    pl_com_all_clr((void *)((s32) wk));
    wk->unk_1AA[2] = 0;
    wk->unk_1AA[3] = 0;
    wk->unk_159 = 0;
    pl_ism_set(wk);
    switch (wk->unk_1E9) {
    case 0:
    case 1:
    case 2:
    case 4:
        wk->unk_1E2 = M2C_FIELD(wk, s16 *, 0x534);
        break;
    case 3:
        if (Sys->unk_03B[0xD6] != wk->unk_548) {
            wk->unk_1E2 = 0;
        } else {
            wk->unk_1E2 = M2C_FIELD(wk, s16 *, 0x534);
        }
        break;
    case 5:
        if (Sys->unk_03B[0xD6] != wk->unk_548) {
            if (Sys->unk_03B[0x13] & 1) {
                wk->unk_1E2 = M2C_FIELD(wk, s16 *, 0x534);
            } else if (Sys->unk_03B[0xB] == 1) {
                wk->unk_1E2 = M2C_FIELD(wk, s16 *, 0x534);
            } else {
                wk->unk_1E2 = 0;
            }
        } else {
            wk->unk_1E2 = M2C_FIELD(wk, s16 *, 0x534);
        }
        break;
    case -1:
        wk->unk_1E2 = 0;
        break;
    }
    wk->unk_208 = 0;
    if (Sys->unk_130[wk->unk_548] == 1) {
        temp_v0_3 = wk->unk_1E9;
        switch (temp_v0_3) {
        case -1:
            break;
        case 0:                                     /* switch 2 */
            super_calc(wk, 0xA8);
            break;
        case 1:                                     /* switch 2 */
            super_calc(wk, 0x90);
            break;
        case 2:                                     /* switch 2 */
            super_calc(wk, 0xC0);
            break;
        case 3:                                     /* switch 2 */
            if (wk->unk_1E2 != 0x64) {
                super_calc(wk, 0x64);
                sp_gauge_up_sub(wk);
            }
            break;
        case 4:                                     /* switch 2 */
            if (wk->unk_208 != 0) {
                if (wk->unk_1E2 < 0xD8) {
                    wk->unk_1E2 = 0xD8;
                    pl_gauge_max_sd((s32) wk);
                    pl_n_stock_sd(wk);
                }
            } else {
                super_calc(wk, 0xD8);
            }
            break;
        case 5:                                     /* switch 2 */
            if (wk->unk_1E2 != 0x48) {
                super_calc(wk, 0x48);
                sp_gauge_up_sub(wk);
            }
            break;
        }
    }
    wk->unk_195 = 0;
    wk->unk_189[1] = 0;
    wk->unk_1A6 = 0;
    wk->unk_1A5 = 0;
    if (Sys->unk_030 == 0x40) {
        temp_v0_4 = wk->unk_1E9;
        switch (temp_v0_4) {
        case -1:
            break;
        case 0:                                     /* switch 3 */
            super_calc(wk, 0xA8);
            break;
        case 1:                                     /* switch 3 */
            super_calc(wk, 0x90);
            break;
        case 2:                                     /* switch 3 */
            super_calc(wk, 0xC0);
            break;
        case 3:                                     /* switch 3 */
            if (wk->unk_1E2 != 0x64) {
                super_calc(wk, 0x64);
                sp_gauge_up_sub(wk);
            }
            break;
        case 4:                                     /* switch 3 */
            if (wk->unk_208 != 0) {
                if (wk->unk_1E2 < 0xD8) {
                    wk->unk_1E2 = 0xD8;
                    pl_gauge_max_sd((s32) wk);
                    pl_n_stock_sd(wk);
                }
            } else {
                super_calc(wk, 0xD8);
            }
            break;
        case 5:                                     /* switch 3 */
            if (wk->unk_1E2 != 0x48) {
                super_calc(wk, 0x48);
                sp_gauge_up_sub(wk);
            }
            break;
        }
    }
    gc_init(wk);
    wk->unk_1B4[0] = 1;
    wk->unk_19E[1] = (s8) *((u8 *)pl_piyo_tbl + wk->unk_001);
    wk->unk_1E1[0] = (s8) *((u8 *)pl_sex_tbl + wk->unk_001);
    wk->unk_148 = pl_vital_tbl[wk->unk_001];
    if (wk->unk_549 == 0) {
        if (wk->unk_001 == 0x2D) {
            temp_a0 = wk->unk_148;
            wk->unk_148 = ((temp_a0 * 0x32) / 100);
        }
        if (wk->unk_001 == 0x2E) {
            temp_a0_2 = wk->unk_148;
            wk->unk_148 = ((temp_a0_2 * 0x3C) / 100);
        }
        temp_v1_2 = wk->unk_001;
        if ((temp_v1_2 == 0xF) || (temp_v1_2 == 0x1F)) {
            temp_a0_3 = wk->unk_148;
            wk->unk_148 = ((temp_a0_3 * 0x50) / 100);
        }
    }
    switch (wk->unk_15C) {
    case 0:
        temp_a0_5 = wk->unk_148;
        wk->unk_148 = (temp_a0_5 * 0x50) / 100;
        break;
    case 1:
        if (Sys->unk_03B[0x13] == 2) {
            temp_a0_6 = wk->unk_148;
            wk->unk_148 = (temp_a0_6 * 0x50) / 100;
        } else {
            temp_a0_6 = wk->unk_148;
            wk->unk_148 = temp_a0_6;
        }
        break;
    case 2:
        temp_a0_7 = wk->unk_148;
        wk->unk_148 = (temp_a0_7 * 0x75) / 100;
        break;
    case 3:
        temp_a0_8 = wk->unk_148;
        wk->unk_148 = (temp_a0_8 * 0x8C) / 100;
        break;
    }
    temp_a1 = wk->unk_148;
    wk->unk_246 = (s16) (((temp_a1 * 0x1E) / 100));
    if (Sys->unk_030 == 0x40) {
        wk->unk_144 = wk->unk_246;
    }
    wk->unk_1DE[1] = 0;
    wk->unk_1B9[0] = (s8) *((u8 *)nage_no_tbl + (wk->unk_001 * 4));
    wk->unk_1B9[1] = (s8) (&nage_no_tbl[1])[wk->unk_001 * 4];
    wk->unk_1B9[2] = (s8) (&nage_no_tbl[2])[wk->unk_001 * 4];
    wk->unk_1B9[3] = (s8) (&nage_no_tbl[3])[wk->unk_001 * 4];
    wk->unk_1B8 = 0;
    wk->unk_1D6 = 0;
    pl_init_jmp[wk->unk_001](wk);
}

void pl_ism_set(PLW *wk) {
    s32 m;
    u8 n;
    s8 c;
    s16 t;

    m = (u8)wk->unk_1D7[0];
    switch (m) {
    case 0:
        wk->unk_1E9 = 0;
        break;
    case 1:
        wk->unk_1E9 = 1;
        break;
    case 2:
        wk->unk_1E9 = 2;
        break;
    case 3:
        wk->unk_1E9 = 3;
        break;
    case 4:
        wk->unk_1E9 = 4;
        break;
    case 5:
        wk->unk_1E9 = 5;
        break;
    case 6:
    case 7:
        c = *(s8 *)(m + ((wk->unk_548 << 1) + (s32)Sys) + 0x1D6);
        if (c == 6) {
            wk->unk_1E9 = -1;
        } else {
            wk->unk_1E9 = c;
        }
        break;
    }
    n = wk->unk_1D7[0];
    switch (n) {
    case 0:
        wk->unk_1E4[1] = 1;
        break;
    case 1:
        wk->unk_1E4[1] = 1;
        break;
    case 2:
        wk->unk_1E4[1] = 1;
        break;
    case 3:
        wk->unk_1E4[1] = -1;
        break;
    case 4:
        wk->unk_1E4[1] = -1;
        break;
    case 5:
        wk->unk_1E4[1] = -1;
        break;
    case 6:
    case 7:
        t = *(s16 *)(n * 2 + ((wk->unk_548 << 2) + (s32)Sys) + 0x1C8);
        if (t & 0x40) {
            wk->unk_1E4[1] = 1;
        } else if (t & 0x80) {
            wk->unk_1E4[1] = -1;
        } else {
            wk->unk_1E4[1] = 0;
        }
        break;
    }
    n = wk->unk_1D7[0];
    switch (n) {
    case 0:
        wk->unk_1EE[0] = 0;
        break;
    case 1:
        wk->unk_1EE[0] = 0;
        break;
    case 2:
        wk->unk_1EE[0] = 1;
        break;
    case 3:
        wk->unk_1EE[0] = 1;
        break;
    case 4:
        wk->unk_1EE[0] = 1;
        break;
    case 5:
        wk->unk_1EE[0] = 1;
        break;
    case 6:
    case 7:
        if (*(s16 *)(n * 2 + ((wk->unk_548 << 2) + (s32)Sys) + 0x1C8) & 0x2000) {
            wk->unk_1EE[0] = 1;
        } else {
            wk->unk_1EE[0] = 0;
        }
        break;
    }
    n = wk->unk_1D7[0];
    switch (n) {
    case 0:
        wk->unk_1ED = 1;
        break;
    case 1:
        wk->unk_1ED = 0;
        break;
    case 2:
        wk->unk_1ED = 0;
        break;
    case 3:
        wk->unk_1ED = 0;
        break;
    case 4:
        wk->unk_1ED = 0;
        break;
    case 5:
        wk->unk_1ED = 0;
        break;
    case 6:
    case 7:
        if (*(s16 *)(n * 2 + ((wk->unk_548 << 2) + (s32)Sys) + 0x1C8) & 0x1000) {
            wk->unk_1ED = 1;
        } else {
            wk->unk_1ED = 0;
        }
        break;
    }
    n = wk->unk_1D7[0];
    switch (n) {
    case 0:
        wk->unk_1E4[2] = 0;
        break;
    case 1:
        wk->unk_1E4[2] = 1;
        break;
    case 2:
        wk->unk_1E4[2] = 0;
        break;
    case 3:
        wk->unk_1E4[2] = 0;
        break;
    case 4:
        wk->unk_1E4[2] = 1;
        break;
    case 5:
        wk->unk_1E4[2] = 1;
        break;
    case 6:
    case 7:
        if (*(s16 *)(n * 2 + ((wk->unk_548 << 2) + (s32)Sys) + 0x1C8) & 0x8000) {
            wk->unk_1E4[2] = 1;
        } else {
            wk->unk_1E4[2] = 0;
        }
        break;
    }
    n = wk->unk_1D7[0];
    switch (n) {
    case 0:
        wk->unk_1E4[3] = 1;
        break;
    case 1:
        wk->unk_1E4[3] = 0;
        break;
    case 2:
        wk->unk_1E4[3] = 1;
        break;
    case 3:
        wk->unk_1E4[3] = 1;
        break;
    case 4:
        wk->unk_1E4[3] = 0;
        break;
    case 5:
        wk->unk_1E4[3] = 0;
        break;
    case 6:
    case 7:
        if (*(s16 *)(n * 2 + ((wk->unk_548 << 2) + (s32)Sys) + 0x1C8) & 0x4000) {
            wk->unk_1E4[3] = 1;
        } else {
            wk->unk_1E4[3] = 0;
        }
        break;
    }
    n = wk->unk_1D7[0];
    switch (n) {
    case 0:
        wk->unk_1E4[4] = 1;
        break;
    case 1:
        wk->unk_1E4[4] = 1;
        break;
    case 2:
        wk->unk_1E4[4] = 0;
        break;
    case 3:
        wk->unk_1E4[4] = -1;
        break;
    case 4:
        wk->unk_1E4[4] = 1;
        break;
    case 5:
        wk->unk_1E4[4] = 0;
        break;
    case 6:
    case 7:
        t = *(s16 *)(n * 2 + ((wk->unk_548 << 2) + (s32)Sys) + 0x1C8);
        if (t & 0x100) {
            wk->unk_1E4[4] = 1;
        } else if (t & 0x200) {
            wk->unk_1E4[4] = -1;
        } else {
            wk->unk_1E4[4] = 0;
        }
        break;
    }
    n = wk->unk_1D7[0];
    switch (n) {
    case 0:
        wk->unk_1EA[0] = 0;
        break;
    case 1:
        wk->unk_1EA[0] = 0;
        break;
    case 2:
        wk->unk_1EA[0] = 0;
        break;
    case 3:
        wk->unk_1EA[0] = 0;
        break;
    case 4:
        wk->unk_1EA[0] = 0;
        break;
    case 5:
        wk->unk_1EA[0] = 0;
        break;
    case 6:
    case 7:
        if (*(s16 *)(n * 2 + ((wk->unk_548 << 2) + (s32)Sys) + 0x1C8) & 0x4) {
            wk->unk_1EA[0] = 1;
        } else {
            wk->unk_1EA[0] = 0;
        }
        break;
    }
    if (wk->unk_001 == 0xE) {
        switch ((u8)wk->unk_1D7[0]) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            wk->unk_1EA[0] = 1;
            break;
        case 6:
        case 7:
            break;
        }
    }
    n = wk->unk_1D7[0];
    switch (n) {
    case 0:
        wk->unk_1F2[1] = 0;
        break;
    case 1:
        wk->unk_1F2[1] = 0;
        break;
    case 2:
        wk->unk_1F2[1] = 0;
        break;
    case 3:
        wk->unk_1F2[1] = 0;
        break;
    case 4:
        wk->unk_1F2[1] = 0;
        break;
    case 5:
        wk->unk_1F2[1] = 0;
        break;
    case 6:
    case 7:
        if (*(s16 *)(n * 2 + ((wk->unk_548 << 2) + (s32)Sys) + 0x1C8) & 0x8) {
            wk->unk_1F2[1] = 1;
        } else {
            wk->unk_1F2[1] = 0;
        }
        break;
    }
    n = wk->unk_1D7[0];
    switch (n) {
    case 0:
        wk->unk_1EA[1] = 0;
        break;
    case 1:
        wk->unk_1EA[1] = 0;
        break;
    case 2:
        wk->unk_1EA[1] = 1;
        break;
    case 3:
        wk->unk_1EA[1] = 0;
        break;
    case 4:
        wk->unk_1EA[1] = 0;
        break;
    case 5:
        wk->unk_1EA[1] = 0;
        break;
    case 6:
    case 7:
        if (*(s16 *)(n * 2 + ((wk->unk_548 << 2) + (s32)Sys) + 0x1C8) & 0x1) {
            wk->unk_1EA[1] = 1;
        } else {
            wk->unk_1EA[1] = 0;
        }
        break;
    }
    n = wk->unk_1D7[0];
    switch (n) {
    case 0:
        wk->unk_1EA[2] = 0;
        break;
    case 1:
        wk->unk_1EA[2] = 0;
        break;
    case 2:
        wk->unk_1EA[2] = 0;
        break;
    case 3:
        wk->unk_1EA[2] = 0;
        break;
    case 4:
        wk->unk_1EA[2] = 0;
        break;
    case 5:
        wk->unk_1EA[2] = 1;
        break;
    case 6:
    case 7:
        if (*(s16 *)(n * 2 + ((wk->unk_548 << 2) + (s32)Sys) + 0x1C8) & 0x2) {
            wk->unk_1EA[2] = 1;
        } else {
            wk->unk_1EA[2] = 0;
        }
        break;
    }
    n = wk->unk_1D7[0];
    switch (n) {
    case 0:
        wk->unk_1EE[1] = 0;
        break;
    case 1:
        wk->unk_1EE[1] = 0;
        break;
    case 2:
        wk->unk_1EE[1] = 0;
        break;
    case 3:
        wk->unk_1EE[1] = 0;
        break;
    case 4:
        wk->unk_1EE[1] = 0;
        break;
    case 5:
        wk->unk_1EE[1] = 0;
        break;
    case 6:
    case 7:
        if (*(s16 *)(n * 2 + ((wk->unk_548 << 2) + (s32)Sys) + 0x1C8) & 0x20) {
            wk->unk_1EE[1] = 1;
        } else {
            wk->unk_1EE[1] = 0;
        }
        break;
    }
    n = wk->unk_1D7[0];
    switch (n) {
    case 0:
        wk->unk_1EE[2] = 0;
        break;
    case 1:
        wk->unk_1EE[2] = 0;
        break;
    case 2:
        wk->unk_1EE[2] = 0;
        break;
    case 3:
        wk->unk_1EE[2] = 0;
        break;
    case 4:
        wk->unk_1EE[2] = 0;
        break;
    case 5:
        wk->unk_1EE[2] = 0;
        break;
    case 6:
    case 7:
        if (*(s16 *)(n * 2 + ((wk->unk_548 << 2) + (s32)Sys) + 0x1C8) & 0x10) {
            wk->unk_1EE[2] = 1;
        } else {
            wk->unk_1EE[2] = 0;
        }
        break;
    }
    n = wk->unk_1D7[0];
    switch (n) {
    case 0:
        wk->unk_1F1 = 1;
        break;
    case 1:
        wk->unk_1F1 = 1;
        break;
    case 2:
        wk->unk_1F1 = 0;
        break;
    case 3:
        wk->unk_1F1 = 1;
        break;
    case 4:
        wk->unk_1F1 = 1;
        break;
    case 5:
        wk->unk_1F1 = 0;
        break;
    case 6:
    case 7:
        if (*(s16 *)(n * 2 + ((wk->unk_548 << 2) + (s32)Sys) + 0x1C8) & 0x400) {
            wk->unk_1F1 = 1;
        } else {
            wk->unk_1F1 = 0;
        }
        break;
    }
    n = wk->unk_1D7[0];
    switch (n) {
    case 0:
        wk->unk_1F2[0] = 0;
        break;
    case 1:
        wk->unk_1F2[0] = 0;
        break;
    case 2:
        wk->unk_1F2[0] = 0;
        break;
    case 3:
        wk->unk_1F2[0] = 0;
        break;
    case 4:
        wk->unk_1F2[0] = 1;
        break;
    case 5:
        wk->unk_1F2[0] = 0;
        break;
    case 6:
    case 7:
        if (*(s16 *)(n * 2 + ((wk->unk_548 << 2) + (s32)Sys) + 0x1C8) & 0x800) {
            wk->unk_1F2[0] = 1;
        } else {
            wk->unk_1F2[0] = 0;
        }
        break;
    }
}

void pl_walk_sub(PLW *wk) {
    if (wk->unk_022 == 0) {
        if (wk->lever2 & 8) {
            pl_walk_set(wk);
        }
    } else if (wk->lever2 & 4) {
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
    if (wk->unk_549 == 0) {
        pl_sp_ck_jmp[wk->unk_001]();
        joke_ck(wk);
        if (special_req_ck() == 0) {
            if ((wk->hitstop == 0) && (wk->unk_14E == 0)) {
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
            if ((wk->unk_005 != 0) || (wk->unk_006 != 3)) {
                wk->unk_159 = 1;
            }
        }
    }
}

void joke_ck(PLW *wk) {

}

s32 oricom_ck(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0x1E9) == 1) {
        if (M2C_FIELD(arg0, s8 *, 0x549) == 0) {
            if ((cmd_HH_check() == 1) && (M2C_FIELD(arg0, s16 *, 0x1E2) == 0x90)) {
                return oricom_ok_ck(arg0);
            }
        }
    }
    return 0;
}

void pl_oricom_set(PLW *wk) {
    wk->unk_004 = 1;
    wk->unk_005 = 0;
    wk->unk_006 = 0xF;
    wk->step = 0;
    wk->unk_1B7 = 0;
    wk->unk_19B[1] = 1;
    wk->unk_1AF = 1;
}

s32 max_start_ck(PLW *arg0) {
    if (arg0->unk_1E9 == 4) {
        if (arg0->unk_549 == 0) {
            if ((arg0->unk_208 == 0) && (cmd_HH_check() == 1) && (arg0->unk_1E2 >= 0x48)) {
                return max_start_ok_ck(arg0);
            }
        }
    }
    return 0;
}

void max_start_set(PLW *wk) {
    wk->unk_004 = 1;
    wk->unk_005 = 0;
    wk->unk_006 = 0x11;
    wk->step = 0;
    wk->unk_1B7 = 0;
    wk->unk_19B[1] = 1;
    wk->unk_022 = 1;
    pl_char_set(wk, 0, 0x45);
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
    if (!(wk->lever2_chg & 0x770)) {
        if (wk->unk_1B9[7] == 0) {
            if ((wk->unk_1B9[4] == 0) && ((wk->lever2_trg & 0x77F) == 4) && !(wk->lever2_old & 0x77F)) {
                wk->unk_1B9[4] = 6;
                wk->unk_1B9[7] = 0x18;
            }
        } else {
            temp_a3 = wk->unk_1B9[4];
            if (temp_a3 != 0) {
                if (((wk->lever2_trg & 0x77F) == 4) || (temp_a1 = wk->lever2, ((temp_a1 & 8) != 0))) {
                    wk->unk_1B9[4] = 0;
                } else if (((wk->lever2_rel & 0x77F) == 4) && !(temp_a1 & 0x77F)) {
                    wk->unk_1B9[4] = temp_a3 + 5;
                }
                temp_a1_2 = wk->lever2 & 0xF;
                if ((temp_a1_2 != 0) && (temp_a1_2 != 4)) {
                    wk->unk_1B9[4] = 0;
                }
            }
        }
        if (wk->unk_1B9[8] == 0) {
            if ((wk->unk_1B9[5] == 0) && ((wk->lever2_trg & 0x77F) == 2) && !(wk->lever2_old & 0x77F)) {
                wk->unk_1B9[5] = 6;
                wk->unk_1B9[8] = 0x18;
            }
        } else {
            temp_a3_2 = wk->unk_1B9[5];
            if (temp_a3_2 != 0) {
                if (((wk->lever2_trg & 0x77F) == 2) || (temp_a1_3 = wk->lever2, ((temp_a1_3 & 8) != 0))) {
                    wk->unk_1B9[5] = 0;
                } else if (((wk->lever2_rel & 0x77F) == 2) && !(temp_a1_3 & 0x77F)) {
                    wk->unk_1B9[5] = temp_a3_2 + 5;
                }
                temp_a1_4 = wk->lever2 & 0xF;
                if ((temp_a1_4 != 0) && (temp_a1_4 != 2)) {
                    wk->unk_1B9[5] = 0;
                }
            }
        }
        if (wk->unk_1B9[9] == 0) {
            if ((wk->unk_1B9[6] == 0) && ((wk->lever2_trg & 0x77F) == 4) && !(wk->lever2_old & 0x77F)) {
                wk->unk_1B9[6] = 6;
                wk->unk_1B9[9] = 0x18;
            }
        } else {
            temp_a3_3 = wk->unk_1B9[6];
            if (temp_a3_3 != 0) {
                if (((wk->lever2_trg & 0x77F) == 4) || (temp_a1_5 = wk->lever2, ((temp_a1_5 & 8) != 0))) {
                    wk->unk_1B9[6] = 0;
                } else if (((wk->lever2_rel & 0x77F) == 4) && !(temp_a1_5 & 0x77F)) {
                    wk->unk_1B9[6] = temp_a3_3 + 3;
                }
                temp_a1_6 = wk->lever2 & 0xF;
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
    if (!(wk->lever2_chg & 0x770)) {
        temp_a2 = wk->unk_1B9[0xD];
        if (temp_a2 == 0) {
            if ((wk->unk_1B9[0x10] == 0) && ((wk->lever2_trg & 0x77F) == 8) && !(wk->lever2_old & 0x77F)) {
                wk->unk_1B9[0xD] = 8;
            }
        } else if ((wk->lever2 & 0x77F) == 0xA) {
            wk->unk_1B9[0xE] = temp_a2;
            wk->unk_1B9[0xD] = 0;
        }
        temp_a2_2 = wk->unk_1B9[0xE];
        if (temp_a2_2 == 0) {
            if ((wk->unk_1B9[0x11] == 0) && ((wk->lever2_trg & 0x77F) == 0xA) && !(wk->lever2_old & 0x77F)) {
                wk->unk_1B9[0xE] = 8;
            }
        } else if ((wk->lever2 & 0x77F) == 8) {
            wk->unk_1B9[0xD] = temp_a2_2;
            wk->unk_1B9[0xE] = 0;
        }
        if ((wk->unk_1B9[0xF] == 0) && (wk->unk_1B9[0x12] == 0) && ((temp_a1 = wk->lever2_trg & 0x77F, (temp_a1 == 8)) || (temp_a1 == 0xA)) && !(wk->lever2_old & 0x77F)) {
            wk->unk_1B9[0xF] = 8;
        }
        if (wk->lever2_rel & 8) {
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

    temp_a2 = arg0->unk_548;
    temp_a1 = &pl_action_flag[temp_a2];
    opp = arg0->opp;
    *temp_a1 = 1;
    arg0->unk_004 = 1;
    arg0->unk_005 = 0;
    arg0->unk_006 = 7;
    arg0->step = 0;
    arg0->unk_1A6 = 0;
    arg0->unk_1FB = 0;
    arg0->unk_190[0] = 0;
    arg0->unk_14C = 0;
    arg0->disp_flags = 0;
    arg0->alpha = 1.0f;
    arg0->unk_153 = 0;
    arg0->unk_194 = 0;
    arg0->atck_btn = 0;
    arg0->unk_1B7 = 0;
    arg0->unk_1AF = 1;
    arg0->unk_1B1[0] = 0;
    if (arg0->unk_1EE[6] != 0) {
        opp->unk_183 = 0;
        pl_all_stop(arg0);
        pl_sd_stop(arg0);
    }
    if (arg0->unk_001 == 7) {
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

    temp_a2 = wk->unk_548;
    temp_a1 = &pl_action_flag[temp_a2];
    opp = (u8 *)wk->opp;
    *temp_a1 = 1;
    wk->unk_004 = 1;
    wk->unk_005 = 0;
    wk->unk_006 = 8;
    wk->step = 0;
    wk->unk_1A6 = 0;
    wk->unk_1FB = 0;
    wk->unk_190[0] = 0;
    wk->unk_14C = 0;
    wk->unk_240[5] = 1;
    wk->disp_flags = 0;
    wk->alpha = 1.0f;
    wk->unk_153 = 0;
    wk->unk_194 = 0;
    wk->atck_btn = 0;
    wk->unk_1B7 = 0;
    wk->unk_1AF = 1;
    wk->unk_1B1[0] = 0;
    if (wk->unk_1EE[6] != 0) {
        opp[0x183] = 0;
        pl_all_stop();
        pl_sd_stop(wk);
    }
    if (wk->unk_001 == 7) {
        pl_sd_stop(wk);
    }
    super_nando(wk);
}

M2C_UNK gc_calc(s32);
void pl_gc_set(PLW *wk);
void pl_gc_set(PLW *wk) {
    PLW *opp = wk->opp;

    pl_action_flag[wk->unk_548] = 1;
    M2C_FIELD(wk, s8 *, 0x1D5) = 1;
    switch (Sys->unk_158[wk->unk_548]) {
    case 0:
        wk->unk_1A9 -= 0xF;
        if (wk->unk_1A9 < 0) {
            wk->unk_1A9 = 0;
        }
        break;
    case 1:
        wk->unk_1A9 = 0;
        break;
    case 2:
    case 3:
        break;
    }
    wk->unk_004 = 1;
    wk->unk_005 = 0;
    wk->unk_006 = 7;
    wk->step = 0;
    wk->unk_141 = 0x12;
    wk->unk_1A6 = 0;
    wk->unk_1FB = 0;
    M2C_FIELD(wk, s8 *, 0x190) = 0;
    wk->unk_14C = 0;
    wk->unk_153 = 0;
    wk->unk_194 = 0;
    wk->unk_1B7 = 0;
    wk->atck_btn = 0;
    wk->unk_1AF = 1;
    M2C_FIELD(wk, s8 *, 0x1B1) = 0;
    atemi_nando(wk);
    wk->unk_14E = 0x10;
    opp->unk_14E = 8;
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
    pl_action_flag[wk->unk_548] = 1;
    wk->unk_1D4[1] = 1;
    switch (Sys->unk_158[wk->unk_548]) {
    case 0:
        wk->unk_1A9 -= 0xA;
        if (wk->unk_1A9 < 0) {
            wk->unk_1A9 = 0;
        }
        break;
    case 1:
        wk->unk_1A9 = 0;
        break;
    case 2:
    case 3:
        break;
    }
    wk->unk_004 = 1;
    wk->unk_005 = 0;
    wk->unk_006 = 0x13;
    wk->step = 0;
    if (wk->unk_549 == 0) {
        wk->unk_022 = 0;
        switch (Sys->unk_12E[wk->unk_548]) {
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
            if (wk->lever2 & 8) {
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
    wk->unk_1B7 = 0;
    wk->unk_19B[1] = 1;
    wk->unk_1B9[0x14] = 0;
    wk->unk_1AA[1] = 0;
    wk->unk_1DA[0] = 0;
    wk->unk_14F[0] = 0x1B;
    wk->unk_14E = 0x10;
    temp_s0->unk_14E = 0x10;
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
        wk->unk_1E0 = 0;
        sw = scroll_work[3];
        pos_x = wk->pos_x;
        min_x = sw - 0xA0;
        if (pos_x <= min_x) {
            diff = pos_x - min_x;
            if (wk->unk_15E > 0) {
                opp->pos_x -= diff;
            }
            wk->pos_x -= diff;
            wk->unk_1E0 = 1;
        } else {
            max_x = sw + 0xA0;
            if (pos_x >= max_x) {
                diff = pos_x - max_x;
                if (wk->unk_15E > 0) {
                    opp->pos_x -= diff;
                }
                wk->pos_x -= diff;
                wk->unk_1E0 = 2;
            } else {
                return;
            }
        }
        if ((wk->unk_004 == 1)
            && ((unk5 = wk->unk_005, unk5 == 1) || ((unk5 == 0) && (wk->unk_006 == 0x12)))
            && (wk->unk_194 == 0)
            && ((wk->unk_157 == 0) || ((u8) wk->unk_19E[2] != 0))
            && (((u8) wk->unk_190[3] == 0) || ((u8) opp->unk_190[3] == 0))
            && ((opp_1E0 = (u8) opp->unk_1E0, opp_1E0 == 0) || ((u8) wk->unk_1E0 == (u8) opp_1E0))) {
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
        lw->unk_1E0 = 0;
        rw->unk_1E0 = 0;
        if (lw->pos_x <= scroll_work[3] - 0xA0) {
            d = lw->pos_x - (scroll_work[3] - 0xA0);
            wk->pos_x -= d;
            em->pos_x -= d;
            lw->unk_1E0 = 1;
        }
        lim = scroll_work[3] + 0xA0;
        if (!(rw->pos_x < lim)) {
            d = rw->pos_x - lim;
            wk->pos_x -= d;
            em->pos_x -= d;
            rw->unk_1E0 = 2;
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
    switch (wk->unk_005) {
    case 0:
        switch (wk->unk_006) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 9:
        case 16:
            if (wk->unk_157 == 0) {
                if (wk->unk_1B7 == 0) {
                    wk->unk_1FE = 0xD000;
                } else {
                    wk->unk_1FE = 0xC000;
                }
            } else {
                wk->unk_1FE = 0xB000;
            }
            break;
        case 5:
            if (wk->unk_157 == 0) {
                if (wk->unk_1B7 == 0) {
                    wk->unk_1FE = 0xA000;
                } else {
                    wk->unk_1FE = 0x9000;
                }
            } else {
                wk->unk_1FE = 0x8000;
            }
            break;
        case 6:
        case 18:
        case 19:
            wk->unk_1FE = 0xE000;
            break;
        case 13:
            wk->unk_1FE = 0x1000;
            break;
        case 10:
        case 12:
            wk->unk_1FE = 0;
            break;
        case 8:
        case 15:
        case 17:
            if (wk->unk_157 == 0) {
                if (wk->unk_1B7 == 0) {
                    wk->unk_1FE = 0x4000;
                } else {
                    wk->unk_1FE = 0x3000;
                }
            } else {
                wk->unk_1FE = 0x2000;
            }
            break;
        case 14:
            if (wk->step != 4) {
                wk->unk_1FE = 0xF000;
                break;
            }
            if (wk->unk_157 == 0) {
                if (wk->unk_1B7 == 0) {
                    wk->unk_1FE = 0xA000;
                } else {
                    wk->unk_1FE = 0x9000;
                }
            } else {
                wk->unk_1FE = 0x8000;
            }
            break;
        case 7:
        case 11:
            if (wk->unk_157 == 0) {
                if (wk->unk_1B7 == 0) {
                    wk->unk_1FE = 0x7000;
                } else {
                    wk->unk_1FE = 0x6000;
                }
            } else {
                wk->unk_1FE = 0x5000;
            }
            break;
        }
        break;
    case 4:
    case 7:
        if (wk->unk_157 == 0) {
            if (wk->unk_1B7 == 0) {
                wk->unk_1FE = 0xD000;
            } else {
                wk->unk_1FE = 0xC000;
            }
        } else {
            wk->unk_1FE = 0xB000;
        }
        break;
    case 1:
    case 5:
    case 6:
        wk->unk_1FE = 0xE000;
        break;
    }
    switch (wk->unk_001) {
    case 28:
        wk->unk_1FE += 0x10;
        break;
    case 38:
        wk->unk_1FE += 0x20;
        break;
    case 20:
        wk->unk_1FE += 0x30;
        break;
    case 12:
        wk->unk_1FE += 0x40;
        break;
    case 11:
        wk->unk_1FE += 0x50;
        break;
    case 42:
        wk->unk_1FE += 0x60;
        break;
    case 2:
        wk->unk_1FE += 0x70;
        break;
    case 14:
        wk->unk_1FE += 0x80;
        break;
    case 36:
        wk->unk_1FE += 0x90;
        break;
    case 44:
        wk->unk_1FE += 0xA0;
        break;
    case 33:
        wk->unk_1FE += 0xB0;
        break;
    case 47:
        wk->unk_1FE += 0xC0;
        break;
    case 29:
        wk->unk_1FE += 0xD0;
        break;
    case 26:
        wk->unk_1FE += 0xE0;
        break;
    case 31:
        wk->unk_1FE += 0xF0;
        break;
    case 15:
        wk->unk_1FE += 0x100;
        break;
    case 34:
        wk->unk_1FE += 0x110;
        break;
    case 45:
        wk->unk_1FE += 0x120;
        break;
    case 13:
        wk->unk_1FE += 0x130;
        break;
    case 16:
        wk->unk_1FE += 0x140;
        break;
    case 1:
        wk->unk_1FE += 0x150;
        break;
    case 0:
        wk->unk_1FE += 0x160;
        break;
    case 17:
        wk->unk_1FE += 0x170;
        break;
    case 3:
        wk->unk_1FE += 0x180;
        break;
    case 41:
        wk->unk_1FE += 0x190;
        break;
    case 43:
        wk->unk_1FE += 0x1A0;
        break;
    case 27:
        wk->unk_1FE += 0x1B0;
        break;
    case 19:
        wk->unk_1FE += 0x1C0;
        break;
    case 21:
        wk->unk_1FE += 0x1D0;
        break;
    case 18:
        wk->unk_1FE += 0x1E0;
        break;
    case 32:
        wk->unk_1FE += 0x1F0;
        break;
    case 37:
        wk->unk_1FE += 0x200;
        break;
    case 5:
        wk->unk_1FE += 0x210;
        break;
    case 10:
        wk->unk_1FE += 0x220;
        break;
    case 8:
        wk->unk_1FE += 0x230;
        break;
    case 40:
        wk->unk_1FE += 0x240;
        break;
    case 35:
        wk->unk_1FE += 0x250;
        break;
    case 7:
        wk->unk_1FE += 0x260;
        break;
    case 22:
        wk->unk_1FE += 0x270;
        break;
    case 6:
        wk->unk_1FE += 0x280;
        break;
    case 23:
        wk->unk_1FE += 0x290;
        break;
    case 46:
        wk->unk_1FE += 0x2A0;
        break;
    case 25:
        wk->unk_1FE += 0x2B0;
        break;
    case 9:
        wk->unk_1FE += 0x2C0;
        break;
    case 4:
        wk->unk_1FE += 0x2D0;
        break;
    case 24:
        wk->unk_1FE += 0x2E0;
        break;
    case 39:
        wk->unk_1FE += 0x2F0;
        break;
    case 30:
        break;
    default:
        wk->unk_1FE += 0x100;
        break;
    }
    if (wk->unk_548 != 0) {
        wk->unk_1FE += 8;
    }
}
