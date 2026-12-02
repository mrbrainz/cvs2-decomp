#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef struct { f32 x, y, z; } V3f;
extern void (*pshl25_00_die_tbl__142[])();
void pshl25_00_die();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK Push_hitck();
void pshl25_ers();

extern void (*pshl25_set_tbl__38[])(PLW *);
extern PLW *Pull_hitck();
s32 pshl25_set(PLW *arg0, s32 arg1, s32 arg2);
s32 pshl25_set(PLW *arg0, s32 arg1, s32 arg2) {
    PLW *var_v0;
    u8 *flg = arg0->unk_3C0;

    if (arg1 == 0) {
        var_v0 = Pull_hitck(0, 0x80, 0);
        if (var_v0 != 0) {
            var_v0->move = pshl25_set_tbl__38[(u8)arg1];
            var_v0->owner = arg0;
            var_v0->pl_slot = arg0->pl_slot;
            var_v0->char_id = arg0->char_id;
            var_v0->is_square = 0;
            var_v0->unk_020 = arg1;
            var_v0->unk_021 = 0;
            var_v0->strength = arg0->strength;
            var_v0->side = arg0->side;
            var_v0->oricom_timer = arg0->oricom_timer;
            var_v0->ratio = arg0->ratio;
            var_v0->work_status = WORK_STATUS_ACTIVE;
            flg[0] = 1;
            var_v0->obj_prio = 2;
            arg0->shell_cnt += 1;
        }
        var_v0 = Pull_hitck(0, 0x80, 0);
        if (var_v0 != 0) {
            var_v0->move = pshl25_set_tbl__38[(u8)arg1];
            var_v0->owner = arg0;
            var_v0->pl_slot = arg0->pl_slot;
            var_v0->char_id = arg0->char_id;
            var_v0->is_square = 0;
            var_v0->unk_020 = arg1;
            var_v0->unk_021 = 1;
            var_v0->strength = arg0->strength;
            var_v0->side = arg0->side;
            var_v0->oricom_timer = arg0->oricom_timer;
            var_v0->ratio = arg0->ratio;
            var_v0->work_status = WORK_STATUS_ACTIVE;
            var_v0->obj_prio = 2;
            arg0->shell_cnt += 1;
        }
        arg0->shell = var_v0;
        return (s32) var_v0;
    } else {
        var_v0 = Pull_hitck(0, 0x80, 0);
        if (var_v0 != 0) {
            var_v0->move = pshl25_set_tbl__38[(u8)arg1];
            var_v0->owner = arg0;
            var_v0->pl_slot = arg0->pl_slot;
            var_v0->char_id = arg0->char_id;
            var_v0->is_square = 0;
            var_v0->unk_020 = arg1;
            var_v0->unk_021 = arg2;
            var_v0->strength = arg0->strength;
            var_v0->side = arg0->side;
            var_v0->oricom_timer = arg0->oricom_timer;
            var_v0->ratio = arg0->ratio;
            var_v0->work_status = WORK_STATUS_ACTIVE;
            var_v0->obj_prio = 2;
            arg0->shell_cnt += 1;
        }
    }
    arg0->shell = var_v0;
    return (s32) var_v0;
}

extern void (*pshl25_00_jmp_tbl__54[])();
void pshl25_00_move();
void pshl25_00_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl25_00_jmp_tbl__54[wk->routine_0]();
}

M2C_UNK shell_char_set(PLW *, u8 *, M2C_UNK);
s32 fptosi(f32);
void pshl25_00_int(PLW *wk);
void pshl25_00_int(PLW *wk) {
    PLW *temp_s0;
    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    u8 *temp_a0;
    u8 *temp_a1;
    u8 temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = 1;
    wk->shl_kaesi_ok = 1;
    wk->shl_golf_ok = 1;
    pshl_tbl_set((s32) wk, 0);
    temp_a0 = temp_s0->cd->anim;
    temp_a1 = &temp_a0[M2C_FIELD(temp_a0, s32 *, 8)];
    if ((u8) wk->unk_021 == 0) {
        shell_char_set(wk, temp_a1, 0x20);
    } else {
        shell_char_set(wk, temp_a1, 0x28);
    }
    if (temp_s0->dir == 0) {
        temp_s2 = temp_s0->pos_x;
        wk->pos_x = temp_s2 - fptosi(72.0f * temp_s0->scale_x);
    } else {
        temp_s2_2 = temp_s0->pos_x;
        wk->pos_x = temp_s2_2 + fptosi(72.0f * temp_s0->scale_x);
    }
    temp_s2_3 = temp_s0->pos_y;
    wk->pos_y = temp_s2_3 + fptosi(64.0f * temp_s0->scale_y);
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)&wk->scale_x = *(V3f *)&temp_s0->scale_x;
    wk->scale_x *= 0.6f;
    wk->scale_y *= 0.6f;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    temp_v1 = wk->strength;
    switch (temp_v1) {
    case 0:
        wk->vel_x = 0x18000;
        wk->vel_y = 0x5A000;
        wk->acc_y = -0x5600;
        wk->timer = 2;
        wk->timer2 = 8;
        break;
    case 1:
        wk->vel_x = 0x28000;
        wk->vel_y = 0x54000;
        wk->acc_y = -0x5700;
        wk->timer = 4;
        wk->timer2 = 0xC;
        break;
    case 2:
        wk->vel_x = 0x38000;
        wk->vel_y = 0x48000;
        wk->acc_y = -0x5800;
        wk->timer = 6;
        wk->timer2 = 0xE;
        break;
    }
    wk->unk_022 = 0x20;
    if (wk->dir == 0) {
        wk->vel_x = -wk->vel_x;
    }
    if ((u8) wk->unk_021 != 0) {
        wk->vel_y = -wk->vel_y;
        wk->acc_y = -wk->acc_y;
    }
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

