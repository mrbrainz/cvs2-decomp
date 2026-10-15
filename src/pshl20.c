#include "common.h"
#include "plw.h"
#include "m2c.h"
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

extern void (*pshl20_000_jmp_tbl__44[])();
void pshl20_000_move();
void pshl20_000_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl20_000_jmp_tbl__44[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl20", pshl20_000_int);

void pshl20_000_mov(PLW *wk) {
    pshl20_00_mov_jp__57[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl20", move_free_002AD670);

void pshl_tbl_set2(s32, s32);
void move_damg_002AD700();
void move_damg_002AD700(s32 a0) {
    M2C_FIELD(a0, s8 *, 0) = 1;
    M2C_FIELD(a0, s16 *, 0x144) = 0xFF;
    M2C_FIELD(a0, s8 *, 5) = 0;
    pshl_tbl_set2(a0, 0);
}

void pshl20_000_die();
void pshl20_000_die(PLW *wk) {
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_a1_3AC;
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_a2_3AC;
    PLW *temp_a1;
    PLW *temp_a2;

    temp_a1 = wk->owner;

    fa_temp_a1_3AC = (void *)temp_a1;
    temp_a2 = temp_a1->opp;
    fa_temp_a2_3AC = (void *)temp_a2;
    wk->unk_004 += 1;
    wk->unk_002[0] = 0;
    if (wk->unk_14F[2] != 0) {
        if (M2C_FIELD(temp_a2, PLW **, 0x3AC) == wk) {
            fa_temp_a2_3AC->v = 0;
        }
    } else {
        fa_temp_a1_3AC->v = 0;
    }
}

void pshl20_000_ers(PLW *wk) {
    Push_hitck();
}
