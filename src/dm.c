#include "common.h"
#include "plw.h"
#include "m2c.h"
void super_add(PLW *wk, s32 n);
void super_calc(PLW *wk, s32 n);
void pshl_vs_sub(PLW *wk, PLW *sh);
s32 hit_range_ck2(PLW *wk1, PLW *wk2, HITBOX *b1, HITBOX *b2);
static void judge_mark_add();

extern u8 hs_timer_tbl[];

extern u8 atemi_ok_flag;
extern s8 keep_p1[6];
extern s8 keep_p2[6];
void damage_set(PLW *atk, PLW *def);
void calc_main(PLW *atk, PLW *def);
void hs_timer_set(PLW *atk, PLW *def);
void shl_slow_ck(PLW *atk, PLW *def);
void shock_set(PLW *atk, PLW *def);
void hit_mark_set(PLW *def);
void hit_flag_set(PLW *atk, PLW *def);
void score_set(PLW *def);
void sp_point_set(PLW *def);
void gp_at_checker(PLW *atk, PLW *def, s8 *keep);

void dm_data_set(PLW *atk, PLW *def);
extern s16 grd_at_buff;
extern s16 grd_at_org;
extern ATKBOX *hit_keeper[2];
extern s16 pl_piyo_ctr_tbl[];
extern s16 vital_total[2];
s8 blocking_ok_ck(PLW *wk, ATKBOX *ab);
void blocking_set(PLW *wk, PLW *atk, u8 kind);
s8 jd_ok_ck(PLW *wk, ATKBOX *ab);
void jd_set(PLW *wk, PLW *atk, u8 kind, ATKBOX *ab);
void grd_special(PLW *atk, PLW *def);
void pl17_sado_set(PLW *wk);
void pl_hit_tbl_sd(PLW *wk, s32 no);
void pl17_kaesi_set(PLW *wk, PLW *atk);
void pl16_atemi_set(PLW *wk);
void pl23_gatck_set(PLW *wk);
void pl23_golf_set(PLW *wk, PLW *atk);
void pl_guard_sd(PLW *wk);
void pl_atemi_sd(PLW *wk);
void pl29_crack_set(PLW *wk);
void no_guard_sub(PLW *atk, PLW *def);
void land_pos_set(PLW *wk);
void pl_spin_sd(PLW *wk);
void dm_set_h_back(PLW *wk);
void dm_set_sit0(PLW *wk);
void dm_set_sit1(PLW *wk);
void dm_set_sit2(PLW *wk);
void dm_set_head0(PLW *wk);
void dm_set_head1(PLW *wk);
void dm_set_head2(PLW *wk);
void dm_set_body0(PLW *wk);
void dm_set_body1(PLW *wk);
void dm_set_body2(PLW *wk);
void dm_set_down(PLW *wk);
void dm_set_dkihon(PLW *wk);
static s32 grd_enable_ck(PLW *def, PLW *atk, ATKBOX *ab);
void auto_grd_time_set(PLW *wk);
void Vib_req(s32 no, s32 kind);
void gc_ctr_set(PLW *wk);
extern s16 vital_buff0[2];
extern u8 dm_calc_flag;
extern s16 dm_buff;
extern u8 atck_level_tbl[];
void atck_calc(PLW *wk);
void def_calc(PLW *wk);
static void kezuri_calc(PLW *wk, ATKBOX *ab);
void total_calc(PLW *wk, ATKBOX *ab);
static void calc_die_set(PLW *atk, PLW *def);
extern s8 auto_grd_timer[2];
void no_guard_set(PLW *atk, PLW *def);
void hit_mark_head(PLW *wk);
void hit_mark_body(PLW *wk);
void hit_mark_foot(PLW *wk);
void cam_shake_set(u8 lv);
void ef_guard_set(PLW *wk);
void ef_gcrush_set(PLW *wk);
void ef_hit_set(PLW *wk);
s32 na_check(void);
void CpSnd_na_vo_Req(s32 no, s32 kind);
u32 Rnd(void);

void dist_init(PLW *wk);
void pshl_pshl_check(void);
void pshl_pl_check(void);
void player_check();
void check(void) {
    player_work[0].hit_atk = 0;
    player_work[1].hit_atk = 0;
    player_work[0].hit_from = 0;
    player_work[1].hit_from = 0;
    player_work[0].counter_hit = 0;
    player_work[1].counter_hit = 0;
    player_work[0].unk_17C[6] = 0;
    player_work[1].unk_17C[6] = 0;
    player_work[0].atemi_flag = 0;
    player_work[1].atemi_flag = 0;
    if (Sys->unk_12E[0] == 0) auto_grd_timer[0] = 0;
    if (Sys->unk_12E[1] == 0) auto_grd_timer[1] = 0;
    if ((u8)player_work[0].super_freeze == 0 && (u8)player_work[1].super_freeze == 0) {
        if (Sys->unk_12E[0] == 2) auto_grd_timer[0] = 2;
        if (Sys->unk_12E[1] == 2) auto_grd_timer[1] = 2;
        if (auto_grd_timer[0]) auto_grd_timer[0]--;
        if (auto_grd_timer[1]) auto_grd_timer[1]--;
        dist_init(&player_work[0]);
        dist_init(&player_work[1]);
        pshl_pshl_check();
        dist_init(&player_work[0]);
        dist_init(&player_work[1]);
        player_check();
        dist_init(&player_work[0]);
        dist_init(&player_work[1]);
        pshl_pl_check();
    }
    if (Sys->unk_150) {
        Sys->unk_150--;
        return;
    }
    if (M2C_FIELD(Sys, s32 *, 0x120) == 300 && M2C_FIELD(Sys, s8 *, 0x115) == 0) {
        Sys->unk_150 = 300;
        if (Sys->unk_030 != 0x40 && player_work[0].ko_state == 0 && player_work[1].ko_state == 0 && (s8)na_check() == 1) {
            CpSnd_na_vo_Req(0x8C, 8);
        }
    }
}


s64 pl_na_check(PLW *arg0);
s32 na_check(void) {
    if (((s64) (pl_na_check(player_work) << 0x38) >> 0x38) == 0) {
        return 0;
    }
    return !(((s64) (pl_na_check(&player_work[1]) << 0x38) >> 0x38) == 0);
}

s64 pl_na_check(PLW *arg0) {
    s8 temp_v1;

    if (arg0->is_cpu != 0) {
        temp_v1 = arg0->char_id;
        if (temp_v1 == 0xD || temp_v1 == 0x19 || (u32)(temp_v1 - 0x2D) < 2U) {
            return 0;
        }
    }
    return 1;
}

void hit_mark_body(PLW *wk);
void pl_ck_sub();
void dm_data_set(PLW *atk, PLW *def);
void hit_checker();

void player_check(PLW *wk) {
    pl_ck_sub(player_work, &player_work[1]);
    pl_ck_sub(&player_work[1], player_work);
    hit_checker(player_work, &player_work[1]);
}

/* Attacker wk's current attack box vs defender em's head/body/foot hurtboxes. */
void pl_ck_sub(PLW *wk, PLW *em) {
    ATKBOX *ab;
    s16 d;

    ab = &wk->atk_tbl[wk->frame->atk_idx];
    wk->hit_parts = 0;
    if (em->air_flag && !em->juggle_timer && ab->unk_1F < em->juggle_cnt && !wk->oricom_timer) return;
    if (wk->work_status != 1) return;
    if (wk->no_atk_flag) return;
    if (wk->catch_state) return;
    if (vs_no_hit_ck(em) != 1) return;
    if (!wk->ignore_def_attr && em->frame->unk_0D == DEF_ATTR_INVULN) return;
    if (wk->frame->atk_idx) {
        if (at_shl_ck(wk) == 1 || em->hit_id != ab->unk_0E) {
            if (em->hurt_idx[0]) {
                if (hit_range_ck(wk, em, &ab->box, &em->hurt_tbl[0][em->hurt_idx[0]]) == 1) {
                    wk->hit_parts += 1;
                    em->hit_pos[0].x_other = em->hit_x_other;
                    em->hit_pos[0].x_self = em->hit_x_self;
                    d = em->hit_x_other - em->hit_x_self;
                    if (d < 0) d = -d;
                    em->hit_dist[0] = d;
                    em->hit_pos[0].y_other = em->hit_y_other;
                    em->hit_pos[0].y_self = em->hit_y_self;
                    d = em->hit_y_other - em->hit_y_self;
                    if (d < 0) d = -d;
                    em->hit_dist[0] += d;
                }
            }
            if (em->hurt_idx[1]) {
                if (hit_range_ck(wk, em, &ab->box, &em->hurt_tbl[1][em->hurt_idx[1]]) == 1) {
                    wk->hit_parts += 2;
                    em->hit_pos[1].x_other = em->hit_x_other;
                    em->hit_pos[1].x_self = em->hit_x_self;
                    d = em->hit_x_other - em->hit_x_self;
                    if (d < 0) d = -d;
                    em->hit_dist[1] = d;
                    em->hit_pos[1].y_other = em->hit_y_other;
                    em->hit_pos[1].y_self = em->hit_y_self;
                    d = em->hit_y_other - em->hit_y_self;
                    if (d < 0) d = -d;
                    em->hit_dist[1] += d;
                }
            }
            if (em->hurt_idx[2]) {
                if (hit_range_ck(wk, em, &ab->box, &em->hurt_tbl[2][em->hurt_idx[2]]) == 1) {
                    wk->hit_parts += 4;
                    em->hit_pos[2].x_other = em->hit_x_other;
                    em->hit_pos[2].x_self = em->hit_x_self;
                    d = em->hit_x_other - em->hit_x_self;
                    if (d < 0) d = -d;
                    em->hit_dist[2] = d;
                    em->hit_pos[2].y_other = em->hit_y_other;
                    em->hit_pos[2].y_self = em->hit_y_self;
                    d = em->hit_y_other - em->hit_y_self;
                    if (d < 0) d = -d;
                    em->hit_dist[2] += d;
                }
            }
            if (wk->hit_parts) {
                em->hit_atk = ab;
                em->hit_from = wk;
            }
        }
    }
    if (_isdip(0, 6)) {
        wk->hit_parts += 1;
        em->vital = 0;
        em->hit_atk = wk->atk_tbl + 1;
        em->hit_from = wk;
    }
}

void dist_init(PLW *wk) {
    u16 *d = (u16 *)wk->hit_dist;
    d[0] = 0xFFFF;
    d[1] = 0xFFFF;
    d[2] = 0xFFFF;
    wk->hit_pos[0].x_other = 0xFFFF;
    wk->hit_pos[0].y_other = 0xFFFF;
    wk->hit_pos[1].x_other = 0xFFFF;
    wk->hit_pos[1].y_other = 0xFFFF;
    wk->hit_pos[2].x_other = 0xFFFF;
    wk->hit_pos[2].y_other = 0xFFFF;
}

s32 vs_no_hit_ck();
s32 vs_no_hit_ck(PLW *wk) {
    if ((wk->work_status == 1) && (wk->catch_state == CATCH_NONE) && ((u8) wk->invuln_flag == 0) && (wk->unk_252[3] == 0) && (wk->invuln_timer == 0) && (wk->unk_14F[0] == 0) && (wk->dizzy_flag == 0) && (wk->frame->hurt_set != 0)) {
        return 1;
    }
    return 0;
}

void hit_check_sub(PLW *p1, PLW *p2) {
    if (p1->routine_1 != PL_R1_DAMAGE && p1->routine_1 != PL_R1_THROWN) {
        keep_p1[0] = p1->routine_1;
        keep_p1[1] = p1->routine_2;
        keep_p1[2] = p1->step;
        keep_p1[3] = p1->strength;
        keep_p1[4] = p1->frame->atk_idx;
    }
    if (p2->routine_1 != PL_R1_DAMAGE && p2->routine_1 != PL_R1_THROWN) {
        keep_p2[0] = p2->routine_1;
        keep_p2[1] = p2->routine_2;
        keep_p2[2] = p2->step;
        keep_p2[3] = p2->strength;
        keep_p2[4] = p2->frame->atk_idx;
    }
}

void hit_checker(PLW *p1, PLW *p2) {
    hit_check_sub(p1, p2);
    if (p1->work_status == 1 && p2->work_status == 1) {
        if (p1->hit_atk) {
            if (p2->hit_atk) {
                dm_data_set(p1, p2);
                dm_data_set(p2, p1);
                gp_at_checker(p1, p2, keep_p2);
                gp_at_checker(p2, p1, keep_p1);
            } else {
                dm_data_set(p2, p1);
                gp_at_checker(p2, p1, keep_p1);
            }
        } else if (p2->hit_atk) {
            dm_data_set(p1, p2);
            gp_at_checker(p1, p2, keep_p2);
        }
    }
}

static void fko_mark_add(PLW *arg0, ATKBOX *arg1, s32 arg2);
static s32 gp_at_sub(PLW *wk, ATKBOX *ab, s8 *keep);
static s32 gp_dm_sub(PLW *wk, ATKBOX *ab, PLW *def);
s32 gp_fko_sub();
void gp_at_checker(PLW *atk, PLW *def, s8 *keep) {
    s8 temp_a0;

    if (def->atemi_flag == 0) {
        if (def->vital >= 0) {
            judge_mark_add(atk, gp_at_sub(atk, def->hit_atk, keep));
        } else if (def->ko_state == KO_TRIGGERED) {
            def->ko_state = KO_GP_CHECKED;
            fko_mark_add(atk, def->hit_atk, gp_fko_sub(atk, def->hit_atk));
        }
        temp_a0 = def->routine_1;
        if ((temp_a0 == 1) || (temp_a0 == 3)) {
            if (atk->routine_1 == PL_R1_THROW) {
                if (((u8) def->unk_190[2] != 0) && (def->combo_cnt == 1)) {
                    judge_mark_add(def, gp_dm_sub(atk, def->hit_atk, def));
                }
            } else {
                judge_mark_add(def, gp_dm_sub(atk, def->hit_atk, def));
            }
        }
    }
}

static s32 gp_at_calc(void *arg0, void *arg1, s32 arg2);
static s32 gp_at_sub(PLW *wk, ATKBOX *ab, s8 *keep) {
    if (wk->oricom_timer != 0) {
        return gp_at_calc(wk, keep, 6);
    }
    if (ab->kind == 2) {
        switch (wk->strength) {
        default:
            return gp_at_calc(wk, keep, 4);
        case STR_MEDIUM:
            return gp_at_calc(wk, keep, 5);
        case STR_HEAVY:
            return gp_at_calc(wk, keep, 7);
        }
    } else if (ab->kind == 1) {
        return gp_at_calc(wk, keep, 3);
    } else if (ab->kind == 3) {
        return gp_at_calc(wk, keep, 3);
    } else {
        switch (wk->strength) {
        default:
            return gp_at_calc(wk, keep, 0);
        case STR_MEDIUM:
            return gp_at_calc(wk, keep, 1);
        case STR_HEAVY:
            return gp_at_calc(wk, keep, 2);
        }
    }
}

