#include "common.h"
#include "plw.h"
extern void (*pshl25_00_die_tbl__142[])();
void pshl25_00_die();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK Push_hitck();
void pshl25_ers();

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_set);

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_00_move);

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_00_int);

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_00_mov);

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_00_mov0);

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_00_mov1);

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_00_mov2);

void pshl25_00_die(PLW *wk) {
    pshl25_00_die_tbl__142[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_00_die0);

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_00_die1);

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_00_die2);

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_01_move);

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_01_int);

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_01_mov);

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_01_die);

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_01_die0);

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_01_die1);

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_02_move);

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_02_int);

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_02_mov);

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_02_die);

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_02_die0);

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_02_die1);

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_03_move);

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_03_int);

extern void (*pshl25_03_mov_tbl__289[])();
void pshl25_03_mov();
void pshl25_03_mov(PLW *wk) {
    pshl25_03_mov_tbl__289[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_03_00);

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_03_01);

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_03_02);

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_03_03);

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_03_04);

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_03_die);

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_03_die0);

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_03_die1);

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_04_move);

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_04_int);

extern void (*pshl25_04_mov_tbl__389[])();
void pshl25_04_mov();
void pshl25_04_mov(PLW *wk) {
    pshl25_04_mov_tbl__389[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_04_00);

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_04_01);

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_04_02);

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_05_move);

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_05_int);

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_05_mov);

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_05_die);

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_05_die0);

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_05_die1);

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_06_move);

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_06_int);

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_06_mov);

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_06_die);

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_06_die0);

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_06_die1);

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_07_move);

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_07_int);

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_07_mov);

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_07_mov0);

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_07_mov1);

INCLUDE_ASM("asm/nonmatchings/pshl25", pshl25_07_mov2);

void pshl25_ers(PLW *wk) {
    Push_hitck();
}
