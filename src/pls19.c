#include "common.h"
#include "plw.h"
extern void (*pls19_jmp_tbl__70[])();
void pls19_move00();
s32 Push_work();
void pls19_ers();
void pls19_die();

INCLUDE_ASM("asm/nonmatchings/pls19", pls19_set);

INCLUDE_ASM("asm/nonmatchings/pls19", free_set_0027EB90);

INCLUDE_ASM("asm/nonmatchings/pls19", pls19_move);

void pls19_move00(PLW *wk) {
    pls19_jmp_tbl__70[wk->unk_004]();
}

extern void (*pls19_jmp_tbl1__75[])();
void pls19_move01();
void pls19_move01(PLW *wk) {
    pls19_jmp_tbl1__75[wk->unk_004]();
}

extern void (*pls19_jmp_tbl2__80[])();
void pls19_move02();
void pls19_move02(PLW *wk) {
    pls19_jmp_tbl2__80[wk->unk_004]();
}

extern void (*pls19_jmp_tbl3__85[])();
void pls19_move03();
void pls19_move03(PLW *wk) {
    pls19_jmp_tbl3__85[wk->unk_004]();
}

extern void (*pls19_jmp_tbl4__90[])();
void pls19_move04();
void pls19_move04(PLW *wk) {
    pls19_jmp_tbl4__90[wk->unk_004]();
}

extern void (*pls19_jmp_tbl5__95[])();
void pls19_move05();
void pls19_move05(PLW *wk) {
    pls19_jmp_tbl5__95[wk->unk_004]();
}

extern void (*pls19_jmp_tbl6__100[])();
void pls19_move06();
void pls19_move06(PLW *wk) {
    pls19_jmp_tbl6__100[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pls19", pls19_int0);

extern void (*pls19_mjmp_tbl0__115[2])();
void pls19_mov();
void pls19_mov(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        pls19_mjmp_tbl0__115[wk->unk_005]();
    }
}

INCLUDE_ASM("asm/nonmatchings/pls19", pls19_mov00);

s32 screen_lr_ck();
void pls19_mov01();
void pls19_mov01(PLW *wk) {
    if (screen_lr_ck() == 0) {
        wk->unk_004 += 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/pls19", pls19_int1);

extern void (*pls19_mjmp_tbl0__151[2])();
void pls19_mov1();
void pls19_mov1(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        pls19_mjmp_tbl0__151[wk->unk_005]();
    }
}

INCLUDE_ASM("asm/nonmatchings/pls19", pls19_mov10);

void pls19_mov11();
void pls19_mov11(PLW *wk) {
    if (screen_lr_ck() == 0) {
        wk->unk_004 += 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/pls19", pls19_int2);

extern void (*pls19_mjmp_tbl2__186[])();
void pls19_mov2();
void pls19_mov2(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        pls19_mjmp_tbl2__186[wk->unk_005]();
    }
}

INCLUDE_ASM("asm/nonmatchings/pls19", pls19_mov20);

INCLUDE_ASM("asm/nonmatchings/pls19", pls19_mov21);

INCLUDE_ASM("asm/nonmatchings/pls19", pls19_mov22);

INCLUDE_ASM("asm/nonmatchings/pls19", pls19_int3);

extern void (*pls19_mjmp_tbl0__231[])();
void pls19_mov3();
void pls19_mov3(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        pls19_mjmp_tbl0__231[wk->unk_005]();
    }
}

INCLUDE_ASM("asm/nonmatchings/pls19", pls19_mov30);

INCLUDE_ASM("asm/nonmatchings/pls19", pls19_mov31);

INCLUDE_ASM("asm/nonmatchings/pls19", pls19_mov32);

INCLUDE_ASM("asm/nonmatchings/pls19", pls19_int4);

extern void (*pls19_mjmp_tbl4__277[2])();
void pls19_mov4();
void pls19_mov4(PLW *wk) {
    pls19_mjmp_tbl4__277[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pls19", pls19_mov40);

INCLUDE_ASM("asm/nonmatchings/pls19", pls19_int5);

extern void (*pls19_mjmp_tbl5__300[2])();
void pls19_mov5();
void pls19_mov5(PLW *wk) {
    pls19_mjmp_tbl5__300[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pls19", pls19_mov50);

INCLUDE_ASM("asm/nonmatchings/pls19", pls19_int6);

extern void (*pls19_mjmp_tbl6__328[2])();
void pls19_mov6();
void pls19_mov6(PLW *wk) {
    pls19_mjmp_tbl6__328[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pls19", pls19_mov60);

void pls19_die(PLW *wk) {
    wk->unk_004 += 1;
}

void pls19_ers(PLW *wk) {
    Push_work();
}
