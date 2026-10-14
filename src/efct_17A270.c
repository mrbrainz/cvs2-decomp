#include "common.h"
#include "plw.h"
void efct_ers();
void efct_die();

INCLUDE_ASM("asm/nonmatchings/efct_17A270", efct01_set);

INCLUDE_ASM("asm/nonmatchings/efct_17A270", efct0f_set);

INCLUDE_ASM("asm/nonmatchings/efct_17A270", efct1e_set);

INCLUDE_ASM("asm/nonmatchings/efct_17A270", efct22_set);

INCLUDE_ASM("asm/nonmatchings/efct_17A270", efct25_set);

INCLUDE_ASM("asm/nonmatchings/efct_17A270", efct26_set);

INCLUDE_ASM("asm/nonmatchings/efct_17A270", efct29_set);

INCLUDE_ASM("asm/nonmatchings/efct_17A270", efct2b_set);

INCLUDE_ASM("asm/nonmatchings/efct_17A270", efct2c_set);

INCLUDE_ASM("asm/nonmatchings/efct_17A270", free_set);

INCLUDE_ASM("asm/nonmatchings/efct_17A270", efct_set);

INCLUDE_ASM("asm/nonmatchings/efct_17A270", free_move);

INCLUDE_ASM("asm/nonmatchings/efct_17A270", efct_move);

INCLUDE_ASM("asm/nonmatchings/efct_17A270", free_int);

INCLUDE_ASM("asm/nonmatchings/efct_17A270", efct_int);

INCLUDE_ASM("asm/nonmatchings/efct_17A270", free_mov);

INCLUDE_ASM("asm/nonmatchings/efct_17A270", efct_mov);

void efct_die(PLW *wk) {
    wk->unk_004 += 1;
    efct_ers(wk);
}

void efct_ers(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/efct_17A270", free_char_set);

INCLUDE_ASM("asm/nonmatchings/efct_17A270", efct_char_set);
