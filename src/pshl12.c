#include "common.h"
#include "plw.h"
extern void (*pshl12_00_jmp_tbl__52[])();
void pshl12_00_move();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK Push_hitck();
void pshl12_ers();

INCLUDE_ASM("asm/nonmatchings/pshl12", pshl12_00_set);

INCLUDE_ASM("asm/nonmatchings/pshl12", pshl12_move);

void pshl12_00_move(PLW *wk) {
    pshl12_00_jmp_tbl__52[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl12", pshl12_00_int);

INCLUDE_ASM("asm/nonmatchings/pshl12", pshl12_00_mov);

INCLUDE_ASM("asm/nonmatchings/pshl12", pshl12_00_die);

void pshl12_ers(PLW *wk) {
    Push_hitck();
}

extern void (*pshl12_08_jmp_tbl__91[])();
void pshl12_08_move();
void pshl12_08_move(PLW *wk) {
    pshl12_08_jmp_tbl__91[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl12", pshl12_08_int);

INCLUDE_ASM("asm/nonmatchings/pshl12", pshl12_08_mov);

extern void (*pshl12_08_die_tbl__118[2])();
void pshl12_08_die();
void pshl12_08_die(PLW *wk) {
    pshl12_08_die_tbl__118[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl12", pshl12_08_die0);

INCLUDE_ASM("asm/nonmatchings/pshl12", pshl12_08_die1);
