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
void pshl18_00_ers();

INCLUDE_ASM("asm/nonmatchings/pshl18", pshl18_00_set);

extern void (*pshl18_00_jmp_tbl__44[])();
void pshl18_00_move();
void pshl18_00_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl18_00_jmp_tbl__44[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl18", pshl18_00_int);

INCLUDE_ASM("asm/nonmatchings/pshl18", pshl18_00_mov);

extern void (*pshl18_00_die_tbl__88[2])();
void pshl18_00_die();
void pshl18_00_die(PLW *wk) {
    pshl18_00_die_tbl__88[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl18", pshl18_00_die0);

INCLUDE_ASM("asm/nonmatchings/pshl18", pshl18_00_die1);

void pshl18_00_ers(PLW *wk) {
    Push_hitck();
}
