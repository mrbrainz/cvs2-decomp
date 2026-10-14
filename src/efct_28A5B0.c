#include "common.h"
#include "plw.h"
s32 Push_work();
void pls28_ers();
void efct_die_0028AA50();

INCLUDE_ASM("asm/nonmatchings/efct_28A5B0", efct28_set);

INCLUDE_ASM("asm/nonmatchings/efct_28A5B0", free_set_0028A5E0);

INCLUDE_ASM("asm/nonmatchings/efct_28A5B0", efct_set_0028A650);

INCLUDE_ASM("asm/nonmatchings/efct_28A5B0", free_move_0028A6C0);

INCLUDE_ASM("asm/nonmatchings/efct_28A5B0", efct_move_0028A750);

INCLUDE_ASM("asm/nonmatchings/efct_28A5B0", free_int_0028A7E0);

INCLUDE_ASM("asm/nonmatchings/efct_28A5B0", efct_int_0028A8A0);

INCLUDE_ASM("asm/nonmatchings/efct_28A5B0", free_mov_0028A970);

INCLUDE_ASM("asm/nonmatchings/efct_28A5B0", efct_mov_0028A9E0);

void efct_die_0028AA50(PLW *wk) {
    wk->unk_004 += 1;
    efct_ers_0028AA60(wk);
}

INCLUDE_ASM("asm/nonmatchings/efct_28A5B0", efct_ers_0028AA60);

INCLUDE_ASM("asm/nonmatchings/efct_28A5B0", free_char_set_0028AA70);

INCLUDE_ASM("asm/nonmatchings/efct_28A5B0", efct_char_set_0028AAF0);

INCLUDE_ASM("asm/nonmatchings/efct_28A5B0", pls28_set);

INCLUDE_ASM("asm/nonmatchings/efct_28A5B0", pls28_move);

INCLUDE_ASM("asm/nonmatchings/efct_28A5B0", type00_move_0028ACA0);

INCLUDE_ASM("asm/nonmatchings/efct_28A5B0", type00_int_0028ACC0);

INCLUDE_ASM("asm/nonmatchings/efct_28A5B0", type00_mov_0028ADC0);

INCLUDE_ASM("asm/nonmatchings/efct_28A5B0", type01_move_0028AEB0);

INCLUDE_ASM("asm/nonmatchings/efct_28A5B0", type01_int_0028AED0);

INCLUDE_ASM("asm/nonmatchings/efct_28A5B0", type01_mov_0028AFE0);

INCLUDE_ASM("asm/nonmatchings/efct_28A5B0", pls28_die);

void pls28_ers(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/efct_28A5B0", pls28_char_set);