static s32 gp_dm_calc(PLW *wk, s32 kind);
static s32 gp_dm_sub(PLW *wk, ATKBOX *ab, PLW *def) {
    s32 r;

    if (wk->oricom_timer != 0) {
        return gp_dm_calc(def, 5);
    }
    if (ab->kind == 2) {
        switch (wk->strength) {
        default:
            r = gp_dm_calc(def, 4);
            break;
        case STR_MEDIUM:
            r = gp_dm_calc(def, 5);
            break;
        case STR_HEAVY:
            r = gp_dm_calc(def, 6);
            break;
        }
    } else if (ab->kind == 1) {
        r = gp_dm_calc(def, 3);
    } else if (ab->kind == 3) {
        r = gp_dm_calc(def, 3);
    } else {
        switch (wk->strength) {
        default:
            r = gp_dm_calc(def, 0);
            break;
        case STR_MEDIUM:
            r = gp_dm_calc(def, 1);
            break;
        case STR_HEAVY:
            r = gp_dm_calc(def, 2);
            break;
        }
    }
    return r;
}

static s32 gp_fko_calc(void *arg0, s32 arg1);
s32 gp_fko_sub(wk, ab, def)
    PLW *wk;
    ATKBOX *ab;
    void *def;
{
    s32 r;

    if (wk->oricom_timer != 0) {
        return gp_fko_calc(def, 4);
    }
    if (ab->kind == 2) {
        switch (wk->strength) {
        case STR_LIGHT:
        default:
            r = gp_fko_calc(def, 2);
            break;
        case STR_MEDIUM:
            r = gp_fko_calc(def, 3);
            break;
        case STR_HEAVY:
            r = gp_fko_calc(def, 5);
            break;
        }
    } else if (ab->kind == 1) {
        r = gp_fko_calc(def, 1);
    } else if (ab->kind == 3) {
        r = gp_fko_calc(def, 1);
    } else {
        r = gp_fko_calc(def, 0);
    }
    return r;
}

M2C_UNK gp_judge(void *, s32);
extern s32 gp_at_tbl[][3];
static s32 gp_at_calc(void *arg0, void *arg1, s32 arg2) {
    s32 var_s1;
    u8 temp_v1;
    void *temp_a2;

    temp_a2 = M2C_FIELD(arg0, void **, 0x3B0);
    if ((M2C_FIELD(temp_a2, s8 *, 0x1A2) != 0) || (M2C_FIELD(temp_a2, u8 *, 0x1A1) != 0)) {
        var_s1 = 1;
        M2C_FIELD(arg1, u8 *, 0) = (u8) M2C_FIELD(temp_a2, s8 *, 5);
        M2C_FIELD(arg1, u8 *, 1) = (u8) M2C_FIELD(temp_a2, s8 *, 6);
        M2C_FIELD(arg1, s8 *, 2) = (s8) M2C_FIELD(temp_a2, s8 *, 7);
        M2C_FIELD(arg1, s8 *, 3) = 0;
        M2C_FIELD(arg1, u8 *, 4) = 0U;
        M2C_FIELD(arg1, u8 *, 5) = 0U;
        gp_judge(arg0, var_s1);
    } else if (((M2C_FIELD(arg1, u8 *, 5) != 0) || (temp_v1 = M2C_FIELD(arg1, u8 *, 1), (temp_v1 == 0xD)) || (temp_v1 == 0x12) || ((M2C_FIELD(arg1, u8 *, 0) == 0) && (temp_v1 == 6))) && (M2C_FIELD(temp_a2, s8 *, 5) != 3)) {
        var_s1 = 0;
        gp_judge(arg0, 2);
    } else {
        if (M2C_FIELD(arg1, u8 *, 4) != 0) {
            var_s1 = 2;
            gp_judge(arg0, 0);
        } else {
            var_s1 = 1;
            gp_judge(arg0, var_s1);
        }
    }
    return gp_at_tbl[arg2][var_s1];
}

extern s32 gp_guard_tbl[7][3];
extern s8 gp_guard_timer[2];
static s32 gp_dm_calc(PLW *wk, s32 kind) {
    s32 var_s1;

    if (wk->dm_kind == DM_KIND_GUARD && wk->routine_1 != PL_R1_THROWN && wk->vital >= 0) {
        if (wk->gcrush_timer != 0 || wk->guard_crush != 0) {
            var_s1 = 0;
            gp_judge(wk, 2);
        } else if (gp_guard_timer[wk->slot] < 9) {
            var_s1 = 2;
            gp_judge(wk, 0);
        } else {
            var_s1 = 1;
            gp_judge(wk, var_s1);
        }
    } else {
        var_s1 = 0;
        gp_judge(wk, 2);
    }
    return gp_guard_tbl[kind][var_s1];
}

extern s32 fko_level_tbl[][6];
static s32 gp_fko_calc(void *arg0, s32 arg1) {
    u8 *p = (u8 *)arg0;
    u8 t = p[1];
    s32 i;

    if (t == 8) {
        if (p[4] != 0) {
            i = 5;
        } else {
            i = 4;
        }
    } else if (t == 7) {
        i = 2;
    } else if (t == 5 || (t == 3 && p[2] == 3)) {
        i = 1;
    } else {
        i = 0;
    }
    return fko_level_tbl[arg1][i];
}

static void judge_mark_add(void *a0, void *a1) {
    pl_gp_calc(a0, a1, (void *)-1);
}

void bonus_gp_calc(PLW *, s32);
static void fko_mark_add(PLW *arg0, ATKBOX *arg1, s32 arg2) {
    PLW *temp_a0;
    PLW *temp_s0;

    temp_a0 = arg0->opp;
    temp_s0 = temp_a0->hit_from;
    Sys->unk_03B[0xE0] = 0;
    if ((arg0->vital >= 0) && (temp_a0->vital < 0)) {
        if (arg0->is_cpu == 0) {
            bonus_gp_calc(arg0, arg2);
        } else {
            pl_gp_calc(temp_a0, -arg2, -1);
        }
        arg0->unk_518[0x23] = arg1->kind;
        if (arg0->unk_518[0x23] == 3) {
            arg0->unk_518[0x23] = 1;
        }
        if (arg0->unk_518[0x23] == 2) {
            Sys->unk_03B[0xE0] = arg0->unk_518[0x25] + 2;
        }
        if (temp_s0->oricom_timer != 0) {
            arg0->unk_518[0x23] = 4;
            Sys->unk_03B[0xE0] = arg0->unk_518[0x25] + 2;
        }
        if (arg2 > 0xC350) {
            arg0->unk_518[0x23] = 5;
            Sys->unk_03B[0xE0] = 1;
        }
        if ((arg0->char_id == CHAR_GOU) && ((u16) arg0->sp_id == SP_GOU_SHUNGOKUSATSU) && (arg0->routine_2 == PL_R2_SUPER) && (arg0->step == 6)) {
            Sys->unk_03B[0xE0] = 4;
        }
        if ((arg0->char_id == CHAR_SGK) && ((u16) arg0->sp_id == SP_SGK_SHUNGOKUSATSU) && (arg0->routine_2 == PL_R2_SUPER) && (arg0->step == 6)) {
            Sys->unk_03B[0xE0] = 4;
        }
        if ((arg0->char_id == CHAR_RY2) && ((u16) arg0->sp_id == SP_RY2_SHUNGOKUSATSU) && (arg0->routine_2 == PL_R2_SUPER) && (arg0->step == 6)) {
            Sys->unk_03B[0xE0] = 4;
        }
        if ((arg0->char_id == CHAR_GOD) && ((u16) arg0->sp_id == SP_GOD_LAST_JUDGEMENT) && (arg0->routine_2 == PL_R2_SUPER) && (arg0->step == 6)) {
            Sys->unk_03B[0xE0] = 4;
        }
    }
}

void dm_data_set(PLW *atk, PLW *def) {
    atemi_ok_flag = 0;
    damage_set(atk, def);
    if (!atemi_ok_flag) {
        calc_main(atk, def);
        hs_timer_set(atk, def);
        shl_slow_ck(atk, def);
        shock_set(atk, def);
        hit_mark_set(def);
        hit_flag_set(atk, def);
        score_set(def);
    }
    sp_point_set(def);
}

void score_set(PLW *def) {

}

/* Hit spark on the hurtbox part with the smallest contact distance. */
void hit_mark_set(PLW *wk) {
    if ((u16)wk->hit_dist[1] > (u16)wk->hit_dist[0]) {
        if ((u16)wk->hit_dist[0] < (u16)wk->hit_dist[2]) {
            hit_mark_head(wk);
        } else {
            hit_mark_foot(wk);
        }
    } else if ((u16)wk->hit_dist[1] < (u16)wk->hit_dist[2]) {
        hit_mark_body(wk);
    } else {
        hit_mark_foot(wk);
    }
    wk->unk_1B8++;
}

void hit_mark_head(PLW *wk) {
    wk->hit_x_other = wk->hit_pos[0].x_other;
    wk->hit_x_self = wk->hit_pos[0].x_self;
    wk->hit_y_other = wk->hit_pos[0].y_other;
    wk->hit_y_self = wk->hit_pos[0].y_self;
    hit_mark_sub(wk);
}

void hit_mark_body(PLW *wk) {
    wk->hit_x_other = wk->hit_pos[1].x_other;
    wk->hit_x_self = wk->hit_pos[1].x_self;
    wk->hit_y_other = wk->hit_pos[1].y_other;
    wk->hit_y_self = wk->hit_pos[1].y_self;
    hit_mark_sub(wk);
}

void hit_mark_foot(PLW *wk) {
    wk->hit_x_other = wk->hit_pos[2].x_other;
    wk->hit_x_self = wk->hit_pos[2].x_self;
    wk->hit_y_other = wk->hit_pos[2].y_other;
    wk->hit_y_self = wk->hit_pos[2].y_self;
    hit_mark_sub(wk);
}

/* Spark position = midpoint of the contact points; camera shake, hit/guard effect and sound. */
void hit_mark_sub(PLW *wk) {
    ATKBOX *ab = wk->hit_atk;
    s16 y;

    if (ab->shake >= 0) cam_shake_set(ab->shake);
    y = wk->hit_y_self + (wk->hit_y_other - wk->hit_y_self) / 2;
    wk->hit_mark_x = wk->hit_x_self + (wk->hit_x_other - wk->hit_x_self) / 2;
    wk->hit_mark_y = y;
    if (wk->dm_kind < 0) {
        if (!wk->guard_crush) {
            if (ab->unk_14 >= 0) ef_guard_set(wk);
            pl_guard_sd(wk);
        } else {
            ef_gcrush_set(wk);
        }
    } else {
        if (ab->unk_14 >= 0) ef_hit_set(wk);
        if (ab->unk_0F != -1) pl_hit_tbl_sd(wk, ab->unk_0F);
    }
}

void shl_slow_ck(PLW *atk, PLW *def) {
    PLW *temp_s0;
    ATKBOX *temp_s1;

    temp_s1 = def->hit_atk;
    temp_s0 = atk->owner;
    if (at_shl_ck(atk) == 1) {
        def->unk_17C[6] = 1;
        if (temp_s1->kind == 2) {
            temp_s0->shl_hit = 2;
            def->shl_hit = -2;
        } else {
            temp_s0->shl_hit = 1;
            def->shl_hit = -1;
            return;
        }
    }
}

void hit_flag_set(PLW *atk, PLW *def) {
    ATKBOX *temp_s1;
    PLW *temp_s0;

    temp_s1 = def->hit_atk;
    temp_s0 = atk->owner;
    if (def->dm_kind == DM_KIND_GUARD) {
        atk->hit_flag = HIT_GUARDED;
        if (at_shl_ck(atk) == 1) {
            if (temp_s1->kind == 2) {
                temp_s0->shl_hit = -2;
            } else {
                temp_s0->shl_hit = -1;
            }
        }
    }
}

/* Unguardable hit (frame attr out of 0..3, or defender +0x1A2/+0x1A1). */
void no_guard_sub(PLW *atk, PLW *def) {
    no_guard_set(atk, def);
    shl_slow_ck(atk, def);
    shock_set(atk, def);
    hit_flag_set(atk, def);
}

/* Hitstop (freeze frames) for both players from the attack entry. */
void hs_timer_set(PLW *atk, PLW *def) {
    s8 lv = def->hit_atk->hitstop_lv;
    u8 *t;
    u8 a, d;

    if (lv >= 0) {
        if (def->dm_kind != DM_KIND_GUARD) {
            t = &hs_timer_tbl[lv * 4];
        } else {
            t = &hs_timer_tbl[lv * 4 + 2];
        }
        a = t[0];
        d = t[1];
        if (!def->guard_crush) {
            atk->hitstop = a;
            def->hitstop = d;
        } else {
            if (a < 16) a = 16;
            if (d < 16) d = 16;
            atk->hitstop = a;
            def->hitstop = d;
        }
    } else {
        atk->hitstop = 0;
        def->hitstop = 0;
    }
    if (atk->oricom_timer) {
        atk->hitstop /= 2;
        def->hitstop /= 2;
    }
}

