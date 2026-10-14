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

s32 screen_lr_ck();
void pls12_mov01();
void pls12_mov01(PLW *wk) {
    if (screen_lr_ck() == 0) {
        wk->unk_004 += 1;
    }
}

extern void (*pls12_jmp_tbl1__104[])();
void pls12_move01();
void pls12_move01(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        pls12_jmp_tbl1__104[wk->unk_004]();
    }
}

INCLUDE_ASM("asm/nonmatchings/pls12", pls12_int1);

extern void (*pls12_mjmp_tbl1__119[2])();
void pls12_mov1();
void pls12_mov1(PLW *wk) {
    pls12_mjmp_tbl1__119[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pls12", pls12_mov10);

void pls12_mov11();
void pls12_mov11(PLW *wk) {
    if (screen_lr_ck() == 0) {
        wk->unk_004 += 1;
    }
}

extern void (*pls12_jmp_tbl2__151[])();
void pls12_move02();
void pls12_move02(PLW *wk) {
    pls12_jmp_tbl2__151[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pls12", pls12_int2);

extern void (*pls12_mjmp_tbl2__161[2])();
void pls12_mov2();
void pls12_mov2(PLW *wk) {
    wk->unk_01C[8] = 2;
    wk->unk_044[0x47] = -1;
    if (Sys->unk_13F[3] == 0) {
        pls12_mjmp_tbl2__161[wk->unk_005]();
    }
}

INCLUDE_ASM("asm/nonmatchings/pls12", pls12_mov20);

void pls12_mov21();
void pls12_mov21(PLW *wk) {
    if (screen_lr_ck() == 0) {
        wk->unk_004 += 1;
    }
}

extern void (*pls12_jmp_tbl3__187[])();
void pls12_move03();
void pls12_move03(PLW *wk) {
    pls12_jmp_tbl3__187[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pls12", pls12_int3);

void pls12_mov3();
void pls12_mov3(PLW *wk) {
    ef_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
    }
}

void pls12_die(PLW *wk) {
    wk->unk_004 += 1;
}

void pls12_ers(PLW *wk) {
    Push_work();
}
