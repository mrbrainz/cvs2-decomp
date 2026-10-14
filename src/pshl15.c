#include "common.h"
#include "plw.h"
extern void (*type00_mov_jp__62_0039B940[])();
void type00_mov_002DABD0();
void pshl15_die();
void move_damg_002DAC90();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK Push_hitck();
void pshl15_ers();

INCLUDE_ASM("asm/nonmatchings/pshl15", ps2McGetInfo);

INCLUDE_ASM("asm/nonmatchings/pshl15", ps2McChdir);

INCLUDE_ASM("asm/nonmatchings/pshl15", ps2McMkdir);

INCLUDE_ASM("asm/nonmatchings/pshl15", ps2McGetDir);

INCLUDE_ASM("asm/nonmatchings/pshl15", ps2McFormat);

INCLUDE_ASM("asm/nonmatchings/pshl15", ps2McOpen);

INCLUDE_ASM("asm/nonmatchings/pshl15", ps2McClose);

INCLUDE_ASM("asm/nonmatchings/pshl15", ps2McSeek);

INCLUDE_ASM("asm/nonmatchings/pshl15", ps2McRead);

INCLUDE_ASM("asm/nonmatchings/pshl15", ps2McWrite);

INCLUDE_ASM("asm/nonmatchings/pshl15", ps2McFlush);

INCLUDE_ASM("asm/nonmatchings/pshl15", ps2McDelete);

INCLUDE_ASM("asm/nonmatchings/pshl15", ps2McGetEntSpace);

INCLUDE_ASM("asm/nonmatchings/pshl15", pshl15_set);

extern void (*pshl15_move_jmp_tbl__44[2])();
void pshl15_move();
void pshl15_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl15_move_jmp_tbl__44[wk->unk_01C[4]]();
}

extern void (*type00_move_jmp_tbl__52_0039B930[])();
void type00_move_002DAAB0();
void type00_move_002DAAB0(PLW *wk) {
    type00_move_jmp_tbl__52_0039B930[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl15", type00_int_002DAAD0);

void type00_mov_002DABD0(PLW *wk) {
    type00_mov_jp__62_0039B940[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl15", move_free_002DABF0);

void move_damg_002DAC90(PLW *wk) {
    wk->unk_000 = 1;
    wk->unk_144 = 0xFF;
    wk->unk_005 = 0;
}

void pshl15_die(PLW *wk) {
    wk->unk_004 += 1;
    wk->unk_002[0] = 0;
}

void pshl15_ers(PLW *wk) {
    Push_hitck();
}
