#include "common.h"
#include "plw.h"
void free14_die();

INCLUDE_ASM("asm/nonmatchings/free14", efct14_set);

INCLUDE_ASM("asm/nonmatchings/free14", free14_ps_set);

INCLUDE_ASM("asm/nonmatchings/free14", free14_move);

INCLUDE_ASM("asm/nonmatchings/free14", free14_ps_move);

INCLUDE_ASM("asm/nonmatchings/free14", free14_int);

INCLUDE_ASM("asm/nonmatchings/free14", free14_ps_int);

INCLUDE_ASM("asm/nonmatchings/free14", free14_mov);

INCLUDE_ASM("asm/nonmatchings/free14", free14_ps_mov);

void free14_die(PLW *wk) {
    wk->unk_004 += 1;
    free14_ers(wk);
}

INCLUDE_ASM("asm/nonmatchings/free14", free14_ers);

INCLUDE_ASM("asm/nonmatchings/free14", free14_char_set);

INCLUDE_ASM("asm/nonmatchings/free14", efct14_char_set);

INCLUDE_ASM("asm/nonmatchings/free14", free14_ps_char_set);
