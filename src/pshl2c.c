#include "common.h"
#include "plw.h"
void pshl2c_201();
extern void (*pshl2c_02_jmp_tbl__242[])();
void pshl2c_02_mov();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK Push_hitck();
void pshl2c_ers();

INCLUDE_ASM("asm/nonmatchings/pshl2c", pshl2c_set);

extern void (*pshl2c_jmp_tbl__44[])();
void pshl2c_move();
void pshl2c_move(PLW *wk) {
    pshl2c_jmp_tbl__44[wk->unk_01C[4]]();
}

INCLUDE_ASM("asm/nonmatchings/pshl2c", pshl2c_00_move);

INCLUDE_ASM("asm/nonmatchings/pshl2c", pshl2c_00_int);

INCLUDE_ASM("asm/nonmatchings/pshl2c", pshl2c_00_mov);

INCLUDE_ASM("asm/nonmatchings/pshl2c", pshl2c_000);

INCLUDE_ASM("asm/nonmatchings/pshl2c", pshl2c_001);

INCLUDE_ASM("asm/nonmatchings/pshl2c", pshl2c_002);

INCLUDE_ASM("asm/nonmatchings/pshl2c", pshl2c_003);

INCLUDE_ASM("asm/nonmatchings/pshl2c", pshl2c_004);

INCLUDE_ASM("asm/nonmatchings/pshl2c", pshl2c_005);

extern void (*pshl2c_00_die_tbl__138[2])();
void pshl2c_00_die();
void pshl2c_00_die(PLW *wk) {
    pshl2c_00_die_tbl__138[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl2c", pshl2c_00_die0);

INCLUDE_ASM("asm/nonmatchings/pshl2c", pshl2c_00_die1);

INCLUDE_ASM("asm/nonmatchings/pshl2c", pshl2c_01_move);

INCLUDE_ASM("asm/nonmatchings/pshl2c", pshl2c_01_int);

INCLUDE_ASM("asm/nonmatchings/pshl2c", pshl2c_01_mov);

INCLUDE_ASM("asm/nonmatchings/pshl2c", pshl2c_100);

INCLUDE_ASM("asm/nonmatchings/pshl2c", pshl2c_101);

INCLUDE_ASM("asm/nonmatchings/pshl2c", pshl2c_102);

extern void (*pshl2c_00_die_tbl__207[2])();
void pshl2c_01_die();
void pshl2c_01_die(PLW *wk) {
    pshl2c_00_die_tbl__207[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl2c", pshl2c_01_die0);

INCLUDE_ASM("asm/nonmatchings/pshl2c", pshl2c_01_die1);

INCLUDE_ASM("asm/nonmatchings/pshl2c", pshl2c_02_move);

INCLUDE_ASM("asm/nonmatchings/pshl2c", pshl2c_02_int);

void pshl2c_02_mov(PLW *wk) {
    pshl2c_02_jmp_tbl__242[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pshl2c", pshl2c_200);

void pshl2c_201(PLW *wk) {
    wk->unk_002[0] = 0;
    wk->unk_004 = 2;
    wk->unk_000 = 2;
}

INCLUDE_ASM("asm/nonmatchings/pshl2c", pshl2c_02_die);

void pshl2c_ers(PLW *wk) {
    Push_hitck();
}

INCLUDE_ASM("asm/nonmatchings/pshl2c", pshl2c_char_set);

INCLUDE_ASM("asm/nonmatchings/pshl2c", pshl2c_char_set2);

INCLUDE_ASM("asm/nonmatchings/pshl2c", pshl2c_se_set);
