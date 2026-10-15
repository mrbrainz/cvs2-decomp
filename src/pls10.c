#include "common.h"
#include "plw.h"
#include "m2c.h"
void pls10_ers();
void pls10_die();

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_set);

void exp_fr_set(s32, s32, s32);
void exp_bk_set(s32, s32, s32);
void exp10_set();
void exp10_set(PLW *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 temp_a1;

    temp_a1 = arg1 & 0xFF;
    switch (temp_a1) {                              /* irregular */
    case 0:
        exp_fr_set((s32) arg0, arg2, arg3);
        break;
    case 1:
        exp_bk_set((s32) arg0, arg2, arg3);
        break;
    }
}

INCLUDE_ASM("asm/nonmatchings/pls10", free_set_002797D0);

INCLUDE_ASM("asm/nonmatchings/pls10", efct_set_00279880);

INCLUDE_ASM("asm/nonmatchings/pls10", exp_fr_set);

INCLUDE_ASM("asm/nonmatchings/pls10", exp_bk_set);

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_move);

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_fr_1_move);

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_fr_2_move);

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_fr_3_move);

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_fr_5_move);

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_fr_6_move);

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_fr_7_move);

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_fr_8_move);

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_bk_1_move);

INCLUDE_ASM("asm/nonmatchings/pls10", exp10_move);

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_int);

void pls10_fr_1_int();
void pls10_fr_1_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->unk_004 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_020[2] = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], (s32) wk->unk_020[0]);
    pls10_fr_1_pos_set(wk);
    wk->unk_0A5[0] = 1;
    wk->unk_0A6 = (s16) temp_s0->unk_0A6;
    wk->dir = temp_s0->dir;
    wk->unk_002[0] = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->unk_020[6] = 4;
    wk->unk_020[7] = 1;
}

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_fr_2_int);

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_fr_3_int);

void pls10_fr_5_int();
void pls10_fr_5_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->unk_004 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_020[2] = wk->unk_020[0];
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], (s32) wk->unk_020[2]);
    pls10_fr_5_pos_set(wk);
    wk->unk_0A5[0] = 1;
    wk->unk_0A6 = (s16) temp_s0->unk_0A6;
    wk->dir = temp_s0->dir;
    wk->unk_002[0] = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->unk_020[6] = 4;
    wk->unk_020[7] = 1;
}

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_fr_6_int);

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_bk_1_int);

void exp10_int();
void exp10_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->unk_004 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_020[2] = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], (s32) wk->unk_020[0]);
    wk->unk_0A5[0] = 1;
    wk->unk_0A6 = (s16) temp_s0->unk_0A6;
    wk->dir = temp_s0->dir;
    wk->unk_002[0] = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->unk_020[6] = 4;
    wk->unk_020[7] = 1;
}

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_mov);

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_fr_1_mov);

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_fr_2_mov);

extern void (*pls10_fr_3_jmp_tbl__300[2])();
void pls10_fr_3_mov();
void pls10_fr_3_mov(PLW *wk) {
    pls10_fr_3_jmp_tbl__300[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_fr_30_mv);

void pls10_fr_31_mv();
void pls10_fr_31_mv(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
        wk->unk_002[0] = 0;
        return;
    }
    ef_char_move();
}

void pls10_fr_5_mov();
void pls10_fr_5_mov(PLW *wk) {
    PLW *temp_s1;
    u8 *temp_v1;

    temp_s1 = wk->owner;
    if (temp_s1->frm_03 < 0) {
        wk->unk_004 += 1;
        wk->cd = temp_s1->cd;
        temp_v1 = temp_s1->cd->anim;
        ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0x17);
        if (temp_s1->unk_005 == 7) {
            wk->unk_002[0] = 0;
        }
    } else {
        pls10_fr_5_pos_set(wk);
    }
}

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_fr_6_mov);

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_fr_7_mov);

void pls10_fr_8_mov();
void pls10_fr_8_mov(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_002[0] = 0;
        return;
    }
    pls10_fr_5_pos_set(wk);
}

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_bk_1_mov);

void exp10_mov();
void exp10_mov(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_002[0] = 0;
        return;
    }
    ef_char_move();
}

void pls10_die(PLW *wk) {
    wk->unk_004 += 1;
    pls10_ers(wk);
}

void pls10_fr_5_die();
void pls10_fr_5_die(PLW *wk) {
    ef_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        pls10_ers(wk);
    }
}

void pls10_ers(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_fr_1_pos_set);

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_fr_5_pos_set);

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_prio_set);
