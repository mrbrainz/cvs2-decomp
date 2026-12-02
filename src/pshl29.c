#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef struct { f32 x, y, z; } V3f;
extern void (*type00_move_jmp_tbl__52_003952C0[])();
void type00_move_002B77D0();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK Push_hitck();
void pshl29_ers();

static void pshl29_move();
void pshl29_set(void *arg0, s8 arg1, s8 arg2);
void pshl29_set(void *arg0, s8 arg1, s8 arg2) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, void (**)(), 0x10) = pshl29_move;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg1;
        M2C_FIELD(temp_v0, s8 *, 0x21) = arg2;
        M2C_FIELD(temp_v0, u8 *, 0x142) = (u8) M2C_FIELD(arg0, u8 *, 0x142);
        M2C_FIELD(temp_v0, u8 *, 0x15C) = (u8) M2C_FIELD(arg0, u8 *, 0x15C);
        M2C_FIELD(temp_v0, s8 *, 0xAF) = (s8) M2C_FIELD(arg0, s8 *, 0xAF);
        M2C_FIELD(temp_v0, s16 *, 0x15A) = (s16) M2C_FIELD(arg0, s16 *, 0x15A);
        M2C_FIELD(arg0, u8 *, 0x1D6) += 1;
        M2C_FIELD(temp_v0, s8 *, 0x24) = 2;
    }
    M2C_FIELD(arg0, void **, 0x3AC) = temp_v0;
}

extern void (*pshl29_move_jmp_tbl__44[])();
static void pshl29_move();
static void pshl29_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl29_move_jmp_tbl__44[wk->unk_020]();
}

void type00_move_002B77D0(PLW *wk) {
    type00_move_jmp_tbl__52_003952C0[wk->routine_0]();
}

extern u8 reppu_rate_tbl__57[];
void type00_int_002B77F0(PLW *wk);
void type00_int_002B77F0(PLW *wk) {
    PLW *temp_s0;
    s32 temp_s2;
    s32 temp_s2_2;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->disp_on = 1;
    wk->cd = temp_s0->cd;
    wk->unk_146 = 0;
    wk->vital = 0;
    pshl_tbl_set((s32) wk, 0);
    wk->unk_154[0] = 1;
    wk->shl_kaesi_ok = 1;
    wk->shl_golf_ok = 1;
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], (s32) temp_s0->strength);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    if (wk->strength == 2) {
        wk->scale_z = 1.0f;
        wk->scale_y = 1.0f;
        wk->scale_x = 1.0f;
    } else {
        wk->scale_z = 0.7f;
        wk->scale_y = 0.7f;
        wk->scale_x = 0.7f;
    }
    wk->vel_x = *(s32 *)(reppu_rate_tbl__57 + (wk->strength * 4));
    wk->acc_x = 0;
    if (wk->dir != 0) {
        wk->vel_x = -wk->vel_x;
        wk->acc_x = -wk->acc_x;
    }
    if (wk->dir == 0) {
        temp_s2 = temp_s0->pos_x;
        wk->pos_x = temp_s2 - (s16)(64.0f * temp_s0->scale_x);
    } else {
        temp_s2_2 = temp_s0->pos_x;
        wk->pos_x = temp_s2_2 + (s16)(64.0f * temp_s0->scale_x);
    }
    wk->pos_y = temp_s0->pos_y;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void type00_mov_002B79A0(PLW *wk) {
    if (pshl_hit_stop_ck() == 0) {
        pl_rate_add_x(wk);
        shell_char_move(wk);
        if (screen_lr_ck(wk) == 0) {
            wk->routine_0 += 1;
            wk->work_status = WORK_STATUS_HIT;
            return;
        }
    }
}


extern void (*type01_move_jmp_tbl__81[])();
void type01_move_002B7A00();
void type01_move_002B7A00(PLW *wk) {
    type01_move_jmp_tbl__81[wk->routine_0]();
}

