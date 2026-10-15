#include "common.h"
#include "plw.h"
#include "m2c.h"
extern void (*type00_mov_jp__62[])();
void type00_mov_0029E860();
void pshl06_die();
void move_damg();
s32 Push_hitck();
void pshl06_ers();

void pshl06_move();
s32 pshl06_set();
s32 pshl06_set(PLW *arg0) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = pshl06_move;
        M2C_FIELD(temp_v0, s8 *, 0x20) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x21) = 0;
        M2C_FIELD(temp_v0, u8 *, 0x142) = (u8) arg0->unk_142;
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, PLW **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 0xAF) = (s8) arg0->unk_0AF;
        M2C_FIELD(temp_v0, s16 *, 0x15A) = (s16) arg0->unk_15A;
        M2C_FIELD(temp_v0, u8 *, 0x15C) = (u8) arg0->unk_15C;
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) arg0->unk_548;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) arg0->unk_001;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x24) = 2;
    }
    M2C_FIELD(arg0, void **, 0x3AC) = temp_v0;
    return (s32) temp_v0;
}

extern void (*pshl06_move_jmp_tbl__44[2])();
void pshl06_move();
void pshl06_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl06_move_jmp_tbl__44[wk->unk_01C[4]]();
}

extern void (*type00_move_jmp_tbl__52_00394500[])();
void type00_move_0029E750();
void type00_move_0029E750(PLW *wk) {
    type00_move_jmp_tbl__52_00394500[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl06", type00_int_0029E770);

void type00_mov_0029E860(PLW *wk) {
    type00_mov_jp__62[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl06", move_free);

void move_damg(PLW *wk) {
    wk->unk_000 = 1;
    wk->unk_144 = 0xFF;
    wk->unk_005 = 0;
}

void pshl06_die(PLW *wk) {
    wk->unk_004 += 1;
    wk->unk_002[0] = 0;
}

void pshl06_ers(PLW *wk) {
    Push_hitck();
}
