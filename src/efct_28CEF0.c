#include "common.h"
#include "plw.h"
#include "m2c.h"
extern void (*pls2a_ty00_tbl__106[])();
void type00_move_0028D4B0();
void efct_ers_0028DBF0();
void efct_die_0028DBE0();

void efct2a_set();
void efct2a_set(PLW *arg0) {
    free_set_0028CF20(arg0);
    efct_set_0028D020(arg0);
}

INCLUDE_ASM("asm/nonmatchings/efct_28CEF0", free_set_0028CF20);

void pls2a_move();
s32 pls2a_set();
s32 pls2a_set(PLW *arg0, s32 arg1, s32 arg2) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(PLW *), 0x10) = pls2a_move;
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

INCLUDE_ASM("asm/nonmatchings/efct_28CEF0", efct_set_0028D020);

INCLUDE_ASM("asm/nonmatchings/efct_28CEF0", free_move_0028D090);

INCLUDE_ASM("asm/nonmatchings/efct_28CEF0", efct_move_0028D120);

INCLUDE_ASM("asm/nonmatchings/efct_28CEF0", free_int_0028D1B0);

INCLUDE_ASM("asm/nonmatchings/efct_28CEF0", efct_int_0028D260);

INCLUDE_ASM("asm/nonmatchings/efct_28CEF0", free_mov_0028D320);

INCLUDE_ASM("asm/nonmatchings/efct_28CEF0", efct_mov_0028D3B0);

INCLUDE_ASM("asm/nonmatchings/efct_28CEF0", pls2a_move);

void type00_move_0028D4B0(PLW *wk) {
    pls2a_ty00_tbl__106[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/efct_28CEF0", type00_int_0028D4D0);

void type00_mov_0028D5D0();
void type00_mov_0028D5D0(PLW *wk) {
    ef_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_002[0] = 0;
    }
}

extern void (*pls2a_ty01_tbl__122[])();
void type01_move_0028D610();
void type01_move_0028D610(PLW *wk) {
    pls2a_ty01_tbl__122[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/efct_28CEF0", type01_int_0028D630);

extern void (*pls2a_ty02_tbl__139[])();
void type02_move_0028D7F0();
void type02_move_0028D7F0(PLW *wk) {
    pls2a_ty02_tbl__139[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/efct_28CEF0", type02_int_0028D810);

void type02_mov_0028D940();
void type02_mov_0028D940(PLW *wk) {
    if ((u8) wk->owner->unk_189[1] == 0) {
        wk->unk_004 += 1;
        wk->unk_002[0] = 0;
    }
}

extern void (*pls2a_ty03_tbl__155[])();
void type03_move_0028D970();
void type03_move_0028D970(PLW *wk) {
    pls2a_ty03_tbl__155[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/efct_28CEF0", type03_int_0028D990);

void type03_mov_0028DB70();
void type03_mov_0028DB70(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner->opp;
    ef_char_move();
    if (wk->frm_03 != 0) {
        temp_s0->frm_time = 0x20;
    }
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_002[0] = 0;
    }
}

void efct_die_0028DBE0(PLW *wk) {
    wk->unk_004 += 1;
    efct_ers_0028DBF0(wk);
}

void efct_ers_0028DBF0(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/efct_28CEF0", free_char_set_0028DC00);

INCLUDE_ASM("asm/nonmatchings/efct_28CEF0", efct_char_set_0028DC80);
