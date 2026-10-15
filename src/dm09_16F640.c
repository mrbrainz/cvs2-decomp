#include "common.h"
#include "plw.h"
#include "m2c.h"
extern void (*dm09_02_move_jp__38[])();
void dm09_02_move();

void dm09_02_move(PLW *wk) {
    dm09_02_move_jp__38[wk->unk_01C[7]]();
}

INCLUDE_ASM("asm/nonmatchings/dm09_16F640", dm09_02_0000);

INCLUDE_ASM("asm/nonmatchings/dm09_16F640", scale_z_move00);

INCLUDE_ASM("asm/nonmatchings/dm09_16F640", dm09_02_0001);

INCLUDE_ASM("asm/nonmatchings/dm09_16F640", scale_xy_move01);

INCLUDE_ASM("asm/nonmatchings/dm09_16F640", dm09_02_0002);

INCLUDE_ASM("asm/nonmatchings/dm09_16F640", scale_xy_move02);

INCLUDE_ASM("asm/nonmatchings/dm09_16F640", dm09_02_0003);

INCLUDE_ASM("asm/nonmatchings/dm09_16F640", alp_move03);

INCLUDE_ASM("asm/nonmatchings/dm09_16F640", dm09_akebono_set);

void dm09_akebono_set2();
void dm09_akebono_set2(PLW *wk) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 5, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = dm09_02_move;
        M2C_FIELD(temp_v0, s8 *, 2) = 1;
        M2C_FIELD(temp_v0, s32 *, 0x28) = 0x10420;
        M2C_FIELD(temp_v0, s32 *, 0x30) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x34) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x38) = 0x42DC0000;
        M2C_FIELD(temp_v0, s8 *, 0x23) = 3;
        M2C_FIELD(temp_v0, s16 *, 0x1C) = 0;
        M2C_FIELD(temp_v0, s16 *, 0x1E) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x60) = 0x3F666666;
        M2C_FIELD(temp_v0, s32 *, 0x64) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x68) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x6C) = 0;
    }
}
