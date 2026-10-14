#include "common.h"
#include "plw.h"
extern void (*pshl19_00_jmp_tbl__52[])();
void pshl19_00_move();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK Push_hitck();
void pshl19_ers();

INCLUDE_ASM("asm/nonmatchings/pshl19", pshl19_set);

INCLUDE_ASM("asm/nonmatchings/pshl19", pshl19_move);

void pshl19_00_move(PLW *wk) {
    pshl19_00_jmp_tbl__52[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl19", pshl19_00_int);

INCLUDE_ASM("asm/nonmatchings/pshl19", pshl19_00_mov);

INCLUDE_ASM("asm/nonmatchings/pshl19", pshl19_00_die);

INCLUDE_ASM("asm/nonmatchings/pshl19", pshl19_00_die0);

INCLUDE_ASM("asm/nonmatchings/pshl19", pshl19_00_die1);

INCLUDE_ASM("asm/nonmatchings/pshl19", pshl19_01_move);

INCLUDE_ASM("asm/nonmatchings/pshl19", pshl19_01_int);

INCLUDE_ASM("asm/nonmatchings/pshl19", pshl19_01_mov);

INCLUDE_ASM("asm/nonmatchings/pshl19", pshl19_01_die);

INCLUDE_ASM("asm/nonmatchings/pshl19", pshl19_01_die0);

INCLUDE_ASM("asm/nonmatchings/pshl19", pshl19_01_die1);

INCLUDE_ASM("asm/nonmatchings/pshl19", pshl19_02_move);

INCLUDE_ASM("asm/nonmatchings/pshl19", pshl19_02_int);

INCLUDE_ASM("asm/nonmatchings/pshl19", pshl19_02_mov);

INCLUDE_ASM("asm/nonmatchings/pshl19", pshl19_02_mov0);

INCLUDE_ASM("asm/nonmatchings/pshl19", pshl19_02_mov1);

INCLUDE_ASM("asm/nonmatchings/pshl19", pshl19_02_pos);

INCLUDE_ASM("asm/nonmatchings/pshl19", pshl19_02_die);

INCLUDE_ASM("asm/nonmatchings/pshl19", pshl19_02_die0);

INCLUDE_ASM("asm/nonmatchings/pshl19", pshl19_02_die1);

INCLUDE_ASM("asm/nonmatchings/pshl19", pshl19_03_move);

INCLUDE_ASM("asm/nonmatchings/pshl19", pshl19_03_int);

INCLUDE_ASM("asm/nonmatchings/pshl19", pshl19_03_mov);

INCLUDE_ASM("asm/nonmatchings/pshl19", pshl19_03_mov00);

INCLUDE_ASM("asm/nonmatchings/pshl19", pshl19_03_mov01);

INCLUDE_ASM("asm/nonmatchings/pshl19", pshl19_03_die);

INCLUDE_ASM("asm/nonmatchings/pshl19", pshl19_04_move);

INCLUDE_ASM("asm/nonmatchings/pshl19", pshl19_04_int);

INCLUDE_ASM("asm/nonmatchings/pshl19", pshl19_04_mov);

INCLUDE_ASM("asm/nonmatchings/pshl19", pshl19_04_die);

INCLUDE_ASM("asm/nonmatchings/pshl19", pshl19_05_move);

INCLUDE_ASM("asm/nonmatchings/pshl19", pshl19_05_int);

INCLUDE_ASM("asm/nonmatchings/pshl19", pshl19_05_mov);

INCLUDE_ASM("asm/nonmatchings/pshl19", pshl19_05_die);

void pshl19_ers(PLW *wk) {
    Push_hitck();
}
