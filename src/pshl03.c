#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 Push_hitck();
void pshl03_00_ers();

void pshl03_00_move();
extern void (*pshl03_set_tbl__38[])(PLW *);
s32 pshl03_00_set(PLW *arg0, s32 arg1);
s32 pshl03_00_set(PLW *arg0, s32 arg1) {
    PLW *temp_v0;
    s32 ret;

    ret = Pull_hitck(0, 0x80, 0);
    temp_v0 = (PLW *) ret;
    if (ret != 0) {
        arg0->shell_cnt += 1;
        temp_v0->move = pshl03_set_tbl__38[arg1 & 0xFF];
        temp_v0->unk_020 = (s8) arg1;
        temp_v0->owner = arg0;
        temp_v0->strength = arg0->strength;
        temp_v0->side = arg0->side;
        temp_v0->pl_slot = arg0->pl_slot;
        temp_v0->oricom_timer = arg0->oricom_timer;
        temp_v0->ratio = arg0->ratio;
        temp_v0->is_square = 0;
        temp_v0->char_id = arg0->char_id;
        temp_v0->work_status = WORK_STATUS_ACTIVE;
        temp_v0->obj_prio = 2;
    }
    arg0->shell = temp_v0;
    if ((arg1 & 0xFF) == 2) {
        pshl03_00_move(temp_v0);
    }
    return (s32) temp_v0;
}

extern void (*pshl03_00_jmp_tbl__47[])();
void pshl03_00_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl03_00_jmp_tbl__47[wk->routine_0]();
}

extern void (*pshl03_01_jmp_tbl__55[])();
void pshl03_01_move();
void pshl03_01_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl03_01_jmp_tbl__55[wk->routine_0]();
}

typedef struct { f32 x, y, z; } V3f;
s32 fptosi(f32);
extern s32 pshl03_00_spd_tbl[];
void pshl03_00_int(PLW *wk);
void pshl03_00_int(PLW *wk) {
    PLW *temp_s0;
    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    u8 *temp_a1;
    u8 *temp_a1_2;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = 1;
    wk->shl_kaesi_ok = 1;
    wk->shl_golf_ok = 1;
    pshl_tbl_set((s32) wk, 0);
    temp_a1 = temp_s0->cd->anim;
    temp_a1_2 = &temp_a1[M2C_FIELD(temp_a1, s32 *, 8)];
    if (wk->unk_020 == 2) {
        shell_char_set(wk, temp_a1_2, 0);
    } else {
        shell_char_set(wk, temp_a1_2, (s32) wk->strength);
    }
    wk->vel_y = 0;
    wk->vel_x = pshl03_00_spd_tbl[wk->strength];
    if (temp_s0->dir == 0) {
        wk->vel_x = -wk->vel_x;
        temp_s2 = temp_s0->pos_x;
        wk->pos_x = temp_s2 - fptosi(64.0f * temp_s0->scale_x);
    } else {
        temp_s2_2 = temp_s0->pos_x;
        wk->pos_x = temp_s2_2 + fptosi(64.0f * temp_s0->scale_x);
    }
    
    temp_s2_3 = temp_s0->pos_y;
    wk->pos_y = temp_s2_3 + fptosi(60.0f * temp_s0->scale_y);
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)&wk->scale_x = *(V3f *)&temp_s0->scale_x;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->timer = 0xB4;
    if (wk->unk_020 == 2) {
        wk->timer = 0x1C;
    }
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

extern s32 pshl03_01_spd_tbl[];
void pshl03_01_int(PLW *wk);
void pshl03_01_int(PLW *wk) {
    PLW *temp_s0;
    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = 0;
    wk->shl_kaesi_ok = 0;
    wk->shl_golf_ok = 0;
    wk->unk_146 = 0xA;
    wk->vital = 0xA;
    pshl_tbl_set2((s32) wk, 0);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], wk->strength + 3);
    wk->vel_y = 0;
    wk->vel_x = pshl03_01_spd_tbl[wk->strength];
    if (temp_s0->dir == 0) {
        wk->vel_x = -wk->vel_x;
        temp_s2 = temp_s0->pos_x;
        wk->pos_x = temp_s2 - fptosi(92.0f * temp_s0->scale_x);
    } else {
        temp_s2_2 = temp_s0->pos_x;
        wk->pos_x = temp_s2_2 + fptosi(92.0f * temp_s0->scale_x);
    }
    
    temp_s2_3 = temp_s0->pos_y;
    wk->pos_y = temp_s2_3 + fptosi(60.0f * temp_s0->scale_y);
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)&wk->scale_x = *(V3f *)&temp_s0->scale_x;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_on = 1;
    wk->timer = 0x3C;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

