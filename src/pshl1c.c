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
void pshl1c_ers();

INCLUDE_ASM("asm/nonmatchings/pshl1c", pshl1c_00_set);

INCLUDE_ASM("asm/nonmatchings/pshl1c", pshl1c_00_move);

INCLUDE_ASM("asm/nonmatchings/pshl1c", pshl1c_00_int);

INCLUDE_ASM("asm/nonmatchings/pshl1c", pshl1c_00_mov);

extern void (*pshl1c_00_die_tbl__87[2])();
void pshl1c_00_die();
void pshl1c_00_die(PLW *wk) {
    pshl1c_00_die_tbl__87[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl1c", pshl1c_00_die0);

INCLUDE_ASM("asm/nonmatchings/pshl1c", pshl1c_00_die1);

INCLUDE_ASM("asm/nonmatchings/pshl1c", pshl1c_01_int);

INCLUDE_ASM("asm/nonmatchings/pshl1c", pshl1c_02_move);

INCLUDE_ASM("asm/nonmatchings/pshl1c", pshl1c_02_mov);

extern void (*pshl1c_02_die_tbl__140[2])();
void pshl1c_02_die();
void pshl1c_02_die(PLW *wk) {
    pshl1c_02_die_tbl__140[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl1c", pshl1c_02_die0);

INCLUDE_ASM("asm/nonmatchings/pshl1c", pshl1c_02_die1);

INCLUDE_ASM("asm/nonmatchings/pshl1c", pshl1c_03_move);

INCLUDE_ASM("asm/nonmatchings/pshl1c", pshl1c_03_int);

INCLUDE_ASM("asm/nonmatchings/pshl1c", pshl1c_03_mov);

INCLUDE_ASM("asm/nonmatchings/pshl1c", pshl1c_03_die);

INCLUDE_ASM("asm/nonmatchings/pshl1c", pshl1c_04_move);

INCLUDE_ASM("asm/nonmatchings/pshl1c", pshl1c_04_int);

INCLUDE_ASM("asm/nonmatchings/pshl1c", pshl1c_04_mov);

INCLUDE_ASM("asm/nonmatchings/pshl1c", pshl1c_05_move);

INCLUDE_ASM("asm/nonmatchings/pshl1c", pshl1c_05_int);

INCLUDE_ASM("asm/nonmatchings/pshl1c", pshl1c_05_mov);

INCLUDE_ASM("asm/nonmatchings/pshl1c", pshl1c_die);

void pshl1c_ers(PLW *wk) {
    Push_hitck();
}
