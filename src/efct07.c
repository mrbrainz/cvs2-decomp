#include "common.h"
#include "plw.h"
void efct07_ers();
void efct07_die();

INCLUDE_ASM("asm/nonmatchings/efct07", efct07_set);

INCLUDE_ASM("asm/nonmatchings/efct07", efct07_move);

INCLUDE_ASM("asm/nonmatchings/efct07", efct07_int);

INCLUDE_ASM("asm/nonmatchings/efct07", efct07_mov);

void efct07_die(PLW *wk) {
    wk->unk_004 += 1;
    efct07_ers(wk);
}

void efct07_ers(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/efct07", efct07_char_set);
