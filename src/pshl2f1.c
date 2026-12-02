#include "common.h"
#include "plw.h"
#include "m2c.h"
void pshl2f2_mov(PLW *wk);
typedef struct { f32 x, y, z; } V3f;
extern void (*pshl2f0_jmp_tbl__52[])();
void pshl2f0_move();

static void pshl2f_move();
void *pshl2f_set();
void *pshl2f_set(PLW *arg0, s32 arg1, s32 arg2) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        temp_v0->work_status = WORK_STATUS_ACTIVE;
        temp_v0->move = (void (*)(PLW *))pshl2f_move;
        temp_v0->owner = arg0;
        temp_v0->char_id = (s8) arg0->char_id;
        temp_v0->pl_slot = (s8) arg0->slot;
        temp_v0->is_square = 1;
        temp_v0->unk_020 = (s8) arg1;
        temp_v0->unk_021 = (s8) arg2;
        temp_v0->strength = (u8) arg0->strength;
        temp_v0->ratio = (u8) arg0->ratio;
        temp_v0->side = (s8) arg0->side;
        temp_v0->oricom_timer = (s16) arg0->oricom_timer;
        arg0->shell_cnt += 1;
        temp_v0->obj_prio = 2;
    }
    arg0->shell = temp_v0;
    return temp_v0;
}

extern void (*pshl2f_move_jmp_tbl__44[])();
static void pshl2f_move();
static void pshl2f_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl2f_move_jmp_tbl__44[wk->unk_020]();
}

void pshl2f0_move(PLW *wk) {
    pshl2f0_jmp_tbl__52[wk->routine_0]();
}

void pshl2f0_mov(PLW *wk);
static void pshl2f_char_set();
static void pshl2f_char_set();
static void pshl2f_init_comn();
extern s8 pshl2f0_chr_tbl__58[];
extern s16 pshl2f0_pos_tbl__57[];
extern s32 pshl2f0_rate_tbl__59[];
void pshl2f0_int(PLW *wk);
void pshl2f0_int(PLW *wk) {
    PLW *ow;
    s8 i;

    ow = wk->owner;
    pshl2f_init_comn(wk, ow, 0);
    wk->timer = wk->vel_x >> 16;
    wk->timer2 = wk->vel_y >> 16;
    wk->unk_146 = 0;
    wk->vital = 0;
    pshl_tbl_set((s32) wk, 0);
    i = wk->unk_021 * 4;
    pshl2f_char_set(wk, pshl2f0_chr_tbl__58[i + 1]);
    wk->vel_x = pshl2f0_rate_tbl__59[i];
    wk->vel_y = pshl2f0_rate_tbl__59[(s8)(i + 1)];
    wk->acc_x = pshl2f0_rate_tbl__59[(s8)(i + 2)];
    wk->acc_y = pshl2f0_rate_tbl__59[(s8)(i + 3)];
    if (wk->dir == 0) {
        wk->vel_x = -wk->vel_x;
        wk->acc_x = -wk->acc_x;
    }
    *(V3f *)&wk->pos_fx_x = *(V3f *)&ow->pos_fx_x;
    i = wk->unk_021 * 2;
    if (wk->dir == 0) {
        wk->pos_x -= pshl2f0_pos_tbl__57[i];
        i++;
    } else {
        wk->pos_x += pshl2f0_pos_tbl__57[i];
        i++;
    }
    wk->pos_y += pshl2f0_pos_tbl__57[i];
    pshl2f0_mov(wk);
}

static void pshl2f_routine(void *arg0, s8 arg1, s8 arg2, s8 arg3, s32 arg4);
void pshl2f0_ers();
static s32 pshl2f_pl_atck_ck(PLW *arg0);
void CpSnd_wk_vo_Req(PLW *wk, s32 id);
void pshl2f0_mov(PLW *wk) {
    PLW *o;
    PLW *opp;

    o = wk->owner;
    opp = o->opp;
    if (pshl_hit_stop_ck() == 0) {
        if (special_req_ck() == 0) {
            if (Sys->unk_03B[0xE9] == 0) {
                if (pshl2f_pl_atck_ck(wk) != 0) {
                    pshl2f_routine(wk, 2, 0, 0, 0);
                    if (M2C_FIELD(wk, u8 *, 0x21) == 6 && opp->char_id == CHAR_HIB) {
                        CpSnd_wk_vo_Req(wk, 0x24);
                    }
                }
                if (M2C_FIELD(wk, u8 *, 0x21) >= 3 && wk->frm_03 != 0) {
                    wk->frm_03 = 0;
                    if (wk->dir == 0) {
                        wk->pos_x = opp->pos_x + wk->timer;
                    } else {
                        wk->pos_x = opp->pos_x - wk->timer;
                    }
                    wk->pos_y = wk->pos_y + wk->timer2;
                }
                wk->pos_fx_x += wk->vel_x;
                wk->pos_fx_y += wk->vel_y;
                wk->vel_y += wk->acc_y;
                if (wk->pos_y < o->ground_y) {
                    wk->pos_y = o->ground_y;
                    wk->pos_y_frac = 0;
                    pshl2f_routine(wk, 2, 0, 0, 0);
                    CpSnd_wk_vo_Req(wk, 0x2D);
                }
                shell_char_move(wk);
            }
        }
        if (screen_lr_ck(wk) == 0) {
            wk->routine_0 += 1;
            wk->work_status = WORK_STATUS_HIT;
            pshl2f0_ers(wk);
        }
    }
}

