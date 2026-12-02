#include "common.h"
#include "plw.h"
s32 pl0f_auto_atck(PLW *wk); /* D16: a0 accesses fit PLW */
/* D16: data tables typed from asm load widths (try/scratch/d16/census2.py) and row strides; sizes from symbol_addrs */
extern s8 pl0f_reach_tbl__1419[40];
#include "m2c.h"
s32 nage_range_ck();
static s32 jp_nage_range_ck(PLW *wk1, PLW *wk2, void *idx, void *arg3);
s32 pl_rensya();
s32 pl_at_mv_x(PLW *arg0);
void rate_escape1(PLW *wk);
void pl_rate_dir_x(PLW *arg0);
void pl_rate_add_y();
void pl_rate_add_x();
extern void (*rate_run_tbl__1309[])();
void rate_run();
void cancel_time_set();
void pl_rate_clr_y();
void pl_rate_clr_x();
s32 em_super3_ck();

s32 jp_catch_ck0(PLW *arg0, PLW *arg1, void *arg2);
s32 jp_catch_check(PLW *arg0, s32 arg1);
s32 jp_catch_check(PLW *arg0, s32 arg1) {
    PLW *temp_a1;

    temp_a1 = arg0->opp;
    if (temp_a1->air_flag == AIR_GROUND) {
        return 0;
    }
    return jp_catch_ck0((PLW *)((s32) arg0), (PLW *)((s32) temp_a1), (void *) arg1);
}

s32 jp_catch_check2(PLW *arg0, s32 arg1);
s32 jp_catch_check2(PLW *arg0, s32 arg1) {
    PLW *temp_a1;

    temp_a1 = arg0->opp;
    if (temp_a1->crouch != 0) {
        return 0;
    }
    return jp_catch_ck0((PLW *)((s32) arg0), (PLW *)((s32) temp_a1), (void *) arg1);
}

s32 jp_catch_check3(PLW *arg0, s32 arg1);
s32 jp_catch_check3(PLW *arg0, s32 arg1) {
    PLW *temp_a1;

    temp_a1 = arg0->opp;
    if (temp_a1->air_flag != AIR_GROUND) {
        return 0;
    }
    return jp_catch_ck0((PLW *)((s32) arg0), (PLW *)((s32) temp_a1), (void *) arg1);
}

s32 jp_catch_check4(s32 a0, s32 arg1);
s32 jp_catch_check4(s32 a0, s32 arg1) {
    return jp_catch_ck0((PLW *) a0, (PLW *)(M2C_FIELD(a0, s32 *, 0x3B0)), (void *) arg1);
}

s32 catch_ck_1(PLW *wk, void *arg1, void *arg2);
s32 jp_catch_ck0(PLW *arg0, PLW *arg1, void *arg2) {
    s8 temp_v1;

    if (((u8) arg1->unk_190[0] != 0) || (arg1->invuln_timer != 0) || ((u8) arg1->invuln_flag != 0) || (arg1->unk_252[3] != 0) || (arg1->catch_state != CATCH_NONE) || (Sys->unk_13E != 0)) {
        return 0;
    }
    if ((arg1->routine_0 == 1) && ((temp_v1 = arg1->routine_1, (temp_v1 == 0)) || (temp_v1 == 2))) {
        return catch_ck_1(arg0, arg1, arg2);
    }
    if (arg1->gcrush_timer != 0) {
        return catch_ck_1(arg0, arg1, arg2);
    }
    if (arg1->routine_1 != PL_R1_DAMAGE) {
        return 0;
    }
    if (M2C_FIELD(arg1, u8 *, 0x186) != 6) {
        if (arg0->oricom_timer == 0) {
            return 0;
        }
        if (arg1->dm_kind == DM_KIND_GUARD) {
            return 0;
        }
    }
    return catch_ck_1(arg0, arg1, arg2);
}

s32 catch_ck_0(PLW *wk, void *arg1, void *arg2);
extern void (*rate_dash_tbl__1263[])(PLW *);
extern void (*rate_escape_tbl__1380[2])();
s32 catch_check(PLW *arg0, s32 arg1);
s32 catch_check(PLW *arg0, s32 arg1) {
    PLW *temp_a1;
    s8 temp_v1;

    temp_a1 = arg0->opp;
    {
        if (((u8) temp_a1->unk_190[0] != 0) || (temp_a1->invuln_timer != 0) || ((u8) temp_a1->invuln_flag != 0) || (temp_a1->unk_252[3] != 0) || (temp_a1->catch_state != CATCH_NONE) || (temp_a1->air_flag != AIR_GROUND) || (Sys->unk_13E != 0)) {
            return 0;
        }
        if ((temp_a1->routine_0 == 1) && ((temp_v1 = temp_a1->routine_1, (temp_v1 == 0)) || (temp_v1 == 2))) {
            return catch_ck_0(arg0, temp_a1, (void *)arg1);
        }
        if (temp_a1->gcrush_timer != 0) {
            return catch_ck_0(arg0, temp_a1, (void *)arg1);
        }
        if (temp_a1->routine_1 != PL_R1_DAMAGE) {
            return 0;
        }
        if ((u8) temp_a1->unk_186[0] != 6) {
            if (arg0->oricom_timer == 0) {
                return 0;
            }
            if (temp_a1->dm_kind == DM_KIND_GUARD) {
                return 0;
            }
        }
        return catch_ck_0(arg0, temp_a1, (void *)arg1);
    }
}

s32 dm_catch_check(PLW *arg0, s32 arg1);
s32 dm_catch_check(PLW *arg0, s32 arg1) {
    PLW *temp_a1;

    temp_a1 = arg0->opp;
    if (temp_a1->frame->unk_0D != DEF_ATTR_GUARD_STD) {
        return 0;
    }
    if (M2C_FIELD(temp_a1->hurt_idx, u8 *, 4) == 0) {
        return 0;
    }
    if (temp_a1->dizzy_flag != 0) {
        return 0;
    }
    if ((u8)temp_a1->unk_190[0] != 0 || (temp_a1->invuln_timer != 0) || ((u8) temp_a1->invuln_flag != 0) || (temp_a1->unk_252[3] != 0) || (temp_a1->catch_state != CATCH_NONE) || (temp_a1->air_flag != AIR_GROUND) || (Sys->unk_13E != 0)) return 0;
    return catch_ck_0(arg0,temp_a1, (void *)((void *)arg1));
}

s32 dm_catch_check1(PLW *arg0, s32 arg1);
s32 dm_catch_check1(PLW *arg0, s32 arg1) {
    PLW *temp_a1;

    temp_a1 = arg0->opp;
    if (temp_a1->frame->unk_0D != DEF_ATTR_GUARD_STD) {
        return 0;
    }
    if (M2C_FIELD(temp_a1->hurt_idx, u8 *, 4) == 0) {
        return 0;
    }
    if (temp_a1->dizzy_flag != 0) {
        return 0;
    }
    if ((u8) temp_a1->unk_190[0] != 0 || (temp_a1->invuln_timer != 0) || ((u8) temp_a1->invuln_flag != 0) || (temp_a1->unk_252[3] != 0) || (temp_a1->catch_state != CATCH_NONE) || (Sys->unk_13E != 0)) {
        return 0;
    }
    return catch_ck_1(arg0, temp_a1, (void *)arg1);
}

s32 catch_ck_0(PLW *wk, void *arg1, void *arg2)
{
    u8 index = (*(u8 **)((u8 *)arg1 + 0x178))[4];
    u8 *entry = *(u8 **)((u8 *)arg1 + 0x16C) + (index << 3);

    if (index == 0) {
        return 0;
    }

    return (nage_range_ck(wk, arg1, arg2, entry) == 0) ^ 1;
}

s32 catch_ck_1(PLW *wk, void *arg1, void *arg2)
{
    u8 index = (*(u8 **)((u8 *)arg1 + 0x178))[4];
    u8 *entry = *(u8 **)((u8 *)arg1 + 0x16C) + (index << 3);

    if (index == 0) {
        return 0;
    }

    return (jp_nage_range_ck(wk, arg1, arg2, entry) == 0) ^ 1;
}

s32 nage_range_ck(PLW *wk1, PLW *wk2, s32 idx, HITBOX *b2) {
    HITBOX *b1;
    s16 x1, x2, d, w;

    b1 = &wk1->atk_tbl[idx].box;
    x1 = b1->x;
    x2 = b2->x;
    if (wk1->dir) x1 = -x1;
    if (wk2->dir) x2 = -x2;
    x1 = x1 + wk1->pos_x;
    x2 = x2 + wk2->pos_x;
    d = x2 - x1;
    if (d < 0) d = -d;
    w = b1->w + b2->w;
    return ((u16)w < (u16)d) ? 0 : 1;
}

static s32 jp_nage_range_ck(PLW *wk1, PLW *wk2, void *idx, void *arg3) {
    HITBOX *b1;
    HITBOX *b2 = arg3;
    s16 x1, x2, p1, p2, d, w;

    b1 = &wk1->atk_tbl[(s32)idx].box;
    x1 = b1->x;
    x2 = b2->x;
    if (wk1->dir) x1 = -x1;
    if (wk2->dir) x2 = -x2;
    p1 = x1 + wk1->pos_x;
    p2 = x2 + wk2->pos_x;
    d = p2 - p1;
    if (d < 0) d = -d;
    w = b1->w + b2->w;
    if ((u16)w < (u16)d) return 0;
    p1 = b1->y + wk1->pos_y;
    p2 = b2->y + wk2->pos_y;
    p2 -= p1;
    if (p2 < 0) p2 = -p2;
    w = b1->h + b2->h;
    return ((u16)w < (u16)p2) ? 0 : 1;
}

