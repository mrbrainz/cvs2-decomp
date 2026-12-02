#include "common.h"
#include "plw.h"
#include "m2c.h"
static void pshl21_rate_move();
extern void (*pshl21_00_die_tbl__90[])();
void pshl21_00_die();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK Push_hitck();
void pshl21_00_ers();

static void pshl21_00_move();
s32 pshl21_set();
s32 pshl21_set(PLW *arg0, s32 arg1) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))pshl21_00_move;
        temp_v0->owner = arg0;
        temp_v0->char_id = (s8) arg0->char_id;
        temp_v0->pl_slot = (s8) arg0->slot;
        temp_v0->is_square = 0;
        temp_v0->unk_020 = (s8) arg1;
        temp_v0->strength = (u8) arg0->strength;
        temp_v0->side = (s8) arg0->side;
        temp_v0->oricom_timer = (s16) arg0->oricom_timer;
        temp_v0->ratio = (u8) arg0->ratio;
        temp_v0->work_status = WORK_STATUS_ACTIVE;
        temp_v0->obj_prio = 2;
    }
    arg0->shell = temp_v0;
    return (s32) temp_v0;
}

extern void (*pshl21_00_jmp_tbl__44[])();
static void pshl21_00_move();
static void pshl21_00_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl21_00_jmp_tbl__44[wk->routine_0]();
}

typedef struct { f32 x, y, z; } V3f;
s32 fptosi(f32);
extern u8 pshl21_00_spd_tbl[];
extern u8 pshl21_01_spd_tbl[];
void pshl21_00_int(PLW *wk);
void pshl21_00_int(PLW *wk) {
    PLW *temp_s0;
    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    u8 *temp_a0;
    u8 *temp_a1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    if (wk->unk_020 <= 0) {
        wk->vital = 0;
        wk->unk_146 = 0;
        wk->unk_154[0] = 1;
        wk->shl_kaesi_ok = 1;
        wk->shl_golf_ok = 1;
    } else {
        wk->vital = wk->strength + 2;
        wk->unk_146 = wk->vital;
        wk->unk_154[0] = 1;
        wk->shl_kaesi_ok = 1;
        wk->shl_golf_ok = 1;
    }
    pshl_tbl_set((s32) wk, (s32) (u8) wk->unk_020);
    temp_a0 = temp_s0->cd->anim;
    temp_a1 = &temp_a0[M2C_FIELD(temp_a0, s32 *, 8)];
    if (wk->unk_020 <= 0) {
        shell_char_set(wk, (s32 *) temp_a1, (s32) wk->strength);
    } else {
        shell_char_set(wk, (s32 *) temp_a1, wk->strength + 3);
    }
    if (wk->unk_020 <= 0) {
        wk->vel_x = *(s32 *)(pshl21_00_spd_tbl + (wk->strength * 4));
    } else {
        wk->vel_x = *(s32 *)(pshl21_01_spd_tbl + (wk->strength * 4));
    }
    wk->acc_x = 0;
    wk->vel_y = 0;
    wk->acc_y = 0;
    if (temp_s0->dir == 0) {
        wk->vel_x = -wk->vel_x;
        temp_s2 = temp_s0->pos_x;
        wk->pos_x = temp_s2 - fptosi(90.0f * temp_s0->scale_x);
    } else {
        temp_s2_2 = temp_s0->pos_x;
        wk->pos_x = temp_s2_2 + fptosi(90.0f * temp_s0->scale_x);
    }
    temp_s2_3 = temp_s0->pos_y;
    wk->pos_y = temp_s2_3 + fptosi(68.0f * temp_s0->scale_y);
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)&wk->scale_x = *(V3f *)&temp_s0->scale_x;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    if (wk->unk_020 <= 0) {
        wk->timer = (wk->strength * 3) + 6;
    } else {
        wk->timer = (wk->strength * 2) + 0xE;
    }
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
    wk->timer2 = 0;
}

