#include "common.h"
#include "plw.h"
#include "m2c.h"
extern void (*pshl28_jmp_tbl__44[])();
static void pshl28_move();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK Push_hitck();
void pshl28_ers();

s32 pshl28_set();
s32 pshl28_set(PLW *arg0, s32 arg1, s32 arg2) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))pshl28_move;
        temp_v0->owner = arg0;
        temp_v0->char_id = (s8) arg0->char_id;
        temp_v0->pl_slot = (s8) arg0->slot;
        temp_v0->is_square = 0;
        temp_v0->unk_020 = (s8) arg1;
        temp_v0->unk_021 = (s8) arg2;
        temp_v0->strength = (u8) arg0->strength;
        temp_v0->ratio = (u8) arg0->ratio;
        temp_v0->side = (s8) arg0->side;
        temp_v0->oricom_timer = (s16) arg0->oricom_timer;
        temp_v0->work_status = WORK_STATUS_ACTIVE;
        temp_v0->obj_prio = (s8) arg0->obj_prio;
        arg0->shell_cnt += 1;
    }
    arg0->shell = temp_v0;
    return (s32) temp_v0;
}

static void pshl28_move(PLW *wk) {
    pshl28_jmp_tbl__44[wk->unk_020]();
}

extern void (*pshl28_00_jmp_tbl__49[])();
void pshl28_00_move();
void pshl28_00_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl28_00_jmp_tbl__49[wk->routine_0]();
}

struct pshl28_v3 { f32 x, y, z; };
extern s16 pshl28_00_pos__57[1];
void pshl28_00_int(PLW *wk);
void pshl28_00_int(PLW *wk) {
    PLW *temp_s0;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 var_f0;
    f32 var_f1;
    f32 var_f1_2;
    s16 var_v0;
    u8 *temp_a3;
    u8 temp_v0;
    u8 temp_v0_2;
    u8 temp_v0_3;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = 0;
    wk->shl_kaesi_ok = 0;
    wk->shl_golf_ok = 0;
    wk->vital = 0;
    wk->unk_146 = wk->vital;
    pshl_tbl_set((s32) wk, 0);
    temp_a3 = temp_s0->cd->anim;
    shell_char_set(wk, (s32 *) &temp_a3[M2C_FIELD(temp_a3, s32 *, 8)], (u8) wk->unk_021 + (wk->strength * 3));
    *(struct pshl28_v3 *)((u8 *)wk + 0x3C) = *(struct pshl28_v3 *)((u8 *)temp_s0 + 0x3C);
    if (temp_s0->dir == 0) {
        f32 tb = (f32) pshl28_00_pos__57[wk->strength];
        f32 f3 = temp_s0->scale_x;
        wk->pos_x = wk->pos_x - (s32)((16.0f * f3 * (f32) (u32) (u8) wk->unk_021) - (f3 * tb));
    } else {
        f32 tb = (f32) pshl28_00_pos__57[wk->strength];
        f32 f3 = temp_s0->scale_x;
        wk->pos_x = wk->pos_x + (s32)((16.0f * f3 * (f32) (u32) (u8) wk->unk_021) - (f3 * tb));
    }
    wk->pos_y = temp_s0->pos_y - (s32)(8.0f * temp_s0->scale_y * (f32) (u32) (u8) wk->unk_021);
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    wk->scale_z = 1.0f;
    wk->scale_y = 1.0f;
    wk->scale_x = 1.0f;
    switch ((u8) wk->unk_021) {
    case 0:
        wk->sort_prio = -3;
        break;
    case 1:
        wk->sort_prio = -2;
        break;
    case 2:
        wk->sort_prio = -1;
        break;
    }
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

extern void (*pshl28_01_jmp_tbl__80[])();
void pshl28_01_move();
void pshl28_01_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl28_01_jmp_tbl__80[wk->routine_0]();
}

void pshl28_01_int(PLW *wk);
void pshl28_01_int(PLW *wk) {
    s32 saved_reg_s2;
    s32 saved_reg_s1;
    PLW *temp_s0;
    s32 var_s1;
    s32 var_s2;
    u8 *temp_v1;
    u8 temp_v1_2;

    var_s1 = saved_reg_s1;
    var_s2 = saved_reg_s2;
    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = 0;
    wk->shl_kaesi_ok = 0;
    wk->shl_golf_ok = 0;
    wk->vital = 0;
    wk->unk_146 = wk->vital;
    pshl_tbl_set((s32) wk, 0);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], wk->strength + 9);
    temp_v1_2 = (u8) wk->unk_021;
    switch (temp_v1_2) {
    case 0:
        var_s1 = 0xD;
        var_s2 = 0x6E;
        break;
    case 1:
        var_s1 = 0x1D;
        var_s2 = 0x6A;
        break;
    case 2:
        var_s1 = 0x2D;
        var_s2 = 0x66;
        break;
    }
    if (temp_s0->dir == 0) {
        wk->pos_x = temp_s0->pos_x - (s32) ((f32) var_s1 * temp_s0->scale_x);
    } else {
        wk->pos_x = temp_s0->pos_x + (s32) ((f32) var_s1 * temp_s0->scale_x);
    }
    wk->pos_y = temp_s0->pos_y + (s32) ((f32) var_s2 * temp_s0->scale_y);
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    wk->scale_z = 1.0f;
    wk->scale_y = 1.0f;
    wk->scale_x = 1.0f;
    wk->scale_y = 0.75f;
    wk->scale_x = 0.75f;
    wk->sort_prio = -1;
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
    wk->frm_time += (s8) wk->strength + wk->unk_021;
}