void type01_int_002B7A20(PLW *wk);
void type01_int_002B7A20(PLW *wk) {
    PLW *temp_s0;
    s32 temp_s2;
    s32 temp_s2_2;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->disp_on = 1;
    wk->cd = temp_s0->cd;
    wk->unk_146 = 0;
    wk->vital = 0;
    pshl_tbl_set((s32) wk, 0);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], 3);
    wk->unk_154[0] = 0;
    wk->shl_kaesi_ok = 0;
    wk->shl_golf_ok = 0;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    if (wk->dir == 0) {
        temp_s2 = temp_s0->pos_x;
        wk->pos_x = temp_s2 - (s32)(56.0f * temp_s0->scale_x);
    } else {
        temp_s2_2 = temp_s0->pos_x;
        wk->pos_x = temp_s2_2 + (s32)(56.0f * temp_s0->scale_x);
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
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    (*(&wk->pal_id + (1))) = 4;
    (*(&wk->pal_id + (2))) = 1;
    wk->timer = 0x1A;
}

void type01_mov_002B7B70();
void type01_mov_002B7B70(PLW *wk) {
    PLW *temp_s1;
    s16 temp_v1;
    u8 *temp_s2;

    temp_s1 = wk->owner;
    temp_s2 = temp_s1->unk_3C0;
    if ((pshl_hit_stop_ck() == 0) && ((shell_char_move(wk), (M2C_FIELD(temp_s2, u8 *, 6) == 1)) || (temp_v1 = wk->timer - 1, wk->timer = temp_v1, ((s16) temp_v1 == 0)) || ((u8) temp_s1->unk_190[2] != 0))) {
        wk->routine_0 += 1;
        wk->work_status = WORK_STATUS_HIT;
    }
}

extern void (*type02_move_jmp_tbl__106[])();
void type02_move_002B7C10();
void type02_move_002B7C10(PLW *wk) {
    type02_move_jmp_tbl__106[wk->routine_0]();
}

s32 fptosi(f32);
void type02_int_002B7C30(PLW *wk);
void type02_int_002B7C30(PLW *wk) {
    PLW *temp_s0;
    s32 temp_s2;
    s32 temp_s2_2;
    u8 *temp_a0;
    u8 *temp_a1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->disp_on = 1;
    wk->cd = temp_s0->cd;
    wk->unk_146 = 0;
    wk->vital = 0;
    pshl_tbl_set((s32) wk, 0);
    temp_a0 = temp_s0->cd->anim;
    temp_a1 = &temp_a0[M2C_FIELD(temp_a0, s32 *, 8)];
    if ((u8) wk->unk_021 == 0) {
        shell_char_set(wk, temp_a1, wk->strength + 4);
    } else {
        shell_char_set(wk, temp_a1, wk->strength + 7);
    }
    wk->unk_154[0] = 0;
    wk->shl_kaesi_ok = 0;
    wk->shl_golf_ok = 0;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    if (temp_s0->dir == 0) {
        temp_s2 = temp_s0->pos_x;
        wk->pos_x = temp_s2 - fptosi(12.0f * temp_s0->scale_x);
    } else {
        temp_s2_2 = temp_s0->pos_x;
        wk->pos_x = temp_s2_2 + fptosi(12.0f * temp_s0->scale_x);
    }
    wk->pos_y = temp_s0->pos_y;
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
    wk->timer = 4;
}

void type02_mov_002B7DB0();
void type02_mov_002B7DB0(PLW *wk) {
    PLW *temp_s1;
    s16 temp_a0;
    u8 *temp_s2;

    temp_s1 = wk->owner;
    temp_s2 = temp_s1->unk_3C0;
    if (pshl_hit_stop_ck() == 0) {
        if (M2C_FIELD(temp_s2, u8 *, 5) != 0) {
            wk->routine_0 += 1;
            wk->disp_on = 0;
            wk->work_status = WORK_STATUS_HIT;
            goto block_9;
        }
        temp_a0 = wk->timer;
        wk->timer = temp_a0 - 1;
        if (temp_a0 == 0) {
            wk->routine_0 += 1;
            wk->work_status = WORK_STATUS_HIT;
            goto block_9;
        }
        if ((temp_s1->routine_0 != ROUTINE_0_MOVE) || (temp_s1->routine_1 != 0) || (temp_s1->routine_2 != 8)) {
            wk->routine_0 += 1;
            wk->work_status = WORK_STATUS_HIT;
block_9:;
        }
    }
}

