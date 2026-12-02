#include "common.h"
#include "plw.h"
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK Push_hitck();
void pshl02_ers();
extern void (*type00_move_jmp_tbl__52[])();
void type00_move_0029C060();
#include "m2c.h"
typedef struct { f32 x, y, z; } V3f;

static void pshl02_move();
s32 pshl02_set();
s32 pshl02_set(PLW *arg0, s32 arg1, s32 arg2) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))pshl02_move;
        temp_v0->owner = arg0;
        temp_v0->char_id = (s8) arg0->char_id;
        temp_v0->pl_slot = (s8) arg0->slot;
        temp_v0->unk_020 = (s8) arg1;
        temp_v0->unk_021 = (s8) arg2;
        temp_v0->is_square = 0;
        arg0->shell_cnt += 1;
        temp_v0->side = (s8) arg0->side;
        temp_v0->oricom_timer = (s16) arg0->oricom_timer;
        temp_v0->strength = (u8) arg0->strength;
        temp_v0->ratio = (u8) arg0->ratio;
        temp_v0->work_status = 1;
        temp_v0->obj_prio = 2;
    }
    arg0->shell = temp_v0;
    return (s32) temp_v0;
}

extern void (*pshl02_move_jmp_tbl__44[2])();
static void pshl02_move();
static void pshl02_move(void *arg0) {
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x18), s8 *, 1) != M2C_FIELD(arg0, s8 *, 1)) {
        Push_hitck();
        return;
    }
    pshl02_move_jmp_tbl__44[M2C_FIELD(arg0, s8 *, 0x20)]();
}

void type00_move_0029C060(void *arg0) {
    type00_move_jmp_tbl__52[M2C_FIELD(arg0, s8 *, 4)]();
}

s32 fptosi(f32);
extern s32 pshl02_00_spd_tbl[];
extern u8 pshl02_00_time_tbl[];
void type00_int_0029C080(PLW *arg0);
void type00_int_0029C080(PLW *arg0) {
    PLW *temp_s0;
    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    s32 var_v0;
    u8 *temp_v1;

    temp_s0 = arg0->owner;
    arg0->routine_0 += 1;
    arg0->cd = temp_s0->cd;
    pshl_tbl_set((s32) arg0, 0);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(arg0, temp_v1 + M2C_FIELD(temp_v1, s32 *, 8), (s32) temp_s0->strength);
    arg0->unk_154[0] = 1;
    arg0->shl_kaesi_ok = 1;
    arg0->shl_golf_ok = 1;
    arg0->disp_flags = 0;
    arg0->color_b_bits = 0x3F800000;
    arg0->color_g_bits = 0x3F800000;
    arg0->color_r_bits = 0x3F800000;
    arg0->alpha = 1.0f;
    *(V3f *)((u8 *)arg0 + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    arg0->unk_0A5[0] = 1;
    arg0->disp_prio = temp_s0->disp_prio;
    arg0->dir = temp_s0->dir;
    arg0->vel_x = pshl02_00_spd_tbl[arg0->strength];
    arg0->acc_x = 0;
    if (temp_s0->dir != 0) {
        arg0->vel_x = -arg0->vel_x;
    }
    if (temp_s0->dir == 0) {
        temp_s2 = temp_s0->pos_x;
        arg0->pos_x = temp_s2 - fptosi(88.0f * temp_s0->scale_x);
    } else {
        temp_s2_2 = temp_s0->pos_x;
        arg0->pos_x = temp_s2_2 + fptosi(88.0f * temp_s0->scale_x);
    }
    temp_s2_3 = temp_s0->pos_y;
    arg0->pos_y = temp_s2_3 + fptosi(56.0f * temp_s0->scale_y);
    arg0->timer = (s16) *((u8 *)pshl02_00_time_tbl + arg0->strength);
    arg0->disp_on = 1;
    arg0->unk_0A8[1] = 0x10;
    arg0->unk_0A8[0] = 0x10;
    arg0->unk_0A8[3] = 0x10;
    arg0->unk_0A8[2] = 0x10;
    arg0->blend_src = 4;
    arg0->blend_dst = 1;
    arg0->timer2 = 0;
}

M2C_UNK shell_char_move();
void type00_mov_0029C230();
void type00_mov_0029C230(PLW *arg0) {
    s16 temp_a0;

    shell_char_move();
    pl_rate_add_x(arg0);
    if (screen_lr_ck(arg0) == 0) {
        arg0->routine_0 += 1;
        arg0->disp_on = 0;
        arg0->work_status = 2;
        goto block_4;
    }
    temp_a0 = arg0->timer;
    arg0->timer = temp_a0 - 1;
    if (temp_a0 == 0) {
        arg0->routine_0 += 1;
        arg0->timer2 = 1;
        arg0->work_status = 2;
block_4:;
    }
}

extern void (*pshl02_00_die_tbl__76[2])();
void type00_die();
void type00_die(void *arg0) {
    pshl02_00_die_tbl__76[M2C_FIELD(arg0, s8 *, 5)]();
}

void type00_die_int(PLW *arg0);
void type00_die_int(PLW *arg0) {
    PLW *temp_v1;
    PLW *temp_a1;
    u8 *temp_a1_2;
    u8 *temp_a1_3;

    temp_v1 = arg0->owner;
    temp_a1 = temp_v1->opp;
    arg0->routine_1 += 1;
    if (arg0->unk_14F[2] != 0) {
        temp_a1->shell_cnt -= 1;
        if (temp_a1->shell == arg0) {
            temp_a1->shell = 0;
        }
    } else {
        temp_v1->shell_cnt -= 1;
        temp_v1->shell = 0;
    }
    temp_a1_2 = temp_v1->cd->anim;
    temp_a1_3 = temp_a1_2 + M2C_FIELD(temp_a1_2, s32 *, 8);
    if (arg0->timer2 == 0) {
        shell_char_set(arg0, temp_a1_3, 3);
        return;
    }
    shell_char_set(arg0, temp_a1_3, 5);
}

M2C_UNK shell_char_move();
void type00_die_mov();
void type00_die_mov(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xB3) < 0) {
        M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
        M2C_FIELD(arg0, s8 *, 5) = 0;
        M2C_FIELD(arg0, s8 *, 2) = 0;
    }
    shell_char_move();
}

