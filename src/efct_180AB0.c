#include "common.h"
#include "plw.h"
void efct_ers_00180F90();
void efct_die_00180F80();

void efct11_set();
void efct11_set(PLW *arg0) {
    free_set_00180AE0(arg0);
    efct_set_00180B50(arg0);
}

INCLUDE_ASM("asm/nonmatchings/efct_180AB0", free_set_00180AE0);

INCLUDE_ASM("asm/nonmatchings/efct_180AB0", efct_set_00180B50);

INCLUDE_ASM("asm/nonmatchings/efct_180AB0", free_move_00180BC0);

INCLUDE_ASM("asm/nonmatchings/efct_180AB0", efct_move_00180C90);

INCLUDE_ASM("asm/nonmatchings/efct_180AB0", free_int_00180D60);

INCLUDE_ASM("asm/nonmatchings/efct_180AB0", efct_int_00180E00);

INCLUDE_ASM("asm/nonmatchings/efct_180AB0", free_mov_00180EA0);

INCLUDE_ASM("asm/nonmatchings/efct_180AB0", efct_mov_00180F10);

void efct_die_00180F80(PLW *wk) {
    wk->unk_004 += 1;
    efct_ers_00180F90(wk);
}

void efct_ers_00180F90(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/efct_180AB0", free_char_set_00180FA0);

INCLUDE_ASM("asm/nonmatchings/efct_180AB0", efct_char_set_00181030);