extern void (*type03_move_jmp_tbl__136[])();
void type03_move_002B7E90();
void type03_move_002B7E90(PLW *wk) {
    type03_move_jmp_tbl__136[wk->routine_0]();
}

void type03_int_002B7EB0(PLW *wk);
void type03_int_002B7EB0(PLW *wk) {
    PLW *temp_s0;
    s32 temp_s2;
    s32 temp_s2_2;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->disp_on = 1;
    wk->cd = temp_s0->cd;
    wk->unk_146 = 0;
    wk->vital = 0;
    pshl_tbl_set((s32) wk, 0);
    wk->vital = 0xFF;
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], 0xA);
    wk->unk_154[0] = 0;
    wk->shl_kaesi_ok = 0;
    wk->shl_golf_ok = 0;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    if (temp_s0->dir == 0) {
        temp_s2 = temp_s0->pos_x;
        wk->pos_x = temp_s2 - fptosi(12.0f * temp_s0->scale_x);
    } else {
        temp_s2_2 = temp_s0->pos_x;
        wk->pos_x = temp_s2_2 + fptosi(12.0f * temp_s0->scale_x);
    }
    wk->pos_y = temp_s0->pos_y;
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
    wk->timer = 4;
}

void type03_mov_002B8010(PLW *wk);
void type03_mov_002B8010(PLW *wk) {
    PLW *temp_s0;
    s32 temp_s2_2;
    s32 temp_s2_3;
    u8 *temp_s2;

    temp_s0 = wk->owner;
    temp_s2 = temp_s0->unk_3C0;
    if (pshl_hit_stop_ck() == 0) {
        if (M2C_FIELD(temp_s2, u8 *, 5) != 0) {
            wk->routine_0 += 1;
            wk->disp_on = 0;
            wk->work_status = WORK_STATUS_HIT;
        } else if ((temp_s0->routine_0 != ROUTINE_0_MOVE) || (temp_s0->routine_1 != 0) || (temp_s0->routine_2 != 8)) {
            wk->routine_0 += 1;
            wk->work_status = WORK_STATUS_HIT;
        } else if (wk->routine_1 != 0) {
            wk->work_status = WORK_STATUS_ACTIVE;
            wk->vital = 0xFF;
            wk->routine_1 = 0;
        }
        if (temp_s0->dir == 0) {
            temp_s2_2 = temp_s0->pos_x;
            wk->pos_x = temp_s2_2 - (s16)(12.0f * temp_s0->scale_x);
        } else {
            temp_s2_3 = temp_s0->pos_x;
            wk->pos_x = temp_s2_3 + (s16)(12.0f * temp_s0->scale_x);
        }
        wk->pos_y = temp_s0->pos_y;
    }
}

M2C_UNK ef_delshl29_set(PLW *);
extern s8 die_type_tbl__168[4];
void pshl29_die(PLW *wk);
void pshl29_die(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_s1;
    s8 temp_a1;

    temp_s0 = wk->owner;
    temp_s1 = temp_s0->opp;
    wk->routine_0 += 1;
    if ((wk->hit_flag != HIT_NONE) || (wk->disp_on == 0)) {
        temp_a1 = wk->unk_020;
        if (die_type_tbl__168[temp_a1] != -1) {
            ef_delshl29_set(wk);
        }
    }
    if (wk->unk_14F[2] != 0) {
        temp_s1->shell_cnt -= 1;
        if (temp_s1->shell == wk) {
            temp_s1->shell = 0;
        }
    } else {
        temp_s0->shell_cnt -= 1;
        temp_s0->shell = 0;
    }
}

void pshl29_ers(PLW *wk) {
    wk->disp_on = 0;
    Push_hitck();
}
