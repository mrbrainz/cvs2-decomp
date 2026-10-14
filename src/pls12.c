#include "common.h"
#include "plw.h"
s32 Push_work();
void pls12_ers();
void pls12_die();

INCLUDE_ASM("asm/nonmatchings/pls12", pls12_set);

INCLUDE_ASM("asm/nonmatchings/pls12", free_set_0027C770);

INCLUDE_ASM("asm/nonmatchings/pls12", pls12_move);

INCLUDE_ASM("asm/nonmatchings/pls12", pls12_move00);

INCLUDE_ASM("asm/nonmatchings/pls12", pls12_int);

INCLUDE_ASM("asm/nonmatchings/pls12", pls12_mov);

INCLUDE_ASM("asm/nonmatchings/pls12", pls12_mov00);

INCLUDE_ASM("asm/nonmatchings/pls12", pls12_mov01);

INCLUDE_ASM("asm/nonmatchings/pls12", pls12_move01);

INCLUDE_ASM("asm/nonmatchings/pls12", pls12_int1);

INCLUDE_ASM("asm/nonmatchings/pls12", pls12_mov1);

INCLUDE_ASM("asm/nonmatchings/pls12", pls12_mov10);

INCLUDE_ASM("asm/nonmatchings/pls12", pls12_mov11);

INCLUDE_ASM("asm/nonmatchings/pls12", pls12_move02);

INCLUDE_ASM("asm/nonmatchings/pls12", pls12_int2);

INCLUDE_ASM("asm/nonmatchings/pls12", pls12_mov2);

INCLUDE_ASM("asm/nonmatchings/pls12", pls12_mov20);

INCLUDE_ASM("asm/nonmatchings/pls12", pls12_mov21);

INCLUDE_ASM("asm/nonmatchings/pls12", pls12_move03);

INCLUDE_ASM("asm/nonmatchings/pls12", pls12_int3);

INCLUDE_ASM("asm/nonmatchings/pls12", pls12_mov3);

void pls12_die(PLW *wk) {
    wk->unk_004 += 1;
}

void pls12_ers(PLW *wk) {
    Push_work();
}
