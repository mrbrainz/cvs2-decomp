#include "common.h"
#include "plw.h"
#include "m2c.h"
extern void (*pls06_jmp_tbl__53[])();
void type00_move_00276770();
void pls06_ers();
void pls06_die();

void pls06_move();
s32 pls06_set();
s32 pls06_set(PLW *arg0, s32 arg1, s32 arg2) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(PLW *), 0x10) = pls06_move;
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

INCLUDE_ASM("asm/nonmatchings/pls06", pls06_move);

void type00_move_00276770(PLW *wk) {
    pls06_jmp_tbl__53[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pls06", type00_int_00276790);

extern void (*type00_mov_tbl__63_003F0F54[2])();
void type00_mov_00276840();
void type00_mov_00276840(PLW *wk) {
    type00_mov_tbl__63_003F0F54[wk->unk_005]();
}

void ty00_m00_00276860();
void ty00_m00_00276860(PLW *wk) {
    ef_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_002[0] = 0;
    }
}

void pls06_die(PLW *wk) {
    wk->unk_004 += 1;
    pls06_ers(wk);
}

void pls06_ers(PLW *wk) {
    Push_work();
}