typedef union { struct { f32 a; s16 b; } s; s8 c[6]; } K6;
extern K6 keep_p1;
extern K6 keep_p2;
extern K6 keep_pw;
extern s16 vital_total[2];
s32 pl_dm_to_clr(void *);
s32 ok_catch(PLW *wk);
s32 ok_catch(PLW *wk) {
    PLW *p = wk->opp;
    s8 t;
    p->guard_flag = GUARD_NONE;
    t = p->routine_1;
    if (t != 1 && t != 3) {
        keep_pw.c[0] = t;
        keep_pw.c[1] = p->routine_2;
        keep_pw.c[2] = p->step;
        keep_pw.c[3] = p->strength;
        keep_pw.c[4] = p->frame->atk_idx;
        keep_pw.c[5] = ((u8 *)p)[0x18E];
    } else if (p->slot == 0) {
        keep_pw.s.a = keep_p1.s.a;
        keep_pw.s.b = keep_p1.s.b;
    } else {
        keep_pw.s.a = keep_p2.s.a;
        keep_pw.s.b = keep_p2.s.b;
    }
    p->hit_from = wk;
    if ((u8)p->combo_cnt == 0) {
        vital_total[p->slot] = 0;
    }
    p->dizzy_flag = 0;
    p->counter_hit = 0;
    pl_dm_to_clr(p);
    p->routine_0 = 1;
    p->routine_1 = PL_R1_THROWN;
    p->routine_2 = PL_R2_STAND;
    p->step = 0;
    p->hitstop = 0;
    wk->hitstop = 0;
    p->hitstop2 = 0;
    wk->hitstop2 = 0;
    p->catch_state = CATCH_THROWN;
    wk->catch_state = CATCH_THROWER;
    p->down_flag = 1;
    ((u8 *)p)[0x192] = 1;
    p->crouch = 0;
    p->atck_flag = 0;
    wk->atck_flag = 0;
    ((u8 *)p)[0x197] = 0;
    ((u8 *)wk)[0x197] = 0;
}

M2C_UNK damage_point_set(PLW *);
void catch_out(PLW *arg0, s32 arg1);
void catch_out(PLW *arg0, s32 arg1) {
    PLW *temp_s0;
    ATKBOX *temp_s1;
    s8 temp_a1;
    s8 temp_v0;

    temp_s0 = arg0->opp;
    temp_s1 = &arg0->atk_tbl[arg1];
    arg0->unk_1B9[0x13] = 1;
    temp_s0->guard_flag = GUARD_NONE;
    temp_s0->routine_0 = 1;
    temp_s0->routine_1 = PL_R1_DAMAGE;
    temp_s0->routine_2 = PL_R2_STAND;
    temp_s0->step = 0;
    temp_s0->unk_1DE[0] = 0;
    temp_s0->unk_212[1] = *(s8 *)&temp_s1->unk_16[1];
    temp_v0 = temp_s1->shake;
    if (temp_v0 >= 0) {
        cam_shake_set(temp_v0 & 0xFF);
    }
    temp_a1 = temp_s1->unk_0F;
    if (temp_a1 != -1) {
        pl_hit_tbl_sd(temp_s0, (s32) temp_a1);
    }
    temp_s0->hit_from = arg0;
    temp_s0->hit_atk = temp_s1;
    temp_s0->bound_kind = temp_s1->unk_0A;
    temp_s0->hb_kind = temp_s1->unk_09;
    temp_s0->dm_kind = temp_s1->dm_kind;
    temp_s0->down_timer = temp_s1->unk_1C;
    temp_s0->dir &= ~2;
    M2C_FIELD(temp_s0, s16 *, 0x380) = 0;
    temp_s0->ang_z = 0;
    temp_s0->unk_18F = 1;
    temp_s0->down_flag = 1;
    if (Sys->unk_03B[0xDA] == 0) {
        Sys->unk_03B[0xDA] = temp_s0->side + 1;
        if (arg0->is_cpu != 0) {
            temp_s0->unk_518[0x2B] += 1;
        }
    }
    if (temp_s1->level & 0x7F) {
        dm_cnt_calc(arg0, temp_s0);
    }
    shock_set(arg0, temp_s0);
    damage_point_set(temp_s0);
    calc_main(arg0, temp_s0);
    score_set(temp_s0);
    if (temp_s0->vital < 0) {
        if (temp_s0->dm_kind == DM_KIND_KUZURE) {
            temp_s0->dm_kind = DM_KIND_KUZURE_KO;
        }
        temp_s0->vital = -1;
        temp_s0->down_flag = 1;
        if (temp_s0->ko_state == KO_ALIVE) {
            pl_die1_sd(temp_s0);
        }
    } else if (temp_s0->ko_state == KO_ALIVE) {
        pl_all_stop(temp_s0);
        CpSnd_pl_vo_Req(temp_s0, ((Rnd() & 1) + 2) & 0xFF);
    }
    if (temp_s1->kind == 2) {
        temp_s0->unk_1DE[0] = 1;
        temp_s0->unk_212[1] = 1;
    }
    if (temp_s1->kind == 0) {
        temp_s0->invuln_flag = 1;
        temp_s0->unk_240[9] = 1;
    }
    if (temp_s1->level & 0x7F) {
        gp_at_checker(arg0, temp_s0, &keep_pw);
        temp_s0->unk_190[2] = 0;
        if (temp_s1->kind == 2) {
            Vib_req((s32) temp_s0->slot, 5);
        }
        if (temp_s1->kind == 1) {
            Vib_req((s32) temp_s0->slot, 4);
        }
        if (temp_s1->kind == 3) {
            Vib_req((s32) temp_s0->slot, 4);
        }
        if (temp_s1->kind == 0) {
            Vib_req((s32) temp_s0->slot, 3);
        }
    }
    arg0->catch_state = CATCH_NONE;
    temp_s0->catch_state = CATCH_NONE;
    temp_s0->ang_z = 0;
}

void catch_out2(PLW *wk, s32 arg1);
void catch_out2(PLW *wk, s32 arg1) {
    PLW *temp_s0;
    ATKBOX *temp_s1;
    s8 temp_a1;
    s8 temp_v0;

    temp_s0 = wk->opp;
    temp_s1 = &wk->atk_tbl[arg1];
    wk->unk_1B9[0x13] = 1;
    temp_s0->guard_flag = GUARD_NONE;
    temp_s0->dm_kind = 0;
    temp_s0->routine_0 = 1;
    temp_s0->routine_1 = PL_R1_DAMAGE;
    temp_s0->routine_2 = PL_R2_CROUCH;
    temp_s0->step = 1;
    temp_s0->unk_1DE[0] = 0;
    temp_s0->unk_212[1] = *(s8 *)&temp_s1->unk_16[1];
    temp_v0 = temp_s1->shake;
    if (temp_v0 >= 0) {
        cam_shake_set(temp_v0 & 0xFF);
    }
    temp_a1 = temp_s1->unk_0F;
    if (temp_a1 != -1) {
        pl_hit_tbl_sd(temp_s0, (s32) temp_a1);
    }
    temp_s0->hit_from = wk;
    temp_s0->hit_atk = temp_s1;
    temp_s0->unk_186[0] = 7;
    temp_s0->dm_kind = DM_KIND_NE;
    temp_s0->unk_18F = 1;
    temp_s0->timer = 0x28;
    temp_s0->down_timer = temp_s1->unk_1C;
    temp_s0->air_flag = AIR_GROUND;
    temp_s0->down_flag = 1;
    if (Sys->unk_03B[0xDA] == 0) {
        Sys->unk_03B[0xDA] = temp_s0->side + 1;
        if (wk->is_cpu != 0) {
            temp_s0->unk_518[0x2B] += 1;
        }
    }
    if (temp_s1->level & 0x7F) {
        dm_cnt_calc(wk, temp_s0);
    }
    damage_point_set(temp_s0);
    calc_main(wk, temp_s0);
    score_set(temp_s0);
    if (temp_s0->vital < 0) {
        temp_s0->vital = -1;
        temp_s0->down_flag = 1;
        pl_die1_sd(temp_s0);
    }
    if (temp_s1->kind == 2) {
        temp_s0->unk_1DE[0] = 1;
        temp_s0->unk_212[1] = 1;
    }
    if (temp_s1->level & 0x7F) {
        gp_at_checker(wk, temp_s0, &keep_pw);
        temp_s0->unk_190[2] = 0;
        if (temp_s1->kind == 2) {
            Vib_req((s32) temp_s0->slot, 5);
        }
        if (temp_s1->kind == 1) {
            Vib_req((s32) temp_s0->slot, 4);
        }
        if (temp_s1->kind == 3) {
            Vib_req((s32) temp_s0->slot, 4);
        }
        if (temp_s1->kind == 0) {
            Vib_req((s32) temp_s0->slot, 3);
        }
    }
    wk->catch_state = CATCH_NONE;
    temp_s0->catch_state = CATCH_NONE;
    temp_s0->hit_dir = (u8) wk->dir;
    temp_s0->ang_z = 0;
    pl_char_set(temp_s0, ANIM_KIND_DM, DM_ANIM_KO_LIE);
}

s32 catch_dm_calc(PLW *arg0, s32 arg1);
s32 catch_dm_calc(PLW *arg0, s32 arg1) {
    PLW *temp_s0;
    ATKBOX *temp_s1;
    s8 temp_a1;
    s8 temp_v0;

    temp_s0 = arg0->opp;
    temp_s1 = &arg0->atk_tbl[arg1];
    temp_s0->guard_flag = GUARD_NONE;
    temp_v0 = temp_s1->shake;
    if (temp_v0 >= 0) {
        cam_shake_set(temp_v0 & 0xFF);
    }
    temp_s0->dm_kind = temp_s1->dm_kind;
    temp_a1 = temp_s1->unk_0F;
    if (temp_a1 != -1) {
        pl_hit_tbl_sd(temp_s0, (s32) temp_a1);
    }
    temp_s0->hit_from = arg0;
    temp_s0->hit_atk = temp_s1;
    if (temp_s1->level & 0x7F) {
        dm_cnt_calc(arg0, temp_s0);
    }
    damage_point_set(temp_s0);
    calc_main(arg0, temp_s0);
    score_set(temp_s0);
    if (temp_s0->vital < 0) {
        temp_s0->vital = -1;
        temp_s0->down_flag = 1;
        pl_die1_sd(temp_s0);
    }
    if (temp_s1->level & 0x7F) {
        gp_at_checker(arg0, temp_s0, &keep_pw);
        temp_s0->unk_190[2] = 0;
        if (temp_s1->kind == 2) {
            Vib_req((s32) temp_s0->slot, 5);
        }
        if (temp_s1->kind == 1) {
            Vib_req((s32) temp_s0->slot, 4);
        }
        if (temp_s1->kind == 3) {
            Vib_req((s32) temp_s0->slot, 4);
        }
        if (temp_s1->kind == 0) {
            Vib_req((s32) temp_s0->slot, 3);
        }
    }
    if (temp_s0->vital < 0) {
        return 1;
    }
    if (Sys->unk_13B != 0 || Sys->unk_13E != 0 || Sys->unk_032 != 0) {
        return 1;
    }
    return 0;
}

