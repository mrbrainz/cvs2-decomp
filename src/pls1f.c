#include "common.h"
#include "plw.h"
#include "m2c.h"
void pls1f_ers();
void pls1f_die();

INCLUDE_ASM("asm/nonmatchings/pls1f", pls1f_set);

INCLUDE_ASM("asm/nonmatchings/pls1f", free_set_00284270);

INCLUDE_ASM("asm/nonmatchings/pls1f", efct_set_00284310);

INCLUDE_ASM("asm/nonmatchings/pls1f", pls1f_move);

INCLUDE_ASM("asm/nonmatchings/pls1f", pls1f_fr_1_move);

INCLUDE_ASM("asm/nonmatchings/pls1f", pls1f_fr_2_move);

INCLUDE_ASM("asm/nonmatchings/pls1f", pls1f_fr_3_move);

INCLUDE_ASM("asm/nonmatchings/pls1f", pls1f_fr_4_move);

INCLUDE_ASM("asm/nonmatchings/pls1f", pls1f_int);

void pls1f_fr_1_int();
void pls1f_fr_1_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->unk_004 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_020[2] = wk->unk_020[0];
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], (s32) wk->unk_020[2]);
    M2C_FIELD(wk, s32 *, 0x54) = 0;
    M2C_FIELD(wk, s32 *, 0x58) = 0;
    pls1f_fr_1_pos_set(wk);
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

INCLUDE_ASM("asm/nonmatchings/pls1f", pls1f_fr_2_int);

void pls1f_fr_3_int();
void pls1f_fr_3_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->unk_004 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_020[2] = wk->unk_020[0];
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], (s32) wk->unk_020[2]);
    M2C_FIELD(wk, s32 *, 0x54) = 0;
    M2C_FIELD(wk, s32 *, 0x58) = 0;
    pls1f_fr_3_pos_set(wk);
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

INCLUDE_ASM("asm/nonmatchings/pls1f", pls1f_mov);

void pls1f_fr_1_mov();
void pls1f_fr_1_mov(PLW *wk) {
    if (wk->owner->frm_03 < 0) {
        wk->unk_004 += 1;
        wk->unk_002[0] = 0;
        return;
    }
    ef_char_move();
    pls1f_fr_1_pos_set(wk);
}

void pls1f_fr_2_mov();
void pls1f_fr_2_mov(PLW *wk) {
    if ((s8) wk->owner->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_002[0] = 0;
        return;
    }
    ef_char_move();
}

void pls1f_fr_3_mov();
void pls1f_fr_3_mov(PLW *wk) {
    if (wk->owner->frm_02 == 0) {
        wk->unk_004 += 1;
        wk->unk_002[0] = 0;
        return;
    }
    pls1f_fr_3_pos_set(wk);
    ef_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pls1f", pls1f_fr_4_mov);

void pls1f_die(PLW *wk) {
    wk->unk_004 += 1;
    pls1f_ers(wk);
}

void pls1f_ers(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/pls1f", pls1f_fr_1_pos_set);

INCLUDE_ASM("asm/nonmatchings/pls1f", pls1f_fr_3_pos_set);
