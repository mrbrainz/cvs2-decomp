#include "common.h"
#include "plw.h"
void efct0b_die();
s32 Push_work();
void efct0b_ers();

INCLUDE_ASM("asm/nonmatchings/efct0b", efct0b_set);

INCLUDE_ASM("asm/nonmatchings/efct0b", efct0b_move);

INCLUDE_ASM("asm/nonmatchings/efct0b", efct0b_int);

INCLUDE_ASM("asm/nonmatchings/efct0b", efct0b_mov);

void efct0b_die(PLW *wk) {
    wk->unk_004 += 1;
    wk->unk_002[0] = 0;
}

void efct0b_ers(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/efct0b", efct0b_char_set);

INCLUDE_ASM("asm/nonmatchings/efct0b", efct0b_set2);

INCLUDE_ASM("asm/nonmatchings/efct0b", efct0b_move2);

INCLUDE_ASM("asm/nonmatchings/efct0b", efct0b_int2);

INCLUDE_ASM("asm/nonmatchings/efct0b", efct0b_mov2);
