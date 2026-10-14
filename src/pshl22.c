#include "common.h"
#include "plw.h"
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK Push_hitck();
void pshl22_00_ers();

INCLUDE_ASM("asm/nonmatchings/pshl22", pshl22_set);

INCLUDE_ASM("asm/nonmatchings/pshl22", pshl22_00_move);

INCLUDE_ASM("asm/nonmatchings/pshl22", pshl22_00_int);

INCLUDE_ASM("asm/nonmatchings/pshl22", pshl22_00_mov);

INCLUDE_ASM("asm/nonmatchings/pshl22", pshl22_01_move);

INCLUDE_ASM("asm/nonmatchings/pshl22", pshl22_01_int);

INCLUDE_ASM("asm/nonmatchings/pshl22", pshl22_01_mov);

INCLUDE_ASM("asm/nonmatchings/pshl22", pshl22_02_move);

INCLUDE_ASM("asm/nonmatchings/pshl22", pshl22_02_int);

INCLUDE_ASM("asm/nonmatchings/pshl22", pshl22_02_mov);

INCLUDE_ASM("asm/nonmatchings/pshl22", pshl22_03_move);

INCLUDE_ASM("asm/nonmatchings/pshl22", pshl22_03_int);

INCLUDE_ASM("asm/nonmatchings/pshl22", pshl22_03_mov);

INCLUDE_ASM("asm/nonmatchings/pshl22", pshl22_00_die);

INCLUDE_ASM("asm/nonmatchings/pshl22", pshl22_00_die0);

INCLUDE_ASM("asm/nonmatchings/pshl22", pshl22_00_die1);

void pshl22_00_ers(PLW *wk) {
    Push_hitck();
}

INCLUDE_ASM("asm/nonmatchings/pshl22", pshl22_char_set);

INCLUDE_ASM("asm/nonmatchings/pshl22", pshl22_init_comn);
