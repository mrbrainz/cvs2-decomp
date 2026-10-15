#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 Push_work();
void pls0f_ers();
void pls0f_die();

INCLUDE_ASM("asm/nonmatchings/pls0f", aaSin);

INCLUDE_ASM("asm/nonmatchings/pls0f", aaCos);

INCLUDE_ASM("asm/nonmatchings/pls0f", pls0f_set);

INCLUDE_ASM("asm/nonmatchings/pls0f", free_set_00341BB0);

INCLUDE_ASM("asm/nonmatchings/pls0f", pls0f_fr4_move);

void pls0f_fr4_int();
void pls0f_fr4_int(PLW *wk) {
    PLW *temp_s1;
    u8 *temp_v1;

    temp_s1 = wk->owner;
    wk->unk_004 += 1;
    wk->cd = temp_s1->cd;
    wk->dir = 0;
    temp_v1 = temp_s1->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0);
    wk->unk_0A5[0] = 1;
    wk->unk_0A6 = (s16) temp_s1->unk_0A6;
    wk->unk_002[0] = 1;
    wk->unk_01C = 0xA;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->unk_020[6] = 4;
    wk->unk_020[7] = 5;
}

void pls0f_fr4_mov();
void pls0f_fr4_mov(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    s16 temp_v1;

    fa_wk_1C = (void *)wk;
    temp_v1 = fa_wk_1C->v;
    if (temp_v1 == 0) {
        if (M2C_FIELD(Sys, s16 *, 0x11C) == 0) {
            wk->unk_004 += 1;
            wk->unk_002[0] = 0;
        }
    } else {
        fa_wk_1C->v = (s16) (temp_v1 - 1);
    }
}

void pls0f_die(PLW *wk) {
    wk->unk_004 += 1;
}

void pls0f_ers(PLW *wk) {
    Push_work();
}
