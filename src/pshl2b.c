#include "common.h"
#include "plw.h"
#include "m2c.h"
extern void (*pshl2b_00_jmp_tbl__52[])();
void pshl2b_00_move();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK Push_hitck();
void pshl2b_ers();

static void pshl2b_move();
void pshl2b_set(void *arg0, s8 arg1);
void pshl2b_set(void *arg0, s8 arg1) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = pshl2b_move;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg1;
        M2C_FIELD(temp_v0, u8 *, 0x142) = (u8) M2C_FIELD(arg0, u8 *, 0x142);
        M2C_FIELD(temp_v0, u8 *, 0x15C) = (u8) M2C_FIELD(arg0, u8 *, 0x15C);
        M2C_FIELD(temp_v0, s8 *, 0xAF) = (s8) M2C_FIELD(arg0, s8 *, 0xAF);
        M2C_FIELD(temp_v0, s16 *, 0x15A) = (s16) M2C_FIELD(arg0, s16 *, 0x15A);
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x24) = (s8) M2C_FIELD(arg0, s8 *, 0x24);
    }
    M2C_FIELD(arg0, void **, 0x3AC) = temp_v0;
}

extern void (*pshl2b_jmp_tbl__44[2])();
static void pshl2b_move();
static void pshl2b_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl2b_jmp_tbl__44[wk->unk_020]();
}

void pshl2b_00_move(PLW *wk) {
    pshl2b_00_jmp_tbl__52[wk->routine_0]();
}

extern u8 pshl2b_00_spd_tbl[];
void pshl2b_00_int(PLW *wk);
void pshl2b_00_int(PLW *wk) {
    PLW *temp_s0;
    s32 temp_s2;
    s32 temp_s2_2;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = 1;
    wk->shl_kaesi_ok = 1;
    wk->shl_golf_ok = 1;
    wk->vital = 0;
    wk->unk_146 = (s16) wk->vital;
    pshl_tbl_set((s32) wk, 0);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], (s32) wk->strength);
    wk->dir = temp_s0->dir;
    wk->vel_x = ((s32 *) pshl2b_00_spd_tbl)[wk->strength];
    if (temp_s0->dir == 0) {
        wk->vel_x = -wk->vel_x;
        temp_s2 = temp_s0->pos_x;
        wk->pos_x = temp_s2 - (s32) (72.0f * temp_s0->scale_x);
    } else {
        temp_s2_2 = temp_s0->pos_x;
        wk->pos_x = temp_s2_2 + (s32) (72.0f * temp_s0->scale_x);
    }
    wk->pos_y = temp_s0->pos_y;
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    wk->scale_z_bits = 0x3F800000;
    wk->scale_y = 1.0f;
    wk->scale_x = 1.0f;
    wk->obj_prio = 2;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->timer = 0xB4;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    (*(&wk->pal_id + (1))) = 4;
    (*(&wk->pal_id + (2))) = 1;
    wk->unk_022 = 0;
}

M2C_UNK shell_char_move();
void pshl2b_00_mov(PLW *wk);
void pshl2b_00_mov(PLW *wk) {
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
                wk->routine_0 += 1;
                wk->routine_1 = 0;
                wk->routine_2 = 0;
                wk->step = 0;
                wk->unk_022 = 1;
            } else {
                temp_v1_3 = wk->timer;
                wk->timer = temp_v1_3 - 1;
                if (temp_v1_3 < 0) {
                    wk->routine_0 += 1;
                    wk->routine_1 = 0;
                    wk->routine_2 = 0;
                    wk->step = 0;
                }
            }
            shell_char_move(wk);
            wk->pos_fx_x += wk->vel_x;
        }
    }
}

extern void (*pshl2b_00_die_tbl__85[2])();
void pshl2b_00_die();
void pshl2b_00_die(PLW *wk) {
    pshl2b_00_die_tbl__85[wk->routine_1]();
}

void pshl2b_00_die0(PLW *wk);
void pshl2b_00_die0(PLW *wk) {
    PLW *temp_a3;
    PLW *temp_t0;
    u8 *temp_a0;
    u8 *temp_a1;

    temp_a3 = wk->owner;
    temp_t0 = temp_a3->opp;
    wk->routine_1 += 1;
    if (wk->unk_14F[2] != 0) {
        temp_t0->shell_cnt -= 1;
        if (temp_t0->shell == wk) {
            temp_t0->shell = 0;
        }
    } else {
        temp_a3->shell_cnt -= 1;
        temp_a3->shell = 0;
    }
    temp_a0 = temp_a3->cd->anim;
    temp_a1 = &temp_a0[M2C_FIELD(temp_a0, s32 *, 8)];
    (*(&wk->pal_id + (1))) = 4;
    (*(&wk->pal_id + (2))) = 1;
    if (wk->hit_flag == HIT_LANDED) {
        wk->scale_y = 1.2f;
        if (wk->unk_14F[2] != 0) {
            wk->pos_x = temp_a3->pos_x;
        } else {
            wk->pos_x = temp_t0->pos_x;
        }
        shell_char_set(wk, temp_a1, 3);
        if (wk->unk_022 == 0) {
            CpSnd_wk_vo_Req(wk, 0x2A);
        }
    } else {
        shell_char_set(wk, temp_a1, 4);
    }
}

void pshl2b_00_die1();
void pshl2b_00_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->routine_1 = 0;
    }
    shell_char_move();
}

void pshl2b_ers(PLW *wk) {
    Push_hitck();
}
