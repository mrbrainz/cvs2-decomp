#include "common.h"
#include "plw.h"
extern void (*pshl28_jmp_tbl__44[])();
void pshl28_move();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK Push_hitck();
void pshl28_ers();

INCLUDE_ASM("asm/nonmatchings/pshl28", pshl28_set);

void pshl28_move(PLW *wk) {
    pshl28_jmp_tbl__44[wk->unk_01C[4]]();
}

INCLUDE_ASM("asm/nonmatchings/pshl28", pshl28_00_move);

INCLUDE_ASM("asm/nonmatchings/pshl28", pshl28_00_int);

INCLUDE_ASM("asm/nonmatchings/pshl28", pshl28_01_move);

INCLUDE_ASM("asm/nonmatchings/pshl28", pshl28_01_int);

INCLUDE_ASM("asm/nonmatchings/pshl28", pshl28_02_move);

INCLUDE_ASM("asm/nonmatchings/pshl28", pshl28_02_int);

INCLUDE_ASM("asm/nonmatchings/pshl28", pshl28_00_mov);

INCLUDE_ASM("asm/nonmatchings/pshl28", pshl28_00_die);

INCLUDE_ASM("asm/nonmatchings/pshl28", pshl28_00_die0);

INCLUDE_ASM("asm/nonmatchings/pshl28", pshl28_00_die1);

INCLUDE_ASM("asm/nonmatchings/pshl28", pshl28_03_move);

INCLUDE_ASM("asm/nonmatchings/pshl28", pshl28_03_int);

INCLUDE_ASM("asm/nonmatchings/pshl28", pshl28_03_mov);

INCLUDE_ASM("asm/nonmatchings/pshl28", pshl28_03_die);

INCLUDE_ASM("asm/nonmatchings/pshl28", pshl28_03_die0);

INCLUDE_ASM("asm/nonmatchings/pshl28", pshl28_03_die1);

void pshl28_ers(PLW *wk) {
    Push_hitck();
}
