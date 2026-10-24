#include "common.h"
#include "plw.h"
#include "m2c.h"

extern u8 model_work[];
extern u8 ef_jmp_move[];
extern u8 ef_smoke_dash_move[];
s32 ef_jmp_set();
s32 ef_jmp_set(PLW *arg0) {
    void *var_v0;

    var_v0 = (void *) (Pull_work(0, 3, 0));
    if (var_v0 != 0) {
        M2C_FIELD(var_v0, M2C_UNK **, 0x10) = (void *)ef_smoke_dash_move;
        M2C_FIELD(var_v0, PLW **, 0x18) = arg0;
        M2C_FIELD(var_v0, s8 *, 1) = (s8) arg0->unk_001;
        M2C_FIELD(var_v0, s8 *, 0x8C) = (s8) arg0->unk_548;
        M2C_FIELD(var_v0, s32 *, 0x28) = 0x10;
        M2C_FIELD(var_v0, s8 *, 0x20) = 0;
        M2C_FIELD(var_v0, u8 *, 0x21) = 0xCDU;
        M2C_FIELD(var_v0, s8 *, 0x23) = 0;
        M2C_FIELD(var_v0, s16 *, 0x1C) = 0;
        M2C_FIELD(var_v0, s16 *, 0x1E) = 8;
        M2C_FIELD(var_v0, s8 *, 0x22) = (s8) arg0->dir;
        M2C_FIELD(var_v0, s16 *, 0xAC) = 0;
        M2C_FIELD(var_v0, s16 *, 0x88) = (s16) M2C_FIELD(var_v0, u8 *, 0x21);
        M2C_FIELD(var_v0, u8 **, 0x2C) = (u8 *) (model_work + 0x20);
        M2C_FIELD(var_v0, s8 *, 0x24) = 3;
        M2C_FIELD(var_v0, s8 *, 0x8B) = -1;
        M2C_FIELD(var_v0, s16 *, 0x3E) = (s16) arg0->pos_x;
        M2C_FIELD(var_v0, s16 *, 0x42) = (s16) (arg0->ground_y - 2);
        M2C_FIELD(var_v0, s32 *, 0x48) = 0x40800000;
        M2C_FIELD(var_v0, s32 *, 0x4C) = 0x40800000;
        M2C_FIELD(var_v0, s32 *, 0x50) = 0x40800000;
        var_v0 = (void *) (Pull_work(0, 3, 0));
        if (var_v0 != 0) {
            M2C_FIELD(var_v0, M2C_UNK **, 0x10) = (void *)ef_jmp_move;
            M2C_FIELD(var_v0, PLW **, 0x18) = arg0;
            M2C_FIELD(var_v0, s8 *, 1) = (s8) arg0->unk_001;
            M2C_FIELD(var_v0, s8 *, 0x8C) = (s8) arg0->unk_548;
            M2C_FIELD(var_v0, s32 *, 0x28) = 0x10;
            M2C_FIELD(var_v0, s8 *, 0x20) = 0;
            M2C_FIELD(var_v0, s8 *, 0x23) = 0;
            M2C_FIELD(var_v0, s16 *, 0x1C) = 0xA;
            M2C_FIELD(var_v0, s16 *, 0x1E) = (s16) (M2C_FIELD(var_v0, s16 *, 0x1C) + 0x10);
            M2C_FIELD(var_v0, s8 *, 0x22) = (s8) arg0->dir;
            M2C_FIELD(var_v0, s16 *, 0xAC) = 0;
        }
    }
    return (s32) var_v0;
}

INCLUDE_ASM("asm/nonmatchings/ef_2C6B70", ef_jmp_set2);

INCLUDE_ASM("asm/nonmatchings/ef_2C6B70", ef_jmp_move);

INCLUDE_ASM("asm/nonmatchings/ef_2C6B70", ef_jmp_move2);

INCLUDE_ASM("asm/nonmatchings/ef_2C6B70", ef_smoke_dash_set);

INCLUDE_ASM("asm/nonmatchings/ef_2C6B70", ef_smoke_dash_move);

extern u8 model_work[];
extern u8 ef_smoke_at_move[];
s32 ef_smoke_attack_set();
s32 ef_smoke_attack_set(PLW *arg0, s32 arg1) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 3, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)ef_smoke_at_move;
        M2C_FIELD(temp_v0, PLW **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) arg0->unk_001;
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) arg0->unk_08C;
        M2C_FIELD(temp_v0, s32 *, 0x28) = 0x11;
        M2C_FIELD(temp_v0, s8 *, 0xA4) = (s8) arg0->dir;
        M2C_FIELD(temp_v0, s8 *, 0x24) = (s8) arg0->unk_024;
        M2C_FIELD(temp_v0, s8 *, 0x8B) = -1;
        M2C_FIELD(temp_v0, s16 *, 0x1C) = 0;
        M2C_FIELD(temp_v0, s16 *, 0x1E) = (s16) arg1;
        M2C_FIELD(temp_v0, s32 *, 0x48) = 0x40800000;
        M2C_FIELD(temp_v0, s32 *, 0x4C) = 0x40800000;
        M2C_FIELD(temp_v0, s32 *, 0x50) = 0x40800000;
        M2C_FIELD(temp_v0, s16 *, 0x3E) = (s16) arg0->pos_x;
        M2C_FIELD(temp_v0, s16 *, 0x42) = (s16) arg0->ground_y;
        M2C_FIELD(temp_v0, u8 *, 0x21) = 0x50U;
        M2C_FIELD(temp_v0, s16 *, 0x88) = (s16) M2C_FIELD(temp_v0, u8 *, 0x21);
        M2C_FIELD(temp_v0, u8 **, 0x2C) = (u8 *) (model_work + 0x20);
        M2C_FIELD(temp_v0, s16 *, 0xAC) = 0;
    }
    return (s32) temp_v0;
}

INCLUDE_ASM("asm/nonmatchings/ef_2C6B70", ef_smoke_at_move);

INCLUDE_ASM("asm/nonmatchings/ef_2C6B70", ef_back_dust_set);
