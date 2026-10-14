#include "common.h"
#include "plw.h"
void efct17_ers();
void efct17_die();

void efct17_set();
void efct17_set(PLW *wk) {
    free_set_00181E80(wk);
    efct_set_00181EF0(wk);
}

INCLUDE_ASM("asm/nonmatchings/efct17", free_set_00181E80);

INCLUDE_ASM("asm/nonmatchings/efct17", efct_set_00181EF0);

INCLUDE_ASM("asm/nonmatchings/efct17", free17_move);

INCLUDE_ASM("asm/nonmatchings/efct17", efct17_move);

INCLUDE_ASM("asm/nonmatchings/efct17", free17_int);

INCLUDE_ASM("asm/nonmatchings/efct17", efct17_int);

INCLUDE_ASM("asm/nonmatchings/efct17", free17_mov);

INCLUDE_ASM("asm/nonmatchings/efct17", efct17_mov);

void efct17_die(PLW *wk) {
    wk->unk_004 += 1;
    efct17_ers(wk);
}

void efct17_ers(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/efct17", free17_char_set);

INCLUDE_ASM("asm/nonmatchings/efct17", efct17_char_set);