M2C_UNK shell_char_move();
void pshl03_00_mov(PLW *wk);
void pshl03_00_mov(PLW *wk) {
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
                    pshl_tbl_set2((s32) wk, 0);
                    wk->vel_x = 0;
                    wk->acc_x = 0;
                }
            }
            return;
        }
        {
            if (screen_lr_ck(wk) == 0) {
                wk->routine_0 += 1;
                wk->disp_on = 0;
                goto block_11;
            }
            temp_v1_3 = wk->timer;
            wk->timer = temp_v1_3 - 1;
            if (temp_v1_3 <= 0) {
                wk->routine_0 += 1;
                wk->disp_on = 0;
block_11:;
            }
            shell_char_move(wk);
            wk->pos_fx_x += wk->vel_x;
        }
    }
}

void pshl03_01_mov(PLW *wk);
void pshl03_01_mov(PLW *wk) {
    PLW *temp_s1;
    s16 temp_v1;
    s8 temp_v0;
    s32 temp_v0_2;

    temp_s1 = wk->owner;
    if (pshl_hit_stop_ck() == 0) {
        if (wk->routine_1 != 0) {
            temp_v0 = wk->routine_2;
            if (temp_v0 == 0) {
                wk->routine_2 = temp_v0 + 1;
                *(u8 *)&wk->unk_08F = 8;
            } else {
                temp_v0_2 = ((u8 *)wk)[0x8F] - 1;
                *(u8 *)&wk->unk_08F = temp_v0_2;
                if ((u8)temp_v0_2 == 0) {
                    wk->work_status = WORK_STATUS_ACTIVE;
                    wk->routine_0 = ROUTINE_0_MOVE;
                    wk->routine_1 = 0;
                    wk->routine_2 = 0;
                    wk->step = 0;
                    pshl_tbl_set2((s32) wk, 0);
                }
            }
            shell_char_move(wk);
            return;
        }
        if ((temp_s1->routine_0 != ROUTINE_0_MOVE) || (temp_s1->routine_1 != 0) || (temp_s1->routine_2 != 8)) {
            wk->routine_0 += 1;
            wk->disp_on = 0;
            goto block_14;
        }
        temp_v1 = wk->timer;
        wk->timer = temp_v1 - 1;
        if (temp_v1 <= 0) {
            wk->routine_0 += 1;
            wk->disp_on = 0;
block_14:;
        }
        shell_char_move(wk);
    }
}

extern void (*pshl03_00_die_tbl__122[2])();
void pshl03_00_die();
void pshl03_00_die(PLW *wk) {
    pshl03_00_die_tbl__122[wk->routine_1]();
}

void pshl03_00_die0(PLW *wk);
void pshl03_00_die0(PLW *wk) {
    u8 *temp_s0;
    PLW *temp_s1;
    PLW *temp_a1;
    u8 *temp_a2;

    temp_s1 = wk->owner;
    temp_a1 = temp_s1->opp;
    wk->routine_1 += 1;
    if (wk->unk_14F[2] != 0) {
        temp_a1->shell_cnt -= 1;
        if (temp_a1->shell == wk) {
            temp_a1->shell = 0;
        }
    } else {
        temp_s1->shell_cnt -= 1;
        temp_s1->shell = 0;
    }
    temp_a2 = temp_s1->cd->anim;
    temp_s0 = &temp_a2[M2C_FIELD(temp_a2, s32 *, 8)];
    if (wk->unk_020 == 1) {
        wk->work_status = WORK_STATUS_ACTIVE;
        wk->routine_0 = ROUTINE_0_MOVE;
        wk->routine_1 = 0;
        wk->routine_2 = 0;
        wk->step = 0;
        wk->unk_020 = 2;
        wk->unk_146 = 0;
        wk->vital = 0;
        pshl_tbl_set2((s32) wk, 0);
        shell_char_set(wk, temp_s0, wk->strength + 7);
        temp_s1->shell_cnt += 1;
        temp_s1->shell = wk;
    }
    if (wk->unk_020 == 0) {
        shell_char_set(wk, temp_s0, 6);
    }
}

void pshl03_00_die1();
void pshl03_00_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->routine_1 = 0;
    }
    shell_char_move();
}

void pshl03_00_ers(PLW *wk) {
    Push_hitck();
}
