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
void pshl17_00_ers();

INCLUDE_ASM("asm/nonmatchings/pshl17", pshl17_00_set);

INCLUDE_ASM("asm/nonmatchings/pshl17", pshl17_00_move);

INCLUDE_ASM("asm/nonmatchings/pshl17", pshl17_00_int);

INCLUDE_ASM("asm/nonmatchings/pshl17", pshl17_00_mov);

extern void (*pshl17_00_die_tbl__72[2])();
void pshl17_00_die();
void pshl17_00_die(PLW *wk) {
    pshl17_00_die_tbl__72[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl17", pshl17_00_die0);

INCLUDE_ASM("asm/nonmatchings/pshl17", pshl17_00_die1);

void pshl17_00_ers(PLW *wk) {
    Push_hitck();
}