extern void (*pshl2f0_die_tbl__97[])();
void pshl2f0_die();
void pshl2f0_die(PLW *wk) {
    pshl2f0_die_tbl__97[wk->routine_1](wk);
    wk->disp_on ^= 1;
}

void pshl2f0_die0(s32 a0);
void pshl2f0_die0(s32 a0) {
    s8 temp_v1;
    void *temp_v0 = M2C_FIELD(a0, void **, 0x18);

    M2C_FIELD(a0, s8 *, 5) = (s8)(M2C_FIELD(a0, s8 *, 5) + 1);
    M2C_FIELD(temp_v0, s32 *, 0x3AC) = 0;
    temp_v1 = M2C_FIELD(a0, s8 *, 0x153);
    if (temp_v1 != 0) {
        if (temp_v1 != -2) {
            pshl2f_routine((void *) a0, 3, 0, 0, 0);
            return;
        }
        goto block_4;
    }
block_4:
    M2C_FIELD(a0, s32 *, 0x94) = 0xA0000;
    M2C_FIELD(a0, s32 *, 0x9C) = 0xFFFF0000;
    pshl2f_char_set(a0, 3);
}

void pshl2f0_die1();
void pshl2f0_die1(PLW *wk) {
    PLW *temp_a2;

    temp_a2 = wk->owner;
    wk->pos_fx_y += wk->vel_y;
    wk->vel_y += wk->acc_y;
    if (wk->pos_y < temp_a2->ground_y) {
        wk->routine_1 += 1;
        wk->pos_y = temp_a2->ground_y;
        wk->pos_y_frac = 0;
        wk->vel_y = 0x20000;
        wk->acc_y = -0x4000;
    }
    shell_char_move();
}

void pshl2f0_die2(PLW *wk);
void pshl2f0_die2(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    wk->pos_fx_y += wk->vel_y;
    wk->vel_y += wk->acc_y;
    if (wk->pos_y < temp_s0->ground_y) {
        pshl2f_routine(wk, 3, 0, 0, 0);
        wk->pos_y = temp_s0->ground_y;
        wk->pos_y_frac = 0;
    }
    shell_char_move(wk);
}

void pshl2f0_ers(PLW *wk) {
    PLW *temp_v1;

    temp_v1 = wk->owner;
    if (--*(u8 *)&temp_v1->shell_cnt == 0) {
        temp_v1->shell = 0;
    }
    Push_hitck();
}

extern void (*pshl2f1_jmp_tbl__129[])();
void pshl2f1_move(PLW *wk);
void pshl2f1_move(PLW *wk) {
    PLW *temp_a1;

    temp_a1 = wk->owner;
    if (M2C_FIELD(Sys, s16 *, 0x11C) == -1) {
        temp_a1->shell = 0;
        temp_a1->shell_cnt -= 1;
        Push_hitck(wk);
        return;
    }
    pshl2f1_jmp_tbl__129[wk->routine_0](wk);
}

void pshl2f1_mov();
void pshl2f1_int(PLW *wk);
void pshl2f1_int(PLW *wk) {
    PLW *temp_s1;
    s8 temp_a2;

    temp_s1 = wk->owner;
    pshl2f_init_comn(wk, temp_s1, 0);
    wk->unk_146 = 0;
    wk->vital = 0;
    pshl_tbl_set((s32) wk, 1);
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s1->pos_fx_x;
    wk->air_flag = AIR_GROUND;
    wk->vel_y = 0x100000;
    wk->acc_y = -0x18000;
    wk->acc_x = 0;
    temp_a2 = wk->dir;
    wk->vel_x = (temp_a2 == 0) ? -0x12000 : 0x12000;
    wk->pos_y += 1;
    pshl2f_char_set(wk, 4);
    pshl2f1_mov(wk);
}

extern void (*pshl2f1_mov_jmp__143[])();
void pshl2f1_mov(PLW *wk) {
    if (pshl_hit_stop_ck() == 0) {
        if (special_req_ck() == 0) {
            if (Sys->unk_03B[0xE9] == 0) {
                pshl2f1_mov_jmp__143[wk->routine_2](wk);
            }
        }
        if (screen_lr_ck(wk) == 0) {
            wk->routine_0 += 1;
            wk->work_status = WORK_STATUS_HIT;
        }
    }
}