extern void (*pshl25_00_mov_tbl__83[])();
void pshl25_00_mov();
void pshl25_00_mov(PLW *wk) {
    if (pshl_hit_stop_ck() == 0) {
        pshl25_00_mov_tbl__83[wk->step](wk);
        if (screen_lr_ck(wk) == 0) {
            wk->disp_on = 0;
            wk->routine_0 = ROUTINE_0_DIE;
            wk->routine_1 = 0;
            wk->routine_2 = 0;
            wk->step = 0;
            return;
        }
        shell_char_move(wk);
    }
}

extern s8 pshl25_00_mv0_tbl0__92[];
extern s8 pshl25_00_mv0_tbl1__93[];
void pshl25_00_mov0(PLW *wk);
void pshl25_00_mov0(PLW *wk) {
    PLW *ow;
    u8 *anim;
    u8 *flg;

    ow = wk->owner;
    flg = ow->unk_3C0;
    wk->pos_fx_x += wk->vel_x;
    wk->pos_fx_y += wk->vel_y;
    wk->vel_y += wk->acc_y;
    if (wk->timer2 >= 0x2F) {
        wk->timer2 = 0x2E;
    }
    if ((u8) wk->unk_021 == 0) {
        if (pshl25_00_mv0_tbl0__92[wk->timer2++] != wk->unk_022) {
            wk->unk_022 = pshl25_00_mv0_tbl0__92[wk->timer2];
            anim = ow->cd->anim;
            shell_char_set(wk, &anim[*(s32 *)(anim + 8)], wk->unk_022);
        }
    } else {
        if (pshl25_00_mv0_tbl1__93[wk->timer2++] != wk->unk_022) {
            wk->unk_022 = pshl25_00_mv0_tbl1__93[wk->timer2];
            anim = ow->cd->anim;
            shell_char_set(wk, &anim[*(s32 *)(anim + 8)], wk->unk_022);
        }
    }
    if ((u8) wk->unk_021 == 0) {
        if (wk->pos_y <= (ow->ground_y + 0x40)) {
            wk->step += 1;
            *(V3f *)&wk->scale_x = *(V3f *)&ow->scale_x;
            wk->pos_y = ow->ground_y + (s32)(64.0f * ow->scale_y);
            wk->vel_x = 0x70000;
            if (wk->dir == 0) {
                wk->vel_x = -wk->vel_x;
            }
            anim = ow->cd->anim;
            shell_char_set(wk, &anim[*(s32 *)(anim + 8)], wk->strength);
        }
    } else if (wk->pos_y >= (ow->ground_y + 0x40)) {
        if (flg[0] == 0) {
            wk->step += 1;
            *(V3f *)&wk->scale_x = *(V3f *)&ow->scale_x;
            wk->pos_y = ow->ground_y + (s32)(64.0f * ow->scale_y);
            wk->vel_x = 0x70000;
            if (wk->dir == 0) {
                wk->vel_x = -wk->vel_x;
            }
            anim = ow->cd->anim;
            shell_char_set(wk, &anim[*(s32 *)(anim + 8)], wk->strength);
        } else {
            wk->disp_on = 0;
            wk->routine_0 = ROUTINE_0_DIE;
            wk->routine_1 = 0;
            wk->routine_2 = 0;
            wk->step = 0;
            return;
        }
    }
}

void pshl25_00_mov1();
void pshl25_00_mov1(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    struct { s8 p[0x3c]; s32 v; } *fa_wk_3C;
    s16 temp_v1;

    fa_wk_3C = (void *)wk;
    fa_wk_1C = (void *)wk;
    fa_wk_3C->v = (s32) (fa_wk_3C->v + wk->vel_x);
    temp_v1 = fa_wk_1C->v - 1;
    fa_wk_1C->v = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->step += 1;
        fa_wk_1C->v = 6;
    }
}

void pshl25_00_mov2();
void pshl25_00_mov2(PLW *wk) {
    s16 temp_v1;

    wk->pos_fx_x = (s32) (wk->pos_fx_x + wk->vel_x);
    wk->scale_x = (f32) (wk->scale_x - 0.1f);
    wk->scale_y = (f32) (wk->scale_y - 0.1f);
    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->routine_0 = ROUTINE_0_DIE;
        wk->routine_1 = 0;
        wk->routine_2 = 0;
        wk->step = 0;
    }
}

void pshl25_00_die(PLW *wk) {
    pshl25_00_die_tbl__142[wk->routine_1]();
}

void pshl25_00_die0(PLW *wk);
void pshl25_00_die0(PLW *wk) {
    PLW *temp_a1;
    PLW *temp_a2;
    u8 *temp_a3;
    u8 *temp_v1;

    temp_a1 = wk->owner;
    temp_a2 = temp_a1->opp;
    wk->routine_1 += 1;
    temp_a3 = temp_a1->unk_3C0;
    if ((u8) wk->unk_021 == 0) {
        *temp_a3 = 0;
    }
    if (wk->unk_14F[2] != 0) {
        temp_a2->shell_cnt -= 1;
        if (temp_a2->shell == wk) {
            temp_a2->shell = 0;
        }
    } else {
        temp_a1->shell_cnt -= 1;
        temp_a1->shell = 0;
    }
    if (wk->hit_flag != HIT_NONE) {
        wk->routine_1 = 2;
        wk->disp_on = 1;
        temp_v1 = temp_a1->cd->anim;
        shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], 0x16);
        return;
    }
    wk->timer = 4;
    wk->disp_on = 1;
    wk->pos_fx_x += wk->vel_x;
}

void pshl25_00_die1();
void pshl25_00_die1(PLW *wk) {
    s16 temp_v1;

    shell_char_move();
    wk->scale_x = (f32) (wk->scale_x - 0.1f);
    wk->scale_y = (f32) (wk->scale_y - 0.1f);
    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->routine_0 += 1;
        wk->routine_1 = 0;
        wk->disp_on = 0;
    }
    wk->pos_fx_x = (s32) (wk->pos_fx_x + wk->vel_x);
}

