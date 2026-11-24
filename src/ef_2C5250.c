#include "common.h"
#include "plw.h"
#include "m2c.h"

void ef_mark_comn_002C5330(void *arg0, s16 arg1, s16 arg2, s8 arg3, s8 arg4);
void ef_ikari_set(void *arg0, s16 arg1, s16 arg2);
void ef_ikari_set(void *arg0, s16 arg1, s16 arg2) {
    ef_mark_comn_002C5330(arg0, arg1, arg2, 0, 0);
    ef_mark_comn_002C5330(arg0, arg1, arg2, 0, 1);
    ef_mark_comn_002C5330(arg0, arg1, arg2, 0, 2);
    ef_mark_comn_002C5330(arg0, arg1, arg2, 0, 3);
    ef_mark_comn_002C5330(arg0, arg1, arg2, 0, 4);
    ef_mark_comn_002C5330(arg0, arg1, arg2, 0, 5);
    ef_mark_comn_002C5330(arg0, arg1, arg2, 1, 0);
}

static void ef_ikari_move();
extern u8 model_work[];
extern u8 set06_mdl_tbl[2];
void ef_mark_comn_002C5330(void *arg0, s16 arg1, s16 arg2, s8 arg3, s8 arg4) {
    struct { s8 p[0x20]; s8 v; } *fa_temp_v0_20;
    struct { s8 p[0x21]; s8 v; } *fa_temp_v0_21;
    struct { s8 p[0x24]; s8 v; } *fa_temp_v0_24;
    struct { s8 p[0x26]; s8 v; } *fa_temp_v0_26;
    struct { s8 p[0x27]; s8 v; } *fa_temp_v0_27;
    struct { s8 p[0x28]; s32 v; } *fa_temp_v0_28;
    struct { s8 p[0x3e]; s16 v; } *fa_temp_v0_3E;
    struct { s8 p[0x42]; s16 v; } *fa_temp_v0_42;
    struct { s8 p[0x48]; s32 v; } *fa_temp_v0_48;
    struct { s8 p[0x4c]; s32 v; } *fa_temp_v0_4C;
    struct { s8 p[0x50]; s32 v; } *fa_temp_v0_50;
    struct { s8 p[0x64]; s32 v; } *fa_temp_v0_64;
    struct { s8 p[0x68]; s32 v; } *fa_temp_v0_68;
    struct { s8 p[0x6c]; s32 v; } *fa_temp_v0_6C;
    struct { s8 p[0x88]; s16 v; } *fa_temp_v0_88;
    struct { s8 p[0x8c]; s8 v; } *fa_temp_v0_8C;
    struct { s8 p[0x90]; s32 v; } *fa_temp_v0_90;
    struct { s8 p[0x94]; s32 v; } *fa_temp_v0_94;
    struct { s8 p[0xa4]; s8 v; } *fa_temp_v0_A4;
    struct { s8 p[0xac]; s16 v; } *fa_temp_v0_AC;
    struct { s8 p[0x1]; s8 v; } *fa_temp_v0_1;
    s16 var_v1;
    s64 temp_a2;
    s64 temp_a3;
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 3, 0));

    fa_temp_v0_1 = (void *)temp_v0;

    fa_temp_v0_AC = (void *)temp_v0;

    fa_temp_v0_A4 = (void *)temp_v0;

    fa_temp_v0_94 = (void *)temp_v0;

    fa_temp_v0_90 = (void *)temp_v0;

    fa_temp_v0_8C = (void *)temp_v0;

    fa_temp_v0_88 = (void *)temp_v0;

    fa_temp_v0_6C = (void *)temp_v0;

    fa_temp_v0_68 = (void *)temp_v0;

    fa_temp_v0_64 = (void *)temp_v0;

    fa_temp_v0_50 = (void *)temp_v0;

    fa_temp_v0_4C = (void *)temp_v0;

    fa_temp_v0_48 = (void *)temp_v0;

    fa_temp_v0_42 = (void *)temp_v0;

    fa_temp_v0_3E = (void *)temp_v0;

    fa_temp_v0_28 = (void *)temp_v0;

    fa_temp_v0_27 = (void *)temp_v0;

    fa_temp_v0_26 = (void *)temp_v0;

    fa_temp_v0_24 = (void *)temp_v0;

    fa_temp_v0_21 = (void *)temp_v0;

    fa_temp_v0_20 = (void *)temp_v0;
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = ef_ikari_move;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        fa_temp_v0_1->v = (s8) M2C_FIELD(arg0, s8 *, 1);
        temp_a2 = arg1;
        temp_a3 = arg2;
        fa_temp_v0_8C->v = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        fa_temp_v0_28->v = 0;
        fa_temp_v0_20->v = arg3;
        fa_temp_v0_21->v = arg4;
        fa_temp_v0_88->v = (s16) set06_mdl_tbl[fa_temp_v0_20->v];
        M2C_FIELD(temp_v0, u8 **, 0x2C) = (u8 *) (model_work + 0x20);
        fa_temp_v0_24->v = 0;
        fa_temp_v0_90->v = (s32) temp_a2;
        fa_temp_v0_94->v = (s32) temp_a3;
        fa_temp_v0_3E->v = (s16) (M2C_FIELD(arg0, s16 *, 0x3E) + temp_a2);
        if (M2C_FIELD(arg0, u16 *, 0xAC) & 0x8000) {
            var_v1 = M2C_FIELD(arg0, s16 *, 0x42) - temp_a3;
            fa_temp_v0_42->v = var_v1;
        } else {
            var_v1 = M2C_FIELD(arg0, s16 *, 0x42) + temp_a3;
            fa_temp_v0_42->v = var_v1;
        }
        fa_temp_v0_48->v = 0x3F800000;
        fa_temp_v0_4C->v = 0x3F800000;
        fa_temp_v0_50->v = 0x3F800000;
        fa_temp_v0_A4->v = (s8) M2C_FIELD(arg0, s8 *, 0xA4);
        fa_temp_v0_AC->v = 0;
        fa_temp_v0_28->v = (s32) (fa_temp_v0_28->v | 0x400);
        fa_temp_v0_6C->v = 0x3F800000;
        fa_temp_v0_68->v = 0x3F800000;
        fa_temp_v0_64->v = 0x3F800000;
        fa_temp_v0_26->v = 4;
        fa_temp_v0_27->v = 1;
        fa_temp_v0_28->v = (s32) (fa_temp_v0_28->v | 0x40);
    }
}

void type00_move_002C54D0(void *arg0);
void type01_move_002C56F0(void *arg0);
static void ef_ikari_move();
static void ef_ikari_move(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0x20) == 0) {
        type00_move_002C54D0(arg0);
        return;
    }
    type01_move_002C56F0(arg0);
}

INCLUDE_ASM("asm/nonmatchings/ef_2C5250", type00_move_002C54D0);

INCLUDE_ASM("asm/nonmatchings/ef_2C5250", type01_move_002C56F0);
