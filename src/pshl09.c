#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 Push_hitck();
void pshl09_00_ers();

static void pshl09_00_move();
s32 pshl09_set();
s32 pshl09_set(PLW *arg0, s32 arg1) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))pshl09_00_move;
        temp_v0->unk_020 = (s8) arg1;
        temp_v0->strength = (u8) arg0->strength;
        temp_v0->owner = arg0;
        temp_v0->side = (s8) arg0->side;
        temp_v0->oricom_timer = (s16) arg0->oricom_timer;
        temp_v0->ratio = (u8) arg0->ratio;
        temp_v0->pl_slot = (s8) arg0->slot;
        temp_v0->is_square = 0;
        temp_v0->char_id = (s8) arg0->char_id;
        temp_v0->work_status = WORK_STATUS_ACTIVE;
        temp_v0->obj_prio = 2;
    }
    arg0->shell = temp_v0;
    return (s32) temp_v0;
}

extern void (*pshl09_00_jmp_tbl__44[])();
static void pshl09_00_move();
static void pshl09_00_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl09_00_jmp_tbl__44[wk->routine_0]();
}

typedef struct { f32 x, y, z; } V3f;
s16 fptosi(f32);
extern s32 pshl09_00_spd_tbl[];
extern s32 pshl09_01_spd_tbl[];
extern s32 pshl09_02_spd_tbl[];
void pshl09_00_int(PLW *wk);
void pshl09_00_int(PLW *wk) {
    PLW *temp_s0;
    s16 temp_s2;
    s16 temp_s2_2;
    s16 temp_s2_3;
    s16 temp_s2_4;
    s16 temp_s2_5;
    s16 temp_s2_6;
    s8 temp_v0;
    s8 temp_v1;
    s8 temp_v1_2;
    u8 *temp_a0;
    u8 *temp_a1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    if (wk->unk_020 < 2) {
        wk->vital = 0;
    } else {
        wk->vital = wk->strength + 3;
    }
    wk->unk_146 = wk->vital;
    pshl_tbl_set((s32) wk, (s32) (u8) wk->unk_020);
    temp_v1 = wk->unk_020;
    temp_a0 = temp_s0->cd->anim;
    temp_a1 = &temp_a0[M2C_FIELD(temp_a0, s32 *, 8)];
    if (temp_v1 == 0) {
        shell_char_set(wk, (s32 *) temp_a1, (s32) wk->strength);
    } else if (temp_v1 == 1) {
        shell_char_set(wk, (s32 *) temp_a1, wk->strength + 3);
    } else {
        shell_char_set(wk, (s32 *) temp_a1, wk->strength + 6);
    }
    temp_v0 = wk->unk_020;
    if (temp_v0 < 2) {
        wk->vel_x = pshl09_00_spd_tbl[wk->strength];
    } else if (temp_v0 < 5) {
        wk->vel_x = pshl09_01_spd_tbl[wk->strength];
    } else {
        wk->vel_x = pshl09_02_spd_tbl[wk->strength];
    }
    wk->vel_y = 0;
    if (wk->unk_020 < 2) {
        wk->unk_154[0] = 1;
        wk->shl_kaesi_ok = 1;
        wk->shl_golf_ok = 1;
    } else {
        wk->unk_154[0] = 0;
        wk->shl_kaesi_ok = 0;
        wk->shl_golf_ok = 0;
    }
    temp_v1_2 = wk->unk_020;
    if ((temp_v1_2 == 1) || (temp_v1_2 >= 5)) {
        if (temp_s0->dir == 0) {
            wk->vel_x = -wk->vel_x;
            temp_s2 = temp_s0->pos_x;
            wk->pos_x = temp_s2 - fptosi(106.0f * temp_s0->scale_x);
        } else {
            temp_s2_2 = temp_s0->pos_x;
            wk->pos_x = temp_s2_2 + fptosi(106.0f * temp_s0->scale_x);
        }
        temp_s2_3 = temp_s0->pos_y;
        wk->pos_y = temp_s2_3 + fptosi(51.0f * temp_s0->scale_y);
    } else {
        if (temp_s0->dir == 0) {
            wk->vel_x = -wk->vel_x;
            temp_s2_4 = temp_s0->pos_x;
            wk->pos_x = temp_s2_4 - fptosi(120.0f * temp_s0->scale_x);
        } else {
            temp_s2_5 = temp_s0->pos_x;
            wk->pos_x = temp_s2_5 + fptosi(120.0f * temp_s0->scale_x);
        }
        temp_s2_6 = temp_s0->pos_y;
        wk->pos_y = temp_s2_6 + fptosi(86.0f * temp_s0->scale_y);
    }
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->timer = 0xB4;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

M2C_UNK shell_char_move();
void pshl09_00_mov(PLW *wk);
void pshl09_00_mov(PLW *wk) {
    s16 temp_v1_3;
    s8 temp_v1;
    s32 temp_v1_2;

    if (pshl_hit_stop_ck() == 0) {
        if (wk->routine_1 != 0) {
            temp_v1 = wk->routine_2;
            if (temp_v1 == 0) {
                wk->routine_2 = temp_v1 + 1;
                *(u8 *) &wk->unk_08F = 2;
                shell_char_move(wk);
            } else {
                temp_v1_2 = *(volatile u8 *) &wk->unk_08F - 1;
                *(u8 *) &wk->unk_08F = temp_v1_2;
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

        if (screen_lr_ck(wk) == 0) {
            wk->disp_on = 0;
            wk->routine_0 += 1;
            wk->routine_1 = 0;
            wk->routine_2 = 0;
            wk->step = 0;
        } else {
            temp_v1_3 = wk->timer;
            wk->timer = temp_v1_3 - 1;
            if (temp_v1_3 <= 0) {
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

extern void (*pshl09_00_die_tbl__106[2])();
void pshl09_00_die();
void pshl09_00_die(PLW *wk) {
    pshl09_00_die_tbl__106[wk->routine_1]();
}

void pshl09_00_die0(PLW *wk) {
    PLW *temp_v1;
    PLW *temp_a1;
    u8 *temp_a1_3;

    temp_v1 = wk->owner;
    temp_a1 = temp_v1->opp;
    wk->routine_1 += 1;
    if (!(wk->unk_14F[2] == 0)) {
        temp_a1->shell_cnt -= 1;
        if (temp_a1->shell == wk) {
            temp_a1->shell = 0;
        }
    } else {
        temp_v1->shell_cnt -= 1;
        temp_v1->shell = 0;
    }
    temp_a1_3 = temp_v1->cd->anim;
    temp_a1_3 = &temp_a1_3[M2C_FIELD(temp_a1_3, s32 *, 8)];
    if (wk->unk_020 < 2) {
        shell_char_set(wk, temp_a1_3, 9);
        return;
    }
    shell_char_set(wk, temp_a1_3, 0xA);
}


void pshl09_00_die1();
void pshl09_00_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->routine_1 = 0;
    }
    shell_char_move();
}

void pshl09_00_ers(PLW *wk) {
    Push_hitck();
}
