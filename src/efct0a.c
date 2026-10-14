#include "common.h"
#include "plw.h"
void efct0a_ers();
void efct0a_die();

INCLUDE_ASM("asm/nonmatchings/efct0a", efct0a_set);

INCLUDE_ASM("asm/nonmatchings/efct0a", efct0a_move);

INCLUDE_ASM("asm/nonmatchings/efct0a", efct0a_int);

INCLUDE_ASM("asm/nonmatchings/efct0a", efct0a_mov);

void efct0a_die(PLW *wk) {
    wk->unk_004 += 1;
    efct0a_ers(wk);
}

void efct0a_ers(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/efct0a", efct0a_char_set);
