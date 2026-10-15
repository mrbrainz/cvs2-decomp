#include "common.h"
#include "plw.h"
#include "m2c.h"
extern void (*type00_jmp_tbl__53[])();
void type00_move_0027D450();
void pls16_die();
s32 Push_work();
void pls16_ers();

void pls16_move();
s32 pls16_set();
s32 pls16_set(PLW *arg0, s32 arg1, s32 arg2) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(PLW *), 0x10) = pls16_move;
        M2C_FIELD(temp_v0, PLW **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) arg0->unk_001;
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) arg0->unk_548;
        M2C_FIELD(temp_v0, s8 *, 0x20) = (s8) arg1;
        M2C_FIELD(temp_v0, s8 *, 0x21) = (s8) arg2;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
    }
    return (s32) temp_v0;
}

INCLUDE_ASM("asm/nonmatchings/pls16", pls16_move);

void type00_move_0027D450(PLW *wk) {
    type00_jmp_tbl__53[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pls16", type00_int_0027D470);

INCLUDE_ASM("asm/nonmatchings/pls16", type00_mov_0027D510);

INCLUDE_ASM("asm/nonmatchings/pls16", ty00_m00_0027D580);

extern void (*type01_jmp_tbl__78[])();
void type01_move_0027D5E0();
void type01_move_0027D5E0(PLW *wk) {
    if ((u8) wk->unk_020[1] != 0) {
        wk->unk_020[4] = wk->owner->unk_020[4];
        wk->unk_070[0x1B] = wk->owner->unk_070[0x1B] + 1;
    }
    type01_jmp_tbl__78[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pls16", type01_int_0027D630);

INCLUDE_ASM("asm/nonmatchings/pls16", type01_mov_0027D6F0);

extern void (*type02_jmp_tbl__103[])();
void type02_move_0027D790();
void type02_move_0027D790(PLW *wk) {
    if ((u8) wk->unk_020[1] != 0) {
        wk->unk_020[4] = wk->owner->unk_020[4];
        wk->unk_070[0x1B] = wk->owner->unk_070[0x1B] + 1;
    }
    type02_jmp_tbl__103[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pls16", type02_int_0027D7E0);

INCLUDE_ASM("asm/nonmatchings/pls16", type02_mov_0027D8A0);

extern void (*type03_jmp_tbl__128[])();
void type03_move();
void type03_move(PLW *wk) {
    if ((u8) wk->unk_020[1] != 0) {
        wk->unk_020[4] = wk->owner->unk_020[4];
        wk->unk_070[0x1B] = wk->owner->unk_070[0x1B] + 1;
    }
    type03_jmp_tbl__128[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pls16", type03_int);

INCLUDE_ASM("asm/nonmatchings/pls16", type03_mov);

void ty03_m00();
void ty03_m00(PLW *wk) {
    PLW *temp_s1;
    u8 *temp_a0;
    u8 *temp_a1;

    temp_s1 = wk->owner;
    ef_char_move();
    if (temp_s1->unk_3C0[0] != 0) {
        wk->unk_005 += 1;
        temp_a0 = temp_s1->cd->anim;
        temp_a1 = &temp_a0[M2C_FIELD(temp_a0, s32 *, 0xC)];
        if ((u8) wk->unk_020[1] == 0) {
            ef_char_set(wk, temp_a1, 7);
            return;
        }
        ef_char_set(wk, temp_a1, 9);
    }
}

void ty03_m01();
void ty03_m01(PLW *wk) {
    ef_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_002[0] = 0;
    }
}

extern void (*type04_jmp_tbl__172[])();
void type04_move();
void type04_move(PLW *wk) {
    wk->unk_020[4] = wk->owner->unk_020[4];
    wk->unk_070[0x1B] = wk->owner->unk_070[0x1B] + 1;
    type04_jmp_tbl__172[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pls16", type04_int);

extern void (*type04_mov_tbl__182[2])();
void type04_mov();
void type04_mov(PLW *wk) {
    type04_mov_tbl__182[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pls16", ty04_m00);

void pls16_die(PLW *wk) {
    wk->unk_004 += 1;
    wk->unk_002[0] = 0;
}

void pls16_ers(PLW *wk) {
    Push_work();
}
