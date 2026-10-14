#include "common.h"
#include "plw.h"
void efct_ers_001806E0();
void efct_die_001806D0();

INCLUDE_ASM("asm/nonmatchings/efct_180450", efct0e_set);

INCLUDE_ASM("asm/nonmatchings/efct_180450", efct_move_001804D0);

INCLUDE_ASM("asm/nonmatchings/efct_180450", efct_int_00180580);

INCLUDE_ASM("asm/nonmatchings/efct_180450", efct_mov_00180620);

void efct_die_001806D0(PLW *wk) {
    wk->unk_004 += 1;
    efct_ers_001806E0(wk);
}

void efct_ers_001806E0(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/efct_180450", efct_char_set_001806F0);
