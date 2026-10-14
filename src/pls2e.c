#include "common.h"
#include "plw.h"
extern void (*pls2e_jmp_tbl__100[])();
void pls2e_move00();
s32 Push_work();
void pls2e_ers();
void pls2e_die();

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_set);

INCLUDE_ASM("asm/nonmatchings/pls2e", free_set_002904D0);

INCLUDE_ASM("asm/nonmatchings/pls2e", free_set2_00290560);

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_fr4_move);

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_fr4_int);

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_fr4_mov);

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_move);

void pls2e_move00(PLW *wk) {
    pls2e_jmp_tbl__100[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_move01);

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_move02);

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_move03);

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_move04);

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_move05);

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_move06);

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_int);

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_mov);

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_mov00);

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_mov01);

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_int1);

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_mov1);

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_mov10);

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_mov11);

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_int2);

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_mov2);

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_mov20);

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_mov21);

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_mov22);

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_int3);

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_mov3);

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_mov30);

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_mov31);

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_mov32);

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_int4);

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_mov4);

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_mov40);

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_int5);

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_mov5);

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_mov50);

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_int6);

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_mov6);

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_mov60);

void pls2e_die(PLW *wk) {
    wk->unk_004 += 1;
}

void pls2e_ers(PLW *wk) {
    Push_work();
}
