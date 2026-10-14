#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 Push_work();
void pls0d_ers();
void pls0d_die();

INCLUDE_ASM("asm/nonmatchings/pls0d", pls0d_set);

INCLUDE_ASM("asm/nonmatchings/pls0d", free_set_00277AF0);

INCLUDE_ASM("asm/nonmatchings/pls0d", free_set2);

INCLUDE_ASM("asm/nonmatchings/pls0d", efct_set_00277C00);

INCLUDE_ASM("asm/nonmatchings/pls0d", pls0d_fr1_move);

INCLUDE_ASM("asm/nonmatchings/pls0d", pls0d_fr2_move);

INCLUDE_ASM("asm/nonmatchings/pls0d", pls0d_fr5_move);

INCLUDE_ASM("asm/nonmatchings/pls0d", pls0d_fr3_move);

INCLUDE_ASM("asm/nonmatchings/pls0d", pls0d_fr4_move);

INCLUDE_ASM("asm/nonmatchings/pls0d", pls0d_fr4_int);

INCLUDE_ASM("asm/nonmatchings/pls0d", pls0d_fr4_mov);

INCLUDE_ASM("asm/nonmatchings/pls0d", pls0d_move);

INCLUDE_ASM("asm/nonmatchings/pls0d", pls0d_fr1_int);

INCLUDE_ASM("asm/nonmatchings/pls0d", pls0d_fr2_int);

void pls0d_fr5_int();
void pls0d_fr5_int(PLW *wk) {
    pls0d_fr2_int(wk);
    M2C_FIELD(wk, s32 *, 0x6C) = 0x3F800000;
    M2C_FIELD(wk, s32 *, 0x68) = 0x3F800000;
    M2C_FIELD(wk, s32 *, 0x64) = 0x3F800000;
    M2C_FIELD(wk, s32 *, 0x60) = 0x3F800000;
}

INCLUDE_ASM("asm/nonmatchings/pls0d", pls0d_fr3_int);

INCLUDE_ASM("asm/nonmatchings/pls0d", pls0d_int);

INCLUDE_ASM("asm/nonmatchings/pls0d", pls0d_fr1_mov);

INCLUDE_ASM("asm/nonmatchings/pls0d", pls0d_fr2_mov);

INCLUDE_ASM("asm/nonmatchings/pls0d", pls0d_fr5_mov);

INCLUDE_ASM("asm/nonmatchings/pls0d", pls0d_mov);

INCLUDE_ASM("asm/nonmatchings/pls0d", pls0d_fr3_mov);

void pls0d_die(PLW *wk) {
    wk->unk_004 += 1;
}

void pls0d_ers(PLW *wk) {
    Push_work();
}
