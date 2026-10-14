#include "common.h"
#include "plw.h"
void free14_ers();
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

void free14_ers(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/free14", free14_char_set);

INCLUDE_ASM("asm/nonmatchings/free14", efct14_char_set);

INCLUDE_ASM("asm/nonmatchings/free14", free14_ps_char_set);
