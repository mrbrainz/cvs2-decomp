#include "common.h"
#include "plw.h"
void efct2d_ers();
void efct2d_die();

INCLUDE_ASM("asm/nonmatchings/efct2d", efct2d_set);

INCLUDE_ASM("asm/nonmatchings/efct2d", efct2d_move);

INCLUDE_ASM("asm/nonmatchings/efct2d", efct2d_int);

INCLUDE_ASM("asm/nonmatchings/efct2d", efct2d_mov);

void efct2d_die(PLW *wk) {
    wk->unk_004 += 1;
    efct2d_ers(wk);
}

void efct2d_ers(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/efct2d", efct2d_char_set);
