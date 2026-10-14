#include "common.h"
#include "plw.h"
void efct18_ers();
void efct18_die();

INCLUDE_ASM("asm/nonmatchings/efct18", efct18_set);

INCLUDE_ASM("asm/nonmatchings/efct18", efct18_move);

INCLUDE_ASM("asm/nonmatchings/efct18", efct18_int);

INCLUDE_ASM("asm/nonmatchings/efct18", efct18_mov);

void efct18_die(PLW *wk) {
    wk->unk_004 += 1;
    efct18_ers(wk);
}

void efct18_ers(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/efct18", efct18_char_set);
