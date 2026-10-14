#include "common.h"
#include "plw.h"
s32 Push_work();
void pls16_ers();

INCLUDE_ASM("asm/nonmatchings/pls16", pls16_set);

INCLUDE_ASM("asm/nonmatchings/pls16", pls16_move);

INCLUDE_ASM("asm/nonmatchings/pls16", type00_move_0027D450);

INCLUDE_ASM("asm/nonmatchings/pls16", type00_int_0027D470);

INCLUDE_ASM("asm/nonmatchings/pls16", type00_mov_0027D510);

INCLUDE_ASM("asm/nonmatchings/pls16", ty00_m00_0027D580);

INCLUDE_ASM("asm/nonmatchings/pls16", type01_move_0027D5E0);

INCLUDE_ASM("asm/nonmatchings/pls16", type01_int_0027D630);

INCLUDE_ASM("asm/nonmatchings/pls16", type01_mov_0027D6F0);

INCLUDE_ASM("asm/nonmatchings/pls16", type02_move_0027D790);

INCLUDE_ASM("asm/nonmatchings/pls16", type02_int_0027D7E0);

INCLUDE_ASM("asm/nonmatchings/pls16", type02_mov_0027D8A0);

INCLUDE_ASM("asm/nonmatchings/pls16", type03_move);

INCLUDE_ASM("asm/nonmatchings/pls16", type03_int);

INCLUDE_ASM("asm/nonmatchings/pls16", type03_mov);

INCLUDE_ASM("asm/nonmatchings/pls16", ty03_m00);

INCLUDE_ASM("asm/nonmatchings/pls16", ty03_m01);

INCLUDE_ASM("asm/nonmatchings/pls16", type04_move);

INCLUDE_ASM("asm/nonmatchings/pls16", type04_int);

INCLUDE_ASM("asm/nonmatchings/pls16", type04_mov);

INCLUDE_ASM("asm/nonmatchings/pls16", ty04_m00);

INCLUDE_ASM("asm/nonmatchings/pls16", pls16_die);

void pls16_ers(PLW *wk) {
    Push_work();
}