M2C_UNK shell_char_move();
void pshl25_00_die2();
void pshl25_00_die2(PLW *wk) {
    shell_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->routine_1 = 0;
        wk->disp_on = 0;
    }
}

extern void (*pshl25_01_jmp_tbl__176[])();
void pshl25_01_move();
void pshl25_01_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl25_01_jmp_tbl__176[wk->routine_0]();
}

void pshl25_01_int(PLW *wk);
void pshl25_01_int(PLW *wk) {
    PLW *temp_s0;
    s32 var_v0_2;
    u8 *temp_v1_2;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = 0;
    wk->shl_kaesi_ok = 0;
    wk->shl_golf_ok = 0;
    pshl_tbl_set((s32) wk, 0);
    switch (wk->strength) {
    case 0:
        wk->pos_fx_x = 0x400000;
        break;
    case 1:
        wk->pos_fx_x = 0x500000;
        break;
    case 2:
        wk->pos_fx_x = 0x600000;
        break;
    }
    if (temp_s0->dir == 0) {
        wk->pos_x = temp_s0->pos_x - fptosi((f32) wk->pos_x * temp_s0->scale_x);
    } else {
        wk->pos_x = temp_s0->pos_x + fptosi((f32) wk->pos_x * temp_s0->scale_x);
    }
    wk->pos_y = temp_s0->pos_y;
    temp_v1_2 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1_2[M2C_FIELD(temp_v1_2, s32 *, 8)], wk->strength + 6);
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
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

void pshl25_01_mov();
void pshl25_01_mov(PLW *wk) {
    if (pshl_hit_stop_ck() == 0) {
        if (screen_lr_ck(wk) == 0) {
            wk->routine_0 += 1;
            wk->routine_1 = 0;
            wk->routine_2 = 0;
            wk->step = 0;
        }
        shell_char_move(wk);
        if ((s8) wk->frm_flags < 0) {
            wk->routine_0 += 1;
            wk->routine_1 = 0;
            wk->routine_2 = 0;
            wk->step = 0;
        }
    }
}

extern void (*pshl25_01_die_tbl__206[2])();
void pshl25_01_die();
void pshl25_01_die(PLW *wk) {
    pshl25_01_die_tbl__206[wk->routine_1]();
}

void pshl25_01_die0();
void pshl25_01_die0(s32 a0) {
    void *temp_a1;
    void *temp_v1;

    temp_v1 = M2C_FIELD(a0, void **, 0x18);
    temp_a1 = M2C_FIELD(temp_v1, void **, 0x3B0);
    M2C_FIELD(a0, s8 *, 5) += 1;
    if (M2C_FIELD(a0, s8 *, 0x151) != 0) {
        M2C_FIELD(temp_a1, u8 *, 0x1D6) -= 1;
        if (M2C_FIELD(temp_a1, s32 *, 0x3AC) == a0) {
            ((struct { s8 p[0x3ac]; s32 v; } *)temp_a1)->v = 0;
        }
    } else {
        M2C_FIELD(temp_v1, u8 *, 0x1D6) -= 1;
        ((struct { s8 p[0x3ac]; s32 v; } *)temp_v1)->v = 0;
    }
    shell_char_move(a0, (s32) temp_a1);
}

void pshl25_01_die1();
void pshl25_01_die1(PLW *wk) {
    shell_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->routine_1 = 0;
        wk->disp_on = 0;
    }
}

extern void (*pshl25_02_jmp_tbl__226[])();
void pshl25_02_move();
void pshl25_02_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl25_02_jmp_tbl__226[wk->routine_0]();
}

extern s32 pshl25_02_spd_tbl[];
void pshl25_02_int(PLW *wk);
void pshl25_02_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = 0;
    wk->shl_kaesi_ok = 0;
    wk->shl_golf_ok = 0;
    pshl_tbl_set((s32) wk, 0);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], wk->strength + 3);
    wk->vel_x = pshl25_02_spd_tbl[wk->strength * 2];
    wk->vel_y = pshl25_02_spd_tbl[wk->strength * 2 + 1];
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    if (temp_s0->dir == 0) {
        wk->vel_x = -wk->vel_x;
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
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void pshl25_02_mov();
void pshl25_02_mov(PLW *wk) {
    PLW *temp_s1;

    temp_s1 = wk->owner;
    if (pshl_hit_stop_ck() == 0) {
        wk->pos_fx_x += wk->vel_x;
        wk->pos_fx_y += wk->vel_y;
        if (wk->pos_y < temp_s1->ground_y) {
            wk->disp_on = 0;
            wk->routine_0 += 1;
            wk->routine_1 = 0;
            wk->routine_2 = 0;
            wk->step = 0;
            goto block_9;
        }
        if (screen_lr_ck(wk) == 0) {
            wk->disp_on = 0;
            wk->routine_0 += 1;
            wk->routine_1 = 0;
            wk->routine_2 = 0;
            wk->step = 0;
            goto block_9;
        }
        shell_char_move(wk);
        if ((s8) wk->frm_flags < 0) {
            wk->routine_0 += 1;
            wk->routine_1 = 0;
            wk->routine_2 = 0;
            wk->step = 0;
block_9:;
        }
    }
}

extern void (*pshl25_02_die_tbl__253[2])();
void pshl25_02_die();
void pshl25_02_die(PLW *wk) {
    pshl25_02_die_tbl__253[wk->routine_1]();
}

void pshl25_02_die0();
void pshl25_02_die0(s32 a0) {
    void *temp_a1;
    void *temp_v1;

    temp_v1 = M2C_FIELD(a0, void **, 0x18);
    temp_a1 = M2C_FIELD(temp_v1, void **, 0x3B0);
    M2C_FIELD(a0, s8 *, 5) += 1;
    if (M2C_FIELD(a0, s8 *, 0x151) != 0) {
        M2C_FIELD(temp_a1, u8 *, 0x1D6) -= 1;
        if (M2C_FIELD(temp_a1, s32 *, 0x3AC) == a0) {
            ((struct { s8 p[0x3ac]; s32 v; } *)temp_a1)->v = 0;
        }
    } else {
        M2C_FIELD(temp_v1, u8 *, 0x1D6) -= 1;
        ((struct { s8 p[0x3ac]; s32 v; } *)temp_v1)->v = 0;
    }
    shell_char_move(a0, (s32) temp_a1);
}

void pshl25_02_die1();
void pshl25_02_die1(PLW *wk) {
    shell_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->routine_1 = 0;
        wk->disp_on = 0;
    }
}

