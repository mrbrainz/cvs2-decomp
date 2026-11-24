#include "common.h"
#include "plw.h"
#include "m2c.h"

static void ef_just_dif_public(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void ef_just_dif_set();
void ef_just_dif_set(s32 arg0, s32 arg1, s32 arg2) {
    ef_just_dif_public(arg0, arg1, arg2, 0);
    ef_just_dif_public(arg0, arg1, arg2, 1);
    ef_just_dif_public(arg0, arg1, arg2, 2);
}

extern u8 model_work[];
static void ef_just_dif_move(void *arg0);
static void ef_just_dif_public(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    struct { s8 p[0x18]; s32 v; } *fa_temp_v0_18;
    struct { s8 p[0x1c]; s16 v; } *fa_temp_v0_1C;
    struct { s8 p[0x1e]; s16 v; } *fa_temp_v0_1E;
    struct { s8 p[0x20]; s8 v; } *fa_temp_v0_20;
    struct { s8 p[0x22]; s8 v; } *fa_temp_v0_22;
    struct { s8 p[0x23]; s8 v; } *fa_temp_v0_23;
    struct { s8 p[0x24]; s8 v; } *fa_temp_v0_24;
    struct { s8 p[0x26]; s8 v; } *fa_temp_v0_26;
    struct { s8 p[0x27]; s8 v; } *fa_temp_v0_27;
    struct { s8 p[0x28]; s32 v; } *fa_temp_v0_28;
    struct { s8 p[0x3e]; s16 v; } *fa_temp_v0_3E;
    struct { s8 p[0x42]; s16 v; } *fa_temp_v0_42;
    struct { s8 p[0x48]; s32 v; } *fa_temp_v0_48;
    struct { s8 p[0x4c]; s32 v; } *fa_temp_v0_4C;
    struct { s8 p[0x50]; s32 v; } *fa_temp_v0_50;
    struct { s8 p[0x88]; s16 v; } *fa_temp_v0_88;
    struct { s8 p[0x8c]; s8 v; } *fa_temp_v0_8C;
    struct { s8 p[0xa4]; s8 v; } *fa_temp_v0_A4;
    struct { s8 p[0xac]; s16 v; } *fa_temp_v0_AC;
    struct { s8 p[0x1]; s8 v; } *fa_temp_v0_1;
    s16 var_v1;
    s16 var_v1_2;
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 3, 0));

    fa_temp_v0_1 = (void *)temp_v0;
    fa_temp_v0_AC = (void *)temp_v0;
    fa_temp_v0_A4 = (void *)temp_v0;
    fa_temp_v0_8C = (void *)temp_v0;
    fa_temp_v0_88 = (void *)temp_v0;
    fa_temp_v0_50 = (void *)temp_v0;
    fa_temp_v0_4C = (void *)temp_v0;
    fa_temp_v0_48 = (void *)temp_v0;
    fa_temp_v0_42 = (void *)temp_v0;
    fa_temp_v0_3E = (void *)temp_v0;
    fa_temp_v0_28 = (void *)temp_v0;
    fa_temp_v0_27 = (void *)temp_v0;
    fa_temp_v0_26 = (void *)temp_v0;
    fa_temp_v0_24 = (void *)temp_v0;
    fa_temp_v0_23 = (void *)temp_v0;
    fa_temp_v0_22 = (void *)temp_v0;
    fa_temp_v0_20 = (void *)temp_v0;
    fa_temp_v0_1E = (void *)temp_v0;
    fa_temp_v0_1C = (void *)temp_v0;
    fa_temp_v0_18 = (void *)temp_v0;

    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)ef_just_dif_move;
        fa_temp_v0_18->v = arg0;
        fa_temp_v0_1->v = (s8) M2C_FIELD(arg0, s8 *, 1);
        fa_temp_v0_8C->v = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        fa_temp_v0_28->v = 0;
        fa_temp_v0_20->v = (s8) arg3;
        fa_temp_v0_1C->v = 0;
        fa_temp_v0_1E->v = 0;
        switch (arg3) {
        case 0:
            fa_temp_v0_22->v = 0;
            fa_temp_v0_23->v = 0x7B;
            fa_temp_v0_24->v = 1;
            break;
        case 1:
            fa_temp_v0_22->v = 2;
            fa_temp_v0_23->v = 0x7C;
            fa_temp_v0_24->v = 1;
            break;
        case 2:
            fa_temp_v0_23->v = 0x7F;
            fa_temp_v0_24->v = 2;
            fa_temp_v0_22->v = 5;
            break;
        }
        fa_temp_v0_88->v = (s16) fa_temp_v0_23->v;
        M2C_FIELD(temp_v0, u8 **, 0x2C) = (u8 *) (model_work + 0x20);
        if (M2C_FIELD(arg0, s8 *, 0xA4) != 0) {
            var_v1 = M2C_FIELD(arg0, s16 *, 0x3E) + 0x28;
            fa_temp_v0_3E->v = var_v1;
        } else {
            var_v1 = M2C_FIELD(arg0, s16 *, 0x3E) - 0x28;
            fa_temp_v0_3E->v = var_v1;
        }
        if (M2C_FIELD(arg0, u8 *, 0x1B7) != 0) {
            var_v1_2 = M2C_FIELD(arg0, s16 *, 0x42) + 0x30;
            fa_temp_v0_42->v = var_v1_2;
        } else {
            var_v1_2 = M2C_FIELD(arg0, s16 *, 0x42) + 0x40;
            fa_temp_v0_42->v = var_v1_2;
        }
        fa_temp_v0_48->v = 0x3F800000;
        fa_temp_v0_4C->v = 0x3F800000;
        fa_temp_v0_50->v = 0x3F800000;
        fa_temp_v0_A4->v = ((struct { s8 p[0xa4]; s8 v; } *)arg0)->v;
        fa_temp_v0_AC->v = 0;
        fa_temp_v0_28->v = (s32) (fa_temp_v0_28->v | 0x40);
        fa_temp_v0_26->v = 4;
        fa_temp_v0_27->v = 1;
    }
}

