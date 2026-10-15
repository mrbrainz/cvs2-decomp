#include "common.h"
#include "plw.h"
#include "m2c.h"
extern void (*type00_mov_tbl__63_00392D80[])();
void type00_mov_00276F10();
void pls08_die();
s32 Push_work();
void pls08_ers();

void pls08_move();
void pls08_set();
void pls08_set(s32 arg0, s32 arg1, s32 arg2) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(PLW *), 0x10) = pls08_move;
        M2C_FIELD(temp_v0, s32 *, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x20) = (s8) arg1;
        M2C_FIELD(temp_v0, s8 *, 0x21) = (s8) arg2;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/pls08", pls08_move);

extern void (*pls08_jmp_tbl__53[])();
void type00_move_00276E40();
void type00_move_00276E40(PLW *wk) {
    pls08_jmp_tbl__53[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pls08", type00_int_00276E60);

void type00_mov_00276F10(PLW *wk) {
    type00_mov_tbl__63_00392D80[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pls08", ty00_m00_00276F30);

void ty00_m01_00277030();
void ty00_m01_00277030(PLW *wk) {
    PLW *temp_s1;
    s16 temp_a0;
    u8 *temp_v1;

    temp_s1 = wk->owner;
    pl_rate_add();
    temp_a0 = M2C_FIELD(temp_s1, s16 *, 0x20E);
    if (wk->pos_y < temp_a0) {
        wk->pos_y = temp_a0;
        M2C_FIELD(wk, s16 *, 0x40) = 0;
        wk->unk_005 += 1;
        temp_v1 = temp_s1->cd->anim;
        ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 6);
        M2C_FIELD(wk, s16 *, 0x1C) = 0x3C;
    }
}

void ty00_m02_002770B0();
void ty00_m02_002770B0(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    s16 temp_a0;

    fa_wk_1C = (void *)wk;
    ef_char_move();
    temp_a0 = fa_wk_1C->v;
    fa_wk_1C->v = (s16) (temp_a0 - 1);
    if (temp_a0 == 0) {
        wk->unk_005 += 1;
        fa_wk_1C->v = 0x1E;
    }
}

void ty00_m03_00277100();
void ty00_m03_00277100(PLW *wk) {
    s16 temp_a1;

    M2C_FIELD(wk, s32 *, 0x28) = (s32) (M2C_FIELD(wk, s32 *, 0x28) | 0x20);
    M2C_FIELD(wk, f32 *, 0x60) = (f32) (M2C_FIELD(wk, f32 *, 0x60) - 0.033333335f);
    temp_a1 = M2C_FIELD(wk, s16 *, 0x1C);
    M2C_FIELD(wk, s16 *, 0x1C) = (s16) (temp_a1 - 1);
    if (temp_a1 == 0) {
        wk->unk_004 += 1;
        wk->unk_002[0] = 0;
    }
}

extern void (*pls08_jmp_tbl__99[])();
void type01_move();
void type01_move(PLW *wk) {
    pls08_jmp_tbl__99[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pls08", type01_int);

extern void (*type01_mov_tbl__109[2])();
void type01_mov();
void type01_mov(PLW *wk) {
    type01_mov_tbl__109[wk->unk_005]();
}

M2C_UNK ef_char_set(PLW *, u8 *, M2C_UNK);
void ty01_m00();
void ty01_m00(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    ef_char_move();
    pl_rate_add_y(wk);
    if (temp_s0->frm_03 != 0) {
        wk->unk_005 += 1;
        temp_v1 = temp_s0->cd->anim;
        ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 1);
    }
}

void ty01_m01();
void ty01_m01(PLW *wk) {
    ef_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
    }
}

void pls08_die(PLW *wk) {
    wk->unk_004 += 1;
    wk->unk_002[0] = 0;
}

void pls08_ers(PLW *wk) {
    Push_work();
}
