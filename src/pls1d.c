#include "common.h"
#include "plw.h"
extern void (*pls1d_mv0_jmp_tbl__75[])();
void pls1d_mov0();
void pls1d_ers();
void pls1d_mv0_03();
void pls1d_die();

INCLUDE_ASM("asm/nonmatchings/pls1d", pls1d_set);

INCLUDE_ASM("asm/nonmatchings/pls1d", free_set_00282900);

INCLUDE_ASM("asm/nonmatchings/pls1d", pls1d_int);

INCLUDE_ASM("asm/nonmatchings/pls1d", pls1d_move);

INCLUDE_ASM("asm/nonmatchings/pls1d", pls1d_int0);

void pls1d_mov0(PLW *wk) {
    pls1d_mv0_jmp_tbl__75[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pls1d", pls1d_mv0_00);

INCLUDE_ASM("asm/nonmatchings/pls1d", pls1d_mv0_01);

INCLUDE_ASM("asm/nonmatchings/pls1d", pls1d_mv0_02);

void pls1d_mv0_03(PLW *wk) {

}

INCLUDE_ASM("asm/nonmatchings/pls1d", pls1d_move1);

INCLUDE_ASM("asm/nonmatchings/pls1d", pls1d_int1);

INCLUDE_ASM("asm/nonmatchings/pls1d", pls1d_mov1);

INCLUDE_ASM("asm/nonmatchings/pls1d", pls1d_move2);

INCLUDE_ASM("asm/nonmatchings/pls1d", pls1d_int2);

INCLUDE_ASM("asm/nonmatchings/pls1d", pls1d_mov2);

void pls1d_die(PLW *wk) {
    wk->unk_004 += 1;
    pls1d_ers(wk);
}

void pls1d_ers(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/pls1d", pls1d_pos_set);
