#include "common.h"
#include "plw.h"
void efct1f_ers();
void efct1f_die();

INCLUDE_ASM("asm/nonmatchings/efct1f", efct1f_set);

INCLUDE_ASM("asm/nonmatchings/efct1f", free_set_00183310);

INCLUDE_ASM("asm/nonmatchings/efct1f", efct_set_00183380);

INCLUDE_ASM("asm/nonmatchings/efct1f", free1f_move);

INCLUDE_ASM("asm/nonmatchings/efct1f", efct1f_move);

INCLUDE_ASM("asm/nonmatchings/efct1f", free1f_int);

INCLUDE_ASM("asm/nonmatchings/efct1f", efct1f_int);

INCLUDE_ASM("asm/nonmatchings/efct1f", free1f_mov);

INCLUDE_ASM("asm/nonmatchings/efct1f", efct1f_mov);

void efct1f_die(PLW *wk) {
    wk->unk_004 += 1;
    efct1f_ers(wk);
}

void efct1f_ers(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/efct1f", free1f_char_set);

INCLUDE_ASM("asm/nonmatchings/efct1f", efct1f_char_set);
