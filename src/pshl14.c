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

extern void (*pshl14_jmp_tbl__44[])();
void pshl14_move();
void pshl14_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl14_jmp_tbl__44[wk->unk_01C[4]]();
}

void pshl14_00_move(PLW *wk) {
    pshl14_00_jmp_tbl__52[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl14", pshl14_00_int);

INCLUDE_ASM("asm/nonmatchings/pshl14", pshl14_00_mov);

INCLUDE_ASM("asm/nonmatchings/pshl14", pshl14_00_die);

void pshl14_ers(PLW *wk) {
    Push_hitck();
}

extern void (*pshl14_04_jmp_tbl__99[])();
void pshl14_04_move();
void pshl14_04_move(PLW *wk) {
    pshl14_04_jmp_tbl__99[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl14", pshl14_04_int);

INCLUDE_ASM("asm/nonmatchings/pshl14", pshl14_04_mov);

void pshl14_04_die(PLW *wk) {
    PLW *temp_a1;

    temp_a1 = wk->owner;
    wk->unk_004 += 1;
    temp_a1->unk_1D6 -= 1;
}

extern void (*pshl14_06_jmp_tbl__131[])();
void pshl14_06_move();
void pshl14_06_move(PLW *wk) {
    pshl14_06_jmp_tbl__131[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl14", pshl14_06_int);

INCLUDE_ASM("asm/nonmatchings/pshl14", pshl14_06_mov);

INCLUDE_ASM("asm/nonmatchings/pshl14", pshl14_06_die);

extern void (*pshl14_08_jmp_tbl__197[])();
void pshl14_08_move();
void pshl14_08_move(PLW *wk) {
    pshl14_08_jmp_tbl__197[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl14", pshl14_08_int);

INCLUDE_ASM("asm/nonmatchings/pshl14", pshl14_08_mov);

INCLUDE_ASM("asm/nonmatchings/pshl14", pshl14_08_die);

extern void (*pshl14_0a_jmp_tbl__245[])();
void pshl14_0a_move();
void pshl14_0a_move(PLW *wk) {
    pshl14_0a_jmp_tbl__245[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl14", pshl14_0a_int);

INCLUDE_ASM("asm/nonmatchings/pshl14", pshl14_0a_mov);

extern void (*pshl14_02_jmp_tbl__269[])();
void pshl14_02_move();
void pshl14_02_move(PLW *wk) {
    pshl14_02_jmp_tbl__269[wk->unk_004]();
}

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