extern void (*pshl28_02_jmp_tbl__102[])();
void pshl28_02_move();
void pshl28_02_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl28_02_jmp_tbl__102[wk->routine_0]();
}

struct V3 { f32 x, y, z; };
extern s16 pshl28_02_posx__110[1];
extern s16 pshl28_02_posy__111[1];
void pshl28_02_int(PLW *wk);
void pshl28_02_int(PLW *wk) {
    PLW *temp_s0;
    s32 var_a3;
    s32 var_s1;
    s32 i;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = 0;
    wk->shl_kaesi_ok = 0;
    wk->shl_golf_ok = 0;
    wk->vital = 0;
    wk->unk_146 = wk->vital;
    pshl_tbl_set((s32) wk, 0);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], wk->strength + 0xC);
    i = wk->strength;
    var_a3 = pshl28_02_posx__110[i];
    var_s1 = pshl28_02_posy__111[i];
    switch ((u8) wk->unk_021) {
    case 0:
        break;
    case 1:
        var_a3 = (s16)(var_a3 + 0x10);
        var_s1 = (s16)(var_s1 - 8);
        break;
    case 2:
        var_a3 = (s16)(var_a3 + 0x20);
        var_s1 = (s16)(var_s1 - 0x10);
        break;
    }
    *(struct V3 *)&wk->pos_fx_x = *(struct V3 *)&temp_s0->pos_fx_x;
    if (temp_s0->dir == 0) {
        wk->pos_x = wk->pos_x - (s16)((f32) var_a3 * temp_s0->scale_x);
    } else {
        wk->pos_x = wk->pos_x + (s16)((f32) var_a3 * temp_s0->scale_x);
    }
    wk->pos_y += (s16)((f32) var_s1 * temp_s0->scale_y);
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    wk->scale_z = 1.0f;
    wk->scale_y = 1.0f;
    wk->scale_x = 1.0f;
    wk->sort_prio = -1;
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
    wk->frm_time += (s8) wk->unk_021;
}

M2C_UNK shell_char_move();
void pshl28_00_mov(PLW *wk);
void pshl28_00_mov(PLW *wk) {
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
                goto block_11;
            }
            if ((s8) wk->frm_flags < 0) {
                wk->routine_0 += 1;
                wk->routine_1 = 0;
                wk->routine_2 = 0;
                wk->step = 0;
block_11:;
            }
            shell_char_move(wk);
        }
    }
}

extern void (*pshl28_00_die_tbl__145[2])();
void pshl28_00_die();
void pshl28_00_die(PLW *wk) {
    pshl28_00_die_tbl__145[wk->routine_1]();
}

void pshl28_00_die0();
void pshl28_00_die0(PLW *wk) {
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_a1_3AC;
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_a2_3AC;
    PLW *temp_a1;
    PLW *temp_a2;

    temp_a1 = wk->owner;

    fa_temp_a1_3AC = (void *)temp_a1;
    temp_a2 = temp_a1->opp;
    fa_temp_a2_3AC = (void *)temp_a2;
    wk->routine_1 += 1;
    if (wk->unk_14F[2] != 0) {
        temp_a2->shell_cnt -= 1;
        if (temp_a2->shell == wk) {
            fa_temp_a2_3AC->v = 0;
        }
    } else {
        temp_a1->shell_cnt -= 1;
        fa_temp_a1_3AC->v = 0;
    }
}

void pshl28_00_die1();
void pshl28_00_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->routine_1 = 0;
    }
    shell_char_move();
}

extern void (*pshl28_03_jmp_tbl__165[])();
void pshl28_03_move();
void pshl28_03_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl28_03_jmp_tbl__165[wk->routine_0]();
}