s32 catch_dm_calc2(PLW *arg0, s32 arg1);
s32 catch_dm_calc2(PLW *arg0, s32 arg1) {
    PLW *temp_s0;
    ATKBOX *temp_s1;
    s32 var_v0;
    s8 temp_a1;
    s8 temp_v0;

    temp_s0 = arg0->opp;
    temp_s1 = &arg0->atk_tbl[arg1];
    temp_s0->guard_flag = GUARD_NONE;
    temp_v0 = temp_s1->shake;
    if (temp_v0 >= 0) {
        cam_shake_set(temp_v0 & 0xFF);
    }
    temp_s0->dm_kind = temp_s1->dm_kind;
    temp_a1 = temp_s1->unk_0F;
    if (temp_a1 != -1) {
        pl_hit_tbl_sd(temp_s0, (s32) temp_a1);
    }
    temp_s0->hit_from = arg0;
    temp_s0->hit_atk = temp_s1;
    calc_main(arg0, temp_s0);
    score_set(temp_s0);
    if (temp_s0->vital < 0) {
        temp_s0->vital = -1;
        temp_s0->down_flag = 1;
        pl_die1_sd(temp_s0);
    }
    if (temp_s1->level & 0x7F) {
        temp_s0->unk_190[2] = 0;
        if (temp_s1->kind == 2) {
            Vib_req((s32) temp_s0->slot, 5);
        }
        if (temp_s1->kind == 1) {
            Vib_req((s32) temp_s0->slot, 4);
        }
        if (temp_s1->kind == 3) {
            Vib_req((s32) temp_s0->slot, 4);
        }
        if (temp_s1->kind == 0) {
            Vib_req((s32) temp_s0->slot, 3);
        }
    }
    if (temp_s0->vital < 0) {
        return 1;
    }
    if ((Sys->unk_13B != 0) || (Sys->unk_13E != 0) || (Sys->unk_032 != 0)) {
        return 1;
    }
    return 0;
}

s32 catch_dm_calc3(PLW *arg0, s32 arg1);
s32 catch_dm_calc3(PLW *arg0, s32 arg1) {
    PLW *temp_s0;
    ATKBOX *temp_s1;
    s8 temp_a1;
    s8 temp_v0;

    temp_s0 = arg0->opp;
    temp_s1 = &arg0->atk_tbl[arg1];
    temp_s0->guard_flag = GUARD_NONE;
    temp_v0 = temp_s1->shake;
    if (temp_v0 >= 0) {
        cam_shake_set(temp_v0 & 0xFF);
    }
    temp_s0->dm_kind = temp_s1->dm_kind;
    temp_a1 = temp_s1->unk_0F;
    if (temp_a1 != -1) {
        pl_hit_tbl_sd(temp_s0, (s32) temp_a1);
    }
    temp_s0->hit_from = arg0;
    temp_s0->hit_atk = temp_s1;
    if (temp_s1->level & 0x7F) {
        dm_cnt_calc(arg0, temp_s0);
    }
    calc_main(arg0, temp_s0);
    score_set(temp_s0);
    if (temp_s0->vital < 0) {
        temp_s0->vital = -1;
        temp_s0->down_flag = 1;
        pl_die1_sd(temp_s0);
    }
    if (temp_s1->level & 0x7F) {
        gp_at_checker(arg0, temp_s0, &keep_pw);
        temp_s0->unk_190[2] = 0;
        if (temp_s1->kind == 2) {
            Vib_req((s32) temp_s0->slot, 5);
        }
        if (temp_s1->kind == 1) {
            Vib_req((s32) temp_s0->slot, 4);
        }
        if (temp_s1->kind == 3) {
            Vib_req((s32) temp_s0->slot, 4);
        }
        if (temp_s1->kind == 0) {
            Vib_req((s32) temp_s0->slot, 3);
        }
    }
    if (temp_s0->vital < 0) {
        return 1;
    }
    if (Sys->unk_13B != 0 || Sys->unk_13E != 0 || Sys->unk_032 != 0) {
        return 1;
    }
    return 0;
}

void pl_furi_check();
void pl_furi_check(PLW *arg0) {
    u16 temp_v1;

    temp_v1 = arg0->lever_chg;
    if (temp_v1 != 0) {
        if (temp_v1 & 0xF) {
            pl_char_move(arg0);
        }
        if (arg0->lever_chg & BTN_ALL) {
            pl_char_move(arg0);
        }
    }
}

s32 pl_nige_check();
s32 pl_nige_check(PLW *arg0, PLW *arg1) {

    if (Sys->unk_13B == 0) {
        if (arg1->vital < 0) {
            return 0;
        }
        if (arg1->is_cpu == 0) {
            if (arg1->lever_chg != 0) {
                arg1->unk_1DA[1] = 2;
                if (arg1->lever_chg & LEVER_DIR_MASK) {
                    arg0->wait_timer -= 3;
                }
                if (arg1->lever_chg & BTN_ALL) {
                    arg0->wait_timer = arg0->wait_timer - 1;
                    goto block_14;
                }
            }
        } else if ((u32) (Rnd() & 0x7F) < (u8) arg1->em_level) {
            arg1->unk_1DA[1] = 2;
            if ((u32) (Rnd() & 0x7F) < (u8) arg1->em_level) {
                arg0->wait_timer -= 3;
            }
            if ((u32) (Rnd() & 0x3F) < (u8) arg1->em_level) {
                arg0->wait_timer = arg0->wait_timer - 1;
block_14:;
            }
        }
        arg0->wait_timer -= 1;
        if (arg0->wait_timer >= 0) {
            return 0;
        }
        goto block_18;
    }
block_18:
    arg0->wait_timer = 0;
    return 1;
}

M2C_UNK catch_char_set(void *, u8);
void catch_hosei0(PLW *wk);
void catch_hosei0(PLW *wk) {
    s16 var_a2;
    void *temp_a3;
    u8 *temp_t1;
    PLW *temp_v1;
    s16 dy;

    temp_v1 = wk->opp;
    temp_t1 = M2C_FIELD(wk->cd, u8 **, 0x18);
    temp_a3 = temp_t1 + *(s32 *)(temp_t1 + M2C_FIELD(temp_t1, s32 *, 0x10) + (temp_v1->char_id * 4)) + (M2C_FIELD(wk->frame, u8 *, 0x10) * 8);
    var_a2 = M2C_FIELD(temp_a3, s16 *, 0);
    dy = M2C_FIELD(temp_a3, s16 *, 2);
    if (wk->catch_state != CATCH_NONE) {
        if (wk->dir != 0) {
            var_a2 = (s16) -var_a2;
        }
        temp_v1->pos_x = (s16) (var_a2 + wk->pos_x);
        temp_v1->pos_y = (s16) (dy + wk->pos_y);
        temp_v1->dir = (s8) (wk->dir ^ M2C_FIELD(temp_a3, s8 *, 4));
        M2C_FIELD(temp_v1, s16 *, 0x380) = (s16) (M2C_FIELD(temp_a3, s8 *, 7) << 8);
        temp_v1->ang_z = (s16) (M2C_FIELD(temp_v1, s16 *, 0x380) & 0x8000);
        if (M2C_FIELD(temp_a3, s8 *, 5) == 0) {
            M2C_FIELD(temp_v1, s8 *, 0x152) = 0;
        } else {
            M2C_FIELD(temp_v1, s8 *, 0x152) = 1;
        }
        catch_char_set(temp_v1, M2C_FIELD(temp_a3, u8 *, 6));
    }
}

void catch_hosei1(PLW *wk);
void catch_hosei1(PLW *wk) {
    u8 *temp_a3;
    s16 var_a2;
    u8 *temp_t1;
    PLW *temp_v1;
    s16 dy;

    temp_v1 = wk->opp;
    temp_t1 = M2C_FIELD(wk->cd, u8 **, 0x18);
    temp_a3 = temp_t1 + *(s32 *)(temp_t1 + M2C_FIELD(temp_t1, s32 *, 0x10) + (temp_v1->char_id * 4));
    temp_a3 += M2C_FIELD(wk->frame, u8 *, 0x10) * 8;
    var_a2 = -M2C_FIELD(temp_a3, s16 *, 0);
    dy = -M2C_FIELD(temp_a3, s16 *, 2);
    if (wk->catch_state != CATCH_NONE) {
        if (wk->dir != 0) {
            var_a2 = (s16) -var_a2;
        }
        wk->pos_x = (s16) (var_a2 + temp_v1->pos_x);
        wk->pos_y = (s16) (dy + temp_v1->pos_y);
        temp_v1->dir = (s8) (wk->dir ^ M2C_FIELD(temp_a3, s8 *, 4));
        M2C_FIELD(temp_v1, s16 *, 0x380) = (s16) (M2C_FIELD(temp_a3, s8 *, 7) << 8);
        temp_v1->ang_z = (s16) (M2C_FIELD(temp_v1, s16 *, 0x380) & 0x8000);
        if (M2C_FIELD(temp_a3, s8 *, 5) == 0) {
            M2C_FIELD(temp_v1, s8 *, 0x152) = 0;
        } else {
            M2C_FIELD(temp_v1, s8 *, 0x152) = 1;
        }
        catch_char_set(temp_v1, M2C_FIELD(temp_a3, u8 *, 6));
    }
}

s32 super3_ck(PLW *arg0);
s32 super3_ck(PLW *arg0) {
    s8 temp_v0;
    temp_v0 = arg0->groove;
    switch (temp_v0) {
    case GROOVE_NONE:
        break;
    case GROOVE_C:
        if (arg0->sp_gauge == GROOVE_C_MAX) {
            return 1;
        }
        break;
    case GROOVE_A:
        return 0;
    case GROOVE_P:
        if (arg0->sp_gauge == GROOVE_P_MAX) {
            return 1;
        }
        break;
    case GROOVE_S:
        if ((arg0->vital <= M2C_FIELD(arg0, s16 *, 0x246)) && (arg0->max_timer != 0)) {
            return 1;
        }
        break;
    case GROOVE_N:
        if ((arg0->sp_gauge >= GROOVE_K_MAX) && (arg0->max_timer != 0)) {
            return 1;
        }
        break;
    case GROOVE_K:
        if (arg0->max_timer != 0) {
            return 1;
        }
        break;
    }
    return 0;
}

s32 em_super3_ck(PLW *wk) {
    return super3_ck(wk);
}

