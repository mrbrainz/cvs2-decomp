#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef struct { f32 x, y, z; } V3f;
void pshl14_0a_die();
void pshl14_04_die();
void pshl14_02_die();
extern void (*pshl14_00_jmp_tbl__52[])();
void pshl14_00_move();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK Push_hitck();
void pshl14_ers();

static void pshl14_move();
s32 pshl14_00_set();
s32 pshl14_00_set(PLW *arg0, s32 arg1) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))pshl14_move;
        temp_v0->owner = arg0;
        temp_v0->char_id = (s8) arg0->char_id;
        temp_v0->pl_slot = (s8) arg0->slot;
        temp_v0->is_square = 0;
        temp_v0->unk_020 = (s8) arg1;
        temp_v0->strength = (u8) arg0->strength;
        temp_v0->ratio = (u8) arg0->ratio;
        temp_v0->side = (s8) arg0->side;
        temp_v0->oricom_timer = (s16) arg0->oricom_timer;
        temp_v0->work_status = WORK_STATUS_ACTIVE;
        temp_v0->obj_prio = 2;
        arg0->shell_cnt += 1;
    }
    arg0->shell = temp_v0;
    return (s32) temp_v0;
}

extern void (*pshl14_jmp_tbl__44[])();
static void pshl14_move();
static void pshl14_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl14_jmp_tbl__44[wk->unk_020]();
}

void pshl14_00_move(PLW *wk) {
    pshl14_00_jmp_tbl__52[wk->routine_0]();
}

s32 fptosi(f32);
void pshl14_00_int(PLW *wk);
void pshl14_00_int(PLW *wk) {
    PLW *temp_s0;
    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    u8 *temp_v1;
    u8 temp_v1_2;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = 1;
    wk->shl_kaesi_ok = 1;
    wk->shl_golf_ok = 1;
    pshl_tbl_set((s32) wk, 0);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], (s32) wk->strength);
    temp_v1_2 = wk->strength;
    switch (temp_v1_2) {
    case 0:
        wk->vel_x = 0x30000;
        wk->acc_x = 0;
        break;
    case 1:
        wk->vel_x = 0x40000;
        wk->acc_x = 0;
        break;
    case 2:
        wk->vel_x = 0x50000;
        wk->acc_x = 0;
        break;
    }
    wk->vel_y = 0;
    wk->acc_y = 0;
    if (temp_s0->dir == 1) {
        temp_s2 = temp_s0->pos_x;
        wk->pos_x = temp_s2 + fptosi(98.0f * temp_s0->scale_x);
    } else {
        wk->vel_x = -wk->vel_x;
        temp_s2_2 = temp_s0->pos_x;
        wk->pos_x = temp_s2_2 - fptosi(98.0f * temp_s0->scale_x);
    }
    
    temp_s2_3 = temp_s0->pos_y;
    wk->pos_y = temp_s2_3 + fptosi(62.0f * temp_s0->scale_y);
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
    wk->hit_flag = HIT_NONE;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_INVSRCALPHA;
}

void pshl14_00_mov();
void pshl14_00_mov(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    if (pshl_hit_stop_ck() == 0) {
        wk->pos_fx_x += wk->vel_x;
        wk->vel_y += wk->acc_y;
        wk->pos_fx_y += wk->vel_y;
        if (wk->pos_y < temp_s0->ground_y) {
            wk->routine_0 = wk->routine_0 + 1;
            goto block_6;
        }
        if (screen_lr_ck(wk) == 0) {
            wk->routine_0 = wk->routine_0 + 1;
block_6:;
        }
        shell_char_move(wk);
    }
}

void pshl14_00_die();
void pshl14_00_die(PLW *wk) {
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_a1_3AC;
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_a2_3AC;
    PLW *temp_a1;
    PLW *temp_a2;
    u8 *temp_v1;

    temp_a1 = wk->owner;

    fa_temp_a1_3AC = (void *)temp_a1;
    temp_a2 = temp_a1->opp;
    fa_temp_a2_3AC = (void *)temp_a2;
    if (wk->hit_flag != HIT_NONE) {
        wk->routine_0 = ROUTINE_0_MOVE;
        wk->hit_flag = HIT_NONE;
        temp_v1 = temp_a1->cd->anim;
        shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], 3);
        wk->vel_x = -0x20000;
        wk->acc_x = 0;
        wk->vel_y = 0x20000;
        wk->acc_y = -0x8000;
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
        }
    } else {
        if (wk->unk_14F[2] != 0) {
            temp_a2->shell_cnt -= 1;
            if (temp_a2->shell == wk) {
                fa_temp_a2_3AC->v = 0;
            }
        } else {
            temp_a1->shell_cnt -= 1;
            fa_temp_a1_3AC->v = 0;
        }
        wk->routine_0 += 1;
    }
}

