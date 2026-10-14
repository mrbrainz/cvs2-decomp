#include "common.h"
#include "plw.h"
void pls06_die();

INCLUDE_ASM("asm/nonmatchings/pls06", pls06_set);

INCLUDE_ASM("asm/nonmatchings/pls06", pls06_move);

INCLUDE_ASM("asm/nonmatchings/pls06", type00_move_00276770);

INCLUDE_ASM("asm/nonmatchings/pls06", type00_int_00276790);

INCLUDE_ASM("asm/nonmatchings/pls06", type00_mov_00276840);

INCLUDE_ASM("asm/nonmatchings/pls06", ty00_m00_00276860);

void pls06_die(PLW *wk) {
    wk->unk_004 += 1;
    pls06_ers(wk);
}

INCLUDE_ASM("asm/nonmatchings/pls06", pls06_ers);
