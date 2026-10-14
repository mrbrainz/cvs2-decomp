#include "common.h"
#include "plw.h"
void efct23_ers();
void efct23_die();

INCLUDE_ASM("asm/nonmatchings/efct23", efct23_set);

INCLUDE_ASM("asm/nonmatchings/efct23", efct23_move);

INCLUDE_ASM("asm/nonmatchings/efct23", efct23_int);

INCLUDE_ASM("asm/nonmatchings/efct23", efct23_mov);

void efct23_die(PLW *wk) {
    wk->unk_004 += 1;
    efct23_ers(wk);
}

void efct23_ers(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/efct23", efct23_char_set);
