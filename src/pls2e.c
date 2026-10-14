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

extern void (*pls2e_jmp_tbl1__105[])();
void pls2e_move01();
void pls2e_move01(PLW *wk) {
    pls2e_jmp_tbl1__105[wk->unk_004]();
}

extern void (*pls2e_jmp_tbl2__110[])();
void pls2e_move02();
void pls2e_move02(PLW *wk) {
    pls2e_jmp_tbl2__110[wk->unk_004]();
}

extern void (*pls2e_jmp_tbl3__115[])();
void pls2e_move03();
void pls2e_move03(PLW *wk) {
    pls2e_jmp_tbl3__115[wk->unk_004]();
}

extern void (*pls2e_jmp_tbl4__120[])();
void pls2e_move04();
void pls2e_move04(PLW *wk) {
    pls2e_jmp_tbl4__120[wk->unk_004]();
}

extern void (*pls2e_jmp_tbl5__125[])();
void pls2e_move05();
void pls2e_move05(PLW *wk) {
    pls2e_jmp_tbl5__125[wk->unk_004]();
}

extern void (*pls2e_jmp_tbl6__130[])();
void pls2e_move06();
void pls2e_move06(PLW *wk) {
    pls2e_jmp_tbl6__130[wk->unk_004]();
}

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

extern void (*pls2e_mjmp_tbl4__307[2])();
void pls2e_mov4();
void pls2e_mov4(PLW *wk) {
    pls2e_mjmp_tbl4__307[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_mov40);

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_int5);

extern void (*pls2e_mjmp_tbl5__330[2])();
void pls2e_mov5();
void pls2e_mov5(PLW *wk) {
    pls2e_mjmp_tbl5__330[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_mov50);

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_int6);

extern void (*pls2e_mjmp_tbl6__358[2])();
void pls2e_mov6();
void pls2e_mov6(PLW *wk) {
    pls2e_mjmp_tbl6__358[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_mov60);

void pls2e_die(PLW *wk) {
    wk->unk_004 += 1;
}

void pls2e_ers(PLW *wk) {
    Push_work();
}