extern void (*type01_move_jmp_tbl__100[])();
void type01_move_0029C3B0();
void type01_move_0029C3B0(void *arg0) {
    type01_move_jmp_tbl__100[M2C_FIELD(arg0, s8 *, 4)]();
}

void type01_mov_0029C4C0(PLW *arg0, s32 unused_a1, s8 unused_a2, s32 unused_a3);
void type01_int_0029C3D0(PLW *arg0);
void type01_int_0029C3D0(PLW *arg0) {
    PLW *temp_s0;
    s8 temp_a2;
    u8 *temp_v1;

    temp_s0 = arg0->owner;
    arg0->routine_0 += 1;
    arg0->cd = temp_s0->cd;
    arg0->unk_146 = 0;
    arg0->vital = 0;
    pshl_tbl_set((s32) arg0, 0);
    arg0->unk_154[0] = 0;
    arg0->shl_kaesi_ok = 0;
    arg0->shl_golf_ok = 0;
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(arg0, temp_v1 + M2C_FIELD(temp_v1, s32 *, 8), 4);
    arg0->unk_0A5[0] = 1;
    arg0->disp_prio = temp_s0->disp_prio;
    temp_a2 = temp_s0->dir;
    arg0->dir = temp_a2;
    arg0->disp_flags = 0;
    arg0->color_b_bits = 0x3F800000;
    arg0->color_g_bits = 0x3F800000;
    arg0->color_r_bits = 0x3F800000;
    arg0->alpha = 1.0f;
    *(V3f *)((u8 *)arg0 + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    arg0->disp_on = 1;
    arg0->unk_0A8[1] = 0;
    arg0->unk_0A8[0] = 0;
    arg0->unk_0A8[3] = 0;
    arg0->unk_0A8[2] = 0;
    arg0->blend_src = 4;
    arg0->blend_dst = 1;
    arg0->timer = 6;
    type01_mov_0029C4C0(arg0, 0x3F800000, temp_a2, 1);
}

void type01_mov_0029C4C0(PLW *arg0, s32 unused_a1, s8 unused_a2, s32 unused_a3) {
    s16 temp_a2;
    s16 temp_s2;
    s16 temp_s2_2;
    s16 temp_s2_3;
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 0x18);
    if ((M2C_FIELD(temp_s0, s8 *, 4) != 1) || (M2C_FIELD(temp_s0, s8 *, 5) != 0) || (M2C_FIELD(temp_s0, s8 *, 6) != 8)) {
        M2C_FIELD(arg0, s8 *, 2) = 0;
        M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
        M2C_FIELD(arg0, s8 *, 0) = 2;
        return;
    }
    temp_a2 = M2C_FIELD(arg0, s16 *, 0x1C);
    M2C_FIELD(arg0, s16 *, 0x1C) = (s16) (temp_a2 - 1);
    if (temp_a2 == 0) {
        M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
        M2C_FIELD(arg0, s8 *, 2) = 0;
        M2C_FIELD(arg0, s8 *, 0) = 2;
        return;
    }
    if (M2C_FIELD(temp_s0, s8 *, 0xA4) == 0) {
        temp_s2 = M2C_FIELD(temp_s0, s16 *, 0x3E);
        M2C_FIELD(arg0, s16 *, 0x3E) = temp_s2 - (s16)(72.0f * M2C_FIELD(temp_s0, f32 *, 0x48));
    } else {
        temp_s2_2 = M2C_FIELD(temp_s0, s16 *, 0x3E);
        M2C_FIELD(arg0, s16 *, 0x3E) = temp_s2_2 + (s16)(72.0f * M2C_FIELD(temp_s0, f32 *, 0x48));
    }
    temp_s2_3 = M2C_FIELD(temp_s0, s16 *, 0x42);
    M2C_FIELD(arg0, s16 *, 0x42) = (s16) (temp_s2_3 + (s16)(58.0f * M2C_FIELD(temp_s0, f32 *, 0x4C)));
}

void pshl02_die();
void pshl02_die(void *arg0) {
    void *temp_a1;

    temp_a1 = M2C_FIELD(arg0, void **, 0x18);
    M2C_FIELD(arg0, s8 *, 4) += 1;
    M2C_FIELD(temp_a1, u8 *, 0x1D6) -= 1;
    M2C_FIELD(arg0, s8 *, 2) = 0;
}

void pshl02_ers(void *arg0) {
    M2C_FIELD(arg0, s8 *, 2) = 0;
    Push_hitck();
}
