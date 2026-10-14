#include "common.h"
#include "plw.h"
void efct09_ers();
void efct09_die();

INCLUDE_ASM("asm/nonmatchings/efct09", efct09_set);

INCLUDE_ASM("asm/nonmatchings/efct09", efct09_move);

INCLUDE_ASM("asm/nonmatchings/efct09", efct09_int);

INCLUDE_ASM("asm/nonmatchings/efct09", efct09_mov);

void efct09_die(PLW *wk) {
    wk->unk_004 += 1;
    efct09_ers(wk);
}

void efct09_ers(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/efct09", efct09_char_set);
