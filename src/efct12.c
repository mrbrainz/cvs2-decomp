#include "common.h"
#include "plw.h"
void efct12_ers();
void efct12_die();

INCLUDE_ASM("asm/nonmatchings/efct12", efct12_set);

INCLUDE_ASM("asm/nonmatchings/efct12", efct12_move);

INCLUDE_ASM("asm/nonmatchings/efct12", efct12_int);

INCLUDE_ASM("asm/nonmatchings/efct12", efct12_mov);

void efct12_die(PLW *wk) {
    wk->unk_004 += 1;
    efct12_ers(wk);
}

void efct12_ers(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/efct12", efct12_char_set);