s32 super_ck(PLW *arg0);
s32 super_ck(PLW *arg0) {
    s8 temp_v0;

    temp_v0 = arg0->groove;
    switch (temp_v0) {
    case GROOVE_NONE:
        break;
    case GROOVE_C:
        if (arg0->sp_gauge >= GROOVE_C_LV1) {
            return 1;
        }
        break;
    case GROOVE_A:
        if (arg0->sp_gauge >= GROOVE_K_MAX) {
            return 1;
        }
        if (arg0->oricom_timer > 1) {
            return 1;
        }
        break;
    case GROOVE_P:
        if (arg0->sp_gauge == GROOVE_P_MAX) {
            return 1;
        }
        break;
    case GROOVE_S:
        if (arg0->vital > M2C_FIELD(arg0, s16 *, 0x246)) {
            if (arg0->max_timer != 0) {
                goto block_13;
            }
            break;
        }
block_13:
        return 1;
    case GROOVE_N:
        if (arg0->sp_gauge >= GROOVE_K_MAX) {
            return 1;
        }
        break;
    case GROOVE_K:
        if (arg0->max_timer != 0) {
            return 1;
        }
        break;
    }
    return 0;
}

s32 gc_ck(void *arg0);
s32 gc_ck(void *arg0) {
    s8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, s8 *, 0x1E9);
    switch (temp_v0) {
    case GROOVE_NONE:
        break;
    case GROOVE_C:
        if (M2C_FIELD(arg0, s16 *, 0x1E2) >= GROOVE_C_LV1) {
            return 1;
        }
        break;
    case GROOVE_A:
        if (M2C_FIELD(arg0, s16 *, 0x1E2) >= GROOVE_A_LV1) {
            return 1;
        }
        break;
    case GROOVE_P:
        if (M2C_FIELD(arg0, s16 *, 0x1E2) == GROOVE_P_MAX) {
            return 1;
        }
        break;
    case GROOVE_S:
        if (M2C_FIELD(arg0, s16 *, 0x208) != 0) {
            return 1;
        }
        break;
    case GROOVE_N:
        if (M2C_FIELD(arg0, s16 *, 0x1E2) >= GROOVE_A_LV1) {
            return 1;
        }
        break;
    case GROOVE_K:
        if (M2C_FIELD(arg0, s16 *, 0x208) == 0) {
            if (M2C_FIELD(arg0, s16 *, 0x1E2) >= GROOVE_K_GC_COST) {
                return 1;
            }
            break;
        }
        return 1;
    }
    return 0;
}

void combo_last_ck(void *arg0, u8 arg1);
s32 em_super_ck(void *arg0);
s32 em_super_ck(void *arg0) {
    s8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, s8 *, 0x1E9);
    switch (temp_v0) {
    case GROOVE_NONE:
        break;
    case GROOVE_C:
        if (M2C_FIELD(arg0, s16 *, 0x1E2) >= GROOVE_C_LV1) {
            combo_last_ck((void *)((s32) arg0), (s32) M2C_FIELD(arg0, u8 *, 0x142));
            return 1;
        }
        break;
    case GROOVE_A:
        if (M2C_FIELD(arg0, s16 *, 0x1E2) >= GROOVE_A_LV1) {
            combo_last_ck((void *)((s32) arg0), (s32) M2C_FIELD(arg0, u8 *, 0x142));
            return 1;
        }
        break;
    case GROOVE_P:
        if (M2C_FIELD(arg0, s16 *, 0x1E2) == GROOVE_P_MAX) {
            combo_last_ck((void *)((s32) arg0), (s32) M2C_FIELD(arg0, u8 *, 0x142));
            return 1;
        }
        break;
    case GROOVE_S:
        if ((M2C_FIELD(arg0, s16 *, 0x144) <= M2C_FIELD(arg0, s16 *, 0x246)) || (M2C_FIELD(arg0, s16 *, 0x208) != 0)) {
            combo_last_ck((void *)((s32) arg0), (s32) M2C_FIELD(arg0, u8 *, 0x142));
            return 1;
        }
        break;
    case GROOVE_N:
        if (M2C_FIELD(arg0, s16 *, 0x1E2) >= GROOVE_A_LV1) {
            combo_last_ck((void *)((s32) arg0), (s32) M2C_FIELD(arg0, u8 *, 0x142));
            return 1;
        }
        break;
    case GROOVE_K:
        if (M2C_FIELD(arg0, s16 *, 0x208) != 0) {
            combo_last_ck((void *)((s32) arg0), (s32) M2C_FIELD(arg0, u8 *, 0x142));
            return 1;
        }
        break;
    }
    return 0;
}

s32 pl_sp_ok_ck_1(void *arg0, s32 arg1);
s32 pl_sp_ok_ck_1(void *arg0, s32 arg1);
s32 pl_oricom_ok_ck();
s32 oricom_ok_ck(void *arg0);
s32 oricom_ok_ck(void *arg0)
{
  s32 var_s1;
  if ((*((s16 *) (((s8 *) arg0) + 0x15A))) > (2 - 1))
  {
    return 0;
  }
  if ((*((s8 *) (((s8 *) arg0) + 0x157))) == 0)
  {
    var_s1 = 0;
    if ((*((u8 *) (((s8 *) arg0) + 0x1A6))) == 0)
    {
      var_s1 = 1;
      if (pl_oricom_ok_ck(arg0, 1, 1) == 0)
      {
        return 0;
      }
    }
    return pl_sp_ok_ck_1(arg0, var_s1);
  }
  if (((((*((s8 *) (((s8 *) arg0) + 4))) == 1) && ((*((s8 *) (((s8 *) arg0) + 5))) == 0)) && ((*((s8 *) (((s8 *) arg0) + 6))) == 3)) && ((*((s8 *) (((s8 *) arg0) + 7))) == 2))
  {
    return 0;
  }
  if ((*((s8 *) (((s8 *) arg0) + 0x159))) == (-1))
  {
    return 0;
  }
  if (pl_oricom_ok_ck(arg0, 1, 1) == 0)
  {
    return 0;
  }
  return pl_sp_ok_ck_1(arg0, 1);
}

s32 pl_max_start_ok_ck(PLW *wk, M2C_UNK arg1, M2C_UNK arg2);
s32 max_start_ok_ck(PLW *arg0);
s32 max_start_ok_ck(PLW *arg0) {
    s32 var_s0;

    if (arg0->max_timer != 0) return 0;
    {
        if (arg0->air_flag == AIR_GROUND) {
            var_s0 = 0;
            if ((u8) arg0->reversal_timer == 0) {
                var_s0 = 1;
                if (pl_max_start_ok_ck(arg0, 1, 1) == 0) {
                    return 0;
                }
            }
            return pl_sp_ok_ck_1(arg0, var_s0);
        }
    }
    return 0;
}

s32 super_ok_ck();
s32 super_ok_ck(PLW *wk) {
    s32 var_s0;

    var_s0 = 0;
    if ((u8) wk->reversal_timer == 0) {
        var_s0 = 1;
        if (wk->air_flag != AIR_GROUND) {
            return 0;
        }
        if (pl_sp_ok_ck_2(wk, 1, 1) == 0) {
            return 0;
        }
        goto block_6;
    }
block_6:
    return pl_sp_ok_ck_1(wk, var_s0);
}

s32 pl_sp_ok_ck_2(PLW *wk, M2C_UNK, M2C_UNK); /* D16: a0 accesses fit PLW */
s32 super_ok_ck2();
s32 super_ok_ck2(void *arg0) {
    if ((M2C_FIELD(arg0, s8 *, 4) == 1) && (M2C_FIELD(arg0, s8 *, 5) == 0) && (M2C_FIELD(arg0, s8 *, 6) == 3) && (M2C_FIELD(arg0, s8 *, 7) == 2)) {
        return 0;
    }
    if (M2C_FIELD(arg0, s8 *, 0x157) == 0) {
        return 0;
    }
    if (M2C_FIELD(arg0, s8 *, 0x159) == -1) {
        return 0;
    }
    if (pl_sp_ok_ck_2(arg0, 1, 1) == 0) {
        return 0;
    }
    return pl_sp_ok_ck_1(arg0, 1);
}

s32 pl_sp_ok_ck();
s32 pl_sp_ok_ck(void *arg0) {
    s32 var_s0;

    var_s0 = 0;
    if (M2C_FIELD(arg0, u8 *, 0x1A6) == 0) {
        var_s0 = 1;
        if (M2C_FIELD(arg0, s8 *, 0x157) != 0) {
            return 0;
        }
        if (pl_sp_ok_ck_2(arg0, 1, 0) == 0) {
            return 0;
        }
        goto block_6;
    }
block_6:
    return pl_sp_ok_ck_1(arg0, var_s0);
}

s32 pl_sp_ok_ck_2(PLW *wk, M2C_UNK, M2C_UNK); /* D16: a0 accesses fit PLW */
s32 pl_sp_ok_ck2();
s32 pl_sp_ok_ck2(void *arg0) {
    if ((M2C_FIELD(arg0, s8 *, 4) == 1) && (M2C_FIELD(arg0, s8 *, 5) == 0) && (M2C_FIELD(arg0, s8 *, 6) == 3) && (M2C_FIELD(arg0, s8 *, 7) == 2)) {
        return 0;
    }
    if (M2C_FIELD(arg0, s8 *, 0x157) == 0) {
        return 0;
    }
    if (M2C_FIELD(arg0, s8 *, 0x159) == -1) {
        return 0;
    }
    if (pl_sp_ok_ck_2(arg0, 1, 0) == 0) {
        return 0;
    }
    return pl_sp_ok_ck_1(arg0, 1);
}

void pl_sp_ok();
s32 pl_sp_ok_ck3(s32 arg0);
s32 pl_sp_ok_ck3(s32 arg0) {
    if (gc_ck((void *)arg0) == 0 || (M2C_FIELD(arg0, s8 *, 0x1A2) != 0) || (M2C_FIELD(arg0, u8 *, 0x1A1) != 0) || (M2C_FIELD(arg0, s8 *, 4) != 1) || (M2C_FIELD(arg0, s8 *, 5) != 1) || (M2C_FIELD(arg0, u8 *, 0x186) != 1) || (M2C_FIELD(arg0, s8 *, 0x187) != -1) || (M2C_FIELD(arg0, s8 *, 0x157) != 0) || (Sys->unk_13B != 0) || (Sys->unk_13E != 0) || (Sys->unk_032 != 0) || (M2C_FIELD(arg0, s8 *, 0x180) != 0) || (M2C_FIELD(arg0, s8 *, 0x1B3) >= 6)) return 0;
    pl_sp_ok(arg0,0); return 1;
}

