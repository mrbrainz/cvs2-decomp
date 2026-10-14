#include "common.h"
#include "plw.h"
void pls07_ers();
void pls07_die();

INCLUDE_ASM("asm/nonmatchings/pls07", pls07_set);

INCLUDE_ASM("asm/nonmatchings/pls07", free_set_00276950);

INCLUDE_ASM("asm/nonmatchings/pls07", pls07_move);

INCLUDE_ASM("asm/nonmatchings/pls07", pls07_int);

INCLUDE_ASM("asm/nonmatchings/pls07", pls07_mov);

void pls07_die(PLW *wk) {
    wk->unk_004 += 1;
    pls07_ers(wk);
}

void pls07_ers(PLW *wk) {
    Push_work();
}
