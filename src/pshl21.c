#include "common.h"
#include "plw.h"
#include "m2c.h"
extern void (*pshl21_00_die_tbl__90[])();
void pshl21_00_die();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK Push_hitck();
void pshl21_00_ers();

void pshl21_00_move();
s32 pshl21_set();
s32 pshl21_set(PLW *arg0, s32 arg1) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = pshl21_00_move;
        M2C_FIELD(temp_v0, PLW **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) arg0->unk_001;
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) arg0->unk_548;
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x20) = (s8) arg1;
        M2C_FIELD(temp_v0, u8 *, 0x142) = (u8) arg0->unk_142;
        M2C_FIELD(temp_v0, s8 *, 0xAF) = (s8) arg0->unk_0AF;
        M2C_FIELD(temp_v0, s16 *, 0x15A) = (s16) arg0->unk_15A;
        M2C_FIELD(temp_v0, u8 *, 0x15C) = (u8) arg0->unk_15C;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x24) = 2;
    }
    M2C_FIELD(arg0, void **, 0x3AC) = temp_v0;
    return (s32) temp_v0;
}

extern void (*pshl21_00_jmp_tbl__44[])();
void pshl21_00_move();
void pshl21_00_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl21_00_jmp_tbl__44[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl21", pshl21_00_int);

INCLUDE_ASM("asm/nonmatchings/pshl21", pshl21_00_mov);

void pshl21_00_die(PLW *wk) {
    pshl21_00_die_tbl__90[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl21", pshl21_00_die0);

INCLUDE_ASM("asm/nonmatchings/pshl21", pshl21_00_die1);

M2C_UNK shell_char_move();
void pshl21_00_die2();
void pshl21_00_die2(PLW *wk) {
    shell_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
        return;
    }
    pshl21_rate_move(wk);
}

M2C_UNK shell_char_move();
void pshl21_00_die3();
void pshl21_00_die3(PLW *wk) {
    shell_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
    }
}

void pshl21_00_ers(PLW *wk) {
    Push_hitck();
}

INCLUDE_ASM("asm/nonmatchings/pshl21", pshl21_rate_move);