M2C_UNK shell_char_move();
M2C_UNK shell_char_move();
M2C_UNK shell_char_move();
void pshl21_00_mov(PLW *wk);
void pshl21_00_mov(PLW *wk) {
    s16 temp_v1_3;
    s8 temp_v1;
    s32 temp_v1_2;

    if (pshl_hit_stop_ck() == 0) {
        if (wk->routine_1 != 0) {
            temp_v1 = wk->routine_2;
            if (temp_v1 == 0) {
                wk->routine_2 = temp_v1 + 1;
                *(u8 *)&wk->unk_08F = 2;
                shell_char_move(wk);
            } else {
                temp_v1_2 = *(volatile u8 *)&wk->unk_08F - 1;
                *(u8 *)&wk->unk_08F = temp_v1_2;
                if ((u8)temp_v1_2 == 0) {
                    wk->work_status = WORK_STATUS_ACTIVE;
                    wk->routine_0 = ROUTINE_0_MOVE;
                    wk->routine_1 = 0;
                    wk->routine_2 = 0;
                    wk->step = 0;
                    pshl_tbl_set((s32) wk, (s32) (u8) wk->unk_020);
                }
            }
            return;
        }
        {
            if (screen_lr_ck(wk) == 0) {
                wk->disp_on = 0;
                wk->timer2 = 1;
                wk->routine_0 += 1;
                wk->routine_1 = 0;
                wk->routine_2 = 0;
                wk->step = 0;
                goto block_11;
            }
            temp_v1_3 = wk->timer;
            wk->timer = temp_v1_3 - 1;
            if (temp_v1_3 <= 0) {
                wk->work_status = WORK_STATUS_HIT;
                wk->timer2 = 1;
                wk->routine_0 += 1;
                wk->routine_1 = 0;
                wk->routine_2 = 0;
                wk->step = 0;
block_11:;
            }
            shell_char_move(wk);
            pshl21_rate_move(wk);
        }
    }
}

void pshl21_00_die(PLW *wk) {
    pshl21_00_die_tbl__90[wk->routine_1]();
}

void pshl21_00_die1();
void pshl21_00_die0(PLW *wk);
void pshl21_00_die0(PLW *wk) {
    PLW *owner;
    PLW *opp;

    owner = wk->owner;
    opp = owner->opp;
    wk->routine_1 += 1;
    if (wk->unk_14F[2] != 0) {
        opp->shell_cnt -= 1;
        if (opp->shell == wk) {
            opp->shell = 0;
        }
    } else {
        owner->shell_cnt -= 1;
        owner->shell = 0;
    }
    wk->acc_x = -wk->vel_x / 24;
    pshl21_00_die1(wk);
}

void pshl21_00_die1(PLW *wk) {
    u8 *temp_a1;
    u8 *temp_a1_2;
    PLW *hp_owner = wk->owner;

    wk->routine_1 += 1;
    temp_a1 = hp_owner->cd->anim;
    temp_a1_2 = &temp_a1[M2C_FIELD(temp_a1, s32 *, 8)];
    if (wk->timer2 == 0) {
        wk->routine_1 += 1;
        wk->vel_x = 0;
        wk->acc_x = 0;
        if (wk->unk_020 <= 0) {
            shell_char_set(wk, temp_a1_2, 8);
        } else {
            shell_char_set(wk, temp_a1_2, 9);
        }
    } else {
        if (wk->unk_020 <= 0) {
            shell_char_set(wk, temp_a1_2, 6);
        } else {
            shell_char_set(wk, temp_a1_2, 7);
        }
        wk->vel_x = wk->vel_x / 2;
    }
    shell_char_move(wk);
    pshl21_rate_move(wk);
}

void pshl21_00_die2();
void pshl21_00_die2(PLW *wk) {
    shell_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->routine_1 = 0;
        return;
    }
    pshl21_rate_move(wk);
}

void pshl21_00_die3();
void pshl21_00_die3(PLW *wk) {
    shell_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->routine_1 = 0;
    }
}

void pshl21_00_ers(PLW *wk) {
    Push_hitck();
}

static void pshl21_rate_move(PLW *wk) {
    s32 temp_a1;

    temp_a1 = wk->vel_x;
    if (temp_a1 != 0) {
        wk->pos_fx_x = (s32) (wk->pos_fx_x + temp_a1);
        wk->vel_x += wk->acc_x;
        if ((wk->vel_x * wk->acc_x) > 0) {
            wk->vel_x = 0;
            wk->acc_x = 0;
        }
    }
}
