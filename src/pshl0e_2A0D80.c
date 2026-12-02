#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef struct { f32 x, y, z; } V3f;
s32 Push_hitck();
void pshl0e_000_ers();

static void pshl0e_000_move();
s32 pshl0e_00_set(PLW *arg0);
s32 pshl0e_00_set(PLW *arg0) {
    PLW *temp_v0;

    if ((temp_v0 = (void *) (Pull_hitck(0, 0x80, 0))) != 0) {
        temp_v0->move = pshl0e_000_move;
        temp_v0->strength = arg0->strength;
        temp_v0->owner = arg0;
        temp_v0->side = arg0->side;
        temp_v0->oricom_timer = arg0->oricom_timer;
        temp_v0->ratio = arg0->ratio;
        temp_v0->pl_slot = arg0->slot;
        temp_v0->is_square = 1;
        temp_v0->char_id = arg0->char_id;
        temp_v0->work_status = WORK_STATUS_ACTIVE;
        temp_v0->obj_prio = 2;
        efct0e_set(temp_v0, 1);
    }
    arg0->shell = temp_v0;
    return (s32) temp_v0;
}

static void pshl0e_es_move();
s32 pshl0e_es_set(PLW *arg0);
s32 pshl0e_es_set(PLW *arg0) {
    PLW *temp_v0;

    if ((temp_v0 = (void *) (Pull_hitck(0, 0x80, 0))) != 0) {
        temp_v0->move = pshl0e_es_move;
        temp_v0->strength = arg0->strength;
        temp_v0->owner = arg0;
        temp_v0->side = arg0->side;
        temp_v0->oricom_timer = arg0->oricom_timer;
        temp_v0->ratio = arg0->ratio;
        temp_v0->pl_slot = arg0->slot;
        temp_v0->is_square = 1;
        temp_v0->char_id = arg0->char_id;
        temp_v0->work_status = WORK_STATUS_ACTIVE;
        temp_v0->obj_prio = 2;
        efct0e_set(temp_v0, 1);
    }
    arg0->shell = temp_v0;
    return (s32) temp_v0;
}

extern void (*pshl0e_000_jmp_tbl__50[])();
static void pshl0e_000_move();
static void pshl0e_000_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl0e_000_jmp_tbl__50[wk->routine_0]();
}

extern void (*pshl0e_es_jmp_tbl__58[])();
static void pshl0e_es_move();
static void pshl0e_es_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl0e_es_jmp_tbl__58[wk->routine_0]();
}

extern void (*pshl0e_000_die_tbl__126[2])();
extern void (*pshl0e_es_die_tbl__152[2])();
extern u8 pshl0e_00_data[];
void pshl0e_000_int(PLW *wk);
void pshl0e_000_int(PLW *wk) {
    PLW *temp_s0;
    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    s32 var_v0;
    u8 *temp_v1_2;
    void *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->dir = temp_s0->dir;
    if (wk->dir != 0) {
        temp_s2 = temp_s0->pos_x;
        wk->pos_x = temp_s2 + (s32)(9.0f * temp_s0->scale_x);
    } else {
        temp_s2_2 = temp_s0->pos_x;
        wk->pos_x = temp_s2_2 - (s32)(9.0f * temp_s0->scale_x);
    }
    var_v0 = (s32)(54.0f * temp_s0->scale_y);
    var_v0 = temp_s0->pos_y + var_v0;
    wk->pos_y = var_v0;
    temp_v1 = (u8 *)pshl0e_00_data + (wk->strength * 8);
    wk->timer = M2C_FIELD(temp_v1, s16 *, 0);
    wk->vital = M2C_FIELD(temp_v1, s16 *, 2);
    wk->vel_x = M2C_FIELD(temp_v1, s32 *, 4);
    if (wk->dir == 0) {
        wk->vel_x = -wk->vel_x;
    }
    temp_s2_3 = temp_s0->pos_y;
    wk->pos_y = temp_s2_3 + (s32)(54.0f * temp_s0->scale_y);
    wk->cd = temp_s0->cd;
    wk->vital = 0;
    wk->unk_146 = wk->vital;
    pshl_tbl_set((s32) wk, 0);
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)&wk->scale_x = *(V3f *)&temp_s0->scale_x;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    temp_v1_2 = temp_s0->cd->anim;
    shell_char_set(wk, (s32 *) &temp_v1_2[M2C_FIELD(temp_v1_2, s32 *, 8)], wk->strength + 3);
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
    wk->unk_154[0] = 1;
    wk->shl_kaesi_ok = 1;
    wk->shl_golf_ok = 1;
    wk->timer2 = 0;
}

extern u8 pshl0e_01_data[];
void pshl0e_es_int(PLW *wk);
void pshl0e_es_int(PLW *wk) {
    PLW *temp_s0;
    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    s32 var_v0;
    u8 *temp_v1_2;
    void *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->dir = temp_s0->dir;
    if (wk->dir != 0) {
        temp_s2 = temp_s0->pos_x;
        wk->pos_x = temp_s2 + (s32)(9.0f * temp_s0->scale_x);
    } else {
        temp_s2_2 = temp_s0->pos_x;
        wk->pos_x = temp_s2_2 - (s32)(9.0f * temp_s0->scale_x);
    }
    var_v0 = (s32)(54.0f * temp_s0->scale_y);
    var_v0 = temp_s0->pos_y + var_v0;
    wk->pos_y = var_v0;
    temp_v1 = (u8 *)pshl0e_01_data + (wk->strength * 8);
    wk->timer = M2C_FIELD(temp_v1, s16 *, 0);
    wk->vital = M2C_FIELD(temp_v1, s16 *, 2);
    wk->vel_x = M2C_FIELD(temp_v1, s32 *, 4);
    if (wk->dir == 0) {
        wk->vel_x = -wk->vel_x;
    }
    temp_s2_3 = temp_s0->pos_y;
    wk->pos_y = temp_s2_3 + (s32)(54.0f * temp_s0->scale_y);
    wk->cd = temp_s0->cd;
    wk->unk_146 = wk->vital;
    pshl_tbl_set((s32) wk, (wk->strength + 3) & 0xFF);
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)&wk->scale_x = *(V3f *)&temp_s0->scale_x;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    temp_v1_2 = temp_s0->cd->anim;
    shell_char_set(wk, (s32 *) &temp_v1_2[M2C_FIELD(temp_v1_2, s32 *, 8)], wk->strength + 0xB);
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
    wk->unk_154[0] = 0;
    wk->shl_kaesi_ok = 0;
    wk->shl_golf_ok = 0;
    wk->timer2 = 0;
}