s32 pl_btn_ck(s32 arg0);
s32 pl_btn_ck(s32 arg0) {
    s32 var_a1;
    s8 temp_t0;
    s8 temp_t1;
    s8 temp_v1;
    void *temp_a3;
    void *temp_a2;
    void *temp_v1x;

    temp_v1x = M2C_FIELD(arg0, void **, 0xB8);
    temp_a2 = (void *)(M2C_FIELD(arg0, s32 *, 0x170) + (M2C_FIELD(temp_v1x, u8 *, 9) << 5));
    temp_a3 = M2C_FIELD(arg0, void **, 0x3B0);
    var_a1 = 0;
    if (M2C_FIELD(arg0, u8 *, 0x1A6) == 0) {
        var_a1 = 1;
        if (M2C_FIELD(arg0, s8 *, 0x157) != 0) {
            return 0;
        }
        temp_t0 = M2C_FIELD(arg0, s8 *, 4);
        if (temp_t0 == 1) {
            temp_t1 = M2C_FIELD(arg0, s8 *, 5);
            if (temp_t1 == 0) {
                goto body;
            }
        }
        return 0;
body:
        if ((M2C_FIELD(arg0, s8 *, 0x1F0) == 1) && ((M2C_FIELD(arg0, s8 *, 0x153) != 0) || (M2C_FIELD(arg0, s8 *, 0x194) != 0)) && (M2C_FIELD(arg0, s8 *, 0x15E) == 0) && (M2C_FIELD(temp_a3, s8 *, 0x15E) == 0) && (M2C_FIELD(arg0, s8 *, 6) == 7)) {
            return 1;
        }
        if ((M2C_FIELD(arg0, s8 *, 0x1E9) == GROOVE_C) && (M2C_FIELD(arg0, s8 *, 6) == 8) && (M2C_FIELD(arg0, u8 *, 0x142) == 1) && ((M2C_FIELD(arg0, s8 *, 0x153) == 1) || (M2C_FIELD(arg0, s8 *, 0x194) == 2)) && (M2C_FIELD(arg0, s8 *, 0x15E) == 0) && (M2C_FIELD(temp_a3, s8 *, 0x15E) == 0)) {
            M2C_FIELD(arg0, s8 *, 0x1F4) = 1;
            return 1;
        }
        if (M2C_FIELD(temp_a2, s8 *, 0x1E) == 1) {
            return 1;
        }
        if (temp_t0 == 1) {
            if ((temp_t1 != 0) || (temp_v1 = M2C_FIELD(arg0, s8 *, 6), (temp_v1 == 7)) || ((u32) (temp_v1 - 8) <= 2U) || ((u32) (temp_v1 - 0xC) <= 3U) || ((u32) (temp_v1 - 0x11) <= 2U) || (M2C_FIELD(arg0, u8 *, 0x19A) != 0)) {
                goto ret0;
            }
        } else {
ret0:
            return 0;
        }
    }
    return pl_sp_ok_ck_1((void *) arg0, var_a1);
}

s32 pl_btn_ck2(PLW *wk);
s32 pl_btn_ck2(PLW *wk) {
    s32 arg0 = (s32)wk;
    s32 var_a1;
    s8 temp_t0;
    s8 temp_t1;
    s8 temp_s2;
    s8 temp_v1;
    void *temp_a3;
    void *temp_a2;
    void *temp_v1x;

    temp_v1x = M2C_FIELD(arg0, void **, 0xB8);
    temp_a2 = (void *)(M2C_FIELD(arg0, s32 *, 0x170) + (M2C_FIELD(temp_v1x, u8 *, 9) << 5));
    temp_a3 = M2C_FIELD(arg0, void **, 0x3B0);
    var_a1 = 0;
    if (M2C_FIELD(arg0, u8 *, 0x1A6) == 0) {
        var_a1 = 1;
        temp_t0 = M2C_FIELD(arg0, s8 *, 4);
        if (temp_t0 == 1) {
            temp_t1 = M2C_FIELD(arg0, s8 *, 5);
            if (temp_t1 == 0) {
                goto body;
            }
        }
        return 0;
body:
        temp_s2 = M2C_FIELD(arg0, s8 *, 0x157);
        if (temp_s2 == 0) {
            return 0;
        }
        if (M2C_FIELD(arg0, s8 *, 0x159) == -1) {
            return 0;
        }
        if ((M2C_FIELD(arg0, s8 *, 0x1F0) == 1) && ((M2C_FIELD(arg0, s8 *, 0x153) != 0) || (M2C_FIELD(arg0, s8 *, 0x194) != 0)) && (M2C_FIELD(arg0, s8 *, 0x15E) == 0) && (M2C_FIELD(temp_a3, s8 *, 0x15E) == 0) && (M2C_FIELD(arg0, s8 *, 6) == 7)) {
            return 1;
        }
        if ((M2C_FIELD(arg0, s8 *, 0x1E9) == GROOVE_C) && (M2C_FIELD(arg0, s8 *, 6) == 8) && (M2C_FIELD(arg0, u8 *, 0x142) == 1) && ((M2C_FIELD(arg0, s8 *, 0x153) == 1) || (M2C_FIELD(arg0, s8 *, 0x194) == 2)) && (M2C_FIELD(arg0, s8 *, 0x15E) == 0) && (M2C_FIELD(temp_a3, s8 *, 0x15E) == 0)) {
            M2C_FIELD(arg0, s8 *, 0x1F4) = 1;
            return 1;
        }
        if (M2C_FIELD(temp_a2, s8 *, 0x1E) == 1) {
            return 1;
        }
        if (temp_s2 != 0) {
            if ((temp_t0 != 1) || (temp_t1 != 0) || (temp_v1 = M2C_FIELD(arg0, s8 *, 6), (temp_v1 == 7)) || ((u32) (temp_v1 - 8) <= 2U) || ((u32) (temp_v1 - 0xC) <= 3U) || ((u32) (temp_v1 - 0x11) <= 2U) || (M2C_FIELD(arg0, u8 *, 0x19A) != 0)) {
                goto ret0;
            }
        } else {
ret0:
            return 0;
        }
    }
    return pl_sp_ok_ck_1((void *) arg0, var_a1);
}

void pl_sp_ok(void *arg0, s32 arg1) {
    if (arg1 == 0) {
        M2C_FIELD(arg0, s8 *, 0x1A5) = 1;
        M2C_FIELD(arg0, s8 *, 0x1A6) = 0;
    }
    M2C_FIELD(arg0, s8 *, 0x1B7) = 0;
    M2C_FIELD(arg0, s8 *, 0x140) = 0;
    M2C_FIELD(arg0, s8 *, 0x198) = 0;
}

s32 pl_sp_ok_ck_1(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s8 *, 0x183) = 0;
    M2C_FIELD(arg0, s8 *, 0x184) = 0;
    if (M2C_FIELD(arg0, s8 *, 0x159) == -1) {
        return 0;
    }
    if (Sys->unk_13B != 0 || Sys->unk_13E != 0 || Sys->unk_032 != 0 || M2C_FIELD(arg0,s8 *,0x180) != 0) return 0;
    pl_sp_ok(arg0,arg1); return 1;
}

s32 pl_sp_ok_ck_2(PLW *wk, M2C_UNK arg1, M2C_UNK arg2) {
    PLW *em = wk->opp;
    ATKBOX *atk = &wk->atk_tbl[wk->frame->atk_idx];
    s8 act;

    if (wk->routine_0 != 1 || wk->routine_1 != PL_R1_FREE) {
        return 0;
    }
    if (wk->jump_type == JUMP_SMALL) {
        return 0;
    }
    if (wk->oricom_timer > 1 && wk->unk_240[5] == 0 && special_req_ck() == 0 && wk->alpha == 1.0f) {
        act = wk->routine_2;
        if (act != 9 && wk->catch_state == CATCH_NONE && em->catch_state == CATCH_NONE && act != 15) {
            if (wk->hit_flag != HIT_NONE || wk->shl_hit != 0) {
                return 1;
            }
            if (act == 5) {
                return 1;
            }
        }
    }
    if (arg2 != 0 && wk->unk_1EE[2] == 1 && (wk->hit_flag != HIT_NONE || wk->shl_hit != 0) && wk->catch_state == CATCH_NONE &&
        em->catch_state == CATCH_NONE) {
        act = wk->routine_2;
        if (act != 15 && act != 8 && act == 7) {
            wk->unk_1F2[2] = 2;
            return 1;
        }
    }
    if (wk->groove == GROOVE_C && wk->routine_2 == PL_R2_SUPER && wk->strength == STR_MEDIUM && (wk->hit_flag == HIT_LANDED || wk->shl_hit == 2) &&
        wk->catch_state == CATCH_NONE && em->catch_state == CATCH_NONE) {
        wk->unk_1F2[2] = 1;
        return 1;
    }
    if (wk->unk_1EE[1] == 1 && wk->hit_flag != HIT_NONE && wk->catch_state == CATCH_NONE && em->catch_state == CATCH_NONE) {
        act = wk->routine_2;
        if (act == 5 || (act == 3 && wk->step == 3)) {
            return 1;
        }
        if (act == 14 && wk->step == 4) {
            return 1;
        }
    }
    if (*(s8 *)&atk->unk_1D[1] == 1) {
        return 1;
    }
    act = wk->routine_2;
    if (act == 7 || (u32)(act - 8) <= 1 || (u32)(act - 11) <= 4 || (u32)(act - 17) <= 2) {
        return 0;
    }
    if (act == 5 || act == 10 || (act == 3 && wk->step == 3)) {
        if (wk->jump_type == JUMP_SMALL) {
            return 0;
        }
        if (arg2 != 0) {
            if (wk->unk_1DA[0] == 0) {
                return 0;
            }
        } else if (wk->unk_1AA[1] == 0) {
            return 0;
        }
    }
    return !wk->dizzy_flag;
}

s32 pl_oricom_ok_ck(void *arg0) {
    s8 temp_a1;

    if ((M2C_FIELD(arg0, s8 *, 4) != 1) || (M2C_FIELD(arg0, s8 *, 5) != 0)) {
        return 0;
    }
    if (M2C_FIELD(arg0, u8 *, 0x19A) != 0) {
        return 0;
    }
    temp_a1 = M2C_FIELD(arg0, s8 *, 6);
    if ((temp_a1 == 5) && (M2C_FIELD(arg0, u8 *, 0x1CD) != 0)) {
        return 1;
    }
    if (((u32) (temp_a1 - 5) <= 10U) || ((u32) (temp_a1 - 0x11) <= 2U) || ((temp_a1 == 3) && (M2C_FIELD(arg0, s8 *, 7) == 3))) {
        return 0;
    }
    return 1;
}