extern void (*pshl25_03_jmp_tbl__273[])();
void pshl25_03_move();
void pshl25_03_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl25_03_jmp_tbl__273[wk->routine_0]();
}

void pshl25_03_int(PLW *wk);
void pshl25_03_int(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_s1;
    s32 temp_s1_2;
    s32 temp_s1_3;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    temp_s1 = temp_s0->opp;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = 1;
    wk->shl_kaesi_ok = 1;
    wk->shl_golf_ok = 1;
    wk->vital = 0;
    wk->unk_146 = (s16) wk->vital;
    wk->unk_14A[0] = 1;
    pshl_tbl_set((s32) wk, 0);
    if (temp_s0->dir == 0) {
        temp_s1_2 = temp_s1->pos_x;
        wk->pos_x = temp_s1_2 - fptosi(400.0f * temp_s0->scale_x);
    } else {
        temp_s1_3 = temp_s1->pos_x;
        wk->pos_x = temp_s1_3 + fptosi(400.0f * temp_s0->scale_x);
    }
    wk->pos_y = temp_s0->pos_y;
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], 0xE);
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir ^ 1;
    wk->disp_on = 1;
    wk->timer = 0x1A;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_INVSRCALPHA;
}

extern void (*pshl25_03_mov_tbl__289[])();
void pshl25_03_mov();
void pshl25_03_mov(PLW *wk) {
    pshl25_03_mov_tbl__289[wk->step]();
}

extern s32 scroll_work[];
void pshl25_03_00(PLW *wk);
void pshl25_03_00(PLW *wk) {
    PLW *temp_a1;
    s16 temp_v1;

    temp_a1 = wk->owner;
    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->step += 1;
        wk->timer = 0;
        wk->hit_flag = HIT_NONE;
        shell_char_move(wk);
        return;
    }
    wk->pos_fx_x = scroll_work[0x1];
    if (temp_a1->dir == 0) {
        wk->pos_fx_x -= (wk->timer << 0x14) + 0x900000;
    } else {
        wk->pos_fx_x += (wk->timer << 0x14) + 0x900000;
    }
}

void pshl25_03_01(PLW *wk);
void pshl25_03_01(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_s1;

    temp_s0 = wk->owner;
    temp_s1 = temp_s0->opp;
    shell_char_move(wk);
    if (wk->hit_flag != HIT_NONE) {
        temp_s1->dir = temp_s0->dir;
        temp_s0->unk_18C[1] = 1;
    }
    if (wk->frame->atk_idx == 0) {
        wk->work_status = WORK_STATUS_ACTIVE;
        wk->no_atk_flag = 0;
    }
    if ((wk->timer == 0) && (wk->hit_flag != HIT_NONE)) {
        temp_s1->pos_fx_x = wk->pos_fx_x;
        wk->timer += 1;
        if (wk->dir != 0) {
            temp_s1->pos_x += (s16)(64.0f * temp_s0->scale_x);
        } else {
            temp_s1->pos_x -= (s16)(64.0f * temp_s0->scale_x);
        }
    }
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->vel_x = 0x10000;
        wk->timer = 3;
        wk->frm_03 = 0;
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
        }
    }
}

void pshl25_03_02();
void pshl25_03_02(PLW *wk) {
    PLW *temp_s0;
    s16 temp_v1;
    u8 *temp_v1_2;

    temp_s0 = wk->owner;
    shell_char_move();
    wk->pos_fx_x = (s32) (wk->pos_fx_x + wk->vel_x);
    if (wk->frame->atk_idx == 0) {
        wk->work_status = WORK_STATUS_ACTIVE;
        wk->no_atk_flag = 0;
    }
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        temp_v1 = wk->timer - 1;
        wk->timer = temp_v1;
        if ((s16) temp_v1 == 0) {
            wk->step += 1;
            wk->vel_x = 0x40000;
            if (wk->dir != 0) {
                wk->vel_x = -wk->vel_x;
            }
            temp_v1_2 = temp_s0->cd->anim;
            shell_char_set(wk, &temp_v1_2[M2C_FIELD(temp_v1_2, s32 *, 8)], 0xF);
        }
    }
}

void pshl25_03_03();
void pshl25_03_03(PLW *wk) {
    shell_char_move();
    if (wk->frm_03 != 0) {
        wk->pos_fx_x = (s32) (wk->pos_fx_x + wk->vel_x);
    }
    if (wk->frame->atk_idx == 0) {
        wk->work_status = WORK_STATUS_ACTIVE;
        wk->no_atk_flag = 0;
    }
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->timer = 0x1E;
        wk->vel_x = 0x80000;
        if (wk->dir != 0) {
            wk->vel_x = -wk->vel_x;
        }
    }
}

void pshl25_03_04();
void pshl25_03_04(PLW *wk) {
    s16 temp_v1;

    wk->pos_fx_x = (s32) (wk->pos_fx_x + wk->vel_x);
    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->routine_0 += 1;
        wk->routine_1 = 0;
        wk->step = 0;
        wk->disp_on = 0;
    }
}

extern void (*pshl25_03_die_tbl__353[2])();
void pshl25_03_die();
void pshl25_03_die(PLW *wk) {
    pshl25_03_die_tbl__353[wk->routine_1]();
}

