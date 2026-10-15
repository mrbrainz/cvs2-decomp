#include "common.h"
#include "plw.h"
#include "m2c.h"
extern void (*pls1d_mv0_jmp_tbl__75[])();
void pls1d_mov0();
void pls1d_ers();
void pls1d_mv0_03();
void pls1d_die();

void free_set_00282900(s32, s32, s32, s32);
void pls1d_set();
void pls1d_set(PLW *arg0, s32 arg1) {
    s32 temp_v1;

    temp_v1 = arg1 & 0xFF;
    switch (temp_v1) {                              /* irregular */
    case 0:
        free_set_00282900((s32) arg0, 5, 0, 0);
        break;
    case 1:
        free_set_00282900((s32) arg0, 6, 1, 1);
        break;
    case 2:
        free_set_00282900((s32) arg0, 7, 2, 2);
        break;
    }
}

INCLUDE_ASM("asm/nonmatchings/pls1d", free_set_00282900);

void pls1d_int();
void pls1d_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->unk_004 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_020[2] = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], (s32) wk->unk_020[0]);
    M2C_FIELD(wk, s32 *, 0x54) = 0;
    M2C_FIELD(wk, s32 *, 0x58) = 0;
    pls1d_pos_set(wk);
    wk->unk_0A5[0] = 1;
    wk->unk_0A6 = (s16) temp_s0->unk_0A6;
    wk->dir = temp_s0->dir;
    wk->unk_002[0] = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->unk_020[6] = 4;
    wk->unk_020[7] = 5;
    wk->unk_01C = (s16) M2C_FIELD(temp_s0, s16 *, 0x23C);
}

INCLUDE_ASM("asm/nonmatchings/pls1d", pls1d_move);

void pls1d_int0();
void pls1d_int0(PLW *wk) {
    if (wk->owner->frm_02 != 0) {
        pls1d_int(wk);
    }
}

void pls1d_mov0(PLW *wk) {
    pls1d_mv0_jmp_tbl__75[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pls1d", pls1d_mv0_00);

INCLUDE_ASM("asm/nonmatchings/pls1d", pls1d_mv0_01);

void pls1d_mv0_02();
void pls1d_mv0_02(PLW *wk) {
    ef_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->unk_005 += 1;
    }
}

void pls1d_mv0_03(PLW *wk) {

}

INCLUDE_ASM("asm/nonmatchings/pls1d", pls1d_move1);

INCLUDE_ASM("asm/nonmatchings/pls1d", pls1d_int1);

M2C_UNK pl_rate_add();
s32 screen_lr_ck(PLW *);
void pls1d_mov1();
void pls1d_mov1(PLW *wk) {
    pl_rate_add();
    if (screen_lr_ck(wk) == 0) {
        wk->unk_004 += 1;
        wk->unk_002[0] = 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/pls1d", pls1d_move2);

void pls1d_int2();
void pls1d_int2(PLW *wk) {
    if (wk->owner->frm_02 == 2) {
        pls1d_int(wk);
        wk->unk_020[6] = 4;
        wk->unk_020[7] = 1;
    }
}

void pls1d_mov2();
void pls1d_mov2(PLW *wk) {
    pls1d_pos_set(wk);
    ef_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_002[0] = 0;
    }
}

void pls1d_die(PLW *wk) {
    wk->unk_004 += 1;
    pls1d_ers(wk);
}

void pls1d_ers(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/pls1d", pls1d_pos_set);
