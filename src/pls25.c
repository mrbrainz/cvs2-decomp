#include "common.h"
#include "plw.h"
void pls25_die();

INCLUDE_ASM("asm/nonmatchings/pls25", pls25_set);

INCLUDE_ASM("asm/nonmatchings/pls25", pls25_move);

INCLUDE_ASM("asm/nonmatchings/pls25", type00_move_00287A20);

INCLUDE_ASM("asm/nonmatchings/pls25", type00_int_00287A40);

INCLUDE_ASM("asm/nonmatchings/pls25", type00_mov_00287B40);

INCLUDE_ASM("asm/nonmatchings/pls25", type01_move_00287BA0);

INCLUDE_ASM("asm/nonmatchings/pls25", type01_mov_00287BC0);

INCLUDE_ASM("asm/nonmatchings/pls25", type02_move_00287C00);

INCLUDE_ASM("asm/nonmatchings/pls25", type02_int_00287C20);

INCLUDE_ASM("asm/nonmatchings/pls25", type02_mov_00287D40);

void pls25_die(PLW *wk) {
    wk->unk_004 += 1;
    pls25_ers(wk);
}

INCLUDE_ASM("asm/nonmatchings/pls25", pls25_ers);