void pshl28_03_int(PLW *wk);
void pshl28_03_int(PLW *wk) {
    s32 saved_reg_s1;
    PLW *temp_s0;
    s32 var_s1;
    u8 *temp_v1;
    u8 temp_v0;

    var_s1 = saved_reg_s1;
    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = 0;
    wk->shl_kaesi_ok = 0;
    wk->shl_golf_ok = 0;
    wk->unk_14A[0] = 1;
    wk->vital = 0;
    wk->unk_146 = wk->vital;
    pshl_tbl_set((s32) wk, (((u8) wk->unk_021 & 1) + 1) & 0xFF);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], wk->strength + 0xF);
    temp_v0 = (u8) wk->unk_021;
    switch (temp_v0) {
    case 0:
        var_s1 = 0x60;
        break;
    case 1:
        var_s1 = 0x80;
        break;
    case 2:
        var_s1 = 0xA0;
        break;
    case 3:
        var_s1 = 0xC0;
        break;
    case 4:
        var_s1 = 0xE0;
        break;
    case 5:
        var_s1 = 0x100;
        break;
    }
    if (temp_s0->dir == 0) {
        wk->pos_x = temp_s0->pos_x - (s32) ((f32) var_s1 * temp_s0->scale_x);
    } else {
        wk->pos_x = temp_s0->pos_x + (s32) ((f32) var_s1 * temp_s0->scale_x);
    }
    wk->pos_y = temp_s0->pos_y;
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    wk->scale_z = 1.0f;
    wk->scale_y = 1.0f;
    wk->scale_x = 1.0f;
    wk->obj_prio = 2;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_on = 1;
    wk->timer = wk->strength + 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x40;
    wk->unk_0A8[2] = 0x40;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
    wk->frm_time += (wk->unk_021 * 6) + 1;
}

void pshl28_03_mov(PLW *wk) {
    PLW *temp_s0;
    s16 temp_v0;
    s8 temp_v1;
    u8 temp_v1_2;
    u8 *temp_v1_3;

    temp_s0 = wk->owner;
    if (pshl_hit_stop_ck() == 0) {
        if (wk->routine_1 != 0) {
            temp_v1 = wk->routine_2;
            if (temp_v1 == 0) {
                wk->routine_2 = temp_v1 + 1;
                wk->unk_08F = 2;
                shell_char_move(wk);
            } else {
                temp_v1_2 = --*(u8 *)&wk->unk_08F;
                if (temp_v1_2 != 0) {
                    return;
                }
                wk->work_status = WORK_STATUS_ACTIVE;
                wk->routine_0 = ROUTINE_0_MOVE;
                wk->routine_1 = 0;
                wk->routine_2 = 0;
                wk->step = 0;
                pshl_tbl_set((s32) wk, (s32) (u8) wk->unk_020);
            }
            return;
        }

        if (screen_lr_ck(wk) == 0) {
            wk->disp_on = 0;
            wk->routine_0 += 1;
            wk->routine_1 = 0;
            wk->routine_2 = 0;
            wk->step = 0;
        } else if ((s8) wk->frm_flags < 0) {
            temp_v0 = wk->timer - 1;
            wk->timer = temp_v0;
            if ((s16) temp_v0 == 0) {
                wk->routine_0 += 1;
                wk->routine_1 = 0;
                wk->routine_2 = 0;
                wk->step = 0;
            } else {
                temp_v1_3 = temp_s0->cd->anim;
                shell_char_set(wk, &temp_v1_3[M2C_FIELD(temp_v1_3, s32 *, 8)], wk->strength + 0xF);
                wk->work_status = WORK_STATUS_ACTIVE;
                wk->no_atk_flag = 0;
                if (wk->dir != 0) {
                    wk->pos_x = wk->pos_x + 0xC0;
                } else {
                    wk->pos_x = wk->pos_x - 0xC0;
                }
            }
        }
        shell_char_move(wk);
        wk->pos_y = temp_s0->ground_y;
        return;
    }
}


extern void (*pshl28_03_die_tbl__216[2])();
void pshl28_03_die();
void pshl28_03_die(PLW *wk) {
    pshl28_03_die_tbl__216[wk->routine_1]();
}

void pshl28_03_die0();
void pshl28_03_die0(PLW *wk) {
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_a1_3AC;
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_a2_3AC;
    PLW *temp_a1;
    PLW *temp_a2;

    temp_a1 = wk->owner;

    fa_temp_a1_3AC = (void *)temp_a1;
    temp_a2 = temp_a1->opp;
    fa_temp_a2_3AC = (void *)temp_a2;
    wk->routine_1 += 1;
    if (wk->unk_14F[2] != 0) {
        temp_a2->shell_cnt -= 1;
        if (temp_a2->shell == wk) {
            fa_temp_a2_3AC->v = 0;
        }
    } else {
        temp_a1->shell_cnt -= 1;
        fa_temp_a1_3AC->v = 0;
    }
}

void pshl28_03_die1();
void pshl28_03_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->routine_1 = 0;
    }
    shell_char_move();
}

void pshl28_ers(PLW *wk) {
    Push_hitck();
}
