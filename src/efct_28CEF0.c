#include "common.h"
#include "plw.h"
#include "m2c.h"
void free_set_0028CF20();
void efct_set_0028D020();
extern void (*pls2a_ty00_tbl__106[])();
void type00_move_0028D4B0();
void efct_ers_0028DBF0();
void efct_die_0028DBE0();

void efct2a_set();
void efct2a_set(PLW *arg0) {
    free_set_0028CF20(arg0);
    efct_set_0028D020(arg0);
}

void *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);
extern u8 free_move_0028D090[];
void free_set_0028CF20(void *arg0) {
    void *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)free_move_0028D090;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
    }
}

void pls2a_move(PLW *wk);
s32 pls2a_set();
s32 pls2a_set(PLW *arg0, s32 arg1, s32 arg2) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))pls2a_move;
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

extern u8 efct_move_0028D120[];
void efct_set_0028D020(void *arg0) {
    void *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)efct_move_0028D120;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/efct_28CEF0", free_move_0028D090);

INCLUDE_ASM("asm/nonmatchings/efct_28CEF0", efct_move_0028D120);

INCLUDE_ASM("asm/nonmatchings/efct_28CEF0", free_int_0028D1B0);

INCLUDE_ASM("asm/nonmatchings/efct_28CEF0", efct_int_0028D260);

INCLUDE_ASM("asm/nonmatchings/efct_28CEF0", free_mov_0028D320);

INCLUDE_ASM("asm/nonmatchings/efct_28CEF0", efct_mov_0028D3B0);

extern void (*pls2a_jmp_tbl__96[])();
void pls2a_move(PLW *wk) {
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
        pls2a_jmp_tbl__96[wk->unk_020](wk);
    }
}

void type00_move_0028D4B0(PLW *wk) {
    pls2a_ty00_tbl__106[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/efct_28CEF0", type00_int_0028D4D0);

void type00_mov_0028D5D0();
void type00_mov_0028D5D0(PLW *wk) {
    ef_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_002 = 0;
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
        wk->unk_002 = 0;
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
        wk->unk_002 = 0;
    }
}

void efct_die_0028DBE0(PLW *wk) {
    wk->unk_004 += 1;
    efct_ers_0028DBF0(wk);
}

void efct_ers_0028DBF0(PLW *wk) {
    Push_work();
}

void free_char_set_0028DC00(PLW *wk);
void free_char_set_0028DC00(PLW *wk) {
    PLW *temp_a2;
    u8 *temp_a1;
    u8 *temp_a3;

    temp_a2 = wk->owner;
    temp_a3 = temp_a2->cd->anim;
    temp_a1 = &temp_a3[M2C_FIELD(temp_a3, s32 *, 0xC)];
    if (temp_a2->frame->eff_no != 0) {
        wk->unk_002 = 1;
        if (wk->unk_022 == temp_a2->frame->eff_no) {
            ef_char_move();
            return;
        }
        wk->unk_022 = (s8) temp_a2->frame->eff_no;
        ef_char_set(wk, temp_a1, (s32) temp_a2->frame->eff_no);
        return;
    }
    wk->unk_002 = 0;
    wk->unk_022 = 0;
}

void efct_char_set_0028DC80(PLW *wk);
void efct_char_set_0028DC80(PLW *wk) {
    PLW *temp_a2;
    u8 *temp_a1;
    u8 *temp_a3;

    temp_a2 = wk->owner;
    temp_a3 = temp_a2->cd->anim;
    temp_a1 = &temp_a3[M2C_FIELD(temp_a3, s32 *, 0xC)];
    if (temp_a2->frame->unk_13 != 0) {
        wk->unk_002 = 1;
        if (wk->unk_022 == temp_a2->frame->unk_13) {
            ef_char_move();
            return;
        }
        wk->unk_022 = (s8) temp_a2->frame->unk_13;
        ef_char_set(wk, temp_a1, (s32) temp_a2->frame->unk_13);
        return;
    }
    wk->unk_002 = 0;
    wk->unk_022 = 0;
}