void slow_time_set(PLW *wk, s8 arg1);
void dm_calc_die(PLW *arg0);
void dm_cnt_calc(PLW *arg0, PLW *arg1);
void piyo_calc(PLW *wk);
extern void (*dm_set_jmp_jmp__537[])();
extern void (*dm_set_nml_jmp__536[])();
void no_guard_set(PLW *atk, PLW *def) {
    PLW *var_s0;
    ATKBOX *temp_s1;
    PLW *temp_v1;
    s8 temp_a0;
    s8 temp_a1;
    s8 temp_v1_2;

    var_s0 = atk;
    temp_s1 = def->hit_atk;
    if (at_shl_ck(atk) == 1) {
        var_s0 = atk->owner;
    }
    if (Sys->unk_03B[0xDA] == 0) {
        Sys->unk_03B[0xDA] = def->side + 1;
        if (var_s0->is_cpu != 0) {
            temp_v1 = var_s0->opp;
            temp_v1->unk_518[0x2B] += 1;
        }
    }
    dm_cnt_calc(var_s0, def);
    def->unk_190[2] = 1;
    def->reversal_timer = 0;
    if ((def->atck_flag != 0) && (M2C_FIELD(def->frame_attr, s8 *, 3) >= 0)) {
        def->counter_hit = 1;
        def->unk_252[0] = 1;
        pl_counter_sd(def);
    }
    if ((def->prev_routine_1 == PL_R1_FREE) && (def->prev_routine_2 == PL_R2_RUN)) {
        def->counter_hit = 1;
        def->unk_252[0] = 1;
        pl_counter_sd(def);
    }
    if (def->counter_hit == 0) {
        s8 *sysp = (s8 *)Sys;
        temp_v1_2 = sysp[0x14E + def->slot];
        switch (temp_v1_2) {                        /* irregular */
        case 2:
            if (!(Rnd() & 1)) {
            case 1:
                temp_a0 = def->prev_routine_1;
                if ((temp_a0 != 1) && (temp_a0 != 3)) {
                    def->counter_hit = 1;
                    def->unk_252[0] = 1;
                    pl_counter_sd(def);
                }
            }
            break;
        case 0:
            break;
        }
    }
    piyo_calc(def);
    if (def->vital < 0) {
        dm_calc_die(def);
        return;
    }
    if (((u32) M2C_FIELD(Sys, u32 *, 0x120) < 0x12CU) && (Sys->unk_150 == 0)) {
        if (temp_s1->kind == 0) {
            if (atk->oricom_timer != 0) {
                goto block_29;
            }
        } else {
block_29:
            Sys->unk_150 = 0x12C;
            if ((Sys->unk_030 != 0x40) && (player_work->ko_state == KO_ALIVE) && (player_work[1].ko_state == 0) && ((s8)na_check() == 1)) {
                CpSnd_na_vo_Req(0x8D, 8);
            }
        }
    }
    def->unk_212[1] = M2C_FIELD(temp_s1, s8 *, 0x17);
    temp_a1 = (s8) temp_s1->unk_1D[0];
    if (temp_a1 != 0) {
        slow_time_set(def, temp_a1);
    }
    if (temp_s1->kind == 2) {
        def->unk_212[1] = 1;
        Vib_req((s32) def->slot, 5);
    }
    if (temp_s1->kind == 1) {
        Vib_req((s32) def->slot, 4);
    }
    if (temp_s1->kind == 3) {
        Vib_req((s32) def->slot, 4);
    }
    if (temp_s1->kind == 0) {
        Vib_req((s32) def->slot, 3);
    }
    if ((def->dizzy_flag != 0) || (def->air_flag != AIR_GROUND)) {
        dm_set_jmp_jmp__537[temp_s1->dm_kind](def, temp_s1);
    } else {
        dm_set_nml_jmp__536[temp_s1->dm_kind](def, temp_s1);
    }
    if (def->dm_kind == DM_KIND_TOBI) {
        if (def->ko_state == KO_ALIVE) {
            pl_all_stop(def);
            CpSnd_pl_vo_Req(def, ((Rnd() & 1) + 2) & 0xFF);
        }
    } else if (def->down_flag != 0) {
        if (def->ko_state == KO_ALIVE) {
            pl_all_stop(def);
            CpSnd_pl_vo_Req(def, ((Rnd() & 1) + 2) & 0xFF);
        }
    } else {
        pl_dm1_sd(def);
    }
}

void dm_set_h_back(PLW *wk);
extern void (*dm_set_die_jmp__612[])();
void dm_calc_die(PLW *arg0) {
    ATKBOX *temp_s0;
    s8 temp_a1;
    s8 temp_v1;

    temp_s0 = arg0->hit_atk;
    Vib_req((s32) arg0->slot, 5);
    if ((arg0->air_flag == AIR_GROUND) && ((*(u8 *)&arg0->guard_flag != GUARD_NONE) || (temp_s0->dm_kind == DM_KIND_KUZURE) || (temp_s0->dm_kind == DM_KIND_KUZURE_KO))) {
        arg0->crouch = 0;
        arg0->down_flag = 1;
        arg0->invuln_flag = 1;
        arg0->dm_kind = DM_KIND_KUZURE_KO;
        dm_set_h_back(arg0);
        pl_die2_sd(arg0);
        temp_a1 = temp_s0->unk_1D[0];
        if (temp_a1 != 0) {
            slow_time_set(arg0, temp_a1);
        }
        return;
    }
    arg0->down_flag = 1;
    arg0->unk_190[2] = 1;
    arg0->guard_crush = 0;
    arg0->dm_kind = temp_s0->dm_kind;
    temp_a1 = temp_s0->unk_1D[0];
    if (temp_a1 != 0) {
        slow_time_set(arg0, temp_a1);
    }
    dm_set_die_jmp__612[temp_s0->dm_kind](arg0);
    pl_die1_sd(arg0);
}

void dm_set_nml(PLW *wk) {
    ATKBOX *ab = wk->hit_atk;

    if ((u16)wk->hit_dist[0] < (u16)wk->hit_dist[1]) {
        if (ab->dm_kind == 0) {
            dm_set_head0(wk);
        } else if (ab->dm_kind == 1) {
            dm_set_head1(wk);
        } else {
            dm_set_head2(wk);
        }
    } else if (ab->dm_kind == 0) {
        dm_set_body0(wk);
    } else if (ab->dm_kind == 1) {
        dm_set_body1(wk);
    } else {
        dm_set_body2(wk);
    }
}

void dm_set_head0(PLW *wk);
void dm_set_head1(PLW *wk);
void dm_set_head2(PLW *wk);
void dm_set_body0(PLW *wk);
void dm_set_body1(PLW *wk);
void dm_set_body2(PLW *wk);
void dm_set_down(PLW *wk);
void dm_set_dkihon(PLW *wk);

void dm_set_head0(PLW *wk) {
    if (wk->crouch == 0) {
        wk->dm_kind = DM_KIND_HEAD_L;
        dm_set_h_back(wk);
    } else {
        dm_set_sit0(wk);
    }
}

void dm_set_head1(PLW *wk);
void dm_set_head2(PLW *wk);
void dm_set_body0(PLW *wk);
void dm_set_body1(PLW *wk);
void dm_set_body2(PLW *wk);
void dm_set_down(PLW *wk);
void dm_set_dkihon(PLW *wk);

void dm_set_head1(PLW *wk) {
    if (wk->crouch == 0) {
        wk->dm_kind = DM_KIND_HEAD_M;
        dm_set_h_back(wk);
    } else {
        dm_set_sit1(wk);
    }
}

void dm_set_head2(PLW *wk);
void dm_set_body0(PLW *wk);
void dm_set_body1(PLW *wk);
void dm_set_body2(PLW *wk);
void dm_set_down(PLW *wk);
void dm_set_dkihon(PLW *wk);

void dm_set_head2(PLW *wk) {
    if (wk->crouch == 0) {
        wk->dm_kind = DM_KIND_HEAD_H;
        dm_set_h_back(wk);
    } else {
        dm_set_sit2(wk);
    }
}

void dm_set_body0(PLW *wk);
void dm_set_body1(PLW *wk);
void dm_set_body2(PLW *wk);
void dm_set_down(PLW *wk);
void dm_set_dkihon(PLW *wk);

void dm_set_body0(PLW *wk) {
    if (wk->crouch == 0) {
        wk->dm_kind = DM_KIND_BODY_L;
        dm_set_h_back(wk);
    } else {
        dm_set_sit0(wk);
    }
}

void dm_set_body1(PLW *wk);
void dm_set_body2(PLW *wk);
void dm_set_down(PLW *wk);
void dm_set_dkihon(PLW *wk);

void dm_set_body1(PLW *wk) {
    if (wk->crouch == 0) {
        wk->dm_kind = DM_KIND_BODY_M;
        dm_set_h_back(wk);
    } else {
        dm_set_sit1(wk);
    }
}

void dm_set_body2(PLW *wk);
void dm_set_down(PLW *wk);
void dm_set_dkihon(PLW *wk);

void dm_set_body2(PLW *wk) {
    if (wk->crouch == 0) {
        wk->dm_kind = DM_KIND_BODY_H;
        dm_set_h_back(wk);
    } else {
        dm_set_sit2(wk);
    }
}

void dm_set_sit0(PLW *wk);
void dm_set_sit1(PLW *wk);
void dm_set_sit2(PLW *wk);
void dm_set_head0(PLW *wk);
void dm_set_head1(PLW *wk);
void dm_set_head2(PLW *wk);
void dm_set_body0(PLW *wk);
void dm_set_body1(PLW *wk);
void dm_set_body2(PLW *wk);
void dm_set_down(PLW *wk);
void dm_set_dkihon(PLW *wk);

void dm_set_sit0(PLW *wk) {
    wk->dm_kind = DM_KIND_CROUCH_L;
    dm_set_h_back(wk);
}

void dm_set_sit1(PLW *wk);
void dm_set_sit2(PLW *wk);
void dm_set_head0(PLW *wk);
void dm_set_head1(PLW *wk);
void dm_set_head2(PLW *wk);
void dm_set_body0(PLW *wk);
void dm_set_body1(PLW *wk);
void dm_set_body2(PLW *wk);
void dm_set_down(PLW *wk);
void dm_set_dkihon(PLW *wk);

void dm_set_sit1(PLW *wk) {
    wk->dm_kind = DM_KIND_CROUCH_M;
    dm_set_h_back(wk);
}

void dm_set_sit2(PLW *wk);
void dm_set_head0(PLW *wk);
void dm_set_head1(PLW *wk);
void dm_set_head2(PLW *wk);
void dm_set_body0(PLW *wk);
void dm_set_body1(PLW *wk);
void dm_set_body2(PLW *wk);
void dm_set_down(PLW *wk);
void dm_set_dkihon(PLW *wk);

void dm_set_sit2(PLW *wk) {
    wk->dm_kind = DM_KIND_CROUCH_H;
    dm_set_h_back(wk);
}

void dm_set_tobi(PLW *wk) {
    ATKBOX *ab = wk->hit_atk;

    if (wk->opp->oricom_timer == 0) {
        wk->down_flag = 0;
    }
    if (wk->dizzy_flag || ab->kind || wk->vital < 0 || wk->down_flag) {
        dm_set_down(wk);
    } else {
        wk->dm_kind = DM_KIND_TOBI;
    }
}

void dm_set_down(PLW *wk);
void dm_set_dkihon(PLW *wk);

void dm_set_down(PLW *wk) {
    wk->down_flag = 1;
    wk->dm_kind = DM_KIND_DOWN;
}

void dm_set_vec(PLW *wk) {
    ATKBOX *ab = wk->hit_atk;

    wk->down_flag = 1;
    wk->dm_kind = ab->dm_kind;
}

void dm_set_ashi(PLW *wk) {
    ATKBOX *ab = wk->hit_atk;

    wk->down_flag = 1;
    wk->dm_kind = ab->dm_kind;
}

void dm_set_hbokki(PLW *wk) {
    wk->crouch = 0;
    wk->dm_kind = DM_KIND_HEAD_H;
}

void dm_set_seiou(PLW *wk) {
    wk->crouch = 0;
    wk->dm_kind = DM_KIND_SEIOU;
}

void dm_set_bbokki(PLW *wk) {
    wk->crouch = 0;
    wk->dm_kind = DM_KIND_BODY_H;
}

void dm_set_kihon(PLW *wk) {
    wk->dm_kind = wk->hit_atk->dm_kind;
}

void dm_set_poison(PLW *wk) {
    ATKBOX *ab = wk->hit_atk;

    wk->crouch = 0;
    wk->poison_flag = 1;
    wk->invuln_timer = 2;
    wk->juggle_cnt = 0;
    wk->dm_kind = ab->dm_kind;
}

void dm_set_guru(PLW *wk) {
    pl_spin_sd(wk);
    dm_set_dkihon(wk);
    wk->dm_kind = DM_KIND_GURU;
}

void dm_set_dkihon(PLW *wk);

void dm_set_dkihon(PLW *wk) {
    ATKBOX *ab = wk->hit_atk;

    wk->down_flag = 1;
    wk->dm_kind = ab->dm_kind;
}

void dm_set_fdown(PLW *wk) {
    wk->down_flag = 1;
    wk->dm_kind = DM_KIND_FIRE_DOWN;
}

void dm_set_pdown(PLW *wk) {
    wk->down_flag = 1;
    wk->dm_kind = DM_KIND_PSY_DOWN;
}

void dm_set_edown(PLW *wk) {
    wk->down_flag = 1;
    wk->dm_kind = DM_KIND_ELEC_DOWN;
}

void dm_set_poidown(PLW *wk) {
    wk->down_flag = 1;
    wk->dm_kind = DM_KIND_POIS_DOWN;
}

void dm_set_die(PLW *wk) {
    wk->down_flag = 1;
    wk->dm_kind = DM_KIND_DOWN;
}

void dm_set_sleep(PLW *wk) {
    wk->dm_kind = DM_KIND_SLEEP;
    wk->air_flag = AIR_GROUND;
    wk->down_flag = 1;
    land_pos_set(wk);
}

void dm_set_ne(PLW *wk) {
    wk->dm_kind = DM_KIND_NE;
    wk->air_flag = AIR_GROUND;
    wk->down_flag = 1;
    land_pos_set(wk);
}

void dm_set_kuzure(PLW *wk) {
    wk->dm_kind = DM_KIND_KUZURE;
    wk->invuln_flag = 1;
    wk->hb_kind = 0;
}

void dm_set_ranbu(PLW *wk) {
    wk->dm_kind = wk->hit_atk->dm_kind;
}

void dm_set_land(PLW *wk) {
    wk->air_flag = AIR_GROUND;
    wk->crouch = 0;
    wk->down_flag = 0;
    land_pos_set(wk);
    wk->dm_kind = DM_KIND_BODY_H;
    dm_set_h_back(wk);
}

void dm_set_sit0(PLW *wk);
void dm_set_sit1(PLW *wk);
void dm_set_sit2(PLW *wk);
void dm_set_head0(PLW *wk);
void dm_set_head1(PLW *wk);
void dm_set_head2(PLW *wk);
void dm_set_body0(PLW *wk);
void dm_set_body1(PLW *wk);
void dm_set_body2(PLW *wk);
void dm_set_down(PLW *wk);
void dm_set_dkihon(PLW *wk);

void dm_set_h_back(PLW *wk) {
    ATKBOX *ab = wk->hit_atk;
    PLW *opp = wk->opp;

    if ((u8)wk->hb_kind < 3 && ab->kind == 0) {
        if (opp->air_flag) {
            if (opp->strength == STR_LIGHT) {
                wk->hb_kind = 0x20;
            } else {
                wk->hb_kind = 0;
            }
        }
        if (wk->counter_hit) {
            switch ((u8)wk->hb_kind) {
            case 0:
                wk->hb_kind = 0x22;
                break;
            case 1:
                wk->hb_kind = 0x23;
                break;
            case 2:
                wk->hb_kind = 0x24;
                break;
            }
        }
    }
}

void slow_time_set(PLW *wk, s8 arg1) {
    switch (arg1) {
    case 0:
        if (*(u8 *)((u8 *)wk + 0x18E) == 0) {
            Sys->unk_125 = 0x1E;
            Sys->unk_126[0] = 0x3C;
            Sys->unk_126[1] = 5;
        } else {
            Sys->unk_125 = 0x1E;
            Sys->unk_126[0] = 5;
            Sys->unk_126[1] = 5;
        }
        break;
    case 1:
        Sys->unk_125 = 0x14;
        Sys->unk_126[0] = 3;
        Sys->unk_126[1] = 3;
        break;
    }
}

