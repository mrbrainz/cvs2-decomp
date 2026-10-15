#include "common.h"
#include "plw.h"
#include "m2c.h"
extern void (*pls27_ty01_tbl__54[])();
void type01_move_00289AB0();
void pls27_ers();
void pls27_die();

void pls27_move();
s32 pls27_set();
s32 pls27_set(PLW *arg0, s32 arg1, s32 arg2) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(PLW *), 0x10) = pls27_move;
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

INCLUDE_ASM("asm/nonmatchings/pls27", pls27_move);

void type01_move_00289AB0(PLW *wk) {
    pls27_ty01_tbl__54[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pls27", type01_int_00289AD0);

INCLUDE_ASM("asm/nonmatchings/pls27", type01_mov_00289BE0);

void type01_die_00289C60();
void type01_die_00289C60(PLW *wk) {
    s16 temp_v1;

    temp_v1 = M2C_FIELD(wk, s16 *, 0x1C) - 1;
    M2C_FIELD(wk, s16 *, 0x1C) = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->unk_004 += 1;
        wk->unk_002[0] = 0;
        return;
    }
    M2C_FIELD(wk, f32 *, 0x60) = (f32) (M2C_FIELD(wk, f32 *, 0x60) - 0.1f);
}

extern void (*pls27_ty02_tbl__79[])();
void type02_move_00289CC0();
void type02_move_00289CC0(PLW *wk) {
    pls27_ty02_tbl__79[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pls27", type02_int_00289CE0);

INCLUDE_ASM("asm/nonmatchings/pls27", type02_mov_00289E10);

void type02_die();
void type02_die(PLW *wk) {
    s16 temp_v1;

    temp_v1 = M2C_FIELD(wk, s16 *, 0x1C) - 1;
    M2C_FIELD(wk, s16 *, 0x1C) = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->unk_004 += 1;
        wk->unk_002[0] = 0;
        return;
    }
    M2C_FIELD(wk, f32 *, 0x60) = (f32) (M2C_FIELD(wk, f32 *, 0x60) - 0.1f);
}

extern void (*pls27_ty03_tbl__107[])();
void type03_move_00289F40();
void type03_move_00289F40(PLW *wk) {
    pls27_ty03_tbl__107[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pls27", type03_int_00289F60);

INCLUDE_ASM("asm/nonmatchings/pls27", type03_mov_0028A0E0);

extern void (*pls27_ty04_tbl__128[])();
void type04_move_0028A130();
void type04_move_0028A130(PLW *wk) {
    pls27_ty04_tbl__128[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pls27", type04_int_0028A150);

INCLUDE_ASM("asm/nonmatchings/pls27", type04_mov_0028A280);

extern void (*pls27_ty05_tbl__154[])();
void type05_move_0028A420();
void type05_move_0028A420(PLW *wk) {
    pls27_ty05_tbl__154[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pls27", type05_int_0028A440);

void type05_mov_0028A550();
void type05_mov_0028A550(PLW *wk) {
    ef_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_002[0] = 0;
    }
}

void pls27_die(PLW *wk) {
    wk->unk_004 += 1;
    pls27_ers(wk);
}

void pls27_ers(PLW *wk) {
    Push_work();
}
