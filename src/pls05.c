#include "common.h"
#include "plw.h"
#include "m2c.h"
extern void (*pls05_jmp_tbl__53[])();
void type00_move_00276410();
void pls05_ers();
void pls05_die();

INCLUDE_ASM("asm/nonmatchings/pls05", pls05_set);

INCLUDE_ASM("asm/nonmatchings/pls05", pls05_move);

void type00_move_00276410(PLW *wk) {
    pls05_jmp_tbl__53[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pls05", type00_int_00276430);

extern void (*type00_mov_tbl__63[2])();
void type00_mov_002764E0();
void type00_mov_002764E0(PLW *wk) {
    type00_mov_tbl__63[wk->unk_005]();
}

void ty00_m00_00276500();
void ty00_m00_00276500(PLW *wk) {
    ef_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->unk_005 += 1;
        M2C_FIELD(wk, s16 *, 0x1C) = 0x1E;
        wk->unk_090 = 0;
        wk->unk_098 = 0;
        wk->unk_094 = -0x2000;
        wk->unk_09C = 0;
        M2C_FIELD(wk, s32 *, 0x60) = 0x3F800000;
        if (wk->dir != 0) {
            wk->unk_090 = -wk->unk_090;
            wk->unk_098 = -wk->unk_098;
        }
    }
}

void ty00_m01_00276590();
void ty00_m01_00276590(PLW *wk) {
    s16 temp_a0;

    pl_rate_add();
    M2C_FIELD(wk, s32 *, 0x28) = 0x20;
    M2C_FIELD(wk, f32 *, 0x60) = (f32) (M2C_FIELD(wk, f32 *, 0x60) - 0.033333335f);
    temp_a0 = M2C_FIELD(wk, s16 *, 0x1C);
    M2C_FIELD(wk, s16 *, 0x1C) = (s16) (temp_a0 - 1);
    if (temp_a0 == 0) {
        wk->unk_004 += 1;
        wk->unk_002[0] = 0;
    }
}

void pls05_die(PLW *wk) {
    wk->unk_004 += 1;
    pls05_ers(wk);
}

void pls05_ers(PLW *wk) {
    Push_work();
}
