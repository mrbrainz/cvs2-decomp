#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK Push_hitck();
void pshl1d_00_ers();

INCLUDE_ASM("asm/nonmatchings/pshl1d", pshl1d_set);

INCLUDE_ASM("asm/nonmatchings/pshl1d", pshl1d_00_move);

INCLUDE_ASM("asm/nonmatchings/pshl1d", pshl1d_00_int);

INCLUDE_ASM("asm/nonmatchings/pshl1d", pshl1d_00_mov);

INCLUDE_ASM("asm/nonmatchings/pshl1d", pshl1d_01_move);

INCLUDE_ASM("asm/nonmatchings/pshl1d", pshl1d_01_int);

INCLUDE_ASM("asm/nonmatchings/pshl1d", pshl1d_02_move);

INCLUDE_ASM("asm/nonmatchings/pshl1d", pshl1d_02_int);

INCLUDE_ASM("asm/nonmatchings/pshl1d", pshl1d_02_mov);

INCLUDE_ASM("asm/nonmatchings/pshl1d", pshl1d_03_move);

INCLUDE_ASM("asm/nonmatchings/pshl1d", pshl1d_03_int);

INCLUDE_ASM("asm/nonmatchings/pshl1d", pshl1d_04_move);

INCLUDE_ASM("asm/nonmatchings/pshl1d", pshl1d_04_int);

INCLUDE_ASM("asm/nonmatchings/pshl1d", pshl1d_04_mov);

extern void (*pshl1d_00_die_tbl__169[2])();
void pshl1d_00_die();
void pshl1d_00_die(PLW *wk) {
    pshl1d_00_die_tbl__169[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl1d", pshl1d_00_die0);

M2C_UNK shell_char_move();
void pshl1d_00_die1();
void pshl1d_00_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
    }
    shell_char_move();
}

void pshl1d_00_ers(PLW *wk) {
    wk->unk_14C = 0;
    Push_hitck();
}
