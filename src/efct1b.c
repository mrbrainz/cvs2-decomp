#include "common.h"
#include "plw.h"
void efct1b_ers();
void efct1b_die();

INCLUDE_ASM("asm/nonmatchings/efct1b", efct1b_set);

INCLUDE_ASM("asm/nonmatchings/efct1b", efct1c_set);

INCLUDE_ASM("asm/nonmatchings/efct1b", efct1d_set);

INCLUDE_ASM("asm/nonmatchings/efct1b", free_set_00182D40);

INCLUDE_ASM("asm/nonmatchings/efct1b", efct_set_00182DB0);

INCLUDE_ASM("asm/nonmatchings/efct1b", free1e_move);

INCLUDE_ASM("asm/nonmatchings/efct1b", efct1b_move);

INCLUDE_ASM("asm/nonmatchings/efct1b", free1e_int);

INCLUDE_ASM("asm/nonmatchings/efct1b", efct1b_int);

INCLUDE_ASM("asm/nonmatchings/efct1b", free1e_mov);

INCLUDE_ASM("asm/nonmatchings/efct1b", efct1b_mov);

void efct1b_die(PLW *wk) {
    wk->unk_004 += 1;
    efct1b_ers(wk);
}

void efct1b_ers(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/efct1b", free1e_char_set);

INCLUDE_ASM("asm/nonmatchings/efct1b", efct1b_char_set);