void pshl25_03_die0();
void pshl25_03_die0(s32 a0) {
    void *temp_a1;
    void *temp_v1;

    temp_v1 = M2C_FIELD(a0, void **, 0x18);
    temp_a1 = M2C_FIELD(temp_v1, void **, 0x3B0);
    M2C_FIELD(a0, s8 *, 5) += 1;
    if (M2C_FIELD(a0, s8 *, 0x151) != 0) {
        M2C_FIELD(temp_a1, u8 *, 0x1D6) -= 1;
        if (M2C_FIELD(temp_a1, s32 *, 0x3AC) == a0) {
            ((struct { s8 p[0x3ac]; s32 v; } *)temp_a1)->v = 0;
        }
    } else {
        M2C_FIELD(temp_v1, u8 *, 0x1D6) -= 1;
        ((struct { s8 p[0x3ac]; s32 v; } *)temp_v1)->v = 0;
    }
    shell_char_move(a0, (s32) temp_a1);
}

void pshl25_03_die1();
void pshl25_03_die1(PLW *wk) {
    shell_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->routine_1 = 0;
        wk->disp_on = 0;
    }
}

extern void (*pshl25_04_jmp_tbl__373[])();
void pshl25_04_move();
void pshl25_04_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl25_04_jmp_tbl__373[wk->routine_0]();
}

void pshl25_04_int(PLW *wk);
void pshl25_04_int(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_s1;
    s32 temp_s1_2;
    s32 temp_s1_3;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    temp_s1 = temp_s0->opp;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = 1;
    wk->shl_kaesi_ok = 1;
    wk->shl_golf_ok = 1;
    wk->vital = 0;
    wk->unk_146 = (s16) wk->vital;
    wk->unk_14A[0] = 1;
    pshl_tbl_set((s32) wk, 0);
    if (temp_s0->dir == 0) {
        temp_s1_2 = temp_s1->pos_x;
        wk->pos_x = temp_s1_2 + fptosi(384.0f * temp_s0->scale_x);
    } else {
        temp_s1_3 = temp_s1->pos_x;
        wk->pos_x = temp_s1_3 - fptosi(384.0f * temp_s0->scale_x);
    }
    wk->pos_y = temp_s0->pos_y;
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], 0xD);
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir ^ 1;
    wk->disp_on = 1;
    wk->timer = 0x28;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_INVSRCALPHA;
}

extern void (*pshl25_04_mov_tbl__389[])();
void pshl25_04_mov();
void pshl25_04_mov(PLW *wk) {
    pshl25_04_mov_tbl__389[wk->step]();
}

void pshl25_04_00(PLW *wk);
void pshl25_04_00(PLW *wk) {
    PLW *mwk;
    PLW *em;

    mwk = wk->owner;
    em = mwk->opp;
    if (--wk->timer == 0) {
        wk->step += 1;
        wk->timer = 0;
        wk->hit_flag = HIT_NONE;
        shell_char_move(wk);
        return;
    }
    wk->pos_x = em->pos_x;
    if (mwk->dir == 0) {
        wk->pos_x = wk->pos_x + (s32)(mwk->scale_x * (f32) ((wk->timer * 0xA) + 0x40));
    } else {
        wk->pos_x = wk->pos_x - (s32)(mwk->scale_x * (f32) ((wk->timer * 0xA) + 0x40));
    }
}

void pshl25_04_01(PLW *wk) {
    PLW *mwk = wk->owner;
    PLW *em = mwk->opp;
    s32 d;
    s32 i;
    s16 tbl[13] = { 0, 3, 4, 15, -15, -22, -19, -2, -11, -5, 26, 8, 16 };

    shell_char_move(wk);
    if (wk->hit_flag != HIT_NONE) {
        em->dir = mwk->dir ^ 1;
        mwk->unk_18C[1] = 1;
    }
    if (wk->frame->atk_idx == 0) {
        wk->work_status = WORK_STATUS_ACTIVE;
        wk->no_atk_flag = 0;
    }
    if (wk->timer == 0 && wk->hit_flag != HIT_NONE) {
        em->pos_fx_x = wk->pos_fx_x;
        wk->timer += 1;
        if (wk->dir == 0) {
            d = (s32)(80.0f * mwk->scale_x);
            em->pos_x = em->pos_x + d;
        } else {
            d = (s32)(80.0f * mwk->scale_x);
            em->pos_x = em->pos_x - d;
        }
    }
    i = wk->frm_02;
    if (i != 0) {
        if (wk->dir == 0) {
            wk->pos_x += tbl[(s8)i];
        } else {
            wk->pos_x = wk->pos_x - tbl[(s8)i];
        }
        wk->frm_02 = 0;
    }
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->timer = 0x1E;
        wk->vel_x = 0x80000;
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
        }
    }
}

void pshl25_04_02();
void pshl25_04_02(PLW *wk) {
    s16 temp_v1;

    wk->pos_fx_x = (s32) (wk->pos_fx_x + wk->vel_x);
    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->routine_0 += 1;
        wk->routine_1 = 0;
        wk->step = 0;
        wk->disp_on = 0;
    }
}

extern void (*pshl25_05_jmp_tbl__436[])();
void pshl25_05_move();
void pshl25_05_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl25_05_jmp_tbl__436[wk->routine_0]();
}

void pshl25_05_int(PLW *wk);
void pshl25_05_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;
    u8 temp_v1_2;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = 0;
    wk->shl_kaesi_ok = 0;
    wk->shl_golf_ok = 0;
    wk->vital = (wk->strength * 2) + 3;
    wk->unk_146 = wk->vital;
    pshl_tbl_set((s32) wk, 1);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], wk->strength + 9);
    temp_v1_2 = wk->strength;
    switch (temp_v1_2) {                            /* irregular */
    case 0:
        wk->pos_fx_x = 0x500000;
        wk->timer = 0x28;
block_10:
        break;
    case 1:
        wk->pos_fx_x = 0x500000;
        wk->timer = 0x3C;
        goto block_10;
    case 2:
        wk->pos_fx_x = 0x500000;
        wk->timer = 0x50;
        goto block_10;
    }
    if (temp_s0->dir == 0) {
        wk->pos_x = temp_s0->pos_x - fptosi((f32) wk->pos_x * temp_s0->scale_x);
    } else {
        wk->pos_x = temp_s0->pos_x + fptosi((f32) wk->pos_x * temp_s0->scale_x);
    }
    wk->pos_y = temp_s0->pos_y;
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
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

