#include "common.h"
#include "plw.h"
void efct19_ers();
void efct19_die();

INCLUDE_ASM("asm/nonmatchings/efct19", efct19_set);

INCLUDE_ASM("asm/nonmatchings/efct19", efct19_move);

INCLUDE_ASM("asm/nonmatchings/efct19", efct19_int);

INCLUDE_ASM("asm/nonmatchings/efct19", efct19_mov);

void efct19_die(PLW *wk) {
    wk->unk_004 += 1;
    efct19_ers(wk);
}

void efct19_ers(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/efct19", efct19_char_set);