M2C_UNK shell_char_move();
void pshl0e_000_mov(PLW *wk);
void pshl0e_000_mov(PLW *wk) {
    s16 temp_v1_3;
    s8 temp_v1;
    s32 temp_v1_2;

    if (pshl_hit_stop_ck() != 0) {
        return;
    }

    if (wk->routine_1 != 0) {
        temp_v1 = wk->routine_2;
        if (temp_v1 == 0) {
            wk->routine_2 = temp_v1 + 1;
            (*(&wk->unk_08F + (0))) = 2;
            shell_char_move(wk);
        } else {
            temp_v1_2 = *(u8 *)&wk->unk_08F - 1;
            (*(&wk->unk_08F + (0))) = temp_v1_2;
            if (!(temp_v1_2 & 0xFF)) {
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

    if (screen_lr_ck(wk) == 0) {
        wk->disp_on = 0;
        wk->routine_0 += 1;
        wk->routine_1 = 0;
        wk->routine_2 = 0;
        wk->step = 0;
        wk->timer2 = 1;
        goto block_11;
    }
    temp_v1_3 = wk->timer;
    wk->timer = temp_v1_3 - 1;
    if (temp_v1_3 <= 0) {
        wk->routine_0 += 1;
        wk->routine_1 = 0;
        wk->routine_2 = 0;
        wk->step = 0;
        wk->timer2 = 1;
block_11:;
    }
    shell_char_move(wk);
    wk->pos_fx_x += wk->vel_x;
}

void pshl0e_es_mov(PLW *wk);
void pshl0e_es_mov(PLW *wk) {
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
                    pshl_tbl_set((s32) wk, (wk->strength + 3) & 0xFF);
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
                wk->timer2 = 1;
                goto block_11;
            }
            temp_v1_3 = wk->timer;
            wk->timer = temp_v1_3 - 1;
            if (temp_v1_3 <= 0) {
                wk->routine_0 += 1;
                wk->routine_1 = 0;
                wk->routine_2 = 0;
                wk->step = 0;
                wk->timer2 = 1;
block_11:;
            }
            shell_char_move(wk);
            wk->pos_fx_x += wk->vel_x;
        }
    }
}

void pshl0e_000_die();
void pshl0e_000_die(PLW *wk) {
    pshl0e_000_die_tbl__126[wk->routine_1]();
}

void pshl0e_000_die0(PLW *wk);
void pshl0e_000_die0(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_v1;
    u8 *temp_a0;
    u8 *temp_a1;

    temp_s0 = wk->owner;
    temp_v1 = temp_s0->opp;
    wk->routine_1 += 1;
    if (wk->unk_14F[2] != 0) {
        temp_v1->shell_cnt -= 1;
        if (temp_v1->shell == wk) {
            temp_v1->shell = 0;
        }
    } else {
        temp_s0->shell_cnt -= 1;
        temp_s0->shell = 0;
    }
    wk->is_square = 0;
    temp_a0 = temp_s0->cd->anim;
    temp_a1 = &temp_a0[M2C_FIELD(temp_a0, s32 *, 8)];
    if (wk->timer2 == 0) {
        shell_char_set(wk, temp_a1, 9);
    } else {
        shell_char_set(wk, temp_a1, 0x13);
    }
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->scale_x *= 0.8f;
    wk->scale_y *= 0.8f;
}

void pshl0e_000_die1();
void pshl0e_000_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->routine_1 = 0;
        wk->disp_on = 0;
    }
    shell_char_move();
}

void pshl0e_es_die();
void pshl0e_es_die(PLW *wk) {
    pshl0e_es_die_tbl__152[wk->routine_1]();
}

void pshl0e_es_die0(PLW *wk);
void pshl0e_es_die0(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_v1;
    u8 *temp_a0;
    u8 *temp_a1;

    temp_s0 = wk->owner;
    temp_v1 = temp_s0->opp;
    wk->routine_1 += 1;
    if (wk->unk_14F[2] != 0) {
        temp_v1->shell_cnt -= 1;
        if (temp_v1->shell == wk) {
            temp_v1->shell = 0;
        }
    } else {
        temp_s0->shell_cnt -= 1;
        temp_s0->shell = 0;
    }
    wk->is_square = 0;
    temp_a0 = temp_s0->cd->anim;
    temp_a1 = &temp_a0[M2C_FIELD(temp_a0, s32 *, 8)];
    if (wk->timer2 == 0) {
        shell_char_set(wk, temp_a1, 0xE);
    } else {
        shell_char_set(wk, temp_a1, 0x14);
    }
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
}

void pshl0e_000_ers(PLW *wk) {
    Push_hitck();
}
