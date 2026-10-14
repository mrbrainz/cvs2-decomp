#include "common.h"
#include "plw.h"
void efct_ers_0017AC80();
void efct_die_0017AC70();
void efct16_set();

INCLUDE_ASM("asm/nonmatchings/efct_17A9C0", efct02_set);

INCLUDE_ASM("asm/nonmatchings/efct_17A9C0", efct06_set);

void efct16_set(PLW *wk) {
    efct06_set(wk);
}

INCLUDE_ASM("asm/nonmatchings/efct_17A9C0", efct_move_0017AAB0);

INCLUDE_ASM("asm/nonmatchings/efct_17A9C0", efct_int_0017AB60);

INCLUDE_ASM("asm/nonmatchings/efct_17A9C0", efct_mov_0017AC00);

void efct_die_0017AC70(PLW *wk) {
    wk->unk_004 += 1;
    efct_ers_0017AC80(wk);
}

void efct_ers_0017AC80(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/efct_17A9C0", efct_char_set_0017AC90);
