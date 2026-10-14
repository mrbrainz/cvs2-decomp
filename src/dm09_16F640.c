#include "common.h"
#include "plw.h"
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

INCLUDE_ASM("asm/nonmatchings/dm09_16F640", dm09_akebono_set2);
