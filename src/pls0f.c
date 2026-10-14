#include "common.h"
#include "plw.h"
s32 Push_work();
void pls0f_ers();
void pls0f_die();

INCLUDE_ASM("asm/nonmatchings/pls0f", aaSin);

INCLUDE_ASM("asm/nonmatchings/pls0f", aaCos);

INCLUDE_ASM("asm/nonmatchings/pls0f", pls0f_set);

INCLUDE_ASM("asm/nonmatchings/pls0f", free_set_00341BB0);

INCLUDE_ASM("asm/nonmatchings/pls0f", pls0f_fr4_move);

INCLUDE_ASM("asm/nonmatchings/pls0f", pls0f_fr4_int);

INCLUDE_ASM("asm/nonmatchings/pls0f", pls0f_fr4_mov);

void pls0f_die(PLW *wk) {
    wk->unk_004 += 1;
}

void pls0f_ers(PLW *wk) {
    Push_work();
}