s32 pl_max_start_ok_ck(PLW *wk, M2C_UNK arg1, M2C_UNK arg2) {
    s8 act;

    if (wk->routine_0 != 1 || wk->routine_1 != PL_R1_FREE) {
        return 0;
    }
    if (wk->dizzy_flag != 0) {
        return 0;
    }
    act = wk->routine_2;
    if (act == 5 && ((u8 *)wk)[0x1CD] != 0) {
        return 1;
    }
    if (act == 3 || (u32)(act - 5) <= 10U || (u32)(act - 17) <= 2U || (act == 3 && wk->step == 3)) {
        return 0;
    }
    return 1;
}

M2C_UNK pl_com_all_clr();
void pl_sp_punch();
void pl_sp_punch(void *arg0, void *arg1) {
    u16 temp_v1;

    temp_v1 = M2C_FIELD(arg1, u16 *, 6);
    if (temp_v1 & 0x400) {
        M2C_FIELD(arg0, s8 *, 0x142) = 2;
    } else if (temp_v1 & 0x200) {
        M2C_FIELD(arg0, s8 *, 0x142) = 1;
    } else {
        M2C_FIELD(arg0, s8 *, 0x142) = 0;
    }
    pl_com_all_clr();
}

M2C_UNK pl_com_all_clr();
void pl_sp_kick();
void pl_sp_kick(void *arg0, void *arg1) {
    u16 temp_v1;

    temp_v1 = M2C_FIELD(arg1, u16 *, 6);
    if (temp_v1 & 0x40) {
        M2C_FIELD(arg0, s8 *, 0x142) = 2;
    } else if (temp_v1 & 0x20) {
        M2C_FIELD(arg0, s8 *, 0x142) = 1;
    } else {
        M2C_FIELD(arg0, s8 *, 0x142) = 0;
    }
    pl_com_all_clr();
}

void combo_punch(PLW *wk, s8 *cmd);
void combo_punch(PLW *wk, s8 *cmd) {
    u16 temp_v1;
    u8 v;

    temp_v1 = M2C_FIELD(cmd, s16 *, 6) & 0x700;
    if (temp_v1 & 0x400) {
        v = 2;
    } else if (temp_v1 & 0x200) {
        v = 1;
    } else {
        v = 0;
    }
    combo_last_ck(wk, v);
    pl_com_all_clr(wk);
}

void combo_kick(PLW *wk, s8 *cmd);
void combo_kick(PLW *wk, s8 *cmd) {
    u16 temp_v1;
    u8 v;

    temp_v1 = M2C_FIELD(cmd, s16 *, 6) & 0x70;
    if (temp_v1 & 0x40) {
        v = 2;
    } else if (temp_v1 & 0x20) {
        v = 1;
    } else {
        v = 0;
    }
    combo_last_ck(wk, v);
    pl_com_all_clr(wk);
}

void combo_last_ck(void *arg0, u8 arg1) {

    switch (M2C_FIELD(arg0, s8 *, 0x1E9)) {
    case GROOVE_NONE:
        break;
    case GROOVE_C:
        if ((arg1 & 0xFF) == 2) {
            if (M2C_FIELD(arg0, s16 *, 0x1E2) < GROOVE_C_MAX) {
                arg1 = 1;
            }
        }
        if (((arg1 & 0xFF) == 1) && (M2C_FIELD(arg0, s16 *, 0x1E2) < GROOVE_C_LV2)) {
            arg1 = 0;
        }
        break;
    case GROOVE_A:
        arg1 = 0;
        break;
    case GROOVE_P:
        arg1 = 2;
        break;
    case GROOVE_S:
        arg1 = 0;
        if ((M2C_FIELD(arg0, s16 *, 0x144) <= M2C_FIELD(arg0, s16 *, 0x246)) && (M2C_FIELD(arg0, s16 *, 0x208) != 0)) {
            arg1 = 2;
        }
        break;
    case GROOVE_N:
        arg1 = 0;
        if (M2C_FIELD(arg0, s16 *, 0x208) != 0) {
            arg1 = 2;
        }
        break;
    case GROOVE_K:
        arg1 = 2;
        break;
    }
    M2C_FIELD(arg0, s8 *, 0x142) = arg1;
}

void combo_calc(PLW *arg0);
void combo_calc(PLW *arg0) {
    s8 temp_v1;

    arg0->invuln_timer = 2;
    if (Sys->unk_130[arg0->slot] != 3) {
        temp_v1 = arg0->groove;
        switch (temp_v1) {
        case GROOVE_NONE:
            break;
        case GROOVE_C:
            super_calc(arg0, (s16) -((arg0->strength + 1) * GROOVE_C_LV1));
            return;
        case GROOVE_A:
            if (arg0->oricom_timer != 0) {
                arg0->oricom_timer = 1;
                arg0->sp_gauge = 0;
                return;
            }
            super_calc(arg0, -GROOVE_A_LV1);
            return;
        case GROOVE_P:
            super_calc(arg0, -GROOVE_P_MAX);
            return;
        case GROOVE_S:
            if (arg0->max_timer != 0) {
                arg0->max_timer = 0;
                arg0->sp_gauge = 0;
            }
            break;
        case GROOVE_N:
            if (arg0->max_timer != 0) {
                arg0->max_timer = 0;
            }
            super_calc(arg0, -GROOVE_A_LV1);
            return;
        case GROOVE_K:
            if (arg0->max_timer != 0) {
                arg0->max_timer = 0;
                arg0->sp_gauge = 0;
            }
            break;
        }
    }
}

void gc_calc(PLW *wk);
void gc_calc(PLW *wk) {
    s8 temp_v1;

    temp_v1 = wk->groove;
    switch (temp_v1) {
    case GROOVE_NONE:
        break;
    case GROOVE_C:
        super_calc(wk, -GROOVE_C_LV1);
        return;
    case GROOVE_A:
        super_calc(wk, -GROOVE_A_LV1);
        return;
    case GROOVE_P:
        super_calc(wk, -GROOVE_P_MAX);
        return;
    case GROOVE_S:
        wk->max_timer = 0;
        wk->sp_gauge = 0;
        break;
    case GROOVE_N:
        super_calc(wk, -GROOVE_A_LV1);
        return;
    case GROOVE_K:
        if (wk->max_timer == 0) {
            super_calc(wk, -GROOVE_K_GC_COST);
            return;
        }
        wk->max_timer = 0;
        wk->sp_gauge = 0;
        break;
    }
    return;
}

void super_time_set(PLW *wk);
void super_time_set(PLW *wk) {
    u8 type = wk->strength;
    PLW *opp = wk->opp;
    switch (type) {
    case 0: opp->hitstop = 2; wk->invuln_timer = 4; break;
    case 1: opp->hitstop = 4; wk->invuln_timer = 10; break;
    case 2: opp->hitstop = 6; wk->invuln_timer = 18; break;
    }
}

void shl_super_time_set(PLW *wk);
void shl_super_time_set(PLW *wk) {
    u8 type = wk->strength;
    PLW *opp = wk->opp;
    switch (type) {
    case 0: opp->hitstop = 2; wk->invuln_timer = 3; break;
    case 1: opp->hitstop = 4; wk->invuln_timer = 8; break;
    case 2: opp->hitstop = 6; wk->invuln_timer = 15; break;
    }
}

extern u8 cancel_cnt_tbl[];
void pl_atck_nml(PLW *arg0, s32 arg1);
void pl_atck_nml(PLW *arg0, s32 arg1) {
    PLW *temp_s0;

    temp_s0 = arg0->opp;
    pl_char_set(arg0, ANIM_KIND_NML, arg1);
    arg0->atck_btn = 0;
    if (arg0->char_id == CHAR_BLA) {
        pl_sd_stop(arg0);
    }
    arg0->hit_flag = HIT_NONE;
    arg0->shl_hit = 0;
    arg0->atck_flag = 1;
    arg0->unk_1DE[0] = 0;
    arg0->unk_196[2] = 0;
    arg0->no_atemi = 0;
    arg0->unk_190[0] = 0;
    arg0->disp_flags = 0;
    arg0->alpha = 1.0f;
    if ((arg0->chain_flag == 0) || (arg0->unk_17C[1] != 0)) {
        arg0->unk_1AA[1] = *((s8 *)cancel_cnt_tbl + (((s8)arg0->frm_flags & 0xF) * 2));
        arg0->unk_1DA[0] = *((s8 *)(cancel_cnt_tbl + 1) + (((s8)arg0->frm_flags & 0xF) * 2));
    }
    if (arg0->char_id == CHAR_KSK) {
        if (arg0->unk_17C[1] == 0) {
            temp_s0->juggle_timer = 0;
        }
    }
    pl_at_mv_x(arg0);
}

s32 pl_atck_move(PLW *arg0);
s32 pl_atck_move(PLW *arg0) {
    if ((s8)arg0->frm_flags < 0) {
        if ((u8)arg0->unk_1F8[0] == 0) {
            pl_to_normal();
        } else {
            pl_to_sit();
        }
    } else if ((arg0->frm_03 < 0) && (pl_rensya() == 1)) {
        arg0->step = 0;
    }
    pl_char_move(arg0);
    return pl_at_mv_x(arg0);
}

s32 pl_at_mv_x(PLW *arg0) {
    s32 t = arg0->frm_02;
    if (t != 0) {
        if (arg0->dir == 0) {
            arg0->pos_x -= (s8)t;
        } else {
            arg0->pos_x += (s8)t;
        }
        arg0->frm_02 = 0;
    }
}

