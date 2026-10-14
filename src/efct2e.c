#include "common.h"
#include "plw.h"
void efct2e_ers();
void efct2e_die();

INCLUDE_ASM("asm/nonmatchings/efct2e", efct2e_set);

INCLUDE_ASM("asm/nonmatchings/efct2e", efct2e_move);

INCLUDE_ASM("asm/nonmatchings/efct2e", efct2e_int);

INCLUDE_ASM("asm/nonmatchings/efct2e", efct2e_mov);

void efct2e_die(PLW *wk) {
    wk->unk_004 += 1;
    efct2e_ers(wk);
}

void efct2e_ers(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/efct2e", efct2e_char_set);
