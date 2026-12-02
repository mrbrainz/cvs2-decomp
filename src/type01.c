#include "common.h"
#include "plw.h"
extern void (*type00_move_jmp_tbl__52_003948E0[])();
void type00_move_002A6A60();
#include "m2c.h"
typedef struct { f32 x, y, z; } V3f;
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK Push_hitck();
void pshl16_ers();

static void pshl16_move();
s32 pshl16_set();
s32 pshl16_set(PLW *arg0, s32 arg1, s32 arg2) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))pshl16_move;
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
        temp_v0->work_status = 1;
        temp_v0->obj_prio = 2;
        arg0->shell_cnt += 1;
    }
    arg0->shell = temp_v0;
    return (s32) temp_v0;
}

extern void (*pshl16_move_jmp_tbl__44[])();
static void pshl16_move();
static void pshl16_move(void *arg0) {
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x18), s8 *, 1) != M2C_FIELD(arg0, s8 *, 1)) {
        Push_hitck();
        return;
    }
    pshl16_move_jmp_tbl__44[M2C_FIELD(arg0, s8 *, 0x20)]();
}

void type00_move_002A6A60(void *arg0) {
    type00_move_jmp_tbl__52_003948E0[M2C_FIELD(arg0, s8 *, 4)]();
}

extern struct { s32 x, y; } ty00_rate_t[];
void type00_int_002A6A80(PLW *arg0);
void type00_int_002A6A80(PLW *arg0) {
    PLW *temp_s0;
    s16 temp_s2;
    s32 var_v0;
    u8 *temp_v1;

    temp_s0 = arg0->owner;
    arg0->routine_0 += 1;
    arg0->cd = temp_s0->cd;
    arg0->unk_154[0] = 1;
    arg0->shl_kaesi_ok = 1;
    arg0->shl_golf_ok = 1;
    pshl_tbl_set((s32) arg0, 0);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(arg0, temp_v1 + M2C_FIELD(temp_v1, s32 *, 8), (s32) temp_s0->strength);
    arg0->dir = temp_s0->dir;
    arg0->vel_x = ty00_rate_t[arg0->strength].x;
    arg0->acc_x = 0;
    arg0->vel_y = ty00_rate_t[arg0->strength].y;
    arg0->acc_y = 0;
    if (arg0->dir != 0) {
        arg0->vel_x = -arg0->vel_x;
        arg0->acc_x = -arg0->acc_x;
    }
    if (temp_s0->dir == 0) {
        var_v0 = (s32)((f32) temp_s0->pos_x - (89.0f * temp_s0->scale_x));
    } else {
        var_v0 = (s32)((f32) temp_s0->pos_x + (89.0f * temp_s0->scale_x));
    }
    arg0->pos_x = (s16) var_v0;
    temp_s2 = temp_s0->pos_y;
    arg0->pos_y = temp_s2 + (s32)(54.0f * temp_s0->scale_y);
    arg0->disp_flags = 0;
    arg0->color_b_bits = 0x3F800000;
    arg0->color_g_bits = 0x3F800000;
    arg0->color_r_bits = 0x3F800000;
    arg0->alpha = 1.0f;
    *(V3f *)((u8 *)arg0 + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    arg0->unk_0A5[0] = 1;
    arg0->disp_prio = temp_s0->disp_prio;
    arg0->disp_on = 1;
    arg0->unk_0A8[1] = 0x10;
    arg0->unk_0A8[0] = 0x10;
    arg0->unk_0A8[3] = 0x10;
    arg0->unk_0A8[2] = 0x10;
    arg0->blend_src = 4;
    arg0->blend_dst = 1;
}

M2C_UNK shell_char_move();
void type00_mov_002A6C60();
void type00_mov_002A6C60(PLW *arg0) {
    PLW *temp_s1;

    temp_s1 = arg0->owner;
    if (pshl_hit_stop_ck() == 0) {
        pl_rate_add(arg0);
        shell_char_move(arg0);
        if (screen_lr_ck(arg0) == 0) {
            arg0->routine_0 += 1;
            arg0->disp_on = 0;
            arg0->work_status = 2;
            return;
        }
        if (arg0->pos_y <= temp_s1->ground_y) {
            arg0->routine_0 += 1;
            arg0->work_status = 2;
            pl_setoff_sd(arg0);
        }
    }
}

extern void (*type01_move_jmp_tbl__78[])();
void type01_move_002A6D10();
void type01_move_002A6D10(void *arg0) {
    type01_move_jmp_tbl__78[M2C_FIELD(arg0, s8 *, 4)]();
}

s32 fptosi(f32);
extern s32 ty01_rate_t[];
void type01_int_002A6D30(PLW *arg0);
void type01_int_002A6D30(PLW *arg0) {
    PLW *temp_s0;
    s32 var_v0;
    u8 *temp_v1;

    temp_s0 = arg0->owner;
    arg0->routine_0 += 1;
    arg0->cd = temp_s0->cd;
    arg0->unk_154[0] = 1;
    arg0->shl_kaesi_ok = 1;
    arg0->shl_golf_ok = 1;
    pshl_tbl_set((s32) arg0, 0);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(arg0, temp_v1 + M2C_FIELD(temp_v1, s32 *, 8), temp_s0->strength + 3);
    arg0->dir = temp_s0->dir;
    arg0->vel_x = ty01_rate_t[arg0->strength];
    arg0->acc_x = 0;
    if (arg0->dir != 0) {
        arg0->vel_x = -arg0->vel_x;
        arg0->acc_x = -arg0->acc_x;
    }
    if (arg0->dir == 0) {
        var_v0 = fptosi((f32) temp_s0->pos_x - (56.0f * temp_s0->scale_x));
    } else {
        var_v0 = fptosi((f32) temp_s0->pos_x + (56.0f * temp_s0->scale_x));
    }
    arg0->pos_x = (s16) var_v0;
    arg0->pos_y = temp_s0->pos_y;
    arg0->disp_flags = 0;
    arg0->color_b_bits = 0x3F800000;
    arg0->color_g_bits = 0x3F800000;
    arg0->color_r_bits = 0x3F800000;
    arg0->alpha = 1.0f;
    *(V3f *)((u8 *)arg0 + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    arg0->unk_0A5[0] = 1;
    arg0->disp_prio = temp_s0->disp_prio;
    arg0->disp_on = 1;
    arg0->unk_0A8[1] = 0x10;
    arg0->unk_0A8[0] = 0x10;
    arg0->unk_0A8[3] = 0x10;
    arg0->unk_0A8[2] = 0x10;
    arg0->blend_src = 4;
    arg0->blend_dst = 1;
}

M2C_UNK shell_char_move();
extern u8 pl_init_pos_tbl[];
void type01_mov_002A6ED0(PLW *arg0);
void type01_mov_002A6ED0(PLW *arg0) {
    PLW *temp_s0;
    PLW *temp_s2;
    u8 var_a3;

    temp_s0 = arg0->owner;
    temp_s2 = temp_s0->opp;
    if (pshl_hit_stop_ck() == 0) {
        pl_rate_add_x(arg0);
        shell_char_move(arg0);
        if (screen_lr_ck(arg0) == 0) {
            arg0->routine_0 += 1;
            arg0->disp_on = 0;
            arg0->work_status = 2;
            return;
        }
        if ((u8) arg0->unk_021 == 1) {
            var_a3 = 0;
            if (temp_s0->slot == 0) {
                if (*(s32 *)(pl_init_pos_tbl + (temp_s2->slot * 0xC)) < arg0->pos_fx_x) {
                    var_a3 = 1;
                }
            } else {
                if (*(s32 *)(pl_init_pos_tbl + (temp_s2->slot * 0xC)) > arg0->pos_fx_x) {
                    var_a3 = 1;
                }
            }
            if (var_a3) {
                arg0->routine_0 += 1;
                cam_shake_set(3U);
                temp_s0->timer2 = 1;
            }
        }
    }
}

extern void (*type01_die_tbl__113[2])();
void type01_die_002A7000();
void type01_die_002A7000(void *arg0) {
    type01_die_tbl__113[M2C_FIELD(arg0, s8 *, 5)]();
}

void type01_die0(PLW *arg0) {
    PLW *temp_v1;
    PLW *temp_a1;
    u8 *temp_a0;
    u8 *temp_a1_2;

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
    temp_a0 = temp_v1->cd->anim;
    temp_a1_2 = temp_a0 + M2C_FIELD(temp_a0, s32 *, 8);
    if (arg0->unk_020 == 0) {
        shell_char_set(arg0, temp_a1_2, 0xE);
        arg0->scale_x *= 0.8f;
        arg0->scale_y *= 0.8f;
        return;
    }
    shell_char_set(arg0, temp_a1_2, 0xD);
}


void type01_die1();
void type01_die1(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xB3) < 0) {
        M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
        M2C_FIELD(arg0, s8 *, 5) = 0;
    }
    shell_char_move();
}

