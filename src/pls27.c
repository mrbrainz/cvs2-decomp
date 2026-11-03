#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef struct { f32 x, y, z; } V3f;
extern void (*pls27_ty01_tbl__54[])();
void type01_move_00289AB0();
void pls27_ers();
void pls27_die();

void pls27_move(PLW *wk);
s32 pls27_set();
s32 pls27_set(PLW *arg0, s32 arg1, s32 arg2) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))pls27_move;
        temp_v0->owner = arg0;
        temp_v0->unk_001 = (s8) arg0->unk_001;
        temp_v0->unk_08C = (s8) arg0->unk_548;
        temp_v0->unk_08E = 0;
        temp_v0->unk_020 = (s8) arg1;
        temp_v0->unk_021 = (s8) arg2;
        temp_v0->unk_000 = 1;
    }
    return (s32) temp_v0;
}

extern void (*pls27_jmp_tbl__44[])();
void pls27_move(PLW *wk) {
    PLW *temp_a2;
    PLW *temp_a3;
    s8 temp_a1;

    temp_a2 = wk->owner;
    temp_a1 = wk->unk_001;
    temp_a3 = temp_a2->opp;
    if ((temp_a1 != temp_a2->unk_001) || ((u8) temp_a2->unk_190[2] != 0)) {
        Push_work(wk);
        return;
    }
    if ((u8) temp_a3->unk_1A3[1] == 0) {
        pls27_jmp_tbl__44[wk->unk_020](wk);
    }
}

void type01_move_00289AB0(PLW *wk) {
    pls27_ty01_tbl__54[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pls27", type01_int_00289AD0);

INCLUDE_ASM("asm/nonmatchings/pls27", type01_mov_00289BE0);

void type01_die_00289C60();
void type01_die_00289C60(PLW *wk) {
    s16 temp_v1;

    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->unk_004 += 1;
        wk->unk_002 = 0;
        return;
    }
    wk->alpha = (f32) (wk->alpha - 0.1f);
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

    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->unk_004 += 1;
        wk->unk_002 = 0;
        return;
    }
    wk->alpha = (f32) (wk->alpha - 0.1f);
}

extern void (*pls27_ty03_tbl__107[])();
void type03_move_00289F40();
void type03_move_00289F40(PLW *wk) {
    pls27_ty03_tbl__107[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pls27", type03_int_00289F60);

void type03_mov_0028A0E0();
void type03_mov_0028A0E0(PLW *wk) {
    PLW *temp_a1;

    temp_a1 = wk->owner;
    if (((s8) wk->frm_flags < 0) || ((u8) temp_a1->unk_190[2] != 0)) {
        wk->unk_004 += 1;
        wk->unk_002 = 0;
        return;
    }
    ef_char_move();
}

extern void (*pls27_ty04_tbl__128[])();
void type04_move_0028A130();
void type04_move_0028A130(PLW *wk) {
    pls27_ty04_tbl__128[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pls27", type04_int_0028A150);

s32 fptosi(f32);
void type04_mov_0028A280(PLW *wk);
void type04_mov_0028A280(PLW *wk) {
    PLW *temp_a1;

    temp_a1 = wk->owner;
    if ((temp_a1->unk_004 == 1) && (temp_a1->unk_005 == 0) && (temp_a1->unk_006 == 8) && (temp_a1->frm_02 < 0) && ((u8) temp_a1->unk_190[2] == 0)) {
        if (temp_a1->hitstop == 0) {
            wk->timer += 0x1000;
        }
        *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_a1->pos_fx_x;
        if (temp_a1->dir != 0) {
            wk->pos_fx_x += aaSin(wk->timer, temp_a1) * 0x70;
            wk->pos_fx_y += fptosi((8.388608e6f * wk->unk_04C) + (f32) (aaSin(0x2000 - wk->timer) * 0x30));
            return;
        }
        wk->pos_fx_x -= aaSin(wk->timer, temp_a1) * 0x70;
        wk->pos_fx_y += fptosi((8.388608e6f * wk->unk_04C) + (f32) (aaSin(0x2000 - wk->timer) * 0x30));
        return;
    }
    wk->unk_004 += 1;
    wk->unk_002 = 0;
}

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
        wk->unk_002 = 0;
    }
}

void pls27_die(PLW *wk) {
    wk->unk_004 += 1;
    pls27_ers(wk);
}

void pls27_ers(PLW *wk) {
    Push_work();
}
