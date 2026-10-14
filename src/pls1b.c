#include "common.h"
#include "plw.h"
void pls1b_mov7_04();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
void pls1b_mov7_01();
void pls1b_die();
#include "m2c.h"
s32 Push_work();
void pls1b_ers();

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_set);

INCLUDE_ASM("asm/nonmatchings/pls1b", free_set_00280B50);

INCLUDE_ASM("asm/nonmatchings/pls1b", efct_set_00280BF0);

INCLUDE_ASM("asm/nonmatchings/pls1b", efct_set_k);

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_move);

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_int);

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_mov);

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_move1);

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_int1);

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_move2);

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_mov2);

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_movea);

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_mova);

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_move3);

extern void (*pls1b_mov3_tbl__185[2])();
void pls1b_mov3();
void pls1b_mov3(PLW *wk) {
    pls1b_mov3_tbl__185[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_mov3_00);

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_mov3_01);

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_move4);

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_int4);

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_mov4);

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_move5);

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_int5);

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_move6);

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_int6);

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_mov6);

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_move7);

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_int7);

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_mov7);

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_mov7_00);

void pls1b_mov7_01(void *a0) {
    void *temp_a1;

    temp_a1 = M2C_FIELD(a0, void **, 0x18);
    pls1b_mov7_sub(a0, temp_a1, M2C_FIELD(temp_a1, void **, 0x3B0));
}

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_mov7_02);

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_mov7_03);

void pls1b_mov7_04(void *a0) {
    void *temp_a2;

    temp_a2 = M2C_FIELD(a0, void **, 0x18);
    pls1b_mov7_sub(a0, M2C_FIELD(temp_a2, void **, 0x3B0), temp_a2);
}

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_mov7_05);

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_mov7_sub);

INCLUDE_ASM("asm/nonmatchings/pls1b", daimon_char_set);

INCLUDE_ASM("asm/nonmatchings/pls1b", s_daimon_char_set);

INCLUDE_ASM("asm/nonmatchings/pls1b", daimon_rl_set);

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_move8);

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_int8);

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_mov8);

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_move9);

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_int9);

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_mov9);

INCLUDE_ASM("asm/nonmatchings/pls1b", raijin_pos);

void pls1b_die(PLW *wk) {
    wk->unk_004 += 1;
    M2C_FIELD(wk, s32 *, 0x84) = 0;
    pls1b_ers();
}

void pls1b_ers(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_pos_set);

INCLUDE_ASM("asm/nonmatchings/pls1b", daimon_pos_init);

INCLUDE_ASM("asm/nonmatchings/pls1b", daimon_pos_set);
