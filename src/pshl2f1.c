#include "common.h"
#include "plw.h"
#include "m2c.h"
extern void (*pshl2f0_jmp_tbl__52[])();
void pshl2f0_move();

void pshl2f_move();
void *pshl2f_set();
void *pshl2f_set(PLW *arg0, s32 arg1, s32 arg2) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, void (**)(), 0x10) = pshl2f_move;
        M2C_FIELD(temp_v0, PLW **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) arg0->unk_001;
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) arg0->unk_548;
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x20) = (s8) arg1;
        M2C_FIELD(temp_v0, s8 *, 0x21) = (s8) arg2;
        M2C_FIELD(temp_v0, u8 *, 0x142) = (u8) arg0->unk_142;
        M2C_FIELD(temp_v0, u8 *, 0x15C) = (u8) arg0->unk_15C;
        M2C_FIELD(temp_v0, s8 *, 0xAF) = (s8) arg0->unk_0AF;
        M2C_FIELD(temp_v0, s16 *, 0x15A) = (s16) arg0->unk_15A;
        arg0->unk_1D6 += 1;
        M2C_FIELD(temp_v0, s8 *, 0x24) = 2;
    }
    M2C_FIELD(arg0, void **, 0x3AC) = temp_v0;
    return temp_v0;
}

extern void (*pshl2f_move_jmp_tbl__44[])();
void pshl2f_move();
void pshl2f_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl2f_move_jmp_tbl__44[wk->unk_01C[4]]();
}

void pshl2f0_move(PLW *wk) {
    pshl2f0_jmp_tbl__52[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f0_int);

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f0_mov);

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f0_die);

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f0_die0);

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f0_die1);

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f0_die2);

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f0_ers);

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f1_move);

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f1_int);

extern void (*pshl2f1_mov_jmp__143[])();
void pshl2f1_mov();
void pshl2f1_mov(PLW *wk) {
    if (pshl_hit_stop_ck() == 0) {
        if (special_req_ck() == 0) {
            if (Sys->unk_03B[0xE9] == 0) {
                pshl2f1_mov_jmp__143[wk->unk_006](wk);
            }
        }
        if (screen_lr_ck(wk) == 0) {
            wk->unk_004 += 1;
            wk->unk_000 = 2;
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f1_free00);

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f1_free01);

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f1_free02);

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f1_die);

void pshl2f1_ers();
void pshl2f1_ers(PLW *wk) {
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_v1_3AC;
    PLW *temp_v1;

    temp_v1 = wk->owner;

    fa_temp_v1_3AC = (void *)temp_v1;
    if (M2C_FIELD(temp_v1, PLW **, 0x3AC) == wk) {
        fa_temp_v1_3AC->v = 0;
    }
    Push_hitck();
}

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f1_exp0_pull);

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f1_exp1_pull);

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f2_move);

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f2_int);

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f2_mov);

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f2_die);

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f2_ers);

void pshl2f_init_comn();
void pshl2f_init_comn(void *arg0, void *arg1, s32 arg2) {
    s32 temp_t0;

    temp_t0 = arg2 & 0xFF;
    M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
    M2C_FIELD(arg0, s8 *, 5) = 0;
    M2C_FIELD(arg0, s8 *, 2) = 1;
    M2C_FIELD(arg0, s32 *, 0xA0) = (s32) M2C_FIELD(arg1, s32 *, 0xA0);
    M2C_FIELD(arg0, s8 *, 0x154) = (s8) (temp_t0 & 1);
    M2C_FIELD(arg0, s8 *, 0x155) = (s8) ((s32) (temp_t0 & 2) >> 1);
    M2C_FIELD(arg0, s8 *, 0x156) = (s8) ((s32) (temp_t0 & 4) >> 2);
    M2C_FIELD(arg0, s8 *, 0xA5) = 1;
    M2C_FIELD(arg0, s16 *, 0xA6) = (s16) M2C_FIELD(arg1, s16 *, 0xA6);
    M2C_FIELD(arg0, s8 *, 0xA4) = (s8) M2C_FIELD(arg1, s8 *, 0xA4);
    M2C_FIELD(arg0, s32 *, 0x28) = 0;
    M2C_FIELD(arg0, s32 *, 0x6C) = 0x3F800000;
    M2C_FIELD(arg0, s32 *, 0x68) = 0x3F800000;
    M2C_FIELD(arg0, s32 *, 0x64) = 0x3F800000;
    M2C_FIELD(arg0, s32 *, 0x60) = 0x3F800000;
    M2C_FIELD(arg0, s32 *, 0x50) = 0x3F800000;
    M2C_FIELD(arg0, s32 *, 0x4C) = 0x3F800000;
    M2C_FIELD(arg0, s32 *, 0x48) = 0x3F800000;
    M2C_FIELD(arg0, s8 *, 0xA9) = 0x10;
    M2C_FIELD(arg0, s8 *, 0xA8) = 0x10;
    M2C_FIELD(arg0, s8 *, 0xAB) = 0x20;
    M2C_FIELD(arg0, s8 *, 0xAA) = 0x20;
    M2C_FIELD(arg0, s8 *, 0x26) = 4;
    M2C_FIELD(arg0, s8 *, 0x27) = 5;
}

void pshl2f_char_set();
void pshl2f_char_set(PLW *arg0, s32 arg1) {
    u8 *temp_v1;

    temp_v1 = arg0->owner->cd->anim;
    shell_char_set(arg0, temp_v1 + M2C_FIELD(temp_v1, s32 *, 8), arg1);
}

void pshl2f_rate_sub();
void pshl2f_rate_sub(PLW *wk) {
    M2C_FIELD(wk, s32 *, 0x3C) = (s32) (M2C_FIELD(wk, s32 *, 0x3C) + wk->unk_090);
    wk->unk_090 += wk->unk_098;
    M2C_FIELD(wk, s32 *, 0x40) = (s32) (M2C_FIELD(wk, s32 *, 0x40) + wk->unk_094);
    wk->unk_094 += wk->unk_09C;
}

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f_pl_atck_ck);

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f_routine);
