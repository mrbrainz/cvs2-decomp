#include "common.h"
#include "plw.h"
void efct0d_die();

INCLUDE_ASM("asm/nonmatchings/efct0d", efct0d_set);

INCLUDE_ASM("asm/nonmatchings/efct0d", efct0d_move);

INCLUDE_ASM("asm/nonmatchings/efct0d", efct0d_int);

INCLUDE_ASM("asm/nonmatchings/efct0d", efct0d_mov);

void efct0d_die(PLW *wk) {
    wk->unk_004 += 1;
    efct0d_ers(wk);
}

INCLUDE_ASM("asm/nonmatchings/efct0d", efct0d_ers);

INCLUDE_ASM("asm/nonmatchings/efct0d", efct0d_char_set);
