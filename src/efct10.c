#include "common.h"
#include "plw.h"
void efct10_die();

INCLUDE_ASM("asm/nonmatchings/efct10", efct10_set);

INCLUDE_ASM("asm/nonmatchings/efct10", efct10_move);

INCLUDE_ASM("asm/nonmatchings/efct10", efct10_int);

INCLUDE_ASM("asm/nonmatchings/efct10", efct10_mov);

void efct10_die(PLW *wk) {
    wk->unk_004 += 1;
    efct10_ers(wk);
}

INCLUDE_ASM("asm/nonmatchings/efct10", efct10_ers);

INCLUDE_ASM("asm/nonmatchings/efct10", efct10_char_set);
