#include "common.h"
#include "plw.h"
extern void (*pshl20_00_mov_jp__57[])();
void pshl20_000_mov();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK Push_hitck();
void pshl20_000_ers();

INCLUDE_ASM("asm/nonmatchings/pshl20", pshl20_00_set);

INCLUDE_ASM("asm/nonmatchings/pshl20", pshl20_000_move);

INCLUDE_ASM("asm/nonmatchings/pshl20", pshl20_000_int);

void pshl20_000_mov(PLW *wk) {
    pshl20_00_mov_jp__57[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl20", move_free_002AD670);

INCLUDE_ASM("asm/nonmatchings/pshl20", move_damg_002AD700);

INCLUDE_ASM("asm/nonmatchings/pshl20", pshl20_000_die);

void pshl20_000_ers(PLW *wk) {
    Push_hitck();
}