void piyo_calc(PLW *wk) {
    ATKBOX *ab = wk->hit_atk;
    s8 raw = (s8) ab->unk_0B[1];
    PLW *opp = wk->opp;
    u8 dmg;
    u8 lv;

    if (raw == -1) return;
    if (wk->vital < 0) return;
    dmg = raw;
    if (dmg == 0) {
        lv = ab->level;
        if (!(lv & 0x80)) {
            switch (ab->kind) {
            case 0:
            case 1:
                dmg = lv & 0x7F;
                break;
            case 3:
            case 2:
                dmg = 0;
                break;
            }
        }
    }
    if (wk->counter_hit != 0) {
        dmg = (dmg * 120) / 100;
    }
    if (opp->oricom_timer == 0 && opp->unk_1EE[8] == 0 && opp->chain_flag == 0 && wk->unk_18C[0] == 0) {
        wk->unk_19E[0] = wk->unk_19E[0] + (s8) dmg;
        if ((u8) wk->unk_19E[0] >= (u8) wk->unk_19E[1]) {
            wk->dizzy_flag = 1;
            (*(u8 *)&wk->unk_19E[1]) += 3;
            if ((*(u8 *)&wk->unk_19E[1]) > 0x96) {
                (*(u8 *)&wk->unk_19E[1]) = 0x96;
            }
            wk->piyo_reset_timer = 0;
            wk->unk_19E[0] = 0;
            wk->unk_1DE[0] = 1;
            wk->unk_212[1] = 1;
            wk->unk_18C[0] = 1;
        }
    }
}

M2C_UNK combo_nando(PLW *);
void dm_cnt_calc(PLW *arg0, PLW *arg1) {
    u8 temp_a0;
    u8 temp_v1;

    temp_a0 = arg1->combo_cnt;
    if (temp_a0 != 0x64) {
        if ((temp_a0 == 0) || (arg1->dm_kind == DM_KIND_GUARD)) {
            vital_total[arg1->slot] = 0;
        }
        arg1->combo_cnt += 1;
        combo_nando(arg1);
        temp_a0 = arg0->unk_190[1];
        temp_v1 = arg1->combo_cnt;
        if ((s32) temp_a0 < (s32) temp_v1) {
            arg0->unk_190[1] = (s8) temp_v1;
            if ((s32) arg1->combo_cnt > 4) {
                if (Sys->unk_150 == 0) {
                    if (M2C_FIELD(Sys, u32 *, 0x120) > 0x12CU) {
                        Sys->unk_150 = 0x12C;
                        if ((Sys->unk_030 != 0x40) && (player_work->ko_state == KO_ALIVE) && (player_work[1].ko_state == 0) && ((s8) na_check() == 1)) {
                            CpSnd_na_vo_Req(0x8F, 8);
                        }
                    }
                }
            }
        }
    }
}

/* Hit resolution: parry / just defend / character counters, then hit or guard (guard crush). */
void damage_set(PLW *atk, PLW *def) {
    PLW *src;
    ATKBOX *ab;
    s8 r;
    s16 grd;

    ab = def->hit_atk;
    src = atk;
    def->guard_flag = GUARD_NONE;
    if (def->slot == 0) {
        keep_p1[5] = 0;
    } else {
        keep_p2[5] = 0;
    }
    def->reversal_timer = 0;
    grd_at_buff = 0;
    grd_at_org = 0;
    hit_keeper[def->side] = ab;
    if (at_shl_ck(atk) == 0) {
        def->hit_id = ab->unk_0E & 0x7F;
    } else {
        src = atk->owner;
    }
    def->prev_routine_1 = def->routine_1;
    def->prev_routine_2 = def->routine_2;
    def->prev_step = def->step;
    r = blocking_ok_ck(def, ab);
    if (r) {
        blocking_set(def, atk, r);
        return;
    }
    r = jd_ok_ck(def, ab);
    if (r) {
        jd_set(def, atk, r, ab);
        return;
    }
    if (!src->no_atemi) {
        switch (def->frame->unk_0D) {
        case DEF_ATTR_CNTR_GRD_SP:
            if (def->dir == def->opp_dir && (atk->hit_parts & 1) && ab->kind != 2) {
                grd_special(atk, def);
                return;
            }
            break;
        case DEF_ATTR_CNTR_PL17_SADO:
            if (!at_shl_ck(atk) && def->dir == def->opp_dir && (atk->hit_parts & 1) && ab->kind != 2) {
                atemi_ok_flag++;
                def->atemi_flag = 1;
                def->atemi_sign = 1;
                pl17_sado_set(def);
                if (ab->unk_0F != -1) pl_hit_tbl_sd(def, ab->unk_0F);
                return;
            }
            break;
        case DEF_ATTR_CNTR_PL17_KAESI:
            if (def->dir != atk->dir && at_shl_ck(atk) == 1 && atk->hit_parts && atk->shl_kaesi_ok == 1) {
                atemi_ok_flag++;
                def->atemi_flag = 1;
                def->atemi_sign = -1;
                pl17_kaesi_set(def, atk);
                return;
            }
            break;
        case DEF_ATTR_CNTR_PL16_AIR_SP:
            if (def->dir == def->opp_dir && atk->hit_parts && atk == def->opp &&
                (atk->air_flag || ab->kind == 2 || ab->kind == 1 || ab->kind == 3)) {
                atemi_ok_flag++;
                def->atemi_flag = 1;
                def->atemi_sign = 1;
                def->invuln_flag = 1;
                pl16_atemi_set(def);
                return;
            }
            break;
        case DEF_ATTR_CNTR_PL16_HIGH:
            if (def->dir == def->opp_dir && atk->hit_parts && atk == def->opp && !(ab->unk_15 & 1) &&
                !atk->air_flag && ab->kind == 0) {
                atemi_ok_flag++;
                def->atemi_flag = 1;
                def->atemi_sign = 1;
                def->invuln_flag = 1;
                pl16_atemi_set(def);
                return;
            }
            break;
        case DEF_ATTR_CNTR_PL16_LOW:
            if (def->dir == def->opp_dir && atk->hit_parts && atk == def->opp && (ab->unk_15 & 1) &&
                !atk->air_flag && ab->kind == 0) {
                atemi_ok_flag++;
                def->atemi_flag = 1;
                def->atemi_sign = 1;
                def->invuln_flag = 1;
                pl16_atemi_set(def);
                return;
            }
            break;
        case DEF_ATTR_CNTR_PL23_GATCK:
            if (def->dir == def->opp_dir && atk == def->opp && (atk->hit_parts & (1 << def->strength)) &&
                ab->kind != 2) {
                atemi_ok_flag++;
                def->invuln_flag = 1;
                pl23_gatck_set(def);
                return;
            }
            break;
        case DEF_ATTR_CNTR_PL23_GOLF:
            if (def->dir == def->opp_dir && at_shl_ck(atk) == 1 && atk->hit_parts && atk->shl_golf_ok == 1) {
                atemi_ok_flag++;
                def->atemi_sign = -1;
                def->atemi_flag = 1;
                pl23_golf_set(def, atk);
                return;
            }
            break;
        case DEF_ATTR_CNTR_ARMOR_GRD:
            if (def->dir == def->opp_dir && atk->hit_parts && atk == def->opp &&
                (ab->kind == 0 || (u32)(ab->kind - 1) < 3)) {
                atemi_ok_flag++;
                def->atemi_flag = 1;
                def->atemi_sign = 1;
                def->step++;
                def->invuln_flag = 1;
                atk->hitstop2 = 16;
                def->hitstop2 = 8;
                pl_guard_sd(atk);
                return;
            }
            break;
        case DEF_ATTR_CNTR_ARMOR_ATEMI:
            if (def->dir == def->opp_dir && atk->hit_parts && atk == def->opp && !(ab->unk_15 & 1) &&
                (ab->kind == 0 || ab->kind == 1 || ab->kind == 3)) {
                atemi_ok_flag++;
                def->atemi_flag = 1;
                def->atemi_sign = 1;
                def->step++;
                def->invuln_flag = 1;
                atk->hitstop2 = 16;
                def->hitstop2 = 0;
                pl_atemi_sd(atk);
                return;
            }
            break;
        case DEF_ATTR_CNTR_PL29_AIR_SP:
            if (def->dir == def->opp_dir && atk->hit_parts && atk == def->opp && ab->kind != 2 &&
                (atk->air_flag || ab->kind == 1 || ab->kind == 3)) {
                atemi_ok_flag++;
                def->atemi_flag = 1;
                def->atemi_sign = 1;
                def->invuln_flag = 1;
                pl29_crack_set(def);
                return;
            }
            break;
        case DEF_ATTR_CNTR_PL29_HIGH:
            if (def->dir == def->opp_dir && atk->hit_parts && atk == def->opp && !(ab->unk_15 & 1) &&
                !atk->air_flag && ab->kind == 0) {
                atemi_ok_flag++;
                def->atemi_flag = 1;
                def->atemi_sign = 1;
                def->invuln_flag = 1;
                pl29_crack_set(def);
                return;
            }
            break;
        case DEF_ATTR_CNTR_PL29_LOW:
            if (def->dir == def->opp_dir && atk->hit_parts && atk == def->opp && (ab->unk_15 & 1) &&
                !atk->air_flag && ab->kind == 0) {
                atemi_ok_flag++;
                def->atemi_flag = 1;
                def->atemi_sign = 1;
                def->invuln_flag = 1;
                pl29_crack_set(def);
                return;
            }
            break;
        case DEF_ATTR_CNTR_ARMOR_HIGH:
            if (def->dir == def->opp_dir && atk->hit_parts && atk == def->opp && !(ab->unk_15 & 1)) {
                atemi_ok_flag++;
                def->atemi_flag = 1;
                def->atemi_sign = 1;
                def->step++;
                def->invuln_flag = 1;
                pl_guard_sd(def);
                return;
            }
            break;
        case DEF_ATTR_CNTR_ARMOR_LOW:
            if (def->dir == def->opp_dir && atk->hit_parts && atk == def->opp && (ab->unk_15 & 1)) {
                atemi_ok_flag++;
                def->atemi_flag = 1;
                def->atemi_sign = 1;
                def->step++;
                def->invuln_flag = 1;
                pl_guard_sd(def);
                return;
            }
            break;
        }
    }
    atk->hit_flag = HIT_LANDED;
    def->shl_hit = 0;
    def->guard_flag = GUARD_NONE;
    if (def->slot == 0) {
        keep_p1[5] = 0;
    } else {
        keep_p2[5] = 0;
    }
    def->piyo_reset_timer = pl_piyo_ctr_tbl[def->char_id];
    def->piyo_reset_timer = 180;
    def->unk_18F = 0;
    def->guard_delay = 120;
    if (def->dizzy_flag) def->dizzy_flag = 0;
    def->bound_kind = ab->unk_0A;
    def->down_timer = ab->unk_1C;
    def->hb_kind = ab->unk_09;
    def->juggle_timer = ab->unk_19;
    def->routine_0 = 1;
    def->routine_1 = PL_R1_DAMAGE;
    def->routine_2 = PL_R2_STAND;
    def->step = 0;
    if (def->frame->unk_0D < 0 || def->frame->unk_0D >= 4 || def->gcrush_timer || def->guard_crush) {
        no_guard_sub(atk, def);
        return;
    }
    if (grd_enable_ck(def, atk, ab) == 1) {
    auto_grd_time_set(def);
    vital_total[def->slot] = 0;
    Vib_req(def->slot, 2);
    def->guard_flag = GUARD_ACTIVE;
    if (def->slot == 0) {
        keep_p1[5] = 1;
    } else {
        keep_p2[5] = 1;
    }
    def->dm_kind = DM_KIND_GUARD;
    if (ab->grd_at == 0) {
        grd = ab->level & 0x7F;
    } else if (ab->grd_at > 0) {
        grd = ab->grd_at;
    } else {
        return;
    }
    grd &= 0x7F;
    grd_at_org = grd;
    switch (src->groove) {
    case GROOVE_NONE:
    case GROOVE_A:
    case GROOVE_P:
        break;
    case GROOVE_C:
        if (src->sp_gauge >= GROOVE_C_LV1) {
            if (src->sp_gauge >= GROOVE_C_LV2) {
                if (src->sp_gauge == GROOVE_C_MAX) {
                    grd = grd * 105 / 100;
                } else {
                    grd = grd * 102 / 100;
                }
            } else {
                grd = grd * 101 / 100;
            }
        }
        break;
    case GROOVE_S:
        if (src->max_timer) grd = grd * 115 / 100;
        break;
    case GROOVE_N:
        if (src->max_timer) grd = grd * 120 / 100;
        break;
    case GROOVE_K:
        if (src->max_timer) {
            switch (ab->kind) {
            case 0:
                grd = grd * 135 / 100;
                break;
            case 1:
                grd = grd * 130 / 100;
                break;
            case 2:
                break;
            }
        }
        if (ab->kind == 2) grd = grd * 110 / 100;
        break;
    }
    grd &= 0x7F;
    if (def->air_flag) grd = grd * 150 / 100;
    grd &= 0x7F;
    grd -= (s16)(grd * 100 / 2 / 100);
    grd &= 0x7F;
    if (atk->oricom_timer) grd = grd / 4;
    if (ab->kind == 2) grd = grd / 4;
    if (atk->chain_flag) grd = grd / 2;
    if (grd == 0) grd = 1;
    grd_at_buff = grd;
    switch (Sys->unk_158[def->slot]) {
    case 2:
        grd = 0;
        break;
    case 0:
    case 3:
    case 1:
        break;
    }
    def->guard_bar -= grd;
    if (def->guard_bar < 0) {
        def->guard_crush = 1;
        def->invuln_timer = 2;
        def->guard_flag = GUARD_NONE;
    } else {
        gc_ctr_set(def);
    }
    } else {
        no_guard_sub(atk, def);
    }
}

void grd_special(PLW *atk, PLW *def) {
    atemi_ok_flag += 1;
    def->hit_mark_x = def->hit_x_self + (def->hit_x_other - def->hit_x_self) / 2;
    def->hit_mark_y = def->hit_y_self + (def->hit_y_other - def->hit_y_self) / 2;
    ef_gcancel_set(def);
    def->hitstop = 0;
    def->hit_flag = HIT_GUARDED;
    atk->hitstop2 = 0x10;
}

void auto_grd_time_set(PLW *wk) {
    s8 *base = (s8 *)Sys;
    if (base[wk->slot + 0x12E] == 1) {
        auto_grd_timer[wk->side] = 0x3C;
    }
}