extern void (*type02_move_jmp_tbl__139[])();
void type02_move_002A7120();
void type02_move_002A7120(void *arg0) {
    type02_move_jmp_tbl__139[M2C_FIELD(arg0, s8 *, 4)]();
}

void type02_int_002A7140(PLW *arg0);
void type02_int_002A7140(PLW *arg0) {
    PLW *temp_s0;
    s32 var_v0;
    u8 *temp_v1;

    temp_s0 = arg0->owner;
    arg0->routine_0 += 1;
    arg0->cd = temp_s0->cd;
    arg0->unk_154[0] = 0;
    arg0->shl_kaesi_ok = 0;
    arg0->shl_golf_ok = 0;
    pshl_tbl_set((s32) arg0, 0);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(arg0, temp_v1 + M2C_FIELD(temp_v1, s32 *, 8), 6);
    arg0->dir = temp_s0->dir;
    arg0->vel_x = 0;
    arg0->acc_x = 0;
    arg0->vel_y = 0;
    arg0->acc_y = 0;
    if (arg0->dir == 0) {
        var_v0 = fptosi((f32) temp_s0->pos_x - (56.0f * temp_s0->scale_x));
    } else {
        var_v0 = fptosi((f32) temp_s0->pos_x + (56.0f * temp_s0->scale_x));
    }
    arg0->pos_x = (s16) var_v0;
    arg0->pos_y = temp_s0->pos_y;
    arg0->disp_flags = 0;
    arg0->color_b_bits = 0x3F800000;
    arg0->color_g_bits = 0x3F800000;
    arg0->color_r_bits = 0x3F800000;
    arg0->alpha = 1.0f;
    *(V3f *)((u8 *)arg0 + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    arg0->unk_0A5[0] = 1;
    arg0->disp_prio = temp_s0->disp_prio;
    arg0->disp_on = 1;
    arg0->unk_0A8[1] = 0x10;
    arg0->unk_0A8[0] = 0x10;
    arg0->unk_0A8[3] = 0x10;
    arg0->unk_0A8[2] = 0x10;
    arg0->blend_src = 4;
    arg0->blend_dst = 1;
}

void type02_mov_002A72A0();
void type02_mov_002A72A0(void *arg0) {
    u8 temp_v1;
    void *temp_s1;

    temp_s1 = M2C_FIELD(arg0, void **, 0x18);
    if (pshl_hit_stop_ck() == 0) {
        shell_char_move(arg0);
        if (M2C_FIELD(temp_s1, u8 *, 0x3C2) != 0) {
            M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
            M2C_FIELD(arg0, s8 *, 2) = 0;
            M2C_FIELD(arg0, s8 *, 0) = 2;
            return;
        }
        temp_v1 = M2C_FIELD(arg0, u8 *, 0x21);
        switch (temp_v1) {                          /* irregular */
        case 0:
            if ((M2C_FIELD(temp_s1, s8 *, 4) != 1) || (M2C_FIELD(temp_s1, s8 *, 5) != 0) || (M2C_FIELD(temp_s1, s8 *, 6) != 7)) {
                M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
                M2C_FIELD(arg0, s8 *, 0) = 2;
                return;
            }
            break;
        case 1:
            if ((M2C_FIELD(temp_s1, s8 *, 4) != 1) || (M2C_FIELD(temp_s1, s8 *, 5) != 7)) {
                M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
            }
            break;
        }
    }
}

extern void (*type03_move_jmp_tbl__170[])();
void type03_move_002A7390();
void type03_move_002A7390(void *arg0) {
    type03_move_jmp_tbl__170[M2C_FIELD(arg0, s8 *, 4)]();
}

void type03_int_002A73B0(PLW *arg0);
void type03_int_002A73B0(PLW *arg0) {
    PLW *temp_s0;
    s32 var_v0;
    u8 *temp_v1;

    temp_s0 = arg0->owner;
    arg0->routine_0 += 1;
    arg0->cd = temp_s0->cd;
    arg0->unk_154[0] = 0;
    arg0->shl_kaesi_ok = 0;
    arg0->shl_golf_ok = 0;
    arg0->unk_146 = 0;
    arg0->vital = 0;
    pshl_tbl_set((s32) arg0, 0);
    arg0->vital = 0xFF;
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(arg0, temp_v1 + M2C_FIELD(temp_v1, s32 *, 8), 0xF);
    arg0->vel_x = 0;
    arg0->acc_x = 0;
    arg0->vel_y = 0;
    arg0->acc_y = 0;
    if (temp_s0->dir == 0) {
        var_v0 = fptosi((f32) temp_s0->pos_x - (12.0f * temp_s0->scale_x));
    } else {
        var_v0 = fptosi((f32) temp_s0->pos_x + (12.0f * temp_s0->scale_x));
    }
    arg0->pos_x = (s16) var_v0;
    arg0->pos_y = temp_s0->pos_y;
    arg0->disp_flags = 0;
    arg0->color_b_bits = 0x3F800000;
    arg0->color_g_bits = 0x3F800000;
    arg0->color_r_bits = 0x3F800000;
    arg0->alpha = 1.0f;
    *(V3f *)((u8 *)arg0 + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    arg0->unk_0A5[0] = 1;
    arg0->disp_prio = temp_s0->disp_prio;
    arg0->dir = temp_s0->dir;
    arg0->disp_on = 1;
    arg0->unk_0A8[1] = 0x10;
    arg0->unk_0A8[0] = 0x10;
    arg0->unk_0A8[3] = 0x10;
    arg0->unk_0A8[2] = 0x10;
    arg0->blend_src = 4;
    arg0->blend_dst = 1;
}

extern void (*type04_move_jmp_tbl__202[])();
void type03_mov_002A7520(void *arg0);
void type03_mov_002A7520(void *arg0) {
    s32 var_v0;
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 0x18);
    if (pshl_hit_stop_ck() == 0) {
        if (M2C_FIELD(temp_s0, u8 *, 0x3C0) != 0) {
            M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
            ((struct { s8 p[0x2]; s8 v; } *)arg0)->v = 0;
            M2C_FIELD(arg0, s8 *, 0) = 2;
        } else if ((M2C_FIELD(temp_s0, s8 *, 4) != 1) || (M2C_FIELD(temp_s0, s8 *, 5) != 0) || (M2C_FIELD(temp_s0, s8 *, 6) != 8)) {
            M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
            M2C_FIELD(arg0, s8 *, 0) = 2;
        } else if (M2C_FIELD(arg0, s8 *, 5) != 0) {
            M2C_FIELD(arg0, s8 *, 0) = 1;
            ((struct { s8 p[0x144]; s16 v; } *)arg0)->v = 0xFF;
            ((struct { s8 p[0x5]; s8 v; } *)arg0)->v = 0;
        }
        if (M2C_FIELD(temp_s0, s8 *, 0xA4) == 0) {
            var_v0 = (s32)((f32) M2C_FIELD(temp_s0, s16 *, 0x3E) - (12.0f * M2C_FIELD(temp_s0, f32 *, 0x48)));
        } else {
            var_v0 = (s32)((f32) M2C_FIELD(temp_s0, s16 *, 0x3E) + (12.0f * M2C_FIELD(temp_s0, f32 *, 0x48)));
        }
        M2C_FIELD(arg0, s16 *, 0x3E) = (s16) var_v0;
        M2C_FIELD(arg0, s16 *, 0x42) = (s16) M2C_FIELD(temp_s0, s16 *, 0x42);
    }
}

void type04_move_002A7650();
void type04_move_002A7650(void *arg0) {
    type04_move_jmp_tbl__202[M2C_FIELD(arg0, s8 *, 4)]();
}

void type04_int_002A7670(PLW *arg0);
void type04_int_002A7670(PLW *arg0) {
    PLW *temp_s0;
    s32 var_v0;
    u8 *temp_a0;
    u8 *temp_a1;

    temp_s0 = arg0->owner;
    arg0->routine_0 += 1;
    arg0->cd = temp_s0->cd;
    arg0->unk_154[0] = 0;
    arg0->shl_kaesi_ok = 0;
    arg0->shl_golf_ok = 0;
    pshl_tbl_set((s32) arg0, 0);
    temp_a0 = temp_s0->cd->anim;
    temp_a1 = temp_a0 + M2C_FIELD(temp_a0, s32 *, 8);
    if ((u8) arg0->unk_021 == 0) {
        shell_char_set(arg0, temp_a1, arg0->strength + 7);
    } else {
        shell_char_set(arg0, temp_a1, arg0->strength + 0xA);
    }
    arg0->vel_x = 0;
    arg0->acc_x = 0;
    arg0->vel_y = 0;
    arg0->acc_y = 0;
    if (temp_s0->dir == 0) {
        var_v0 = fptosi((f32) temp_s0->pos_x - (12.0f * temp_s0->scale_x));
    } else {
        var_v0 = fptosi((f32) temp_s0->pos_x + (12.0f * temp_s0->scale_x));
    }
    arg0->pos_x = (s16) var_v0;
    arg0->pos_y = temp_s0->pos_y;
    arg0->disp_flags = 0;
    arg0->color_b_bits = 0x3F800000;
    arg0->color_g_bits = 0x3F800000;
    arg0->color_r_bits = 0x3F800000;
    arg0->alpha = 1.0f;
    *(V3f *)((u8 *)arg0 + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    arg0->unk_0A5[0] = 1;
    arg0->disp_prio = temp_s0->disp_prio;
    arg0->dir = temp_s0->dir;
    arg0->disp_on = 1;
    arg0->unk_0A8[1] = 0x10;
    arg0->unk_0A8[0] = 0x10;
    arg0->unk_0A8[3] = 0x10;
    arg0->unk_0A8[2] = 0x10;
    arg0->blend_src = 4;
    arg0->blend_dst = 1;
    arg0->timer = 4;
}

void type04_mov_002A7800();
void type04_mov_002A7800(void *arg0) {
    s16 temp_a0;
    void *temp_s1;

    temp_s1 = M2C_FIELD(arg0, void **, 0x18);
    if (pshl_hit_stop_ck() == 0) {
        if (M2C_FIELD(temp_s1, u8 *, 0x3C0) != 0) {
            M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
            M2C_FIELD(arg0, s8 *, 2) = 0;
            M2C_FIELD(arg0, s8 *, 0) = 2;
            goto block_9;
        }
        temp_a0 = M2C_FIELD(arg0, s16 *, 0x1C);
        M2C_FIELD(arg0, s16 *, 0x1C) = (s16) (temp_a0 - 1);
        if (temp_a0 == 0) {
            M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
            M2C_FIELD(arg0, s8 *, 0) = 2;
            goto block_9;
        }
        if ((M2C_FIELD(temp_s1, s8 *, 4) != 1) || (M2C_FIELD(temp_s1, s8 *, 5) != 0) || (M2C_FIELD(temp_s1, s8 *, 6) != 8)) {
            M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
            M2C_FIELD(arg0, s8 *, 0) = 2;
block_9:;
        }
    }
}

void pshl16_die(void *arg0);
void pshl16_die(void *arg0) {
    typedef struct { u8 pad[0x3AC]; void *shell; } ShellLink;
    void *temp_a1;
    void *temp_a2;

    temp_a1 = M2C_FIELD(arg0, void **, 0x18);
    temp_a2 = M2C_FIELD(temp_a1, void **, 0x3B0);
    M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
    if (M2C_FIELD(arg0, s8 *, 0x151) != 0) {
        M2C_FIELD(temp_a2, u8 *, 0x1D6) -= 1;
        if (M2C_FIELD(temp_a2, void **, 0x3AC) == arg0) {
            ((ShellLink *)temp_a2)->shell = 0;
        }
    } else {
        M2C_FIELD(temp_a1, u8 *, 0x1D6) -= 1;
        ((ShellLink *)temp_a1)->shell = 0;
    }
}

void pshl16_ers(void) {
    Push_hitck();
}