void pshl25_05_mov(PLW *wk);
void pshl25_05_mov(PLW *wk) {
    PLW *temp_s1;
    s16 temp_v1_3;
    s8 temp_v1;
    s32 temp_v1_2;

    temp_s1 = wk->owner;
    if (pshl_hit_stop_ck() == 0) {
        if (wk->routine_1 != 0) {
            temp_v1 = wk->routine_2;
            if (temp_v1 == 0) {
                wk->routine_2 = temp_v1 + 1;
                *(u8 *)&wk->unk_08F = 8;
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
            if (screen_lr_ck(wk) == 0) {
                wk->routine_0 += 1;
                wk->routine_1 = 0;
                wk->routine_2 = 0;
                wk->step = 0;
                goto block_12;
            }
            shell_char_move(wk);
            temp_v1_3 = wk->timer - 1;
            wk->timer = temp_v1_3;
            if (((s16) temp_v1_3 == 0) || (temp_s1->air_flag != AIR_GROUND)) {
                wk->routine_0 += 1;
                wk->routine_1 = 0;
                wk->routine_2 = 0;
                wk->step = 0;
block_12:;
            }
        }
    }
}

extern void (*pshl25_05_die_tbl__474[2])();
void pshl25_05_die();
void pshl25_05_die(PLW *wk) {
    pshl25_05_die_tbl__474[wk->routine_1]();
}

void pshl25_05_die0(PLW *wk);
void pshl25_05_die0(PLW *wk) {
    PLW *temp_v1;
    PLW *temp_a1;
    u8 *temp_v1_2;

    temp_v1 = wk->owner;
    temp_a1 = temp_v1->opp;
    wk->routine_1 += 1;
    if (wk->unk_14F[2] != 0) {
        temp_a1->shell_cnt -= 1;
        if (temp_a1->shell == wk) {
            temp_a1->shell = 0;
        }
    } else {
        temp_v1->shell_cnt -= 1;
        temp_v1->shell = 0;
    }
    temp_v1_2 = temp_v1->cd->anim;
    shell_char_set(wk, &temp_v1_2[M2C_FIELD(temp_v1_2, s32 *, 8)], 0xC);
}

void pshl25_05_die1();
void pshl25_05_die1(PLW *wk) {
    shell_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->routine_1 = 0;
        wk->disp_on = 0;
    }
}

extern void (*pshl25_06_jmp_tbl__495[])();
void pshl25_06_move();
void pshl25_06_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl25_06_jmp_tbl__495[wk->routine_0]();
}

extern s32 pshl25_06_spd_tbl[];
void pshl25_06_int(PLW *wk);
void pshl25_06_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = 0;
    wk->shl_kaesi_ok = 0;
    wk->shl_golf_ok = 0;
    wk->vital = wk->strength + 3;
    wk->unk_146 = (s16) wk->vital;
    pshl_tbl_set((s32) wk, 1);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], wk->strength + 0x10);
    wk->vel_x = pshl25_06_spd_tbl[wk->strength * 2];
    wk->vel_y = pshl25_06_spd_tbl[wk->strength * 2 + 1];
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    if (temp_s0->dir == 0) {
        wk->vel_x = -wk->vel_x;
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
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void pshl25_06_mov(PLW *wk);
void pshl25_06_mov(PLW *wk) {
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
            wk->pos_fx_y += wk->vel_y;
            if (wk->pos_y < temp_s0->ground_y) {
                wk->disp_on = 0;
                wk->routine_0 += 1;
                wk->routine_1 = 0;
                wk->routine_2 = 0;
                wk->step = 0;
                goto block_13;
            }
            if (screen_lr_ck(wk) == 0) {
                wk->disp_on = 0;
                wk->routine_0 += 1;
                wk->routine_1 = 0;
                wk->routine_2 = 0;
                wk->step = 0;
                goto block_13;
            }
            shell_char_move(wk);
            if ((s8) wk->frm_flags < 0) {
                wk->routine_0 += 1;
                wk->routine_1 = 0;
                wk->routine_2 = 0;
                wk->step = 0;
block_13:;
            }
        }
    }
}

extern void (*pshl25_06_die_tbl__529[2])();
void pshl25_06_die();
void pshl25_06_die(PLW *wk) {
    pshl25_06_die_tbl__529[wk->routine_1]();
}

void pshl25_06_die0();
void pshl25_06_die0(s32 a0) {
    void *temp_a1;
    void *temp_v1;

    temp_v1 = M2C_FIELD(a0, void **, 0x18);
    temp_a1 = M2C_FIELD(temp_v1, void **, 0x3B0);
    M2C_FIELD(a0, s8 *, 5) += 1;
    if (M2C_FIELD(a0, s8 *, 0x151) != 0) {
        M2C_FIELD(temp_a1, u8 *, 0x1D6) -= 1;
        if (M2C_FIELD(temp_a1, s32 *, 0x3AC) == a0) {
            ((struct { s8 p[0x3ac]; s32 v; } *)temp_a1)->v = 0;
        }
    } else {
        M2C_FIELD(temp_v1, u8 *, 0x1D6) -= 1;
        ((struct { s8 p[0x3ac]; s32 v; } *)temp_v1)->v = 0;
    }
    shell_char_move(a0, (s32) temp_a1);
}

void pshl25_06_die1();
void pshl25_06_die1(PLW *wk) {
    shell_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->routine_1 = 0;
        wk->disp_on = 0;
    }
}

extern void (*pshl25_07_jmp_tbl__549[])();
void pshl25_07_move();
void pshl25_07_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl25_07_jmp_tbl__549[wk->routine_0]();
}