void pshl14_ers(PLW *wk) {
    Push_hitck();
}

extern void (*pshl14_04_jmp_tbl__99[])();
void pshl14_04_move();
void pshl14_04_move(PLW *wk) {
    pshl14_04_jmp_tbl__99[wk->routine_0]();
}

void pshl14_04_int(PLW *wk);
void pshl14_04_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    pshl_tbl_set((s32) wk, 0);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], wk->strength + 4);
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->scale_x *= 2.0f;
    wk->scale_y *= 2.0f;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void pshl14_04_mov(PLW *wk);
void pshl14_04_mov(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    if ((temp_s0->hitstop2 == 0) && (pshl_hit_stop_ck() == 0)) {
        if (screen_lr_ck(wk) == 0) {
            wk->routine_0 += 1;
        } else if ((temp_s0->routine_2 != 7) || ((u16) temp_s0->sp_id != SP_MAI_RYU_EN_BU) || ((u8) temp_s0->unk_190[2] != 0) || ((s8) wk->frm_flags < 0)) {
            wk->routine_0 += 1;
            wk->disp_on = 0;
        }
        shell_char_move(wk);
        *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    }
}

void pshl14_04_die(PLW *wk) {
    PLW *temp_a1;

    temp_a1 = wk->owner;
    wk->routine_0 += 1;
    temp_a1->shell_cnt -= 1;
}

extern void (*pshl14_06_jmp_tbl__131[])();
void pshl14_06_move();
void pshl14_06_move(PLW *wk) {
    pshl14_06_jmp_tbl__131[wk->routine_0]();
}

void pshl14_06_int(PLW *wk);
void pshl14_06_int(PLW *wk) {
    PLW *temp_s0;
    u8 *sw;
    s32 temp_s2;
    s8 temp_a3;
    u8 *temp_v1;
    u8 n;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    sw = temp_s0->unk_3C0;
    if (wk->strength == 2) {
        wk->vital = 1;
        wk->unk_146 = wk->vital;
    }
    wk->unk_154[0] = 0;
    wk->shl_kaesi_ok = 0;
    wk->shl_golf_ok = 0;
    pshl_tbl_set((s32) wk, 0);
    temp_v1 = temp_s0->cd->anim;
    temp_v1 = &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)];
    if (wk->unk_020 == 2) {
        shell_char_set(wk, temp_v1, wk->strength + 7);
    } else {
        shell_char_set(wk, temp_v1, wk->strength + 0xA);
    }
    n = sw[0];
    if (n == 1) {
        if (temp_s0->dir == 1) {
            temp_s2 = temp_s0->pos_x;
            wk->pos_x = temp_s2 + (s32)(98.0f * temp_s0->scale_x);
        } else {
            temp_s2 = temp_s0->pos_x;
            wk->pos_x = temp_s2 - (s32)(98.0f * temp_s0->scale_x);
        }
        wk->vel_x = 0x60000;
        temp_s2 = temp_s0->pos_y;
        wk->pos_y = temp_s2 + (s32)(62.0f * temp_s0->scale_y);
    } else if (n == 2) {
        if (temp_s0->dir == 1) {
            temp_s2 = temp_s0->pos_x;
            wk->pos_x = temp_s2 + (s32)(98.0f * temp_s0->scale_x);
        } else {
            temp_s2 = temp_s0->pos_x;
            wk->pos_x = temp_s2 - (s32)(98.0f * temp_s0->scale_x);
        }
        wk->vel_x = 0x80000;
        temp_s2 = temp_s0->pos_y;
        wk->pos_y = temp_s2 + (s32)(52.0f * temp_s0->scale_y);
    } else {
        if (temp_s0->dir == 1) {
            temp_s2 = temp_s0->pos_x;
            wk->pos_x = temp_s2 + (s32)(98.0f * temp_s0->scale_x);
        } else {
            temp_s2 = temp_s0->pos_x;
            wk->pos_x = temp_s2 - (s32)(98.0f * temp_s0->scale_x);
        }
        wk->vel_x = 0xA0000;
        temp_s2 = temp_s0->pos_y;
        wk->pos_y = temp_s2 + (s32)(24.0f * temp_s0->scale_y);
    }
    wk->acc_x = 0;
    wk->vel_y = 0;
    wk->acc_y = 0;
    if (temp_s0->dir == 0) {
        wk->vel_x = -wk->vel_x;
        wk->acc_x = -wk->acc_x;
    }
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)&wk->scale_x = *(V3f *)&temp_s0->scale_x;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    temp_a3 = temp_s0->dir;
    wk->dir = temp_a3;
    wk->disp_on = 1;
    wk->hit_flag = HIT_NONE;
    wk->timer = 0xB4;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_INVSRCALPHA;
    free14_ps_set(wk, 0x10, 0xB4, temp_a3);
}

