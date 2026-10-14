#include "common.h"
#include "plw.h"
void efct1a_ers();
void efct1a_die();

INCLUDE_ASM("asm/nonmatchings/efct1a", efct1a_set);

INCLUDE_ASM("asm/nonmatchings/efct1a", efct1a_move);

INCLUDE_ASM("asm/nonmatchings/efct1a", efct1a_int);

INCLUDE_ASM("asm/nonmatchings/efct1a", efct1a_mov);

void efct1a_die(PLW *wk) {
    wk->unk_004 += 1;
    efct1a_ers(wk);
}

void efct1a_ers(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/efct1a", efct1a_char_set);