/* Can the defender guard this attack? Includes the auto-guard (Sys->unk_12E) path. */
static s32 grd_enable_ck(PLW *wk, PLW *atk, ATKBOX *ab) {
    s8 attr = wk->frame->unk_0D;
    s8 flg = ab->unk_15;

    if (wk->gcrush_timer || wk->guard_crush) return 0;
    if (wk->oricom_timer) return 0;
    if (Sys->unk_12E[wk->slot] == 13) return 0;
    wk->gc_rnd_cnt = 0;
    if (Sys->unk_12E[wk->slot]) {
        if (wk->air_flag) {
            if ((wk->prev_routine_1 == PL_R1_FREE && wk->prev_routine_2 == PL_R2_AIR && wk->jump_type != JUMP_SMALL && (wk->prev_step == 1 || (u32)(wk->prev_step - 4) <= 2))
                || wk->prev_routine_2 == PL_R2_PARRY || (wk->prev_routine_1 == PL_R1_DAMAGE && wk->dm_kind == DM_KIND_GUARD)) {
                if (!wk->can_air_guard) return 0;
                if (ab->kind == 2) return 0;
                if (ab->unk_18) return 0;
                if (!at_shl_ck(atk) && !atk->air_flag) return 0;
                switch (Sys->unk_12E[wk->slot]) {
                case 0: case 1: case 2: case 4: case 5: case 6: case 7:
                    break;
                case 3:
                    if (Rnd() & 1) break;
                case 8: case 9: case 10: case 11: case 12:
                    auto_grd_timer[wk->slot] = 1;
                    break;
                }
                if (auto_grd_timer[wk->side]) return 1;
            }
        } else if ((wk->prev_routine_1 == PL_R1_FREE && (wk->prev_routine_2 == PL_R2_STAND || (u32)(wk->prev_routine_2 - 1) <= 1 || wk->prev_routine_2 == PL_R2_TURN || wk->prev_routine_2 == PL_R2_PARRY || wk->prev_routine_2 == PL_R2_GUARD))
                   || (wk->prev_routine_1 == PL_R1_DAMAGE && wk->dm_kind == DM_KIND_GUARD) || (wk->prev_routine_1 == PL_R1_DAMAGE && wk->prev_routine_2 == PL_R2_WALK)) {
            switch (Sys->unk_12E[wk->slot]) {
                case 0: case 1: case 2: case 4: case 5: case 6: case 7:
                    break;
                case 3:
                    if (Rnd() & 1) break;
                case 8: case 9: case 10: case 11: case 12:
                    auto_grd_timer[wk->slot] = 1;
                    break;
                }
            if (auto_grd_timer[wk->side]) {
                if (!(flg & 1)) {
                    wk->crouch = 0;
                    pl_char_set(wk, ANIM_KIND_DM, DM_ANIM_GUARD_STAND);
                    return 1;
                }
                if (!(flg & 2)) {
                    wk->crouch = 1;
                    pl_char_set(wk, ANIM_KIND_DM, DM_ANIM_GUARD_CROUCH);
                    return 1;
                }
            }
        }
    }
    switch (attr) {
    case DEF_ATTR_GUARD_STD:
        if (wk->air_flag && ((wk->prev_routine_1 == PL_R1_FREE && wk->prev_routine_2 == PL_R2_AIR && wk->jump_type != JUMP_SMALL && (wk->prev_step == 1 || (u32)(wk->prev_step - 4) <= 2))
            || (wk->prev_routine_1 == PL_R1_DAMAGE && wk->dm_kind == DM_KIND_GUARD))) {
            if (!wk->is_cpu) {
                if (!(wk->lever2 & LEVER_BACK)) return 0;
            } else if ((Rnd() & 0x3F) >= wk->em_level) {
                return 0;
            }
            if (!wk->can_air_guard) return 0;
            if (ab->kind == 2) return 0;
            if (ab->unk_18) return 0;
            if (!at_shl_ck(atk) && !atk->air_flag) return 0;
            return 1;
        }
        return 0;
    case DEF_ATTR_GUARD_HIGH_LOW:
        if (flg & 1) return 0;
        break;
    case DEF_ATTR_GUARD_EX:
        if (flg & 2) return 0;
        break;
    case DEF_ATTR_GUARD_AIR:
        if (!wk->can_air_guard) return 0;
        if (wk->air_flag) {
            if (ab->kind == 2) return 0;
            if (ab->unk_18) return 0;
            if (at_shl_ck(atk) == 1) return 1;
            if (!(atk->air_flag == AIR_GROUND)) return 1; else return 0;
        }
        return 0;
    default:
        return 0;
    }
    return 1;
}

s8 blocking_ok_ck(PLW *wk, ATKBOX *ab) {
    s8 flg;
    PLW *opp;

    opp = wk->opp;
    flg = ab->unk_16[0];
    if (wk->routine_0 == 1 && wk->routine_1 == PL_R1_FREE && !(wk->routine_2 == PL_R2_ATCK || wk->routine_2 == PL_R2_SP || wk->routine_2 == PL_R2_SUPER || wk->routine_2 == PL_R2_DASH || wk->routine_2 == PL_R2_GC_ROLL
        || wk->routine_2 == PL_R2_RUN || wk->routine_2 == PL_R2_ESCAPE || wk->routine_2 == PL_R2_DODGE || wk->routine_2 == PL_R2_MAX
        || wk->routine_2 == PL_R2_CHARGE || wk->routine_2 == PL_R2_DOWN_ESC)) {
    wk->gc_rnd_cnt = 0;
    if (wk->unk_1EA[1] == 1) {
        switch (Sys->unk_12E[wk->slot]) {
        case 0: case 1: case 2: case 3: case 6: case 7:
        case 8: case 9: case 10: case 11: case 12: case 13:
            break;
        case 4:
            wk->unk_248[2] = 1;
            break;
        case 5:
            if (Rnd() & 1) wk->unk_248[2] = 1;
            break;
        }
    }
    if (wk->oricom_timer) return 0;
    if (Sys->unk_13E || Sys->unk_13B || wk->unk_17C[4] || wk->ko_state || opp->ko_state || wk->oricom_timer || Sys->unk_032) return 0;
    if (wk->unk_248[2]) {
        if (wk->air_flag == AIR_GROUND) {
            if (wk->prev_routine_1 == PL_R1_FREE && wk->prev_routine_2 == PL_R2_AIR) {
                if (wk->prev_step == 2) {
                    if (wk->wait_timer) return 0;
                } else return 0;
            }
            if (!(flg & 1)) return 1;
            if (!(flg & 2)) return 2;
        } else if (wk->prev_routine_1 == PL_R1_FREE && wk->prev_routine_2 == PL_R2_AIR && (wk->prev_step == 1 || (u32)(wk->prev_step - 4) < 3)) {
            if (wk->jump_type != JUMP_SMALL && !(flg & 4)) return 3;
        } else if (wk->prev_routine_1 == PL_R1_FREE && wk->prev_routine_2 == PL_R2_PARRY && !(flg & 4)) {
            return 3;
        }
    }
    if (wk->unk_1EA[1] == 0) return 0;
    if (wk->is_cpu) {
        if (ab->kind != 2 && (Rnd() & 0x7F) < wk->em_level) {
            if (wk->air_flag == AIR_GROUND) {
                if (wk->air_flag == AIR_GROUND) {
                if (wk->prev_routine_1 == PL_R1_FREE && wk->prev_routine_2 == PL_R2_AIR) {
                    if (wk->prev_step == 2) {
                        if (wk->wait_timer) return 0;
                    } else return 0;
                }
                if (!(flg & 1)) return 1;
                if (!(flg & 2)) return 2;
                }
            } else if (wk->prev_routine_1 == PL_R1_FREE && wk->prev_routine_2 == PL_R2_AIR && (wk->prev_step == 1 || (u32)(wk->prev_step - 4) < 3)) {
                if (wk->jump_type != JUMP_SMALL && !(flg & 4)) return 3;
            } else if (wk->prev_routine_1 == PL_R1_FREE && wk->prev_routine_2 == PL_R2_PARRY && !(flg & 4)) {
                return 3;
            }
        }
        return 0;
    }
    if (wk->air_flag == AIR_GROUND) {
        if (wk->prev_routine_1 == PL_R1_FREE && wk->prev_routine_2 == PL_R2_AIR) {
            if (wk->prev_step == 2) {
                if (wk->wait_timer) return 0;
            } else return 0;
        }
        if (wk->unk_1B9[4] && !(flg & 1)) return 1;
        if (wk->unk_1B9[5] && !(flg & 2)) return 2;
    } else if (wk->unk_1B9[6]) {
        if (wk->prev_routine_1 == PL_R1_FREE && wk->prev_routine_2 == PL_R2_AIR && (wk->prev_step == 1 || (u32)(wk->prev_step - 4) < 3)) {
            if (wk->jump_type != JUMP_SMALL && !(flg & 4)) return 3;
        } else if (wk->prev_routine_1 == PL_R1_FREE && wk->prev_routine_2 == PL_R2_PARRY && !(flg & 4)) {
            return 3;
        }
    }
    }
    return 0;
}

void ef_blocking_set(PLW *, s32, s32);
void blocking_set(PLW *wk, PLW *atk, u8 kind) {
    s32 x;
    s32 y;
    s16 temp_a0;
    s16 temp_a0_2;
    s32 temp_s0;
    s32 temp_v0;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_v0;
    s32 var_v0_2;
    s64 temp_a1;
    s64 temp_v0_3;
    s8 temp_v0_2;

    atemi_ok_flag += 1;
    wk->atemi_flag = 1;
    wk->unk_1D7[1] = 1;
    wk->unk_252[2] = 1;
    wk->dir = (s8) wk->opp_dir;
    if (wk->routine_1 == PL_R1_FREE) {
        if (wk->routine_2 == PL_R2_AIR) {
            if (wk->air_flag != AIR_GROUND) {
                temp_v0 = wk->vel_y;
                if (temp_v0 < 0) {
                    wk->vel_y = -temp_v0;
                    wk->vel_y = (wk->vel_y / 10) * 3;
                }
            }
        }
    }
    wk->routine_0 = 1;
    wk->routine_1 = PL_R1_FREE;
    wk->routine_2 = PL_R2_PARRY;
    wk->step = 0;
    wk->unk_1B9[4] = 0;
    wk->unk_1B9[5] = 0;
    wk->unk_1B9[6] = 0;
    wk->unk_1B9[7] = 0;
    wk->unk_1B9[8] = 0;
    wk->unk_1B9[9] = 0;
    wk->unk_1B9[0xD] = 0;
    wk->unk_1B9[0xE] = 0;
    wk->unk_1B9[0xF] = 0;
    wk->unk_1B9[0x10] = 0;
    wk->unk_1B9[0x11] = 0;
    wk->unk_1B9[0x12] = 0;
    wk->unk_1AA[2] = 0;
    wk->unk_1AA[3] = 0;
    pl_com_clr(wk->unk_258);
    pl_com_clr(&wk->unk_258[8]);
    wk->unk_240[0xA] = 6;
    wk->atck_btn = 0;
    wk->dm_kind = 0;
    atk->hit_flag = HIT_PARRIED;
    atk->shl_hit = -1;
    if (at_shl_ck(atk) == 1) {
        wk->shl_hit = -1;
    }
    wk->wait_timer = 0x12;
    atk->hitstop2 = 0x11;
    temp_v0_2 = wk->groove;
    switch (temp_v0_2) {
    case GROOVE_C:
        super_calc(wk, 5);
        break;
    case GROOVE_A:
        if (wk->oricom_timer == 0) {
            super_calc(wk, 5);
        }
        break;
    case GROOVE_P:
        super_calc(wk, 5);
        break;
    case GROOVE_S:
    case GROOVE_N:
    case GROOVE_K:
        if (wk->max_timer == 0) {
            super_calc(wk, 5);
        }
        break;
    }
    pl_block_vc(wk);
    pl_block_sd(wk);
    temp_s0 = kind & 0xFF;
    pl_char_set(wk, ANIM_KIND_SYS, temp_s0 + 0x3F);
    if (temp_s0 == 2) {
        wk->crouch = 1;
    } else {
        wk->crouch = 0;
    }
    x = (s16)(wk->hit_x_self + (wk->hit_x_other - wk->hit_x_self) / 2);
    y = (s16)(wk->hit_y_self + (wk->hit_y_other - wk->hit_y_self) / 2);
    wk->hit_mark_x = x;
    wk->hit_mark_y = y;
    ef_blocking_set(wk, x, y);
}

s8 jd_ok_ck(PLW *wk, ATKBOX *ab) {
    s8 flg;
    PLW *opp;

    opp = wk->opp;
    flg = ab->unk_15;

    if (wk->routine_0 == 1 && wk->routine_1 == PL_R1_FREE && !(wk->routine_2 == PL_R2_ATCK || wk->routine_2 == PL_R2_SP || wk->routine_2 == PL_R2_SUPER || wk->routine_2 == PL_R2_DASH || wk->routine_2 == PL_R2_GC_ROLL
        || wk->routine_2 == PL_R2_RUN || wk->routine_2 == PL_R2_ESCAPE || wk->routine_2 == PL_R2_DODGE || wk->routine_2 == PL_R2_MAX
        || wk->routine_2 == PL_R2_CHARGE || wk->routine_2 == PL_R2_DOWN_ESC)) {
    wk->gc_rnd_cnt = 0;
    if (wk->unk_1EA[2] == 1) {
        switch (Sys->unk_12E[wk->slot]) {
        case 0: case 1: case 2: case 3: case 4: case 5:
        case 8: case 9: case 10: case 11: case 12: case 13:
            break;
        case 6:
            wk->unk_248[3] = 1;
            break;
        case 7:
            if (Rnd() & 1) wk->unk_248[3] = 1;
            break;
        }
    }
    if (wk->oricom_timer) return 0;
    if (Sys->unk_13E || Sys->unk_13B || wk->unk_17C[4] || wk->ko_state || opp->ko_state || wk->oricom_timer || Sys->unk_032) return 0;
    if (wk->unk_248[3]) {
        if (wk->air_flag == AIR_GROUND) {
            if (wk->prev_routine_1 == PL_R1_FREE && wk->prev_routine_2 == PL_R2_AIR) {
                if (wk->prev_step == 2) {
                    if (wk->wait_timer) return 0;
                } else return 0;
            }
            if (!(flg & 1)) return 1;
            if (!(flg & 2)) return 2;
        } else if ((wk->prev_routine_1 == PL_R1_FREE && wk->prev_routine_2 == PL_R2_AIR && wk->prev_step == 1) || wk->prev_step == 4 || (u32)(wk->prev_step - 5) < 2) {
            if (wk->jump_type != JUMP_SMALL) return 3;
        } else if (wk->prev_routine_1 == PL_R1_FREE && wk->prev_routine_2 == PL_R2_JD) {
            return 3;
        }
    }
    if (wk->unk_1EA[2] == 0) return 0;
    if (wk->is_cpu) {
        if (ab->kind != 2 && (Rnd() & 0x7F) < wk->em_level) {
            if (wk->air_flag == AIR_GROUND) {
                if (wk->prev_routine_1 == PL_R1_FREE && wk->prev_routine_2 == PL_R2_AIR) {
                    if (wk->prev_step == 2) {
                        if (wk->wait_timer) return 0;
                    } else return 0;
                }
                if (!(flg & 1)) return 1;
                if (!(flg & 2)) return 2;
            } else if ((wk->prev_routine_1 == PL_R1_FREE && wk->prev_routine_2 == PL_R2_AIR && wk->prev_step == 1) || wk->prev_step == 4 || (u32)(wk->prev_step - 5) < 2) {
                if (wk->jump_type != JUMP_SMALL) return 3;
            } else if (wk->prev_routine_1 == PL_R1_FREE && wk->prev_routine_2 == PL_R2_JD) {
                return 3;
            }
        }
        return 0;
    }
    if (wk->air_flag == AIR_GROUND) {
        if (wk->prev_routine_1 == PL_R1_FREE && wk->prev_routine_2 == PL_R2_AIR) {
            if (wk->prev_step == 2) {
                if (wk->wait_timer) return 0;
            } else return 0;
        }
        if (wk->unk_1B9[0xD] && !(flg & 1)) return 1;
        if (wk->unk_1B9[0xE] && !(flg & 2)) return 2;
    } else if (wk->unk_1B9[0xF]) {
        if ((wk->prev_routine_1 == PL_R1_FREE && wk->prev_routine_2 == PL_R2_AIR && wk->prev_step == 1) || wk->prev_step == 4 || (u32)(wk->prev_step - 5) < 2) {
            if (wk->jump_type != JUMP_SMALL) return 3;
        }
    } else if (wk->prev_routine_1 == PL_R1_FREE && wk->prev_routine_2 == PL_R2_JD) {
        return 3;
    }
    }
    return 0;
}