f32 motion_float_liner(s32, s32, s32);
extern s8 set01_cnt_tbl[8];
extern s32 set01_mot_tbl[];
static void ef_just_dif_move(void *arg0) {
    struct { s8 p[0x1c]; s16 v; } *a1c = arg0;
    struct { s8 p[0x48]; f32 a; f32 b; } *f = arg0;
    f32 temp_f0;
    s8 idx;
    s32 *m;
    s8 *c;

    if (a1c->v >= 0xD) {
        M2C_FIELD(arg0, s8 *, 2) = 0;
        Push_work();
        return;
    }
    M2C_FIELD(arg0, s8 *, 2) = 1;
    idx = M2C_FIELD(arg0, s8 *, 0x22);
    m = &set01_mot_tbl[idx];
    c = &set01_cnt_tbl[idx];
    f->a = (f32) (motion_float_liner(m[0], a1c->v, c[0]) / 16.0);
    f->b = (f32) (motion_float_liner(m[1], a1c->v, c[1]) / 16.0);
    if (M2C_FIELD(arg0, s8 *, 0x20) != 0) {
        M2C_FIELD(arg0, s32 *, 0x28) = M2C_FIELD(arg0, s32 *, 0x28) | 0x400;
        temp_f0 = (f32) (motion_float_liner(m[2], a1c->v, c[2]) / 16.0);
        M2C_FIELD(arg0, f32 *, 0x6C) = temp_f0;
        M2C_FIELD(arg0, f32 *, 0x68) = temp_f0;
        M2C_FIELD(arg0, f32 *, 0x64) = temp_f0;
    }
    a1c->v = (s16) (a1c->v + 1);
    f->a *= 0.5f;
    f->b *= 0.5f;
}