static void pshl2f_rate_sub();
void pshl2f1_free00();
void pshl2f1_free00(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    pshl2f_rate_sub();
    if (wk->pos_y < temp_s0->ground_y) {
        wk->routine_2 += 1;
        wk->pos_y = temp_s0->ground_y;
        wk->pos_y_frac = 0;
        wk->vel_y = 0;
        wk->acc_y = 0;
        pshl2f_char_set(wk, 5);
        return;
    }
    shell_char_move(wk);
}

void pshl2f1_exp0_pull(PLW *arg0);
s32 pshl2f1_exp1_pull(PLW *arg0);
void pshl2f1_free01();
void pshl2f1_free01(void *arg0) {
    pshl2f_rate_sub();
    if (M2C_FIELD(arg0, s8 *, 0xB3) < 0) {
        M2C_FIELD(arg0, s8 *, 6) = (s8) (M2C_FIELD(arg0, s8 *, 6) + 1);
        pshl2f1_exp0_pull(arg0);
        pshl2f1_exp1_pull(arg0);
        pshl2f1_exp1_pull(arg0);
        pshl2f_char_set(arg0, M2C_FIELD(arg0, u8 *, 0x142) + 0xC);
        return;
    }
    shell_char_move(arg0);
}

void pshl2f1_free02(s32 a0, s32 a1);
void pshl2f1_free02(s32 a0, s32 a1) {
    s32 uninit_a2;
    s32 uninit_a3;

    if (M2C_FIELD(a0, s8 *, 0xB3) < 0) {
        M2C_FIELD(a0, s8 *, 0) = 2;
        pshl2f_routine((void *) a0, 2, 0, 0, 0);
        return;
    }
    shell_char_move(a0, a1, uninit_a2, uninit_a3);
}

void pshl2f1_die(s32 a0);
void pshl2f1_die(s32 a0) {
    void *temp_s0;

    temp_s0 = M2C_FIELD(a0, void **, 0x18);
    pshl2f_routine((void *) a0, 3, 0, 0, 0);
    M2C_FIELD(a0, s8 *, 0) = 2;
    M2C_FIELD(temp_s0, s32 *, 0x3AC) = 0;
    M2C_FIELD(temp_s0, u8 *, 0x1D6) -= 1;
}

void pshl2f1_ers();
void pshl2f1_ers(PLW *wk) {
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_v1_3AC;
    PLW *temp_v1;

    temp_v1 = wk->owner;

    fa_temp_v1_3AC = (void *)temp_v1;
    if (temp_v1->shell == wk) {
        fa_temp_v1_3AC->v = 0;
    }
    Push_hitck();
}

void pshl2f1_exp0_pull(PLW *arg0) {
    PLW *temp_s0;

    temp_s0 = arg0->owner->opp;
    ef_bomb_set(arg0, 0, 0x10);
    CpSnd_cw_vo_Req(arg0, 0x51);
    Vib_req((s32) temp_s0->pl_slot, 4);
}

extern s16 exp_rnd_tbl__190[];
s32 pshl2f1_exp1_pull(PLW *arg0) {
    u8 idx = (s8)(Rnd() & 0xF) * 2;

    ef_bomb_set(arg0, exp_rnd_tbl__190[idx], exp_rnd_tbl__190[idx + 1]);
    return CpSnd_cw_vo_Req(arg0, 0x51);
}

extern void (*pshl2f2_jmp_tbl__196[])();
void pshl2f2_move(PLW *wk);
void pshl2f2_move(PLW *wk) {
    PLW *temp_a1;

    temp_a1 = wk->owner;
    if (M2C_FIELD(Sys, s16 *, 0x11C) == -1) {
        temp_a1->shell = 0;
        temp_a1->shell_cnt -= 1;
        Push_hitck(wk);
        return;
    }
    pshl2f2_jmp_tbl__196[wk->routine_0](wk);
}

void pshl2f2_int(PLW *wk);
void pshl2f2_int(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    pshl2f_init_comn(wk, temp_s0, 0);
    wk->unk_146 = 0;
    wk->vital = 0;
    pshl_tbl_set((s32) wk, 2);
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->air_flag = AIR_GROUND;
    pshl2f_char_set(wk, 0x10);
    pshl2f2_mov(wk);
}

void pshl2f2_mov(PLW *wk) {
    PLW *temp_s1;

    temp_s1 = wk->link;
    if (pshl_hit_stop_ck() == 0) {
        if (temp_s1->routine_1 == 3) {
            *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s1->pos_fx_x;
            if (special_req_ck() == 0) {
                if (Sys->unk_03B[0xE9] == 0) {
                    shell_char_move(wk);
                    if ((s8) wk->frm_flags < 0) {
                        wk->work_status = WORK_STATUS_HIT;
                        wk->routine_0 += 1;
                    }
                    return;
                }
            }
        }
    }
}