void pshl14_06_mov(PLW *wk);
void pshl14_06_mov(PLW *wk) {
    PLW *temp_s0;
    s8 temp_v1;
    s32 temp_v1_2;

    temp_s0 = wk->owner;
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
                    pshl_tbl_set((s32) wk, 0);
                }
            }
            return;
        }
        {
            wk->pos_fx_x += wk->vel_x;
            wk->vel_y += wk->acc_y;
            wk->pos_fx_y += wk->vel_y;
            if (wk->pos_y < temp_s0->ground_y) {
                wk->routine_0 = wk->routine_0 + 1;
                goto block_11;
            }
            if (screen_lr_ck(wk) == 0) {
                wk->routine_0 = wk->routine_0 + 1;
block_11:;
            }
            shell_char_move(wk);
        }
    }
}

void pshl14_06_die();
void pshl14_06_die(PLW *wk) {
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_a1_3AC;
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_a2_3AC;
    PLW *temp_a1;
    PLW *temp_a2;
    u8 *temp_v1;

    temp_a1 = wk->owner;

    fa_temp_a1_3AC = (void *)temp_a1;
    temp_a2 = temp_a1->opp;
    fa_temp_a2_3AC = (void *)temp_a2;
    if (wk->hit_flag != HIT_NONE) {
        wk->routine_0 = ROUTINE_0_MOVE;
        wk->hit_flag = HIT_NONE;
        temp_v1 = temp_a1->cd->anim;
        shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], 3);
        wk->vel_x = -0x20000;
        wk->acc_x = 0;
        wk->vel_y = 0x20000;
        wk->acc_y = -0x8000;
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
            wk->acc_x = -wk->acc_x;
        }
    } else {
        if (wk->unk_14F[2] != 0) {
            temp_a2->shell_cnt -= 1;
            if (temp_a2->shell == wk) {
                fa_temp_a2_3AC->v = 0;
            }
        } else {
            temp_a1->shell_cnt -= 1;
            fa_temp_a1_3AC->v = 0;
        }
        wk->routine_0 += 1;
    }
}

extern void (*pshl14_08_jmp_tbl__197[])();
void pshl14_08_move();
void pshl14_08_move(PLW *wk) {
    pshl14_08_jmp_tbl__197[wk->routine_0]();
}

typedef struct { f32 x, y, z; } V3f_14;
void pshl14_08_int(PLW *wk);
void pshl14_08_int(PLW *wk) {
    PLW *temp_s0;
    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    s8 temp_a3;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->vital = 1;
    wk->unk_146 = wk->vital;
    wk->unk_154[0] = 0;
    wk->shl_kaesi_ok = 0;
    wk->shl_golf_ok = 0;
    pshl_tbl_set((s32) wk, 1);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], 0xC);
    if (temp_s0->dir == 1) {
        temp_s2 = temp_s0->pos_x;
        wk->pos_x = temp_s2 + fptosi(98.0f * temp_s0->scale_x);
    } else {
        temp_s2_2 = temp_s0->pos_x;
        wk->pos_x = temp_s2_2 - fptosi(98.0f * temp_s0->scale_x);
    }
    wk->vel_x = 0xA0000;
    temp_s2_3 = temp_s0->pos_y;
    wk->pos_y = temp_s2_3 + fptosi(24.0f * temp_s0->scale_y);
    wk->acc_x = 0;
    wk->vel_y = 0;
    wk->acc_y = 0;
    if (temp_s0->dir == 0) {
        wk->vel_x = -wk->vel_x;
        wk->acc_x = -wk->acc_x;
    }
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f_14 *)&wk->scale_x = *(V3f_14 *)&temp_s0->scale_x;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    temp_a3 = temp_s0->dir;
    wk->dir = temp_a3;
    wk->disp_on = 1;
    wk->hit_flag = HIT_NONE;
    wk->timer = 0xB4;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_INVSRCALPHA;
    free14_ps_set(wk, 0x10, 0xB4, temp_a3);
}

