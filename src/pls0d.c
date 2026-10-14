#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 Push_work();
void pls0d_ers();
void pls0d_die();

void efct_set_00277C00(s32, s32);
void free_set_00277AF0(s32, s32);
void free_set2(s32, s32);
void pls0d_set();
void pls0d_set(PLW *arg0, s32 arg1) {
    u32 temp_v1;

    temp_v1 = arg1 & 0xFF;
    switch (temp_v1) {
    case 0:
        efct_set_00277C00((s32) arg0, 2);
        return;
    case 1:
        free_set_00277AF0((s32) arg0, 0);
        return;
    case 2:
        free_set_00277AF0((s32) arg0, 1);
        return;
    case 3:
        free_set_00277AF0((s32) arg0, 3);
        return;
    case 4:
        free_set2((s32) arg0, 4);
        return;
    case 5:
        free_set_00277AF0((s32) arg0, 5);
        /* fallthrough */
    default:
        return;
    }
}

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
