#include "common.h"
#include "plw.h"
extern void (*pls12_jmp_tbl__65[])();
void pls12_move00();
s32 Push_work();
void pls12_ers();
void pls12_die();

INCLUDE_ASM("asm/nonmatchings/pls12", pls12_set);

INCLUDE_ASM("asm/nonmatchings/pls12", free_set_0027C770);

INCLUDE_ASM("asm/nonmatchings/pls12", pls12_move);

void pls12_move00(PLW *wk) {
    pls12_jmp_tbl__65[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pls12", pls12_int);

extern void (*pls12_mjmp_tbl0__78[2])();
void pls12_mov();
void pls12_mov(PLW *wk) {
    pls12_mjmp_tbl0__78[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pls12", pls12_mov00);

INCLUDE_ASM("asm/nonmatchings/pls12", pls12_mov01);

INCLUDE_ASM("asm/nonmatchings/pls12", pls12_move01);

INCLUDE_ASM("asm/nonmatchings/pls12", pls12_int1);

extern void (*pls12_mjmp_tbl1__119[2])();
void pls12_mov1();
void pls12_mov1(PLW *wk) {
    pls12_mjmp_tbl1__119[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pls12", pls12_mov10);

INCLUDE_ASM("asm/nonmatchings/pls12", pls12_mov11);

extern void (*pls12_jmp_tbl2__151[])();
void pls12_move02();
void pls12_move02(PLW *wk) {
    pls12_jmp_tbl2__151[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pls12", pls12_int2);

INCLUDE_ASM("asm/nonmatchings/pls12", pls12_mov2);

INCLUDE_ASM("asm/nonmatchings/pls12", pls12_mov20);

INCLUDE_ASM("asm/nonmatchings/pls12", pls12_mov21);

extern void (*pls12_jmp_tbl3__187[])();
void pls12_move03();
void pls12_move03(PLW *wk) {
    pls12_jmp_tbl3__187[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pls12", pls12_int3);

INCLUDE_ASM("asm/nonmatchings/pls12", pls12_mov3);

void pls12_die(PLW *wk) {
    wk->unk_004 += 1;
}

void pls12_ers(PLW *wk) {
    Push_work();
}