void pshl25_07_mov();
extern struct { s32 x, y; } pshl25_07_rate0__557[];
extern struct { s32 x, y; } pshl25_07_rate1__558[];
extern struct { s32 x, y; } pshl25_07_rate2__559[];
void pshl25_07_int(PLW *wk);
void pshl25_07_int(PLW *wk) {
    PLW *temp_s0;
    s16 temp_s2;
    s16 temp_s2_2;
    s16 temp_s2_3;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = 1;
    wk->shl_kaesi_ok = 1;
    wk->shl_golf_ok = 1;
    wk->vital = 0;
    wk->unk_146 = wk->vital;
    pshl_tbl_set((s32) wk, (wk->strength + 2) & 0xFF);
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->scale_x *= 0.6f;
    wk->scale_y *= 0.6f;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    switch ((u8) wk->strength) {
    case 0:
        wk->vel_y = pshl25_07_rate0__557[(u8) wk->unk_021].x;
        wk->acc_y = pshl25_07_rate0__557[(u8) wk->unk_021].y;
        wk->vel_x = 0x20000;
        break;
    case 1:
        wk->vel_y = pshl25_07_rate1__558[(u8) wk->unk_021].x;
        wk->acc_y = pshl25_07_rate1__558[(u8) wk->unk_021].y;
        wk->vel_x = 0x30000;
        break;
    case 2:
        wk->vel_y = pshl25_07_rate2__559[(u8) wk->unk_021].x;
        wk->acc_y = pshl25_07_rate2__559[(u8) wk->unk_021].y;
        wk->vel_x = 0x40000;
        break;
    }
    if (temp_s0->dir == 0) {
        wk->vel_x = -wk->vel_x;
        temp_s2 = temp_s0->pos_x;
        wk->pos_x = temp_s2 - (s32)(72.0f * temp_s0->scale_x);
    } else {
        temp_s2_2 = temp_s0->pos_x;
        wk->pos_x = temp_s2_2 + (s32)(72.0f * temp_s0->scale_x);
    }
    temp_s2_3 = temp_s0->pos_y;
    wk->pos_y = temp_s2_3 + (s32)(64.0f * temp_s0->scale_y);
    wk->disp_on = 1;
    wk->timer = 0x1F;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
    pshl25_07_mov(wk);
}

extern void (*pshl25_07_mov_tbl__573[])();
void pshl25_07_mov(PLW *wk) {
    if (pshl_hit_stop_ck() == 0) {
        pshl25_07_mov_tbl__573[wk->step](wk);
        if (screen_lr_ck(wk) == 0) {
            wk->disp_on = 0;
            wk->routine_0 = ROUTINE_0_DIE;
            wk->routine_1 = 0;
            wk->routine_2 = 0;
            wk->step = 0;
            return;
        }
        shell_char_move(wk);
    }
}

