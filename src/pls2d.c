#include "common.h"
#include "plw.h"
#include "m2c.h"
extern void (*pls2d_fr2_mov_jmp_tbl__158[])();
void pls2d_fr2_mov();
s32 Push_work();
void pls2d_ers();
void pls2d_die();

INCLUDE_ASM("asm/nonmatchings/pls2d", pls2d_set);

INCLUDE_ASM("asm/nonmatchings/pls2d", free_set_0028F3C0);

INCLUDE_ASM("asm/nonmatchings/pls2d", free_set2_0028F470);

INCLUDE_ASM("asm/nonmatchings/pls2d", efct_set_0028F510);

INCLUDE_ASM("asm/nonmatchings/pls2d", pls2d_fr1_move);

INCLUDE_ASM("asm/nonmatchings/pls2d", pls2d_fr2_move);

INCLUDE_ASM("asm/nonmatchings/pls2d", pls2d_fr3_move);

INCLUDE_ASM("asm/nonmatchings/pls2d", pls2d_fr4_move);

INCLUDE_ASM("asm/nonmatchings/pls2d", pls2d_move);

INCLUDE_ASM("asm/nonmatchings/pls2d", pls2d_fr1_int);

INCLUDE_ASM("asm/nonmatchings/pls2d", pls2d_fr2_int);

INCLUDE_ASM("asm/nonmatchings/pls2d", pls2d_fr3_int);

INCLUDE_ASM("asm/nonmatchings/pls2d", pls2d_fr4_int);

INCLUDE_ASM("asm/nonmatchings/pls2d", pls2d_int);

void pls2d_fr1_mov();
void pls2d_fr1_mov(PLW *wk) {
    s16 temp_a0;

    pl_rate_add();
    M2C_FIELD(wk, f32 *, 0x60) = (f32) (M2C_FIELD(wk, f32 *, 0x60) - 0.0625f);
    temp_a0 = M2C_FIELD(wk, s16 *, 0x1C);
    M2C_FIELD(wk, s16 *, 0x1C) = (s16) (temp_a0 - 1);
    if (temp_a0 == 0) {
        wk->unk_004 += 1;
        wk->unk_002[0] = 0;
    }
}

void pls2d_fr2_mov(PLW *wk) {
    pls2d_fr2_mov_jmp_tbl__158[wk->unk_005]();
}

void pls2d_fr2_mov0();
void pls2d_fr2_mov0(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    struct { s8 p[0x48]; f32 v; } *fa_wk_48;
    struct { s8 p[0x4c]; f32 v; } *fa_wk_4C;
    struct { s8 p[0x60]; f32 v; } *fa_wk_60;
    s16 temp_v0;

    fa_wk_60 = (void *)wk;
    fa_wk_4C = (void *)wk;
    fa_wk_48 = (void *)wk;
    fa_wk_1C = (void *)wk;
    if (Sys->unk_13F[3] == 0) {
        fa_wk_60->v += 0.011111111f;
        fa_wk_48->v += 0.011111111f;
        fa_wk_4C->v += 0.011111111f;
        temp_v0 = fa_wk_1C->v - 1;
        fa_wk_1C->v = temp_v0;
        if ((s16) temp_v0 <= 0) {
            fa_wk_1C->v = 0x2D;
            wk->unk_005 += 1;
        }
        ef_char_move();
    }
}

void pls2d_fr2_mov1();
void pls2d_fr2_mov1(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    struct { s8 p[0x48]; f32 v; } *fa_wk_48;
    struct { s8 p[0x4c]; f32 v; } *fa_wk_4C;
    s16 temp_v0;

    fa_wk_4C = (void *)wk;
    fa_wk_48 = (void *)wk;
    fa_wk_1C = (void *)wk;
    fa_wk_48->v += 0.011111111f;
    fa_wk_4C->v += 0.011111111f;
    temp_v0 = fa_wk_1C->v - 1;
    fa_wk_1C->v = temp_v0;
    if ((s16) temp_v0 <= 0) {
        fa_wk_1C->v = 0x5A;
        wk->unk_005 += 1;
    }
    ef_char_move();
}

void pls2d_fr2_mov2();
void pls2d_fr2_mov2(PLW *wk) {
    s16 temp_v0;

    M2C_FIELD(wk, f32 *, 0x60) = (f32) (M2C_FIELD(wk, f32 *, 0x60) - 0.011111111f);
    M2C_FIELD(wk, f32 *, 0x48) = (f32) (M2C_FIELD(wk, f32 *, 0x48) - 0.011111111f);
    M2C_FIELD(wk, f32 *, 0x4C) = (f32) (M2C_FIELD(wk, f32 *, 0x4C) - 0.011111111f);
    temp_v0 = M2C_FIELD(wk, s16 *, 0x1C) - 1;
    M2C_FIELD(wk, s16 *, 0x1C) = temp_v0;
    if ((s16) temp_v0 <= 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
    }
    ef_char_move();
}

void pls2d_fr3_mov();
void pls2d_fr3_mov(PLW *wk) {
    ef_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
    }
}

void pls2d_fr4_mov();
void pls2d_fr4_mov(PLW *wk) {
    s16 temp_a0;

    pl_rate_add();
    M2C_FIELD(wk, f32 *, 0x60) = (f32) (M2C_FIELD(wk, f32 *, 0x60) - 0.03125f);
    temp_a0 = M2C_FIELD(wk, s16 *, 0x1C);
    M2C_FIELD(wk, s16 *, 0x1C) = (s16) (temp_a0 - 1);
    if (temp_a0 == 0) {
        wk->unk_004 += 1;
        wk->unk_002[0] = 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/pls2d", pls2d_mov);

void pls2d_die(PLW *wk) {
    wk->unk_004 += 1;
}

void pls2d_ers(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/pls2d", pls2d_fr5_move);

void pls2d_fr5_int();
void pls2d_fr5_int(PLW *wk) {
    PLW *temp_s1;
    u8 *temp_v1;

    temp_s1 = wk->owner;
    wk->unk_004 += 1;
    wk->cd = temp_s1->cd;
    wk->dir = 0;
    temp_v1 = temp_s1->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 7);
    M2C_FIELD(wk, s32 *, 0x54) = 0;
    M2C_FIELD(wk, s32 *, 0x58) = 0;
    wk->unk_0A5[0] = 1;
    M2C_FIELD(wk, s16 *, 0xA6) = (s16) M2C_FIELD(temp_s1, s16 *, 0xA6);
    wk->unk_002[0] = 1;
    M2C_FIELD(wk, s16 *, 0x1C) = 0xA;
    wk->unk_0A5[4] = 0x10;
    wk->unk_0A5[3] = 0x10;
    wk->unk_0A5[6] = 0x20;
    wk->unk_0A5[5] = 0x20;
    wk->unk_01C[0xA] = 4;
    wk->unk_01C[0xB] = 5;
    pls2d_fr5_mov(wk);
}

INCLUDE_ASM("asm/nonmatchings/pls2d", pls2d_fr5_mov);

INCLUDE_ASM("asm/nonmatchings/pls2d", pls2d_fr6_move);

INCLUDE_ASM("asm/nonmatchings/pls2d", pls2d_fr6_int);

INCLUDE_ASM("asm/nonmatchings/pls2d", pls2d_fr6_mov);