void jd_set(PLW *wk, PLW *atk, u8 kind, ATKBOX *ab) {
    s16 temp_a0;
    s16 temp_a0_2;
    s32 mx;
    s32 my;
    s32 temp_v1_6;
    s32 var_v0;
    s32 var_v0_3;
    s32 var_v0_4;
    s32 var_v0_5;
    s32 var_v0_6;
    s64 temp_a1;
    s64 temp_v0_3;
    s8 temp_v0;
    s8 temp_v0_2;
    s8 temp_v1_2;
    u8 temp_a2;
    void *temp_v1_5;

    atemi_ok_flag++;
    wk->atemi_flag = 1;
    wk->unk_1D7[1] = -1;
    wk->hb_skip = 0x7F;
    wk->dir = (s8) wk->opp_dir;
    wk->dm_kind = 0;
    if (Sys->unk_13E == 0) {
        if (Sys->unk_13B == 0) {
            if ((atk->ko_state == KO_ALIVE) && (wk->ko_state == KO_ALIVE) && (atk->oricom_timer == 0) && (Sys->unk_032 == 0)) {
                var_v0 = (ab->level & 0x7F) / 16;
                wk->vital = wk->vital + (s16)((var_v0 + 1) * 0x64);
                temp_v1_2 = Sys->unk_03B[0xB];
                if ((temp_v1_2 == 2) || (temp_v1_2 == 7)) {
                    if (wk->vital > M2C_FIELD(wk, s16 *, 0x518)) {
                        wk->vital = M2C_FIELD(wk, s16 *, 0x518);
                    }
                } else {
                    if (wk->vital > wk->vital_max) {
                        wk->vital = wk->vital_max;
                    }
                }
            }
        }
    }
    wk->routine_0 = 1;
    wk->routine_1 = PL_R1_FREE;
    wk->routine_2 = PL_R2_JD;
    wk->step = 0;
    wk->unk_1B9[0xD] = 0;
    wk->unk_1B9[0xE] = 0;
    wk->unk_1B9[0xF] = 0;
    wk->unk_1B9[0x10] = 0;
    wk->unk_1B9[0x11] = 0;
    wk->unk_1B9[0x12] = 0;
    wk->unk_1B9[4] = 0;
    wk->unk_1B9[5] = 0;
    wk->unk_1B9[6] = 0;
    wk->unk_1B9[7] = 0;
    wk->unk_1B9[8] = 0;
    wk->unk_1B9[9] = 0;
    wk->unk_1AA[2] = 0;
    wk->unk_1AA[3] = 0;
    pl_com_clr(wk->unk_258);
    pl_com_clr(&wk->unk_258[8]);
    atk->hit_flag = HIT_GUARDED;
    atk->shl_hit = -1;
    if (at_shl_ck(atk) == 1) {
        wk->shl_hit = -1;
    }
    wk->hb_kind = ab->unk_09;
    wk->bound_kind = ab->unk_0A;
    shock_set(atk, wk);
    if (wk->air_flag != AIR_GROUND) {
        dm_rate_set(wk, 0);
        var_v0_3 = wk->vel_x / 4;
        wk->vel_x = var_v0_3;
        var_v0_4 = wk->acc_x / 4;
        wk->acc_x = var_v0_4;
    } else {
        dm_set_h_back(wk);
    }
    wk->hb_step = 0;
    wk->elem_kind = ELEM_NONE;
    temp_v0 = ab->hitstop_lv;
    if (temp_v0 >= 0) {
        temp_v1_5 = hs_timer_tbl + ((temp_v0 * 4) + 2);
        atk->hitstop2 = (s8) M2C_FIELD(temp_v1_5, u8 *, 0);
        wk->hitstop2 = (s8) M2C_FIELD(temp_v1_5, u8 *, 1);
    } else {
        atk->hitstop2 = 0;
        wk->hitstop2 = 0;
    }
    atk->hitstop2 += 3;
    temp_v0_2 = wk->groove;
    switch (temp_v0_2) {
    case GROOVE_C:
        super_calc(wk, 6);
        break;
    case GROOVE_A:
        if (wk->oricom_timer == 0) {
            super_calc(wk, 6);
        }
        break;
    case GROOVE_P:
        super_calc(wk, 6);
        break;
    case GROOVE_S:
    case GROOVE_N:
    case GROOVE_K:
        if (wk->max_timer == 0) {
            super_calc(wk, 6);
        }
        break;
    }
    temp_v1_6 = kind & 0xFF;
    if (temp_v1_6 == 2) {
        wk->crouch = 1;
    } else {
        wk->crouch = 0;
    }
    pl_char_set(wk, ANIM_KIND_SYS, ((temp_v1_6 - 1) * 3) + 0x16);
    pl_guard_sd(wk);
    pl_jdef_sd(wk);
    pl_block_vc(wk);
    mx = (s16)(wk->hit_x_self + (wk->hit_x_other - wk->hit_x_self) / 2);
    my = wk->hit_y_self + (wk->hit_y_other - wk->hit_y_self) / 2;
    wk->hit_mark_x = mx;
    wk->hit_mark_y = my;
    ef_just_dif_set(wk, mx, (s16)my);
}

void shock_set(PLW *atk, PLW *def) {
    s8 temp_a2;
    u8 var_v1;

    def->hit_dir = (u8) atk->dir;
    temp_a2 = (s8) def->hit_atk->unk_0B[0];
    if (temp_a2 == 4) {
        if (atk->target_dist <= 0x18) { } else {
            def->bound_kind = 5;
        }
        var_v1 = 1;
        if (atk->pos_x > def->pos_x) {
            def->hit_dir = 0;
            return;
        }
        def->hit_dir = var_v1;
        return;
    }
    if (temp_a2 == 3) {
        var_v1 = 1;
        if (atk->pos_x < def->pos_x) {
            def->hit_dir = 0;
            return;
        }
        def->hit_dir = var_v1;
        return;
    }
    if (temp_a2 >= 0) {
        def->hit_dir ^= (u8) temp_a2;
        return;
    }
    var_v1 = 1;
    if (atk->pos_x > def->pos_x) {
        def->hit_dir = 0;
        return;
    }
    def->hit_dir = var_v1;
}

/* Damage formula: base from atck_level_tbl, combo scaling, groove/mode modifiers. */
void calc_main(PLW *atk, PLW *def) {
    PLW *src;
    ATKBOX *ab;

    ab = def->hit_atk;
    src = atk;
    if (!Sys->unk_13B && !Sys->unk_13E && !Sys->unk_032 && def->vital >= 0) {
    vital_buff0[def->slot] = 0;
    dm_calc_flag = 1;
    dm_buff = 0;
    if (at_shl_ck(atk) == 1) src = atk->owner;
    {
        s16 lv = ab->level & 0x7F;
        s16 idx = (s16)(lv << 5) + src->em_level;
        dm_buff = (s16)(u16)atck_level_tbl[idx] * 100;
    }
    if (ab->kind != 2 && dm_buff) {
        if (atk->oricom_timer) {
            if (ab->kind == 0) {
                dm_buff = dm_buff * (10 - def->combo_cnt) / 10;
                if (dm_buff <= 100) dm_buff = 100;
            } else {
                dm_buff = dm_buff * (10 - def->combo_cnt) / 10;
                if (dm_buff <= 100) dm_buff = 100;
            }
        } else if (def->combo_cnt > 5) {
            dm_buff = dm_buff * (24 - (def->combo_cnt - 5)) / 24;
            if (dm_buff <= 100) dm_buff = 100;
        }
    }
    if (def->counter_hit) dm_buff = dm_buff * 120 / 100;
    switch (src->groove) {
    case GROOVE_NONE:
    case GROOVE_A:
    case GROOVE_P:
        break;
    case GROOVE_C:
        if (src->sp_gauge >= GROOVE_C_LV1) {
            if (src->sp_gauge >= GROOVE_C_LV2) {
                if (src->sp_gauge == GROOVE_C_MAX) {
                    dm_buff = dm_buff * 105 / 100;
                } else {
                    dm_buff = dm_buff * 102 / 100;
                }
            } else {
                dm_buff = dm_buff * 101 / 100;
            }
        }
        break;
    case GROOVE_S:
        if (src->max_timer) dm_buff = dm_buff * 115 / 100;
        break;
    case GROOVE_N:
        if (src->max_timer) dm_buff = dm_buff * 120 / 100;
        break;
    case GROOVE_K:
        if (src->max_timer) {
            switch (ab->kind) {
            case 0:
                dm_buff = dm_buff * 135 / 100;
                break;
            case 1:
                dm_buff = dm_buff * 130 / 100;
                break;
            case 2:
                break;
            }
        }
        if (ab->kind == 2) dm_buff = dm_buff * 110 / 100;
        break;
    }
    if (dm_buff) {
        if (def->groove == GROOVE_K && def->max_timer) {
            dm_buff -= (s16)(dm_buff / 8);
            if (dm_buff <= 100) dm_buff = 100;
        }
        atck_calc(src);
        def_calc(def);
        if (def->dm_kind == DM_KIND_GUARD) kezuri_calc(src, ab);
    }
    vital_buff0[def->slot] = dm_buff;
    total_calc(def, ab);
    if (def->vital < 0 && !def->catch_state) calc_die_set(src, def);
    }
}

/* Chip damage on guard: damage / 8, at least 100; none if the attack has no chip flag. */
static void kezuri_calc(PLW *wk, ATKBOX *ab) {
    if (!wk->catch_state) {
        if (ab->unk_12) {
            if (dm_buff) {
                dm_buff = dm_buff / 8;
                if (dm_buff <= 100) dm_buff = 100;
            }
        } else {
            dm_buff = 0;
        }
    }
}

/* Defender guts: vital <= 15% of max => x75%, <= 30% => x90%; floor 100. */
void def_calc(PLW *wk) {
    if (wk->vital <= (s16)(wk->vital_max * 15 / 100)) {
        dm_buff = dm_buff * 75 / 100;
    } else if (wk->vital <= (s16)(wk->vital_max * 30 / 100)) {
        dm_buff = dm_buff * 90 / 100;
    }
    if (dm_buff && dm_buff <= 100) dm_buff = 100;
}

/* Attacker-side modifiers: level (unk_15C), char 8 / 0x2D-0x2E specials, guts, Sys damage setting. */
void atck_calc(PLW *wk) {
    PLW *em = wk->opp;
    u8 *ef = em->unk_3C0;

    switch (wk->ratio) {
    case 0:
        dm_buff = dm_buff * 82 / 100;
        break;
    case 1:
        dm_buff = dm_buff * 1;
        break;
    case 2:
        dm_buff = dm_buff * 117 / 100;
        break;
    case 3:
        dm_buff = dm_buff * 130 / 100;
        if (em->ratio == 3) dm_buff = dm_buff * 80 / 100;
        break;
    }
    if (em->char_id == CHAR_BAL && !ef[1]) dm_buff = dm_buff * 125 / 100;
    if (wk->char_id == CHAR_BAL && !ef[1]) dm_buff = dm_buff * 105 / 100;
    if ((wk->char_id == CHAR_SGK || wk->char_id == CHAR_GOD) && wk->is_cpu) dm_buff = dm_buff * 150 / 100;
    if (wk->vital <= (s16)(wk->vital_max * 15 / 100)) {
        dm_buff = dm_buff * 110 / 100;
    } else if (wk->vital <= (s16)(wk->vital_max * 30 / 100)) {
        dm_buff = dm_buff * 105 / 100;
    }
    switch (Sys->unk_03A) {
    case 0:
        dm_buff = dm_buff * 80 / 100;
        break;
    case 1:
        dm_buff = dm_buff * 1;
        break;
    case 2:
        dm_buff = dm_buff * 120 / 100;
        break;
    case 3:
        dm_buff = dm_buff * 140 / 100;
        break;
    }
    if (wk->oricom_timer) dm_buff = dm_buff * 80 / 100;
    if (wk->char_id == CHAR_BAL) dm_buff = dm_buff * 95 / 100;
    if (dm_buff && dm_buff <= 100) dm_buff = 100;
    if (dm_buff > 0x7FFF) dm_buff = 0x7FFF;
}

/* Apply dm_buff to the defender's vital and the per-player damage total; KO clamps. */
void total_calc(PLW *wk, ATKBOX *ab) {
    vital_buff0[wk->slot] = dm_buff;
    if (Sys->unk_030 != 0x40 && Sys->unk_132[wk->slot] != 3) {
        wk->vital = wk->vital - vital_buff0[wk->slot];
    }
    vital_total[wk->slot] = vital_total[wk->slot] + vital_buff0[wk->slot];
    if (vital_total[wk->slot] >= 0x7FFF || vital_total[wk->slot] < 0) vital_total[wk->slot] = 0x7FFF;
    if (vital_total[wk->slot] > wk->vital_max / 4 && !Sys->unk_150) {
        Sys->unk_150 = 300; /* low-vital announcer voice, once */
        if (Sys->unk_030 != 0x40 && !player_work[0].ko_state && !player_work[1].ko_state && (s8)na_check() == 1) {
            CpSnd_na_vo_Req(0x8E, 8);
        }
    }
    if (((ab->level & 0x80) || Sys->unk_136) && wk->vital < 0) wk->vital = 0;
    switch (Sys->unk_132[wk->slot]) {
    case 2:
    case 3:
    case 1:
        if (wk->vital < 0) wk->vital = 0;
        break;
    case 0:
        break;
    }
    if (ab->kind == 3 && wk->vital < 0) wk->vital = 0;
}