s32 pl_touroku(PLW *wk);
s32 pl_touroku(PLW *wk) {
    u16 btn;
    s16 b;
    s32 m;
    u32 sel;

    if (wk->air_flag == AIR_GROUND) {
        if (wk->unk_1EA[0] == 0) {
            return 0;
        }
    } else if (wk->unk_1F2[1] == 0 && wk->unk_17C[1] == 0) {
        return 0;
    }
    btn = wk->atck_btn;
    if (btn != 0) {
        wk->atck_btn = btn | wk->lever_trg;
        b = wk->atck_btn;
    } else {
        return 0;
    }
    if (wk->is_cpu != 0) {
        return 0;
    }
    if (wk->hit_flag != HIT_NONE) {
        sel = (u8)wk->is_kick + wk->strength * 2;
        switch (sel) {
        case 0:
            m = (s16)b & BTN_ALL;
            if (m == 0x10 || m == 0x200 || m == 0x20 || m == 0x400 || m == 0x40) {
                return 1;
            }
            break;
        case 1:
            m = (s16)b & BTN_ALL;
            if (m == 0x200 || m == 0x20 || m == 0x400 || m == 0x40) {
                return 1;
            }
            break;
        case 2:
            m = (s16)b & BTN_ALL;
            if (m == 0x20 || m == 0x400 || m == 0x40) {
                return 1;
            }
            break;
        case 3:
            m = (s16)b & BTN_ALL;
            if (m == 0x400 || m == 0x40) {
                return 1;
            }
            break;
        case 4:
            m = (s16)b & BTN_ALL;
            if (m == 0x40) {
                return 1;
            }
            break;
        case 5:
            return 0;
        }
    }
    return 0;
}

void cancel_time_set(PLW *wk) {
    if (wk->chain_flag == 0) {
        wk->unk_1B9[0x14] = 2;
    }
}

s32 pl_rensya(arg0)
void *arg0;
{
    void *wk = M2C_FIELD(arg0, void **, 0x3B0);
    if ((Sys->unk_13B == 0) && (Sys->unk_032 == 0) && (M2C_FIELD(wk, u8 *, 0x1F7) == 0) && (((PLW *)arg0)->lever_trg & BTN_LL)) {
        M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
        if (M2C_FIELD(arg0, u16 *, 0x4F8) & 0x100) {
            M2C_FIELD(arg0, s8 *, 0x1F9) = 0;
        } else {
            M2C_FIELD(arg0, s8 *, 0x1F9) = 1;
        }
        if (!(M2C_FIELD(arg0, u16 *, 0x4F4) & LEVER_DOWN)) {
            M2C_FIELD(arg0, s8 *, 0x1F8) = 0;
        } else {
            M2C_FIELD(arg0, s8 *, 0x1F8) = 1;
        }
        M2C_FIELD(arg0, s8 *, 0x1B5) = 1;
        return 1;
    }
    M2C_FIELD(arg0, s8 *, 0x1B5) = 0;
    return 0;
}

void pshl_tbl_set(s32 arg0, s32 arg1);
void pshl_tbl_set(s32 arg0, s32 arg1) {
    s32 temp_a3;
    s32 temp_t0;
    s32 o;

    temp_t0 = *(s32 *)(*(s32 *)(arg0 + 0xA0) + 0x18);
    temp_a3 = temp_t0 + ((s32 *)(temp_t0 + *(s32 *)(temp_t0 + 0x1C)))[(u8)arg1];
    *(s32 *)(arg0 + 0x174) = temp_t0 + *(s32 *)(temp_a3 + *(s16 *)(arg0 + 0x144) * 0xC);
    o = *(s16 *)(arg0 + 0x144) * 0xC;
    *(s32 *)(arg0 + 0x160) = *(s32 *)(*(s32 *)(arg0 + 0xA0) + 0x18) + *(s32 *)(o + temp_a3 + 4);
    o = *(s16 *)(arg0 + 0x144) * 0xC;
    *(s32 *)(arg0 + 0x170) = *(s32 *)(*(s32 *)(arg0 + 0xA0) + 0x18) + *(s32 *)(o + temp_a3 + 8);
}

void pshl_tbl_set2(s32 arg0, s32 arg1);
void pshl_tbl_set2(s32 arg0, s32 arg1) {
    s32 temp_a2;
    s32 temp_a3;

    temp_a3 = *(s32 *)(*(s32 *)(arg0 + 0xA0) + 0x18);
    temp_a2 = temp_a3 + ((s32 *)(temp_a3 + *(s32 *)(temp_a3 + 0x1C)))[(u8)arg1];
    *(s32 *)(arg0 + 0x174) = temp_a3 + *(s32 *)temp_a2;
    *(s32 *)(arg0 + 0x160) = *(s32 *)(*(s32 *)(arg0 + 0xA0) + 0x18) + *(s32 *)(temp_a2 + 4);
    *(s32 *)(arg0 + 0x170) = *(s32 *)(*(s32 *)(arg0 + 0xA0) + 0x18) + *(s32 *)(temp_a2 + 8);
}

s32 pshl_hit_stop_ck();
s32 pshl_hit_stop_ck(void *arg0) {
    struct { s8 p[0x14e]; s8 v; } *fa_arg0_14E;
    s8 temp_v0;

    fa_arg0_14E = (void *)arg0;
    temp_v0 = fa_arg0_14E->v;
    if (temp_v0 != 0) {
        fa_arg0_14E->v = (s8) (temp_v0 - 1);
        return 1;
    }
    return 0;
}

void rate_dash(PLW *wk);
void rate_dash(PLW *wk) {
    rate_dash_tbl__1263[wk->step](wk);
}

void rate_dash0();
void rate_dash0(PLW *wk) {
    s16 var_v1;

    wk->step += 1;
    wk->crouch = 0;
    wk->air_flag = AIR_GROUND;
    if (wk->unk_022 == 1) {
        var_v1 = 2;
        wk->timer = var_v1;
    } else {
        var_v1 = 3;
        wk->timer = var_v1;
    }
}

void rate_x_dir();
void rate_dash1(PLW *wk) {
    s16 temp_v0;

    temp_v0 = wk->timer - 1;
    wk->timer = temp_v0;
    if ((s16) temp_v0 <= 0) {
        wk->step += 1;
        wk->air_flag = AIR_AIRBORNE;
        if (wk->unk_022 == 1) {
            wk->vel_x = M2C_FIELD(wk->dash_rate, s32 *, 0);
            wk->vel_y = M2C_FIELD(wk->dash_rate, s32 *, 4);
            wk->acc_x = M2C_FIELD(wk->dash_rate, s32 *, 8);
            wk->acc_y = M2C_FIELD(wk->dash_rate, s32 *, 0xC);
            pl_fstep_sd();
        } else {
            wk->vel_x = M2C_FIELD(wk->dash_rate, s32 *, 0x10);
            wk->vel_y = M2C_FIELD(wk->dash_rate, s32 *, 0x14);
            wk->acc_x = M2C_FIELD(wk->dash_rate, s32 *, 0x18);
            wk->acc_y = M2C_FIELD(wk->dash_rate, s32 *, 0x1C);
            pl_bstep_sd();
        }
        rate_x_dir(wk);
    }
    pl_char_move(wk);
}

void land_pos_set();
void pl_rate_add();
void rate_dash2(PLW *wk);
void rate_dash2(PLW *wk) {
    s16 temp_a0;
    s8 temp_v1;

    pl_char_move(wk);
    temp_v1 = wk->frm_02;
    if (temp_v1 != 0) {
        if (wk->dir == 0) {
            wk->pos_x -= temp_v1;
        } else {
            wk->pos_x += (s16)temp_v1;
        }
        wk->frm_02 = 0;
    }
    pl_rate_add(wk);
    temp_a0 = wk->ground_y;
    if (temp_a0 >= wk->pos_y) {
        if ((s8) wk->frm_flags < 0) {
            land_pos_set(wk);
            ef_gr_set(wk, 0, 0);
            wk->air_flag = AIR_GROUND;
            wk->invuln_flag = 0;
            if (wk->unk_022 == 1) {
                pl_to_normal(wk);
                wk->step += 1;
                pl_fstepe_sd(wk);
                pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_FDASH_END);
                return;
            }
            wk->step += 1;
            wk->timer = 3;
            pl_bstepe_sd(wk);
            pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_BDASH_END);
            return;
        }
        wk->pos_y = temp_a0;
        wk->pos_y_frac = 0;
    }
}

void rate_dash3();
void rate_dash3(PLW *wk) {
    s16 temp_v1;

    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 <= 0) {
        wk->routine_0 = 1;
        wk->routine_1 = PL_R1_FREE;
        wk->routine_2 = PL_R2_STAND;
        wk->step = 0;
        pl_to_clr(wk);
        wk->crouch = 0;
        wk->step += 1;
    }
}

void rate_run(PLW *wk) {
    rate_run_tbl__1309[wk->step]();
}

void rate_x_dir();
void rate_run0();
void rate_run0(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->crouch = 0;
        wk->step += 1;
        wk->vel_x = *wk->run_rate;
        wk->acc_x = 0;
        wk->vel_y = 0;
        wk->acc_y = 0;
        wk->timer = 0;
        rate_x_dir(wk);
        pl_fstep_sd(wk);
        pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_RUN);
    }
}

M2C_UNK pl_atck_set(PLW *);
s32 pl_escape_ck(PLW *);
s32 pl_jump_ck(PLW *);
s32 sp_gauge_up_ck(PLW *);
M2C_UNK sp_gauge_up_set(PLW *);
void rate_run1(PLW *wk);
void rate_run1(PLW *wk) {
    s16 temp_v0;
    s16 temp_v0_2;

    pl_rate_add_x();
    if (wk->is_cpu != 0) {
        temp_v0 = wk->timer;
        if (temp_v0 == 0) {
            wk->step += 1;
            wk->acc_x = -(wk->vel_x / 12);
            pl_rune_sd(wk);
            pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_RUN_END);
            return;
        }
        wk->timer = temp_v0 - 1;
        pl_char_move(wk);
        return;
    }
    temp_v0_2 = wk->timer;
    if (temp_v0_2 == 0) {
        if ((wk->lever2 & LEVER_FWD) != 4) {
            wk->step += 1;
            wk->acc_x = -(wk->vel_x / 12);
            pl_rune_sd(wk);
            pl_char_set(wk, ANIM_KIND_SYS, SYS_ANIM_RUN_END);
        }
    } else {
        wk->timer = temp_v0_2 - 1;
    }
    if (pl_escape_ck(wk) == 1) {
        pl_escape_set(wk);
        return;
    }
    if (sp_gauge_up_ck(wk) == 1) {
        sp_gauge_up_set(wk);
        return;
    }
    if (pl_atck_ck(wk) == 1) {
        pl_atck_set(wk);
        return;
    }
    if (pl_jump_ck(wk) == 1) {
        wk->jump_type = JUMP_SUPER;
        pl_jump_set(wk);
        return;
    }
    pl_char_move(wk);
}

