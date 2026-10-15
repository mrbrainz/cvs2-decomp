#include "common.h"
#include "plw.h"
#include "m2c.h"
extern void (*dm09_02_move_jp__38[])();
void dm09_02_move();

void dm09_02_move(PLW *wk) {
    dm09_02_move_jp__38[wk->unk_023]();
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
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 5, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = dm09_02_move;
        temp_v0->unk_002 = 1;
        temp_v0->disp_flags = 0x10420;
        M2C_FIELD(temp_v0, s32 *, 0x30) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x34) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x38) = 0x42DC0000;
        temp_v0->unk_023 = 3;
        temp_v0->timer = 0;
        temp_v0->timer2 = 0;
        M2C_FIELD(temp_v0, s32 *, 0x60) = 0x3F666666;
        temp_v0->scale_x = 0;
        temp_v0->scale_y = 0;
        temp_v0->scale_z = 0;
    }
}
