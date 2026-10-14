#include "common.h"
#include "plw.h"
void pls02_die();

INCLUDE_ASM("asm/nonmatchings/pls02", pls02_set);

INCLUDE_ASM("asm/nonmatchings/pls02", pls02_move);

INCLUDE_ASM("asm/nonmatchings/pls02", type00_move);

INCLUDE_ASM("asm/nonmatchings/pls02", type00_int);

INCLUDE_ASM("asm/nonmatchings/pls02", type00_mov);

INCLUDE_ASM("asm/nonmatchings/pls02", ty00_m00);

INCLUDE_ASM("asm/nonmatchings/pls02", ty00_m01);

INCLUDE_ASM("asm/nonmatchings/pls02", ty00_m02);

INCLUDE_ASM("asm/nonmatchings/pls02", ty00_m03);

void pls02_die(PLW *wk) {
    wk->unk_004 += 1;
    pls02_ers(wk);
}

INCLUDE_ASM("asm/nonmatchings/pls02", pls02_ers);