void pshl14_08_mov(PLW *wk);
void pshl14_08_mov(PLW *wk) {
    PLW *temp_s0;
    s8 temp_v1;
    s32 temp_v1_2;

    temp_s0 = wk->owner;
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
                    pshl_tbl_set((s32) wk, 1);
                }
            }
            return;
        }
        {
            wk->pos_fx_x += wk->vel_x;
            wk->vel_y += wk->acc_y;
            wk->pos_fx_y += wk->vel_y;
            if (wk->pos_y < temp_s0->ground_y) {
                wk->routine_0 = wk->routine_0 + 1;
                goto block_11;
            }
            if (screen_lr_ck(wk) == 0) {
                wk->routine_0 = wk->routine_0 + 1;
block_11:;
            }
            shell_char_move(wk);
        }
    }
}

void pshl14_08_die();
void pshl14_08_die(PLW *wk) {
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_a1_3AC;
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_a2_3AC;
    PLW *temp_a1;
    PLW *temp_a2;
    u8 *temp_v1;

    temp_a1 = wk->owner;

    fa_temp_a1_3AC = (void *)temp_a1;
    temp_a2 = temp_a1->opp;
    fa_temp_a2_3AC = (void *)temp_a2;
    if (wk->hit_flag != HIT_NONE) {
        wk->routine_0 = ROUTINE_0_MOVE;
        wk->hit_flag = HIT_NONE;
        temp_v1 = temp_a1->cd->anim;
        shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], 3);
        wk->vel_x = -0x20000;
        wk->acc_x = 0;
        wk->vel_y = 0x20000;
        wk->acc_y = -0x8000;
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
            wk->acc_x = -wk->acc_x;
        }
    } else {
        if (wk->unk_14F[2] != 0) {
            temp_a2->shell_cnt -= 1;
            if (temp_a2->shell == wk) {
                fa_temp_a2_3AC->v = 0;
            }
        } else {
            temp_a1->shell_cnt -= 1;
            fa_temp_a1_3AC->v = 0;
        }
        wk->routine_0 += 1;
    }
}

extern void (*pshl14_0a_jmp_tbl__245[])();
void pshl14_0a_move();
void pshl14_0a_move(PLW *wk) {
    pshl14_0a_jmp_tbl__245[wk->routine_0]();
}

void pshl14_0a_int(PLW *wk);
void pshl14_0a_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    pshl_tbl_set((s32) wk, 0);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], wk->strength + 0xD);
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->scale_x *= 2.0f;
    wk->scale_y *= 2.0f;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void pshl14_0a_mov(PLW *wk);
void pshl14_0a_mov(PLW *wk) {
    struct pos3 { f32 x, y, z; };
    PLW *temp_s0;
    f32 f2;
    f32 f1;
    f32 f0;

    temp_s0 = wk->owner;
    if (pshl_hit_stop_ck() == 0) {
        *(struct pos3 *)((u8 *)wk + 0x3C) = *(struct pos3 *)((u8 *)temp_s0 + 0x3C);
        if (screen_lr_ck(wk) == 0) {
            wk->routine_0 += 1;
        } else if (((u8) temp_s0->unk_190[2] != 0) || ((s8) wk->frm_flags < 0)) {
            wk->routine_0 += 1;
            wk->disp_on = 0;
        }
        shell_char_move(wk);
    }
}

extern void (*pshl14_02_jmp_tbl__269[])();
void pshl14_02_move();
void pshl14_02_move(PLW *wk) {
    pshl14_02_jmp_tbl__269[wk->routine_0]();
}

void pshl14_02_int(PLW *wk);
void pshl14_02_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    pshl_tbl_set((s32) wk, 0);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], 5);
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->scale_x *= 2.0f;
    wk->scale_y *= 2.0f;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void pshl14_02_mov(PLW *wk);
void pshl14_02_mov(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    if (pshl_hit_stop_ck() == 0) {
        if (screen_lr_ck(wk) == 0) {
            wk->routine_0 += 1;
        } else if ((temp_s0->routine_2 != 7) || ((u16) temp_s0->sp_id != SP_MAI_GC) || ((u8) temp_s0->unk_190[2] != 0) || ((s8) wk->frm_flags < 0)) {
            wk->routine_0 += 1;
            wk->disp_on = 0;
        }
        shell_char_move(wk);
        *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    }
}

void pshl14_02_die(PLW *wk) {
    PLW *temp_a1;

    temp_a1 = wk->owner;
    wk->routine_0 += 1;
    temp_a1->shell_cnt -= 1;
}

void pshl14_0a_die(PLW *wk) {
    PLW *temp_a1;

    temp_a1 = wk->owner;
    wk->routine_0 += 1;
    temp_a1->shell_cnt -= 1;
}
