#include "common.h"
#include "plw.h"
#include "m2c.h"
extern void (*pls2c_ty00_tbl__54[])();
void type00_move_0028E5D0();
void pls2c_ers();
void pls2c_die();

INCLUDE_ASM("asm/nonmatchings/pls2c", pls2c_set);

extern void (*pls2c_jmp_tbl__44[])();
void pls2c_move(PLW *wk);
void pls2c_move(PLW *wk) {
    s8 temp_a1;
    PLW *temp_a2;
    PLW *temp_v1;

    temp_v1 = wk->owner;
    temp_a1 = wk->unk_001;
    temp_a2 = temp_v1->opp;
    if (temp_a1 != temp_v1->unk_001) {
        Push_work(wk, temp_a1, temp_a2);
        return;
    }
    if ((u8)temp_a2->unk_1A4 == 0) {
        pls2c_jmp_tbl__44[wk->unk_020](wk, temp_a1, temp_a2);
    }
}

void type00_move_0028E5D0(PLW *wk) {
    pls2c_ty00_tbl__54[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pls2c", type00_int_0028E5F0);

void type00_mov_0028E700();
void type00_mov_0028E700(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        return;
    }
    ef_char_move();
    if (wk->frm_03 == 1) {
        wk->frm_03 = 0;
        pl_speech(temp_s0, 4);
    }
}

extern void (*pls2c_ty01_tbl__72[])();
void type01_move_0028E770();
void type01_move_0028E770(PLW *wk) {
    pls2c_ty01_tbl__72[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pls2c", type01_int_0028E790);

INCLUDE_ASM("asm/nonmatchings/pls2c", type01_mov_0028E930);

extern void (*pls2c_ty02_tbl__94[])();
void type02_move_0028E9D0();
void type02_move_0028E9D0(PLW *wk) {
    pls2c_ty02_tbl__94[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pls2c", type02_int_0028E9F0);

void type02_mov_0028EAF0();
void type02_mov_0028EAF0(PLW *wk) {
    PLW *temp_a2;
    s8 temp_a1;

    temp_a1 = wk->step;
    temp_a2 = wk->owner;
    if (temp_a1 == 0) {
        if (temp_a2->unk_153 != 0) {
            wk->step = temp_a1 + 1;
            wk->unk_002 = 1;
            return;
        }
        if (temp_a2->frm_02 != 0x11) {
            wk->unk_004 += 1;
            wk->unk_002 = 0;
            goto block_7;
        }
    } else {
        ef_char_move(wk);
        if ((s8) wk->frm_flags < 0) {
            wk->unk_004 += 1;
            wk->unk_002 = 0;
block_7:;
        }
    }
}

extern void (*pls2c_ty03_tbl__117[])();
void type03_move_0028EB90();
void type03_move_0028EB90(PLW *wk) {
    pls2c_ty03_tbl__117[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pls2c", type03_int_0028EBB0);

INCLUDE_ASM("asm/nonmatchings/pls2c", type03_mov_0028ED00);

extern void (*pls2c_ty04_tbl__141[])();
void type04_move_0028EDB0();
void type04_move_0028EDB0(PLW *wk) {
    pls2c_ty04_tbl__141[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pls2c", type04_int_0028EDD0);

INCLUDE_ASM("asm/nonmatchings/pls2c", type04_mov_0028EEB0);

extern void (*pls2c_ty05_tbl__169[])();
void type05_move_0028F000();
void type05_move_0028F000(PLW *wk) {
    pls2c_ty05_tbl__169[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pls2c", type05_int_0028F020);

INCLUDE_ASM("asm/nonmatchings/pls2c", type05_mov_0028F100);

void pls2c_die(PLW *wk) {
    wk->unk_004 += 1;
    pls2c_ers(wk);
}

void pls2c_ers(PLW *wk) {
    Push_work();
}

void pls2c_char_set();
void pls2c_char_set(PLW *arg0, s32 arg1) {
    u8 *temp_v1;

    temp_v1 = arg0->owner->cd->anim;
    ef_char_set(arg0, temp_v1 + M2C_FIELD(temp_v1, s32 *, 0xC), arg1);
}