extern s8 pshl25_07_mv0_tbl0__582[];
extern s8 pshl25_07_mv0_tbl1__583[];
extern s8 pshl25_07_mv0_tbl2__584[];
extern s8 pshl25_07_mv0_tbl3__585[];
extern s8 pshl25_07_mv0_tbl4__586[];
extern s8 pshl25_07_mv0_tbl5__587[];
extern s8 pshl25_07_mv0_tbl6__588[];
extern s8 pshl25_07_mv0_tbl7__589[];
extern s8 pshl25_07_mv0_tbl8__590[];
void pshl25_07_mov0(PLW *wk);
void pshl25_07_mov0(PLW *wk) {
    PLW *temp_s0;
    s16 temp_s2;
    s16 temp_v1_2;
    u8 *temp_a3;
    u8 *temp_v1;
    u8 *temp_v1_3;
    u8 temp_a2;
    u8 temp_a2_2;
    u8 temp_a3_2;
    u8 temp_a3_7;

    temp_s0 = wk->owner;
    wk->pos_fx_x += wk->vel_x;
    wk->pos_fx_y += wk->vel_y;
    wk->vel_y += wk->acc_y;
    temp_a3 = temp_s0->cd->anim;
    temp_v1 = &temp_a3[M2C_FIELD(temp_a3, s32 *, 8)];
    if (wk->timer2 >= 0x20) {
        wk->timer2 = 0x1F;
    }
    temp_a2 = wk->strength;
    switch (temp_a2) {                              /* switch 1; irregular */
    case 0:                                         /* switch 1 */
        temp_a3_2 = (u8) wk->unk_021;
        switch (temp_a3_2) {                        /* switch 2; irregular */
        case 0:                                     /* switch 2 */
            if (pshl25_07_mv0_tbl0__582[wk->timer2++] != wk->unk_022) {
                wk->unk_022 = *((s8 *)pshl25_07_mv0_tbl0__582 + wk->timer2);
                shell_char_set(wk, temp_v1, (s32) wk->unk_022);
            }
            break;
        case 1:                                     /* switch 2 */
            if (pshl25_07_mv0_tbl3__585[wk->timer2++] != wk->unk_022) {
                wk->unk_022 = *((s8 *)pshl25_07_mv0_tbl3__585 + wk->timer2);
                shell_char_set(wk, temp_v1, (s32) wk->unk_022);
            }
            break;
        case 2:                                     /* switch 2 */
            if (pshl25_07_mv0_tbl5__587[wk->timer2++] != wk->unk_022) {
                wk->unk_022 = *((s8 *)pshl25_07_mv0_tbl5__587 + wk->timer2);
                shell_char_set(wk, temp_v1, (s32) wk->unk_022);
            }
            break;
        case 3:                                     /* switch 2 */
            if (pshl25_07_mv0_tbl8__590[wk->timer2++] != wk->unk_022) {
                wk->unk_022 = *((s8 *)pshl25_07_mv0_tbl8__590 + wk->timer2);
                shell_char_set(wk, temp_v1, (s32) wk->unk_022);
            }
            break;
        }
        break;
    case 1:                                         /* switch 1 */
        temp_a3_7 = (u8) wk->unk_021;
        switch (temp_a3_7) {                        /* switch 3; irregular */
        case 0:                                     /* switch 3 */
            if (pshl25_07_mv0_tbl0__582[wk->timer2++] != wk->unk_022) {
                wk->unk_022 = *((s8 *)pshl25_07_mv0_tbl0__582 + wk->timer2);
                shell_char_set(wk, temp_v1, (s32) wk->unk_022);
            }
            break;
        case 1:                                     /* switch 3 */
            if (pshl25_07_mv0_tbl2__584[wk->timer2++] != wk->unk_022) {
                wk->unk_022 = *((s8 *)pshl25_07_mv0_tbl2__584 + wk->timer2);
                shell_char_set(wk, temp_v1, (s32) wk->unk_022);
            }
            break;
        case 2:                                     /* switch 3 */
            if (pshl25_07_mv0_tbl4__586[wk->timer2++] != wk->unk_022) {
                wk->unk_022 = *((s8 *)pshl25_07_mv0_tbl4__586 + wk->timer2);
                shell_char_set(wk, temp_v1, (s32) wk->unk_022);
            }
            break;
        case 3:                                     /* switch 3 */
            if (pshl25_07_mv0_tbl6__588[wk->timer2++] != wk->unk_022) {
                wk->unk_022 = *((s8 *)pshl25_07_mv0_tbl6__588 + wk->timer2);
                shell_char_set(wk, temp_v1, (s32) wk->unk_022);
            }
            break;
        case 4:                                     /* switch 3 */
            if (pshl25_07_mv0_tbl8__590[wk->timer2++] != wk->unk_022) {
                wk->unk_022 = *((s8 *)pshl25_07_mv0_tbl8__590 + wk->timer2);
                shell_char_set(wk, temp_v1, (s32) wk->unk_022);
            }
            break;
        }
        break;
    case 2:                                         /* switch 1 */
        temp_a2_2 = (u8) wk->unk_021;
        switch (temp_a2_2) {                        /* switch 4 */
        case 0:                                     /* switch 4 */
            if (pshl25_07_mv0_tbl0__582[wk->timer2++] != wk->unk_022) {
                wk->unk_022 = *((s8 *)pshl25_07_mv0_tbl0__582 + wk->timer2);
                shell_char_set(wk, temp_v1, (s32) wk->unk_022);
            }
            break;
        case 1:                                     /* switch 4 */
            if (pshl25_07_mv0_tbl1__583[wk->timer2++] != wk->unk_022) {
                wk->unk_022 = *((s8 *)pshl25_07_mv0_tbl1__583 + wk->timer2);
                shell_char_set(wk, temp_v1, (s32) wk->unk_022);
            }
            break;
        case 2:                                     /* switch 4 */
            if (pshl25_07_mv0_tbl3__585[wk->timer2++] != wk->unk_022) {
                wk->unk_022 = *((s8 *)pshl25_07_mv0_tbl3__585 + wk->timer2);
                shell_char_set(wk, temp_v1, (s32) wk->unk_022);
            }
            break;
        case 3:                                     /* switch 4 */
            if (pshl25_07_mv0_tbl5__587[wk->timer2++] != wk->unk_022) {
                wk->unk_022 = *((s8 *)pshl25_07_mv0_tbl5__587 + wk->timer2);
                shell_char_set(wk, temp_v1, (s32) wk->unk_022);
            }
            break;
        case 4:                                     /* switch 4 */
            if (pshl25_07_mv0_tbl7__589[wk->timer2++] != wk->unk_022) {
                wk->unk_022 = *((s8 *)pshl25_07_mv0_tbl7__589 + wk->timer2);
                shell_char_set(wk, temp_v1, (s32) wk->unk_022);
            }
            break;
        case 5:                                     /* switch 4 */
            if (pshl25_07_mv0_tbl8__590[wk->timer2++] != wk->unk_022) {
                wk->unk_022 = *((s8 *)pshl25_07_mv0_tbl8__590 + wk->timer2);
                shell_char_set(wk, temp_v1, (s32) wk->unk_022);
            }
            break;
        }
        break;
    }
    temp_v1_2 = wk->timer - 1;
    wk->timer = temp_v1_2;
    if ((s16) temp_v1_2 == 0) {
        wk->step += 1;
        *(V3f *)&wk->scale_x = *(V3f *)&temp_s0->scale_x;
        wk->timer = 0xA;
        temp_s2 = temp_s0->ground_y;
        wk->pos_y = temp_s2 + (s32)(64.0f * temp_s0->scale_y);
        wk->vel_x = 0x70000;
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
        }
        temp_v1_3 = temp_s0->cd->anim;
        shell_char_set(wk, &temp_v1_3[M2C_FIELD(temp_v1_3, s32 *, 8)], wk->strength + 0x13);
    }
}

void pshl25_07_mov1();
void pshl25_07_mov1(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    struct { s8 p[0x3c]; s32 v; } *fa_wk_3C;
    s16 temp_v1;

    fa_wk_3C = (void *)wk;
    fa_wk_1C = (void *)wk;
    fa_wk_3C->v = (s32) (fa_wk_3C->v + wk->vel_x);
    temp_v1 = fa_wk_1C->v - 1;
    fa_wk_1C->v = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->step += 1;
        fa_wk_1C->v = 6;
    }
}

void pshl25_07_mov2();
void pshl25_07_mov2(PLW *wk) {
    s16 temp_v1;

    wk->pos_fx_x = (s32) (wk->pos_fx_x + wk->vel_x);
    wk->scale_x = (f32) (wk->scale_x - 0.1f);
    wk->scale_y = (f32) (wk->scale_y - 0.1f);
    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->routine_0 = ROUTINE_0_DIE;
        wk->routine_1 = 0;
        wk->routine_2 = 0;
        wk->step = 0;
    }
}

void pshl25_ers(PLW *wk) {
    Push_hitck();
}
