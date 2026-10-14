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
void pshl13_ers();

INCLUDE_ASM("asm/nonmatchings/pshl13", pshl13_00_set);

INCLUDE_ASM("asm/nonmatchings/pshl13", pshl13_00_move);

INCLUDE_ASM("asm/nonmatchings/pshl13", pshl13_00_int);

INCLUDE_ASM("asm/nonmatchings/pshl13", pshl13_00_mov);

INCLUDE_ASM("asm/nonmatchings/pshl13", pshl13_01_move);

INCLUDE_ASM("asm/nonmatchings/pshl13", pshl13_01_int);

INCLUDE_ASM("asm/nonmatchings/pshl13", pshl13_01_mov);

INCLUDE_ASM("asm/nonmatchings/pshl13", pshl13_01_die);

INCLUDE_ASM("asm/nonmatchings/pshl13", pshl13_01_die0);

INCLUDE_ASM("asm/nonmatchings/pshl13", pshl13_die);

INCLUDE_ASM("asm/nonmatchings/pshl13", pshl13_die0);

INCLUDE_ASM("asm/nonmatchings/pshl13", pshl13_die1);

void pshl13_ers(PLW *wk) {
    Push_hitck();
}