void pshl2f2_die();
void pshl2f2_die(PLW *wk) {
    PLW *hp_owner = wk->owner;
    wk->routine_0 += 1;
    wk->work_status = WORK_STATUS_HIT;
    hp_owner->shell = 0;
}

void pshl2f2_ers();
void pshl2f2_ers(PLW *wk) {
    PLW *temp_v1;

    temp_v1 = wk->owner;
    if (--*(u8 *)&temp_v1->shell_cnt == 0) {
        temp_v1->shell = 0;
    }
    Push_hitck();
}

static void pshl2f_init_comn(void *arg0, void *arg1, s32 arg2) {
    s32 temp_t0;

    temp_t0 = arg2 & 0xFF;
    M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
    M2C_FIELD(arg0, s8 *, 5) = 0;
    M2C_FIELD(arg0, s8 *, 2) = 1;
    M2C_FIELD(arg0, s32 *, 0xA0) = (s32) M2C_FIELD(arg1, s32 *, 0xA0);
    M2C_FIELD(arg0, s8 *, 0x154) = (s8) (temp_t0 & 1);
    M2C_FIELD(arg0, s8 *, 0x155) = (s8) ((s32) (temp_t0 & 2) >> 1);
    M2C_FIELD(arg0, s8 *, 0x156) = (s8) ((s32) (temp_t0 & 4) >> 2);
    M2C_FIELD(arg0, s8 *, 0xA5) = 1;
    M2C_FIELD(arg0, s16 *, 0xA6) = (s16) M2C_FIELD(arg1, s16 *, 0xA6);
    M2C_FIELD(arg0, s8 *, 0xA4) = (s8) M2C_FIELD(arg1, s8 *, 0xA4);
    M2C_FIELD(arg0, s32 *, 0x28) = 0;
    M2C_FIELD(arg0, s32 *, 0x6C) = 0x3F800000;
    M2C_FIELD(arg0, s32 *, 0x68) = 0x3F800000;
    M2C_FIELD(arg0, s32 *, 0x64) = 0x3F800000;
    M2C_FIELD(arg0, s32 *, 0x60) = 0x3F800000;
    M2C_FIELD(arg0, s32 *, 0x50) = 0x3F800000;
    M2C_FIELD(arg0, s32 *, 0x4C) = 0x3F800000;
    M2C_FIELD(arg0, s32 *, 0x48) = 0x3F800000;
    M2C_FIELD(arg0, s8 *, 0xA9) = 0x10;
    M2C_FIELD(arg0, s8 *, 0xA8) = 0x10;
    M2C_FIELD(arg0, s8 *, 0xAB) = 0x20;
    M2C_FIELD(arg0, s8 *, 0xAA) = 0x20;
    M2C_FIELD(arg0, s8 *, 0x26) = 4;
    M2C_FIELD(arg0, s8 *, 0x27) = 5;
}

static void pshl2f_char_set(PLW *arg0, s32 arg1) {
    u8 *temp_v1;

    temp_v1 = arg0->owner->cd->anim;
    shell_char_set(arg0, temp_v1 + M2C_FIELD(temp_v1, s32 *, 8), arg1);
}

static void pshl2f_rate_sub();
static void pshl2f_rate_sub(PLW *wk) {
    wk->pos_fx_x = (s32) (wk->pos_fx_x + wk->vel_x);
    wk->vel_x += wk->acc_x;
    wk->pos_fx_y = (s32) (wk->pos_fx_y + wk->vel_y);
    wk->vel_y += wk->acc_y;
}

static s32 pshl2f_pl_atck_ck(PLW *arg0) {
    PLW *var_a1;
    u8 temp_v0;

    if (arg0->side == 0) {
        var_a1 = &player_work[1];
    } else {
        var_a1 = player_work;
    }
    temp_v0 = var_a1->frame->atk_idx;
    if ((temp_v0 != 0) && (hit_range_ck(arg0, var_a1, (void *)((u8 *)arg0->hurt_tbl[0] + (*arg0->hurt_idx * 8)), &var_a1->atk_tbl[temp_v0 & 0xFF].box) == 1)) {
        return 1;
    }
    return 0;
}

static void pshl2f_routine(void *arg0, s8 arg1, s8 arg2, s8 arg3, s32 arg4) {
    M2C_FIELD(arg0, s8 *, 4) = arg1;
    M2C_FIELD(arg0, s8 *, 5) = arg2;
    M2C_FIELD(arg0, s8 *, 6) = arg3;
    M2C_FIELD(arg0, s8 *, 7) = (s8) arg4;
}
