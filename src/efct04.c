#include "common.h"
#include "plw.h"
void efct04_ers();
void efct04_die();

INCLUDE_ASM("asm/nonmatchings/efct04", efct04_set);

INCLUDE_ASM("asm/nonmatchings/efct04", efct04_move);

INCLUDE_ASM("asm/nonmatchings/efct04", efct04_int);

INCLUDE_ASM("asm/nonmatchings/efct04", efct04_mov);

void efct04_die(PLW *wk) {
    wk->unk_004 += 1;
    efct04_ers(wk);
}

void efct04_ers(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/efct04", efct04_char_set);
