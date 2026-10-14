#include "common.h"
#include "plw.h"
void pshl14_0a_die();
void pshl14_04_die();
void pshl14_02_die();
extern void (*pshl14_00_jmp_tbl__52[])();
void pshl14_00_move();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK Push_hitck();
void pshl14_ers();

INCLUDE_ASM("asm/nonmatchings/pshl14", pshl14_00_set);

INCLUDE_ASM("asm/nonmatchings/pshl14", pshl14_move);

void pshl14_00_move(PLW *wk) {
    pshl14_00_jmp_tbl__52[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl14", pshl14_00_int);

INCLUDE_ASM("asm/nonmatchings/pshl14", pshl14_00_mov);

INCLUDE_ASM("asm/nonmatchings/pshl14", pshl14_00_die);

void pshl14_ers(PLW *wk) {
    Push_hitck();
}

INCLUDE_ASM("asm/nonmatchings/pshl14", pshl14_04_move);

INCLUDE_ASM("asm/nonmatchings/pshl14", pshl14_04_int);

INCLUDE_ASM("asm/nonmatchings/pshl14", pshl14_04_mov);

void pshl14_04_die(PLW *wk) {
    PLW *temp_a1;

    temp_a1 = wk->owner;
    wk->unk_004 += 1;
    temp_a1->unk_1D6 -= 1;
}

INCLUDE_ASM("asm/nonmatchings/pshl14", pshl14_06_move);

INCLUDE_ASM("asm/nonmatchings/pshl14", pshl14_06_int);

INCLUDE_ASM("asm/nonmatchings/pshl14", pshl14_06_mov);

INCLUDE_ASM("asm/nonmatchings/pshl14", pshl14_06_die);

INCLUDE_ASM("asm/nonmatchings/pshl14", pshl14_08_move);

INCLUDE_ASM("asm/nonmatchings/pshl14", pshl14_08_int);

INCLUDE_ASM("asm/nonmatchings/pshl14", pshl14_08_mov);

INCLUDE_ASM("asm/nonmatchings/pshl14", pshl14_08_die);

INCLUDE_ASM("asm/nonmatchings/pshl14", pshl14_0a_move);

INCLUDE_ASM("asm/nonmatchings/pshl14", pshl14_0a_int);

INCLUDE_ASM("asm/nonmatchings/pshl14", pshl14_0a_mov);

INCLUDE_ASM("asm/nonmatchings/pshl14", pshl14_02_move);

INCLUDE_ASM("asm/nonmatchings/pshl14", pshl14_02_int);

INCLUDE_ASM("asm/nonmatchings/pshl14", pshl14_02_mov);

void pshl14_02_die(PLW *wk) {
    PLW *temp_a1;

    temp_a1 = wk->owner;
    wk->unk_004 += 1;
    temp_a1->unk_1D6 -= 1;
}

void pshl14_0a_die(PLW *wk) {
    PLW *temp_a1;

    temp_a1 = wk->owner;
    wk->unk_004 += 1;
    temp_a1->unk_1D6 -= 1;
}