static void calc_die_set(PLW *atk, PLW *def) {
    def->vital = -1;
    def->unk_146 = -1;
    def->guard_crush = 0;
    def->routine_0 = 1;
    def->routine_1 = PL_R1_DAMAGE;
    def->routine_2 = PL_R2_STAND;
    def->step = 0;
    if ((u8) def->guard_flag == GUARD_NONE) {
        dm_calc_die(def);
        return;
    }
    no_guard_set(atk, def);
}

void damage_point_set(PLW *wk);
void sp_point_set(PLW *def) {
    PLW *atk;
    ATKBOX *ab;
    s32 pt;

    atk = def->opp;
    ab = def->hit_atk;
    if (atk->vital < 0 || def->vital < 0) {
        return;
    }
    pt = (s8)ab->unk_11;
    if (pt == 0) {
        switch (ab->kind) {
        case 0:
            if (def->dm_kind == DM_KIND_GUARD) {
                pt = 1;
            } else if (def->combo_cnt == 1) {
                switch (atk->strength) {
                case STR_LIGHT:
                    pt = 2;
                    break;
                case STR_MEDIUM:
                    pt = 4;
                    break;
                case STR_HEAVY:
                    pt = 6;
                    break;
                }
            } else {
                pt = 2;
            }
            break;
        case 1:
            if (def->dm_kind == DM_KIND_GUARD) {
                pt = 1;
            } else if (def->combo_cnt == 1) {
                pt = 4;
            } else {
                pt = 2;
            }
            break;
        case 2:
        case 3:
            pt = 0;
            break;
        }
    } else if (pt == -1) {
        pt = 0;
    }
    super_add(atk, pt * 2);
    damage_point_set(def);
}

s32 sp_gauge_up_sub(PLW *);
void damage_point_set(PLW *wk) {
    ATKBOX *ab = wk->hit_atk;
    s32 lv;
    s32 a;
    s32 b;
    s32 h;
    s32 t;

    if ((wk->dm_kind != DM_KIND_GUARD) || (wk->groove != GROOVE_K)) {
        if ((wk->routine_2 != PL_R2_JD) && (wk->routine_2 != PL_R2_PARRY)) {
            lv = ab->level & 0x7F;
            if (lv != 0) {
                if (wk->max_timer == 0) {
                    if (wk->groove == GROOVE_K) {
                        lv = (s16)lv;
                        if (lv < 0x7E) {
                            lv = (s16)((lv + 2) & 0x7F);
                        }
                        a = wk->vital_max;
                        b = wk->vital;
                        if (b <= a / 2) {
                            if (b <= a / 4) {
                                t = (s16)((s16)lv * 0x7D / 100);
                            } else {
                                t = (s16)((s16)lv * 0x6E / 100);
                            }
                            lv = (s16)(t & 0x7F);
                        }
                        super_calc(wk, lv);
                    } else {
                        super_calc(wk, 2);
                    }
                } else if ((wk->groove == GROOVE_N) && (wk->max_timer == 0)) {
                    super_calc(wk, 1);
                }
            }
            sp_gauge_up_sub(wk);
        }
    }
}

s32 provoke_gauge_up();
s32 provoke_gauge_up(void *arg0) {
    PLW *temp_s0;
    s8 temp_v0;

    temp_s0 = M2C_FIELD(arg0, PLW **, 0x3B0);
    ((struct { s8 p[0x244]; s8 v; } *)arg0)->v = 1;
    if ((Sys->unk_03B[0xD5] == 0) && (M2C_FIELD(arg0, s8 *, 0x549) == 0)) {
        M2C_FIELD(arg0, s8 *, 0x544) = (s8) (M2C_FIELD(arg0, s8 *, 0x544) + 1);
        if (M2C_FIELD(arg0, s8 *, 0x544) > 0x63) {
            ((struct { s8 p[0x544]; s8 v; } *)arg0)->v = 0x63;
        }
    }
    temp_v0 = temp_s0->groove;
    switch (temp_v0) {
    case GROOVE_C:
        super_calc(temp_s0, 0x15);
        break;
    case GROOVE_A:
        if (temp_s0->oricom_timer == 0) {
            super_calc(temp_s0, 0x12);
        }
        break;
    case GROOVE_P:
        super_calc(temp_s0, 0x18);
        break;
    case GROOVE_S:
        if (temp_s0->max_timer == 0) {
            super_calc(temp_s0, 0xC);
        }
        break;
    case GROOVE_N:
        if (temp_s0->max_timer == 0) {
            super_calc(temp_s0, 0x1B);
        }
        break;
    case GROOVE_K:
        if (temp_s0->max_timer == 0) {
            super_calc(temp_s0, 9);
        }
        break;
    }
    return sp_gauge_up_sub(temp_s0);
}

void super_calc(PLW *wk, s32 n) {
    PLW *opp = wk->opp;
    s32 v;
    s16 g;

    if (Sys->unk_13B == 0 && wk->unk_17C[4] == 0 && wk->ko_state == KO_ALIVE && opp->ko_state == KO_ALIVE &&
        wk->oricom_timer == 0 && Sys->unk_032 == 0) {
    v = (s16)n;
    if (v > 0) {
        switch (wk->groove) {
        case GROOVE_NONE:
            break;
        case GROOVE_C:
            g = wk->sp_gauge;
            if (g < 0xA8) {
                if (v == 0) {
                    n = 1;
                }
                if (g < 0x38 && g + (s16)n >= 0x38) {
                    pl_gauge_max_sd(wk);
                }
                g = wk->sp_gauge;
                if (g < 0x70 && g + (s16)n >= 0x70) {
                    pl_gauge_max_sd(wk);
                }
                wk->sp_gauge += n;
                if (wk->sp_gauge >= GROOVE_C_MAX) {
                    wk->sp_gauge = GROOVE_C_MAX;
                    pl_gauge_max_sd(wk);
                    return;
                }
            }
            break;
        case GROOVE_A:
            if (wk->oricom_timer == 0) {
                g = wk->sp_gauge;
                if (g < 0x90) {
                    if (v == 0) {
                        n = 1;
                    }
                    if (g < 0x48 && g + (s16)n >= 0x48) {
                        pl_gauge_max_sd(wk);
                    }
                    wk->sp_gauge += n;
                    if (wk->sp_gauge >= GROOVE_A_MAX) {
                        wk->sp_gauge = GROOVE_A_MAX;
                        pl_gauge_max_sd(wk);
                    }
                }
            }
            break;
        case GROOVE_P:
            g = wk->sp_gauge;
            if (g < 0xC0) {
                if (v == 0) {
                    n = 1;
                }
                wk->sp_gauge = g + n;
                if (wk->sp_gauge >= GROOVE_P_MAX) {
                    wk->sp_gauge = GROOVE_P_MAX;
                    pl_gauge_max_sd(wk);
                }
            }
            break;
        case GROOVE_S:
            g = wk->sp_gauge;
            if (g < 0x64) {
                if (v == 0) {
                    n = 1;
                }
                wk->sp_gauge = g + n;
                if (wk->sp_gauge >= GROOVE_S_MAX) {
                    wk->sp_gauge = GROOVE_S_MAX;
                    sp_gauge_up_sub(wk);
                    pl_gauge_max_sd(wk);
                }
            }
            break;
        case GROOVE_N:
            if (wk->max_timer == 0) {
                g = wk->sp_gauge;
                if (g < 0xD8) {
                    if (v == 0) {
                        n = 1;
                    }
                    if (g < 0x48 && g + (s16)n >= 0x48) {
                        pl_n_stock_sd(wk);
                    }
                    g = wk->sp_gauge;
                    if (g < 0x90 && g + (s16)n >= 0x90) {
                        pl_n_stock_sd(wk);
                    }
                    wk->sp_gauge += n;
                    if (wk->sp_gauge >= GROOVE_N_MAX) {
                        wk->sp_gauge = GROOVE_N_MAX;
                        pl_gauge_max_sd(wk);
                        pl_n_stock_sd(wk);
                    }
                }
            }
            break;
        case GROOVE_K:
            g = wk->sp_gauge;
            if (g < 0x48) {
                if (v == 0) {
                    n = 1;
                }
                wk->sp_gauge = g + n;
                if (wk->sp_gauge >= GROOVE_K_MAX) {
                    wk->sp_gauge = GROOVE_K_MAX;
                    sp_gauge_up_sub(wk);
                    pl_gauge_max_sd(wk);
                }
            }
            break;
        }
    } else {
        wk->sp_gauge += v;
        if (wk->sp_gauge < 0) {
            wk->sp_gauge = 0;
        }
        if (n != 0 && Sys->unk_130[wk->slot] != 0) {
            wk->gauge_delay = 0x78;
        }
    }
    }
}

void super_add(PLW *wk, s32 n) {
    PLW *opp = wk->opp;
    s32 v;
    s16 g;

    if (Sys->unk_13B == 0 && wk->unk_17C[4] == 0 && wk->ko_state == KO_ALIVE && opp->ko_state == KO_ALIVE &&
        wk->oricom_timer == 0 && Sys->unk_032 == 0) {
    v = (s16)n;
    if (v > 0) {
        switch (wk->groove) {
        case GROOVE_NONE:
            break;
        case GROOVE_C:
            g = wk->sp_gauge;
            if (g < 0xA8) {
                if (v == 0) {
                    n = 1;
                }
                if (g < 0x38 && g + (s16)n >= 0x38) {
                    pl_gauge_max_sd(wk);
                }
                g = wk->sp_gauge;
                if (g < 0x70 && g + (s16)n >= 0x70) {
                    pl_gauge_max_sd(wk);
                }
                wk->sp_gauge += n;
                if (wk->sp_gauge >= GROOVE_C_MAX) {
                    wk->sp_gauge = GROOVE_C_MAX;
                    pl_gauge_max_sd(wk);
                    return;
                }
            }
            break;
        case GROOVE_A:
            if (wk->oricom_timer == 0) {
                g = wk->sp_gauge;
                if (g < 0x90) {
                    if (v == 0) {
                        n = 1;
                    }
                    if (g < 0x48 && g + (s16)n >= 0x48) {
                        pl_gauge_max_sd(wk);
                    }
                    wk->sp_gauge += n;
                    if (wk->sp_gauge >= GROOVE_A_MAX) {
                        wk->sp_gauge = GROOVE_A_MAX;
                        pl_gauge_max_sd(wk);
                    }
                }
            }
            break;
        case GROOVE_P:
            g = wk->sp_gauge;
            if (g < 0xC0) {
                if (v == 0) {
                    n = 1;
                }
                wk->sp_gauge = g + n;
                if (wk->sp_gauge >= GROOVE_P_MAX) {
                    wk->sp_gauge = GROOVE_P_MAX;
                    pl_gauge_max_sd(wk);
                }
            }
            break;
        case GROOVE_S:
            break;
        case GROOVE_N:
            if (wk->max_timer == 0) {
                g = wk->sp_gauge;
                if (g < 0xD8) {
                    if (v == 0) {
                        n = 1;
                    }
                    if (g < 0x48 && g + (s16)n >= 0x48) {
                        pl_n_stock_sd(wk);
                    }
                    g = wk->sp_gauge;
                    if (g < 0x90 && g + (s16)n >= 0x90) {
                        pl_n_stock_sd(wk);
                    }
                    wk->sp_gauge += n;
                    if (wk->sp_gauge >= GROOVE_N_MAX) {
                        wk->sp_gauge = GROOVE_N_MAX;
                        pl_gauge_max_sd(wk);
                        pl_n_stock_sd(wk);
                    }
                }
            }
            break;
        case GROOVE_K:
            break;
        }
    } else {
        wk->sp_gauge += v;
        if (wk->sp_gauge < 0) {
            wk->sp_gauge = 0;
        }
        if (n != 0 && Sys->unk_130[wk->slot] != 0) {
            wk->gauge_delay = 0x78;
        }
    }
    }
}

void oshi_check(PLW *a, PLW *b);
void oshi_move(void) {
    s32 t;
    player_work[0].unk_19B[0] = 0;
    player_work[1].unk_19B[0] = 0;
    if ((u8)player_work[0].unk_19B[1] != 0 || (u8)player_work[1].unk_19B[1] != 0) {
        if ((u8)player_work[0].unk_19B[1] != 0) {
            oshi_check(&player_work[1], &player_work[0]);
        } else {
            oshi_check(&player_work[0], &player_work[1]);
        }
        player_work[0].unk_19B[1] = 0;
        player_work[1].unk_19B[1] = 0;
        return;
    }
    if ((t = (u8)player_work[0].wall_edge) != 0) {
        if (t == 1) {
            if (player_work[0].dir == 1) {
                oshi_check(&player_work[1], &player_work[0]);
                return;
            }
            oshi_check(&player_work[0], &player_work[1]);
            return;
        }
        if (player_work[0].dir == 0) {
            oshi_check(&player_work[1], &player_work[0]);
            return;
        }
        oshi_check(&player_work[0], &player_work[1]);
        return;
    }
    if ((t = (u8)player_work[1].wall_edge) != 0) {
        if (t == 1) {
            if (player_work[1].dir == 1) {
                oshi_check(&player_work[1], &player_work[0]);
                return;
            }
            oshi_check(&player_work[0], &player_work[1]);
            return;
        }
        if (player_work[1].dir == 0) {
            oshi_check(&player_work[1], &player_work[0]);
            return;
        }
        oshi_check(&player_work[0], &player_work[1]);
        return;
    }
    oshi_check(&player_work[0], &player_work[1]);
}


extern void *Hitck_chain_top;
void pshl_pshl_check(void) {
    PLW *a;
    PLW *b;
    s32 oa;
    s32 ob;
    u8 ia;
    u8 ib;
    s32 hit_range_ck2();
    void pshl_vs_sub();

    for (a = (PLW *)Hitck_chain_top; a != 0; a = M2C_FIELD(a, PLW **, 0xC)) {
        if (a->disp_on == 0) continue;
        for (b = (PLW *)Hitck_chain_top; b != 0; b = M2C_FIELD(b, PLW **, 0xC)) {
            if (b->disp_on == 0) continue;
            if (a == b) continue;
            if (a->side == b->side) continue;
            if ((u8)a->invuln_flag != 0 && (u8)b->invuln_flag != 0) continue;
            if (a->work_status != 1) continue;
            if (b->work_status != 1) continue;
            if (a->routine_0 != 1) continue;
            if (b->routine_0 != 1) continue;
            ia = *a->hurt_idx;
            if (ia == 0) continue;
            ib = *b->hurt_idx;
            if (ib == 0) continue;
            oa = (ia & 0xFF) * 8;
            ob = (ib & 0xFF) * 8;
            if (hit_range_ck2(a, b, a->hurt_tbl[0] + ia, b->hurt_tbl[0] + ib) == 1) {
                pshl_vs_sub(a, b);
            }
        }
    }
}

