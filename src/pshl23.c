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
void pshl23_ers();

INCLUDE_ASM("asm/nonmatchings/pshl23", pshl23_set);

extern void (*pshl23_jmp_tbl__53[])();
void pshl23_move();
void pshl23_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl23_jmp_tbl__53[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl23", pshl23_int);

INCLUDE_ASM("asm/nonmatchings/pshl23", pshl23_mov);

INCLUDE_ASM("asm/nonmatchings/pshl23", pshl23_die);

void pshl23_ers(PLW *wk) {
    Push_hitck();
}
