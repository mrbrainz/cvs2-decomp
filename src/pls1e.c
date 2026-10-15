#include "common.h"
#include "plw.h"
#include "m2c.h"
void pls1e_die();
s32 Push_work();
void pls1e_ers();

void pls1e_move();
s32 pls1e_set();
s32 pls1e_set(PLW *arg0, s32 arg1) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = pls1e_move;
        M2C_FIELD(temp_v0, PLW **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) arg0->unk_001;
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) arg0->unk_548;
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x20) = (s8) arg1;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x24) = (s8) arg0->unk_01C[8];
        M2C_FIELD(temp_v0, s8 *, 0x8B) = -1;
    }
    return (s32) temp_v0;
}

extern void (*pls1e_jmp_tbl__44[])();
void pls1e_move();
void pls1e_move(PLW *wk) {
    if (wk->unk_001 != wk->owner->unk_001) {
        Push_work();
        return;
    }
    pls1e_jmp_tbl__44[wk->unk_01C[4]]();
}

INCLUDE_ASM("asm/nonmatchings/pls1e", type00_move_002831F0);

INCLUDE_ASM("asm/nonmatchings/pls1e", type00_int_00283270);

INCLUDE_ASM("asm/nonmatchings/pls1e", type00_mov_00283360);

INCLUDE_ASM("asm/nonmatchings/pls1e", ty00_m00_00283440);

void ty00_m01_002834D0();
void ty00_m01_002834D0(PLW *wk) {
    if ((s8) wk->owner->unk_3C4 != 0) {
        wk->unk_005 += 1;
        M2C_FIELD(wk, s16 *, 0x1C) = 0x28;
    }
}

void ty00_m02_00283500();
void ty00_m02_00283500(PLW *wk) {
    PLW *temp_a1;
    s16 temp_a1_2;

    temp_a1 = wk->owner;
    M2C_FIELD(wk, f32 *, 0x48) = (f32) (M2C_FIELD(wk, f32 *, 0x48) - (M2C_FIELD(temp_a1, f32 *, 0x48) / 40.0f));
    M2C_FIELD(wk, f32 *, 0x4C) = (f32) (M2C_FIELD(wk, f32 *, 0x4C) - (M2C_FIELD(temp_a1, f32 *, 0x4C) / 40.0f));
    temp_a1_2 = M2C_FIELD(wk, s16 *, 0x1C);
    M2C_FIELD(wk, s16 *, 0x1C) = (s16) (temp_a1_2 - 1);
    if (temp_a1_2 == 0) {
        wk->unk_004 += 1;
        wk->unk_002[0] = 0;
    }
}

extern void (*type01_jmp_tbl__98[])();
void type01_move_00283560();
void type01_move_00283560(PLW *wk) {
    if ((u8) wk->owner->opp->unk_1A3[1] == 0) {
        type01_jmp_tbl__98[wk->unk_004]();
    }
}

INCLUDE_ASM("asm/nonmatchings/pls1e", type01_int_002835B0);

INCLUDE_ASM("asm/nonmatchings/pls1e", type01_mov_002836C0);

void ty01_m00_00283770();
void ty01_m00_00283770(PLW *wk) {
    if ((s8) wk->owner->unk_3C4 != 0) {
        wk->unk_005 += 1;
        M2C_FIELD(wk, s16 *, 0x1C) = 0x28;
    }
}

void ty01_m01_002837A0();
void ty01_m01_002837A0(PLW *wk) {
    s16 temp_a1;

    M2C_FIELD(wk, f32 *, 0x48) = (f32) (M2C_FIELD(wk, f32 *, 0x48) + ((M2C_FIELD(wk->owner, f32 *, 0x48) / 40.0f) / 2.0f));
    M2C_FIELD(wk, f32 *, 0x60) = (f32) (M2C_FIELD(wk, f32 *, 0x60) - 0.025f);
    temp_a1 = M2C_FIELD(wk, s16 *, 0x1C);
    M2C_FIELD(wk, s16 *, 0x1C) = (s16) (temp_a1 - 1);
    if (temp_a1 == 0) {
        wk->unk_004 += 1;
        wk->unk_002[0] = 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/pls1e", type02_move_00283810);

INCLUDE_ASM("asm/nonmatchings/pls1e", type02_int_00283890);

INCLUDE_ASM("asm/nonmatchings/pls1e", type02_mov_00283990);

INCLUDE_ASM("asm/nonmatchings/pls1e", type03_move_00283A10);

INCLUDE_ASM("asm/nonmatchings/pls1e", type03_int_00283A90);

INCLUDE_ASM("asm/nonmatchings/pls1e", type03_mov_00283B90);

INCLUDE_ASM("asm/nonmatchings/pls1e", type04_move_00283C10);

INCLUDE_ASM("asm/nonmatchings/pls1e", type04_int_00283C80);

void type04_mov_00283DE0();
void type04_mov_00283DE0(PLW *wk) {
    ef_char_move();
    if (wk->frm_03 != 0) {
        M2C_FIELD(wk, s32 *, 0x3C) = (s32) (M2C_FIELD(wk, s32 *, 0x3C) + wk->unk_090);
    }
    if (screen_lr_ck(wk) == 0) {
        wk->unk_004 += 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/pls1e", type05_move);

INCLUDE_ASM("asm/nonmatchings/pls1e", type05_int);

extern void (*type05_mov_tbl__213[2])();
void type05_mov();
void type05_mov(PLW *wk) {
    type05_mov_tbl__213[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pls1e", ty05_m00);

INCLUDE_ASM("asm/nonmatchings/pls1e", ty05_m01);

void pls1e_die(PLW *wk) {
    wk->unk_004 += 1;
    wk->unk_002[0] = 0;
}

void pls1e_ers(PLW *wk) {
    Push_work();
}