static void pshl_damage();
void pshl_vs_sub(PLW *wk, PLW *sh) {
    PLW *own;
    PLW *opp;
    s8 a;

    a = wk->unk_154[0];
    if (a >= 0 && sh->unk_154[0] >= 0) {
        pshl_damage(wk);
        pshl_damage(sh);
        pl_setoff_sd(wk);
        return;
    }
    if (a < 0 && sh->unk_154[0] < 0) {
        pshl_damage(wk);
        pshl_damage(sh);
        pl_setoff_sd(wk);
        return;
    }
    if (a < 0) {
        if (sh->unk_154[0] == 1) {
            own = wk->owner;
            opp = own->opp;
            own->shell_cnt += 1;
            own->atemi_sign = -1;
            opp->shell_cnt -= 1;
            own->shell = sh;
            if (opp->shell == sh) {
                opp->shell = 0;
            }
            sh->work_status = 1;
            sh->unk_154[0] = 0;
            sh->routine_0 = 1;
            sh->routine_1 = PL_R1_FREE;
            sh->routine_2 = PL_R2_STAND;
            sh->step = 0;
            sh->vel_x = -(sh->vel_x * 15 / 10);
            sh->acc_x = -sh->acc_x;
            sh->side = wk->side;
            sh->dir = wk->dir;
            sh->unk_14F[2] = 1;
            sh->oricom_timer = wk->oricom_timer;
            if (own->char_id == CHAR_RUG) {
                CpSnd_pl_vo_Req(own, 0x2B);
            } else {
                pl_setoff_sd(wk);
            }
            pshl_damage(wk);
            return;
        }
        pshl_damage(wk);
        pshl_damage(sh);
        pl_setoff_sd(wk);
        return;
    }
    if (sh->unk_154[0] < 0) {
        if (a == 1) {
            own = sh->owner;
            opp = own->opp;
            opp->shell_cnt -= 1;
            own->atemi_sign = -1;
            own->shell_cnt += 1;
            own->shell = wk;
            if (opp->shell == wk) {
                opp->shell = 0;
            }
            wk->work_status = 1;
            wk->unk_154[0] = 0;
            wk->routine_0 = 1;
            wk->routine_1 = PL_R1_FREE;
            wk->routine_2 = PL_R2_STAND;
            wk->step = 0;
            wk->vel_x = -(wk->vel_x * 15 / 10);
            wk->acc_x = -wk->acc_x;
            wk->side = sh->side;
            wk->dir = sh->dir;
            wk->unk_14F[2] = 1;
            wk->oricom_timer = sh->oricom_timer;
            if (own->char_id == CHAR_RUG) {
                CpSnd_pl_vo_Req(own, 0x2B);
            } else {
                pl_setoff_sd(sh);
            }
            pshl_damage(sh);
            return;
        }
        pshl_damage(wk);
        pshl_damage(sh);
        pl_setoff_sd(wk);
    }
}

static void pshl_damage(PLW *wk) {
    s16 temp_v1;

    wk->work_status += 1;
    if (wk->unk_14A[0] == 0) {
        wk->routine_0 = 1;
        wk->routine_1 = PL_R1_DAMAGE;
        wk->routine_2 = PL_R2_STAND;
        wk->step = 0;
        wk->hit_flag = HIT_PARRIED;
        temp_v1 = wk->vital - 1;
        wk->vital = temp_v1;
        if ((s16) temp_v1 >= 0) {
            if (wk->unk_14F[1] != 0) {
                goto block_4;
            }
        } else {
block_4:
            wk->vital = -1;
            wk->routine_0 = 2;
            wk->routine_1 = PL_R1_FREE;
            wk->unk_14F[1] = 0;
        }
    } else {
        wk->hit_flag = HIT_CLASH;
        wk->no_atk_flag = 1;
    }
}

void pshl_pl_hit();
extern void *Hitck_chain_top;
void pshl_pl_check();
void pshl_pl_check(void) {
    struct { s8 p[0x143]; u8 v; } *fa_var_s0_143;
    PLW *var_s1;
    s8 temp_a0;
    void *var_s0;

    var_s0 = Hitck_chain_top;

    fa_var_s0_143 = (void *)var_s0;
    if (var_s0 != 0) {
        do {
            if ((M2C_FIELD(var_s0, s8 *, 2) != 0) && (M2C_FIELD(var_s0, s8 *, 0) == 1) && (M2C_FIELD(var_s0, u8 *, 0x14C) == 0) && (M2C_FIELD(var_s0, s8 *, 4) == 1)) {
                temp_a0 = M2C_FIELD(var_s0, s8 *, 0xAF);
                if (temp_a0 != 0) {
                    var_s1 = player_work;
                } else {
                    var_s1 = &player_work[1];
                }
                if ((var_s1->side != temp_a0) && (vs_no_hit_ck(var_s1) == 1) && (M2C_FIELD(M2C_FIELD(var_s0, void **, 0xB8), u8 *, 9) != 0)) {
                    fa_var_s0_143->v = 0U;
                    pl_ck_sub(var_s0, var_s1);
                    if (fa_var_s0_143->v != 0) {
                        pshl_pl_hit(var_s0, var_s1);
                    }
                }
            }
            var_s0 = M2C_FIELD(var_s0, void **, 0xC);
            fa_var_s0_143 = (void *)var_s0;
        } while (var_s0 != 0);
    }
}

void pshl_pl_hit(PLW *arg0, PLW *arg1) {
    PLW *temp_s2;
    s16 temp_v1;
    s8 temp_a1;
    s8 var_v1;

    temp_s2 = arg1->opp;
    dm_data_set(arg0, arg1);
    if (arg1->slot == 0) {
        gp_at_checker(temp_s2, arg1, keep_p1);
    } else {
        gp_at_checker(temp_s2, arg1, keep_p2);
    }
    arg0->work_status += 1;
    if (arg0->unk_14A[0] == 0) {
        arg0->routine_0 = 1;
        arg0->routine_1 = PL_R1_DAMAGE;
        arg0->routine_2 = PL_R2_STAND;
        arg0->step = 0;
        temp_v1 = arg0->vital - 1;
        arg0->vital = temp_v1;
        if ((s16) temp_v1 < 0) {
            arg0->routine_0 = 2;
            arg0->routine_1 = PL_R1_FREE;
        }
    } else {
        var_v1 = -1;
        if ((u8) arg1->guard_flag == GUARD_NONE) {
            temp_a1 = arg1->unk_1D7[1];
            var_v1 = -1;
            if (temp_a1 == 1) {
                var_v1 = -2;
                arg0->hit_flag = var_v1;
                goto block_15;
            }
            if (temp_a1 == -1) {
                arg0->hit_flag = var_v1;
                goto block_15;
            }
            arg0->hit_flag = HIT_LANDED;
        } else {
            arg0->hit_flag = var_v1;
block_15:;
        }
        arg0->no_atk_flag = 1;
    }
}

void kabe_oshi_set();
void oshi_set(PLW *wk, PLW *wk2, s16 arg2, u8 arg3);
void oshi_check(PLW *a, PLW *b) {
    u8 ia;
    u8 ib;
    HITBOX ba;
    HITBOX bb;
    s16 dy;
    s16 xb;
    s16 xa;
    s32 push;
    u8 side;

    ia = a->hurt_idx[3];
    ib = b->hurt_idx[3];
    ba = a->box_tbl3[ia];
    bb = b->box_tbl3[ib];
    if (ia == 0 || ib == 0 || a->catch_state || b->catch_state) return;
    if ((a->routine_0 == 1 && a->routine_1 == PL_R1_THROW && a->routine_2 == PL_R2_AIR) || (b->routine_0 == 1 && b->routine_1 == PL_R1_THROW && b->routine_2 == PL_R2_AIR)) return;
    dy = (b->pos_y + bb.y);
    dy -= (a->pos_y + ba.y);
    if (dy < 0) dy = -dy;
    dy = dy - (ba.h + bb.h);
    if (dy >= 0) return;
    xa = ba.x;
    if (a->dir) xa = -xa;
    xa += a->pos_x;
    xb = bb.x;
    if (b->dir) xb = -xb;
    xb += b->pos_x;
    xb -= xa;
    if (xb < 0) {
        xb = -xb;
        side = 1;
    } else {
        side = 0;
    }
    xb -= (ba.w + bb.w);
    if (xb > 0) return;
    push = (s16)-xb;
    a->unk_19B[0] = 1;
    b->unk_19B[0] = 1;
    if (*(u8 *)&a->wall_edge) {
        if (!*(u8 *)&b->wall_edge) {
            kabe_oshi_set(a, b, push);
        } else {
            kabe_oshi_set(b, a, push);
        }
    } else if (*(u8 *)&b->wall_edge) {
        kabe_oshi_set(b, a, push);
    } else {
        oshi_set(a, b, -xb, side);
    }
}

void kabe_oshi_set(void *arg0, void *arg1, s32 arg2) {

    if (M2C_FIELD(arg0, u8 *, 0x1E0) == 1) {
        M2C_FIELD(arg1, s16 *, 0x3E) = M2C_FIELD(arg1, s16 *, 0x3E) + arg2;
    } else {
        M2C_FIELD(arg1, s16 *, 0x3E) = M2C_FIELD(arg1, s16 *, 0x3E) - arg2;
    }
}

void oshi_set(PLW *wk, PLW *wk2, s16 arg2, u8 arg3) {
    s32 b;
    s32 a2;

    arg2 = arg2 / 2;
    a2 = arg2;
    b = (s16)-a2;
    if (arg3 == 1 && wk->pos_x >= wk2->pos_x) {
        a2 = b;
        b = (s16)-b;
    }
    wk->pos_x += b;
    wk2->pos_x += a2;
}

/* Box overlap test; also records both boxes' world positions on wk2 (hit_x_other etc.). */
s32 hit_range_ck(PLW *wk1, PLW *wk2, HITBOX *b1, HITBOX *b2) {
    s16 x1, x2, p1, p2, d;

    x1 = b1->x;
    if (wk1->dir) x1 = -x1;
    x2 = b2->x;
    if (wk2->dir) x2 = -x2;
    p1 = x1 + wk1->pos_x;
    p2 = x2 + wk2->pos_x;
    wk2->hit_x_other = p1;
    wk2->hit_x_self = p2;
    d = p2 - p1;
    if (d < 0) d = -d;
    if ((u16)(b1->w + b2->w) >= (u16)d) {
        p1 = b1->y + wk1->pos_y;
        p2 = b2->y + wk2->pos_y;
        wk2->hit_y_other = p1;
        wk2->hit_y_self = p2;
        d = p2 - p1;
        if (d < 0) d = -d;
        if ((u16)(b1->h + b2->h) >= (u16)d) return 1;
    }
    return 0;
}

s32 hit_range_ck2(PLW *wk1, PLW *wk2, HITBOX *b1, HITBOX *b2) {
    s16 x1, x2, p1, p2, d;
    s32 q1, q2, ok;

    x1 = b1->x;
    if (wk1->dir) x1 = -x1;
    x2 = b2->x;
    if (wk2->dir) x2 = -x2;
    p1 = wk1->pos_x;
    p1 = x1 + p1;
    p2 = wk2->pos_x;
    p2 = x2 + p2;
    d = p2 - p1;
    if (d < 0) d = -d;
    ok = (b1->w + b2->w) >= (u16)d;
    if (ok) {
        q1 = b1->y + wk1->pos_y;
        q2 = b2->y + wk2->pos_y;
        d = q2 - q1;
        if (d < 0) d = -d;
        ok = (b1->h + b2->h) >= (u16)d;
        if (ok) return 1;
    }
    return 0;
}

static s32 at_shl_ck(PLW *wk) {
    return wk->chain_id != CHAIN_ID_PLAYER;
}

s32 dm_die_ck(PLW *wk, s32 no);
s32 dm_die_ck(PLW *wk, s32 no) {
    PLW *def;
    ATKBOX *ab;

    def = wk->opp;
    ab = &wk->atk_tbl[no];
    if (ab->level & 0x80) return 0;
    if (Sys->unk_030 == 0x40) return 0;
    switch (Sys->unk_132[wk->slot]) {
    case 2:
    case 3:
    case 1:
        return 0;
    case 0:
        break;
    }
    dm_buff = (&atck_level_tbl[wk->em_level])[(ab->level & 0x7F) << 5] * 100;
    if (ab->kind != 2 && dm_buff) {
        if (wk->oricom_timer) {
            if (ab->kind == 0) {
                dm_buff = dm_buff * (10 - def->combo_cnt) / 10;
                if (dm_buff <= 100) dm_buff = 100;
            } else {
                dm_buff = dm_buff * (10 - def->combo_cnt) / 10;
                if (dm_buff <= 100) dm_buff = 100;
            }
        } else if (def->combo_cnt > 5) {
            dm_buff = dm_buff * (24 - (def->combo_cnt - 5)) / 24;
            if (dm_buff <= 100) dm_buff = 100;
        }
    }
    if (def->counter_hit) dm_buff = dm_buff * 120 / 100;
    switch (wk->groove) {
    case GROOVE_NONE:
    case GROOVE_A:
    case GROOVE_P:
        break;
    case GROOVE_C:
        if (wk->sp_gauge >= GROOVE_C_LV1) {
            if (wk->sp_gauge >= GROOVE_C_LV2) {
                if (wk->sp_gauge == GROOVE_C_MAX) {
                    dm_buff = dm_buff * 105 / 100;
                } else {
                    dm_buff = dm_buff * 102 / 100;
                }
            } else {
                dm_buff = dm_buff * 101 / 100;
            }
        }
        break;
    case GROOVE_S:
        if (wk->max_timer) dm_buff = dm_buff * 115 / 100;
        break;
    case GROOVE_N:
        if (wk->max_timer) dm_buff = dm_buff * 120 / 100;
        break;
    case GROOVE_K:
        if (wk->max_timer) {
            switch (ab->kind) {
            case 0:
                dm_buff = dm_buff * 135 / 100;
                break;
            case 1:
                dm_buff = dm_buff * 130 / 100;
                break;
            case 2:
                break;
            }
        }
        if (ab->kind == 2) dm_buff = dm_buff * 110 / 100;
        break;
    }
    if (dm_buff) {
        if (def->groove == GROOVE_K && def->max_timer) {
            dm_buff -= (s16)(dm_buff / 8);
            if (dm_buff <= 100) dm_buff = 100;
        }
        atck_calc(wk);
        def_calc(def);
        if (def->dm_kind == DM_KIND_GUARD) kezuri_calc(wk, ab);
    }
    return def->vital < dm_buff;
}
