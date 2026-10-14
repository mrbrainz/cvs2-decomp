#include "common.h"
#include "plw.h"
#include "m2c.h"
extern void (*pls1d_mv0_jmp_tbl__75[])();
void pls1d_mov0();
void pls1d_ers();
void pls1d_mv0_03();
void pls1d_die();

INCLUDE_ASM("asm/nonmatchings/pls1d", pls1d_set);

INCLUDE_ASM("asm/nonmatchings/pls1d", free_set_00282900);

INCLUDE_ASM("asm/nonmatchings/pls1d", pls1d_int);

INCLUDE_ASM("asm/nonmatchings/pls1d", pls1d_move);

void pls1d_int0();
void pls1d_int0(PLW *wk) {
    if (wk->owner->frm_02 != 0) {
        pls1d_int(wk);
    }
}

void pls1d_mov0(PLW *wk) {
    pls1d_mv0_jmp_tbl__75[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pls1d", pls1d_mv0_00);

INCLUDE_ASM("asm/nonmatchings/pls1d", pls1d_mv0_01);

void pls1d_mv0_02();
void pls1d_mv0_02(PLW *wk) {
    ef_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->unk_005 += 1;
    }
}

void pls1d_mv0_03(PLW *wk) {

}

INCLUDE_ASM("asm/nonmatchings/pls1d", pls1d_move1);

INCLUDE_ASM("asm/nonmatchings/pls1d", pls1d_int1);

M2C_UNK pl_rate_add();
s32 screen_lr_ck(PLW *);
void pls1d_mov1();
void pls1d_mov1(PLW *wk) {
    pl_rate_add();
    if (screen_lr_ck(wk) == 0) {
        wk->unk_004 += 1;
        wk->unk_002[0] = 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/pls1d", pls1d_move2);

void pls1d_int2();
void pls1d_int2(PLW *wk) {
    if (wk->owner->frm_02 == 2) {
        pls1d_int(wk);
        wk->unk_01C[0xA] = 4;
        wk->unk_01C[0xB] = 1;
    }
}

void pls1d_mov2();
void pls1d_mov2(PLW *wk) {
    pls1d_pos_set(wk);
    ef_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_002[0] = 0;
    }
}

void pls1d_die(PLW *wk) {
    wk->unk_004 += 1;
    pls1d_ers(wk);
}

void pls1d_ers(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/pls1d", pls1d_pos_set);
