#include "common.h"
#include "plw.h"
#include "m2c.h"
void pls0a_die();
s32 Push_work();
void pls0a_ers();

void pls0a_move();
s32 pls0a_set();
s32 pls0a_set(PLW *arg0, s32 arg1, s32 arg2) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(PLW *), 0x10) = pls0a_move;
        M2C_FIELD(temp_v0, PLW **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) arg0->unk_001;
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) arg0->unk_548;
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x20) = (s8) arg1;
        M2C_FIELD(temp_v0, s8 *, 0x21) = (s8) arg2;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
    }
    return (s32) temp_v0;
}

INCLUDE_ASM("asm/nonmatchings/pls0a", pls0a_move);

INCLUDE_ASM("asm/nonmatchings/pls0a", type00_move_00277450);

INCLUDE_ASM("asm/nonmatchings/pls0a", type00_int_002774D0);

extern void (*type00_mov_tbl__63_003F0F68[2])();
void type00_mov_00277560();
void type00_mov_00277560(PLW *wk) {
    type00_mov_tbl__63_003F0F68[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pls0a", ty00_m00_00277580);

INCLUDE_ASM("asm/nonmatchings/pls0a", type01_move_00277630);

INCLUDE_ASM("asm/nonmatchings/pls0a", type01_int_00277680);

extern void (*type01_mov_tbl__93[2])();
void type01_mov_002777F0();
void type01_mov_002777F0(PLW *wk) {
    type01_mov_tbl__93[wk->unk_005]();
}

void ty01_m00_00277810();
void ty01_m00_00277810(PLW *wk) {
    s16 temp_a0;

    pl_rate_add();
    M2C_FIELD(wk, f32 *, 0x60) = (f32) (M2C_FIELD(wk, f32 *, 0x60) - 0.033333335f);
    temp_a0 = M2C_FIELD(wk, s16 *, 0x1C);
    M2C_FIELD(wk, s16 *, 0x1C) = (s16) (temp_a0 - 1);
    if (temp_a0 == 0) {
        wk->unk_004 += 1;
        wk->unk_002[0] = 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/pls0a", type02_move);

INCLUDE_ASM("asm/nonmatchings/pls0a", type02_int);

void type02_mov();
void type02_mov(PLW *wk) {
    s16 temp_a0;

    pl_rate_add();
    M2C_FIELD(wk, f32 *, 0x60) = (f32) (M2C_FIELD(wk, f32 *, 0x60) - 0.0625f);
    temp_a0 = M2C_FIELD(wk, s16 *, 0x1C);
    M2C_FIELD(wk, s16 *, 0x1C) = (s16) (temp_a0 - 1);
    if (temp_a0 == 0) {
        wk->unk_004 += 1;
        wk->unk_002[0] = 0;
    }
}

void pls0a_die(PLW *wk) {
    wk->unk_002[0] = 0;
    wk->unk_004 += 1;
}

void pls0a_ers(PLW *wk) {
    Push_work();
}
