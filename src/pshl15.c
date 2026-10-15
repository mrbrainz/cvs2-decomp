#include "common.h"
#include "plw.h"
#include "m2c.h"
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

void pshl15_move();
void pshl15_set();
void pshl15_set(PLW *wk) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = pshl15_move;
        M2C_FIELD(temp_v0, s8 *, 0x20) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x21) = 0;
        M2C_FIELD(temp_v0, u8 *, 0x142) = (u8) wk->unk_142;
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, PLW **, 0x18) = wk;
        M2C_FIELD(temp_v0, u8 *, 0x15C) = (u8) wk->unk_15C;
        M2C_FIELD(temp_v0, s8 *, 0xAF) = (s8) wk->unk_0AF;
        M2C_FIELD(temp_v0, s16 *, 0x15A) = (s16) wk->unk_15A;
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) wk->unk_548;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) wk->unk_001;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x24) = 2;
    }
    M2C_FIELD(wk, void **, 0x3AC) = temp_v0;
}

extern void (*pshl15_move_jmp_tbl__44[2])();
void pshl15_move();
void pshl15_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl15_move_jmp_tbl__44[wk->unk_020[0]]();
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
