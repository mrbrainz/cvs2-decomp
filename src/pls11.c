#include "common.h"
#include "plw.h"
#include "m2c.h"
void pls11_ers();
void pls11_die();

INCLUDE_ASM("asm/nonmatchings/pls11", pls11_set);

INCLUDE_ASM("asm/nonmatchings/pls11", exp11_set);

INCLUDE_ASM("asm/nonmatchings/pls11", yami_kasu11_set);

INCLUDE_ASM("asm/nonmatchings/pls11", free_set_0027B5C0);

INCLUDE_ASM("asm/nonmatchings/pls11", efct_set_0027B660);

INCLUDE_ASM("asm/nonmatchings/pls11", exp_fr_set_0027B6F0);

INCLUDE_ASM("asm/nonmatchings/pls11", exp_bk_set_0027B790);

INCLUDE_ASM("asm/nonmatchings/pls11", pls11_move);

INCLUDE_ASM("asm/nonmatchings/pls11", pls11_fr_1_move);

INCLUDE_ASM("asm/nonmatchings/pls11", pls11_fr_2_move);

INCLUDE_ASM("asm/nonmatchings/pls11", pls11_fr_3_move);

INCLUDE_ASM("asm/nonmatchings/pls11", yami_kasu11_move);

INCLUDE_ASM("asm/nonmatchings/pls11", exp11_move);

INCLUDE_ASM("asm/nonmatchings/pls11", pls11_int);

void pls11_fr_1_int();
void pls11_fr_1_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->unk_004 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_01C[6] = wk->unk_01C[4];
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], (s32) wk->unk_01C[6]);
    pls11_fr_1_pos_set(wk);
    wk->unk_0A5[0] = 1;
    M2C_FIELD(wk, s16 *, 0xA6) = (s16) M2C_FIELD(temp_s0, s16 *, 0xA6);
    wk->dir = temp_s0->dir;
    wk->unk_002[0] = 1;
    wk->unk_0A5[4] = 0x10;
    wk->unk_0A5[3] = 0x10;
    wk->unk_0A5[6] = 0x20;
    wk->unk_0A5[5] = 0x20;
    wk->unk_01C[0xA] = 4;
    wk->unk_01C[0xB] = 1;
}

INCLUDE_ASM("asm/nonmatchings/pls11", pls11_fr_2_int);

void pls11_fr_3_int();
void pls11_fr_3_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->unk_004 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_01C[6] = wk->unk_01C[4];
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], (s32) wk->unk_01C[6]);
    pls11_fr_3_pos_set(wk);
    wk->unk_0A5[0] = 1;
    M2C_FIELD(wk, s16 *, 0xA6) = (s16) M2C_FIELD(temp_s0, s16 *, 0xA6);
    wk->dir = temp_s0->dir;
    wk->unk_002[0] = 1;
    wk->unk_0A5[4] = 0x10;
    wk->unk_0A5[3] = 0x10;
    wk->unk_0A5[6] = 0x20;
    wk->unk_0A5[5] = 0x20;
    wk->unk_01C[0xA] = 4;
    wk->unk_01C[0xB] = 1;
}

INCLUDE_ASM("asm/nonmatchings/pls11", exp11_int);

void yami_kasu11_int();
void yami_kasu11_int(PLW *wk) {
    PLW *temp_s1;
    u8 *temp_v1;

    temp_s1 = wk->owner;
    wk->unk_004 += 1;
    wk->cd = temp_s1->cd;
    temp_v1 = temp_s1->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0);
    wk->unk_090 = 0;
    wk->unk_098 = 0;
    wk->unk_094 = 0;
    wk->unk_09C = 0;
    wk->unk_0A5[0] = 1;
    M2C_FIELD(wk, s16 *, 0xA6) = (s16) M2C_FIELD(temp_s1, s16 *, 0xA6);
    wk->unk_002[0] = 1;
    wk->unk_0A5[4] = 0x10;
    wk->unk_0A5[3] = 0x10;
    wk->unk_0A5[6] = 0x20;
    wk->unk_0A5[5] = 0x20;
    wk->unk_01C[0xA] = 4;
    wk->unk_01C[0xB] = 1;
}

INCLUDE_ASM("asm/nonmatchings/pls11", pls11_mov);

void pls11_fr_1_mov();
void pls11_fr_1_mov(PLW *wk) {
    if (wk->owner->frm_03 < 0) {
        wk->unk_004 += 1;
        wk->unk_002[0] = 0;
        return;
    }
    ef_char_move();
    pls11_fr_1_pos_set(wk);
}

void pls11_fr_2_mov();
void pls11_fr_2_mov(PLW *wk) {
    if ((s8) wk->owner->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_002[0] = 0;
        return;
    }
    ef_char_move();
}

void pls11_fr_3_mov();
void pls11_fr_3_mov(PLW *wk) {
    if (wk->owner->frm_02 == 0) {
        wk->unk_004 += 1;
        wk->unk_002[0] = 0;
        return;
    }
    pls11_fr_3_pos_set(wk);
    ef_char_move(wk);
}

void exp11_mov();
void exp11_mov(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_002[0] = 0;
        return;
    }
    ef_char_move();
}

void pls11_die(PLW *wk) {
    wk->unk_004 += 1;
    pls11_ers(wk);
}

void pls11_ers(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/pls11", pls11_fr_1_pos_set);

INCLUDE_ASM("asm/nonmatchings/pls11", pls11_fr_3_pos_set);

INCLUDE_ASM("asm/nonmatchings/pls11", pls11_prio_set);
