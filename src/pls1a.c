#include "common.h"
#include "plw.h"
void pls1a_ers();
void pls1a_die();

INCLUDE_ASM("asm/nonmatchings/pls1a", pls1a_set);

INCLUDE_ASM("asm/nonmatchings/pls1a", free_set_0027FF30);

INCLUDE_ASM("asm/nonmatchings/pls1a", pls1a_move);

INCLUDE_ASM("asm/nonmatchings/pls1a", pls1a_mov);

INCLUDE_ASM("asm/nonmatchings/pls1a", pls1a_int1);

INCLUDE_ASM("asm/nonmatchings/pls1a", pls1a_mov1);

INCLUDE_ASM("asm/nonmatchings/pls1a", pls1a_int);

void pls1a_die(PLW *wk) {
    wk->unk_004 += 1;
    pls1a_ers(wk);
}

void pls1a_ers(PLW *wk) {
    Push_work();
}
