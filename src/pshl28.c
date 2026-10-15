#include "common.h"
#include "plw.h"
#include "m2c.h"
extern void (*pshl28_jmp_tbl__44[])();
void pshl28_move();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK Push_hitck();
void pshl28_ers();

s32 pshl28_set();
s32 pshl28_set(PLW *arg0, s32 arg1, s32 arg2) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = pshl28_move;
        M2C_FIELD(temp_v0, PLW **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) arg0->unk_001;
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) arg0->unk_548;
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x20) = (s8) arg1;
        M2C_FIELD(temp_v0, s8 *, 0x21) = (s8) arg2;
        M2C_FIELD(temp_v0, u8 *, 0x142) = (u8) arg0->unk_142;
        M2C_FIELD(temp_v0, u8 *, 0x15C) = (u8) arg0->unk_15C;
        M2C_FIELD(temp_v0, s8 *, 0xAF) = (s8) arg0->unk_0AF;
        M2C_FIELD(temp_v0, s16 *, 0x15A) = (s16) arg0->unk_15A;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x24) = (s8) arg0->unk_01C[8];
        arg0->unk_1D6 += 1;
    }
    M2C_FIELD(arg0, void **, 0x3AC) = temp_v0;
    return (s32) temp_v0;
}

void pshl28_move(PLW *wk) {
    pshl28_jmp_tbl__44[wk->unk_01C[4]]();
}

extern void (*pshl28_00_jmp_tbl__49[])();
void pshl28_00_move();
void pshl28_00_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl28_00_jmp_tbl__49[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl28", pshl28_00_int);

extern void (*pshl28_01_jmp_tbl__80[])();
void pshl28_01_move();
void pshl28_01_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl28_01_jmp_tbl__80[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl28", pshl28_01_int);

extern void (*pshl28_02_jmp_tbl__102[])();
void pshl28_02_move();
void pshl28_02_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl28_02_jmp_tbl__102[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl28", pshl28_02_int);

INCLUDE_ASM("asm/nonmatchings/pshl28", pshl28_00_mov);

extern void (*pshl28_00_die_tbl__145[2])();
void pshl28_00_die();
void pshl28_00_die(PLW *wk) {
    pshl28_00_die_tbl__145[wk->unk_005]();
}

void pshl28_00_die0();
void pshl28_00_die0(PLW *wk) {
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_a1_3AC;
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_a2_3AC;
    PLW *temp_a1;
    PLW *temp_a2;

    temp_a1 = wk->owner;

    fa_temp_a1_3AC = (void *)temp_a1;
    temp_a2 = temp_a1->opp;
    fa_temp_a2_3AC = (void *)temp_a2;
    wk->unk_005 += 1;
    if (wk->unk_14F[2] != 0) {
        temp_a2->unk_1D6 -= 1;
        if (M2C_FIELD(temp_a2, PLW **, 0x3AC) == wk) {
            fa_temp_a2_3AC->v = 0;
        }
    } else {
        temp_a1->unk_1D6 -= 1;
        fa_temp_a1_3AC->v = 0;
    }
}

M2C_UNK shell_char_move();
void pshl28_00_die1();
void pshl28_00_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
    }
    shell_char_move();
}

extern void (*pshl28_03_jmp_tbl__165[])();
void pshl28_03_move();
void pshl28_03_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl28_03_jmp_tbl__165[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl28", pshl28_03_int);

INCLUDE_ASM("asm/nonmatchings/pshl28", pshl28_03_mov);

extern void (*pshl28_03_die_tbl__216[2])();
void pshl28_03_die();
void pshl28_03_die(PLW *wk) {
    pshl28_03_die_tbl__216[wk->unk_005]();
}

void pshl28_03_die0();
void pshl28_03_die0(PLW *wk) {
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_a1_3AC;
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_a2_3AC;
    PLW *temp_a1;
    PLW *temp_a2;

    temp_a1 = wk->owner;

    fa_temp_a1_3AC = (void *)temp_a1;
    temp_a2 = temp_a1->opp;
    fa_temp_a2_3AC = (void *)temp_a2;
    wk->unk_005 += 1;
    if (wk->unk_14F[2] != 0) {
        temp_a2->unk_1D6 -= 1;
        if (M2C_FIELD(temp_a2, PLW **, 0x3AC) == wk) {
            fa_temp_a2_3AC->v = 0;
        }
    } else {
        temp_a1->unk_1D6 -= 1;
        fa_temp_a1_3AC->v = 0;
    }
}

void pshl28_03_die1();
void pshl28_03_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
    }
    shell_char_move();
}

void pshl28_ers(PLW *wk) {
    Push_hitck();
}
