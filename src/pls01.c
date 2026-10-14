#include "common.h"
#include "plw.h"
void pls01_ers();
void pls01_die();

INCLUDE_ASM("asm/nonmatchings/pls01", pls01_set);

INCLUDE_ASM("asm/nonmatchings/pls01", free_set_00275780);

INCLUDE_ASM("asm/nonmatchings/pls01", pls01_move);

INCLUDE_ASM("asm/nonmatchings/pls01", pls01_int);

INCLUDE_ASM("asm/nonmatchings/pls01", pls01_mov);

void pls01_die(PLW *wk) {
    wk->unk_004 += 1;
    pls01_ers(wk);
}

void pls01_ers(PLW *wk) {
    Push_work();
}