void rate_run2();
void rate_run2(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add_x(wk);
    if (wk->is_cpu != 0) {
        if (wk->vel_x <= 0) {
            if (wk->acc_x <= 0) {
                pl_to_normal(wk);
            }
        } else if (wk->acc_x >= 0) {
            pl_to_normal(wk);
        }
    } else {
        if (pl_escape_ck(wk) == 1) {
            pl_escape_set(wk);
            return;
        }
        if (sp_gauge_up_ck(wk) == 1) {
            sp_gauge_up_set(wk);
            return;
        }
        if (pl_atck_ck(wk) == 1) {
            pl_atck_set(wk);
            return;
        }
        if (pl_jump_ck(wk) == 1) {
            pl_jump_set(wk);
            return;
        }
        if (wk->vel_x <= 0) {
            if (wk->acc_x <= 0) {
                pl_to_normal(wk);
            }
        } else if (wk->acc_x >= 0) {
            pl_to_normal(wk);
        }
    }
}

void rate_escape();
void rate_escape(PLW *wk) {
    rate_escape_tbl__1380[wk->step]();
}

void rate_escape0();
void rate_escape0(PLW *arg0) {

    arg0->crouch = 0;
    arg0->step += 1;
    if (arg0->unk_022 == 1) {
        arg0->vel_x = M2C_FIELD(arg0->escape_rate, s32 *, 0);
    } else {
        arg0->vel_x = M2C_FIELD(arg0->escape_rate, s32 *, 4);
    }
    if (arg0->dir != 0) {
        arg0->vel_x = -arg0->vel_x;
    }
    pl_char_move(arg0);
    rate_escape1(arg0);
}

void rate_escape1(PLW *wk) {
    s16 var_a1;
    s8 temp_v1;

    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    temp_v1 = wk->frm_02;
    if (temp_v1 != 0) {
        wk->frm_02 = 0;
        var_a1 = temp_v1;
        if (wk->dir != 0) {
            var_a1 = -var_a1;
        }
        if (wk->unk_022 == 1) {
            wk->pos_x = wk->pos_x - var_a1;
        } else {
            wk->pos_x = wk->pos_x + var_a1;
        }
    }
    if (wk->frm_03 == 0) {
        wk->pos_fx_x += wk->vel_x;
    }
}

s32 special_req_ck(void) {
    return !(((u8) player_work->super_freeze | (u8) player_work[1].super_freeze) == 0);
}

extern u8 auto_atck_tbl__1418[];
s32 pl0f_auto_atck(PLW *wk) {
    s32 var_v0;
    s32 temp_v1;
    s32 temp_a1;
    s8 temp_v0;
    void *temp_a1_2;

    var_v0 = wk->pos_y - wk->opp->pos_y;
    temp_a1 = wk->target_dist;
    if (var_v0 < 0) {
        var_v0 = -var_v0;
    }
    temp_a1 += 0x10;
    temp_v1 = (s16) var_v0;
    if ((s16) temp_a1 > 0x100) {
        return 0;
    }
    if ((s16) temp_v1 >= 0x80) {
        return 0;
    }
    temp_v0 = *((u8 *)pl0f_reach_tbl__1419 + (s16) (((temp_v1 >> 4) << 2) + (temp_a1 >> 5)));
    if (temp_v0 < 0) {
        return 0;
    }
    temp_a1_2 = (u8 *)auto_atck_tbl__1418 + (s16) (temp_v0 * 4);
    wk->unk_1F8[0] = (u8) M2C_FIELD(temp_a1_2, u8 *, 0);
    wk->is_kick = (u8) M2C_FIELD(temp_a1_2, u8 *, 1);
    wk->strength = (u8) M2C_FIELD(temp_a1_2, u8 *, 2);
    wk->lever_act = (s16) (M2C_FIELD(temp_a1_2, u8 *, 3) << 8);
    return 1;
}

static void auto_atck_ck();
s32 auto_atck_set(void *arg0);
s32 auto_atck_set(void *arg0)
{
  void *temp_a1;
  u8 *var_v1;
  u8 *base;
  temp_a1 = *((void **) (((s8 *) arg0) + 0x3B0));
  if ((*((s8 *) (((s8 *) arg0) + 4))) != 1 || (*((s8 *) (((s8 *) arg0) + 5))) != 0 || (*((s8 *) (((s8 *) arg0) + 6))) != 5)
  {
    return 0;
  }
  {
    base = *((u8 **) (((s8 *) temp_a1) + 0xB8));
    var_v1 = base;
    while (1)
    {
      if ((*((u8 *) (((s8 *) var_v1) + 9))) != 0)
      {
        auto_atck_ck(arg0, temp_a1, (*((u8 **) (((s8 *) temp_a1) + 0x170))) + ((*((u8 *) (((s8 *) base) + 9))) << 5));
        return 1;
      }
      if ((*((s8 *) (((s8 *) var_v1) + 1))) & 0xC0)
      {
        return 0;
      }
      var_v1 += 0x14;
    }

  }
  return 0;
}

static void auto_atck_ck(void *arg0, void *arg1) {
    M2C_FIELD(arg0, u8 *, 0x1F8) = (u8) M2C_FIELD(arg1, u8 *, 0x1F8);
    M2C_FIELD(arg0, u8 *, 0x1F9) = (u8) M2C_FIELD(arg1, u8 *, 0x1F9);
    M2C_FIELD(arg0, u8 *, 0x142) = (u8) M2C_FIELD(arg1, u8 *, 0x142);
    M2C_FIELD(arg0, u16 *, 0x206) = (u16) M2C_FIELD(arg1, u16 *, 0x206);
}

s32 land_pos_ck(PLW *arg0);
s32 land_pos_ck(PLW *arg0) {
    s16 off;

    if ((arg0->routine_0 == 1) && (arg0->routine_1 == PL_R1_FREE) && (arg0->routine_2 == PL_R2_ATCK)) {
        off = 0;
    } else {
        off = (s8) arg0->frame->unk_0B[0];
    }
    return (arg0->ground_y > (arg0->pos_y + (s16) off)) ? 1 : 0;
}

s32 land_pos_ck2(PLW *arg0, s32 arg1);
s32 land_pos_ck2(PLW *arg0, s32 arg1) {
    s16 off;

    if ((arg0->routine_0 == 1) && (arg0->routine_1 == PL_R1_FREE) && (arg0->routine_2 == PL_R2_ATCK)) {
        off = arg1;
    } else {
        off = (s8) arg0->frame->unk_0B[0] + arg1;
    }
    return (arg0->ground_y > (arg0->pos_y + (s16) off)) ? 1 : 0;
}

typedef long long s64;
typedef unsigned long long u64;
#define M2C_MACROS_H
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_LWL(expr) (expr)
#define M2C_FIRST3BYTES(expr) (expr)
#define M2C_UNALIGNED32(expr) (expr)
#define M2C_ERROR(desc) (0)
#define M2C_TRAP_IF(cond) (0)
#define M2C_BREAK() (0)
#define M2C_SYNC() (0)
#define M2C_DCACHE_CLEAN(addr) (0)
#define M2C_DCACHE_INVALIDATE(addr) (0)
#define M2C_DCACHE_CLEAN_INVALIDATE(addr) (0)
#define M2C_DCACHE_BLOCK_SETZERO(addr) (0)
#define M2C_DCACHE_BLOCK_SETZERO_LOCKED(addr) (0)
#define M2C_ICACHE_INVALIDATE(addr) (0)
#define M2C_PREFETCH(addr) (0)
#define M2C_PREFETCH_STORE(addr) (0)
#define GLUE_F64(a, b) (0.0)
#define MULT_HI(a, b) (0)
#define MULTU_HI(a, b) (0)
#define DMULT_HI(a, b) (0)
#define DMULTU_HI(a, b) (0)
#define CLZ(x) (0)
#define REVERSE_BITS(x) (0)
#define ROTATE_RIGHT(x, shift) (0)
#define ARM_RRX(x, carry) (0)
#define BSWAP32(x) (0)
#define BSWAP16(x) (0)
#define BSWAP16X2(x) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#define M2C_MEMCPY_ALIGNED memcpy
#define M2C_MEMCPY_UNALIGNED memcpy
#define M2C_STRUCT_COPY memcpy
#define M2C_LOAD_SR() (0)
#define M2C_LOAD_GBR() (0)
#define M2C_LOAD_VBR() (0)
#define M2C_STORE_SR(a)
#define M2C_STORE_GBR(a)
#define M2C_STORE_VBR(a)
#define M2C_CMP_STR(a, b) (0)
#define M2C_TAS_B(a) (0)
void land_pos_set(PLW *arg0) {
    arg0->pos_y = (s16) arg0->ground_y;
    arg0->pos_y_frac = 0;
}

void pl_rate_clr();
void pl_rate_clr(PLW *wk) {
    pl_rate_clr_x();
    pl_rate_clr_y(wk);
}

void pl_rate_clr_x(PLW *wk) {
    wk->vel_x = 0;
    wk->acc_x = 0;
}

void pl_rate_clr_y(PLW *wk) {
    wk->vel_y = 0;
    wk->acc_y = 0;
}

void rate_x_dir();
void rate_x_dir(PLW *wk) {
    if (wk->dir == 0) {
        wk->vel_x = -wk->vel_x;
        wk->acc_x = -wk->acc_x;
    }
}

void pl_rate_add(PLW *wk) {
    pl_rate_add_x();
    pl_rate_add_y(wk);
}

void pl_rate_add_x(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x3C) = (s32) (M2C_FIELD(arg0, s32 *, 0x3C) + M2C_FIELD(arg0, s32 *, 0x90));
    M2C_FIELD(arg0, s32 *, 0x90) = (s32) (M2C_FIELD(arg0, s32 *, 0x90) + M2C_FIELD(arg0, s32 *, 0x98));
}

void pl_rate_add_y(PLW *wk) {
    wk->pos_fx_y = (s32) (wk->pos_fx_y + wk->vel_y);
    wk->vel_y += wk->acc_y;
}

void pl_rate_dir();
void pl_rate_dir(PLW *wk) {
    pl_rate_dir_x(wk);
    pl_rate_add_y(wk);
}

void pl_rate_dir_x(PLW *arg0) {
    if (arg0->dir != 0) {
        arg0->pos_fx_x = arg0->pos_fx_x + arg0->vel_x;
    } else {
        arg0->pos_fx_x -= arg0->vel_x;
    }
    arg0->vel_x += arg0->acc_x;
}

void pl_suki_move(PLW *arg0);
void pl_suki_move(PLW *arg0) {
    if ((s8)arg0->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(arg0);
}
