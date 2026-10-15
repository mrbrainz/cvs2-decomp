#include "common.h"
#include "plw.h"
#include "m2c.h"
extern void (*pshl26_jmp_tbl__44[])();
void pshl26_move();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK Push_hitck();
void pshl26_ers();

s32 pshl26_set();
s32 pshl26_set(PLW *arg0, s32 arg1) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = pshl26_move;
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
        M2C_FIELD(arg0, void **, 0x14) = temp_v0;
        arg0->unk_1D6 += 1;
    }
    M2C_FIELD(arg0, void **, 0x3AC) = temp_v0;
    return (s32) temp_v0;
}

void pshl26_move(PLW *wk) {
    pshl26_jmp_tbl__44[wk->unk_01C[4]]();
}

extern void (*pshl26_00_jmp_tbl__49[])();
void pshl26_00_move();
void pshl26_00_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl26_00_jmp_tbl__49[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl26", pshl26_00_int);

INCLUDE_ASM("asm/nonmatchings/pshl26", pshl26_00_mov);

extern void (*pshl26_00_die_tbl__87[2])();
void pshl26_00_die();
void pshl26_00_die(PLW *wk) {
    pshl26_00_die_tbl__87[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl26", pshl26_00_die0);

M2C_UNK shell_char_move();
void pshl26_00_die1();
void pshl26_00_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
    }
    shell_char_move();
}

extern void (*pshl26_01_jmp_tbl__110[])();
void pshl26_01_move();
void pshl26_01_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl26_01_jmp_tbl__110[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl26", pshl26_01_int);

INCLUDE_ASM("asm/nonmatchings/pshl26", pshl26_01_mov);

extern void (*pshl26_01_die_tbl__152[2])();
void pshl26_01_die();
void pshl26_01_die(PLW *wk) {
    pshl26_01_die_tbl__152[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl26", pshl26_01_die0);

void pshl26_01_die1();
void pshl26_01_die1(PLW *wk) {
    s16 temp_v0;

    temp_v0 = M2C_FIELD(wk, s16 *, 0x1C) - 1;
    M2C_FIELD(wk, s16 *, 0x1C) = temp_v0;
    if ((s16) temp_v0 == 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
    }
    M2C_FIELD(wk, f32 *, 0x48) = (f32) (M2C_FIELD(wk, f32 *, 0x48) - 0.1f);
    M2C_FIELD(wk, f32 *, 0x4C) = (f32) (M2C_FIELD(wk, f32 *, 0x4C) - 0.1f);
    shell_char_move();
}

extern void (*pshl26_02_jmp_tbl__176[])();
void pshl26_02_move();
void pshl26_02_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl26_02_jmp_tbl__176[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl26", pshl26_02_int);

INCLUDE_ASM("asm/nonmatchings/pshl26", pshl26_02_mov);

INCLUDE_ASM("asm/nonmatchings/pshl26", pshl26_02_mov0);

INCLUDE_ASM("asm/nonmatchings/pshl26", pshl26_02_mov1);

void pshl26_02_mov2();
void pshl26_02_mov2(PLW *wk) {
    s16 temp_v1;

    temp_v1 = M2C_FIELD(wk, s16 *, 0x1C) - 1;
    M2C_FIELD(wk, s16 *, 0x1C) = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
        wk->unk_002[0] = 0;
        return;
    }
    M2C_FIELD(wk, s32 *, 0x3C) = (s32) (M2C_FIELD(wk, s32 *, 0x3C) + wk->unk_090);
    M2C_FIELD(wk, s32 *, 0x40) = (s32) (M2C_FIELD(wk, s32 *, 0x40) + wk->unk_094);
}

extern void (*pshl26_02_die_tbl__261[2])();
void pshl26_02_die();
void pshl26_02_die(PLW *wk) {
    pshl26_02_die_tbl__261[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl26", pshl26_02_die0);

void pshl26_02_die1();
void pshl26_02_die1(PLW *wk) {
    s16 temp_v1;

    temp_v1 = M2C_FIELD(wk, s16 *, 0x1C) - 1;
    M2C_FIELD(wk, s16 *, 0x1C) = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->unk_004 += 1;
    }
}

extern void (*pshl26_04_jmp_tbl__286[])();
void pshl26_04_move();
void pshl26_04_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl26_04_jmp_tbl__286[wk->unk_004]();
}

void pshl_tbl_set(s32, s32);
void pshl26_04_pos(s32, s32, s32, s32);
void pshl26_04_int();
void pshl26_04_int(PLW *arg0) {
    PLW *temp_s0;
    s8 temp_a2;
    u8 *temp_v1;

    temp_s0 = arg0->owner;
    arg0->unk_004 += 1;
    arg0->unk_01C[6] = 0;
    arg0->cd = temp_s0->cd;
    arg0->unk_154[0] = 0;
    arg0->unk_155 = 0;
    arg0->unk_156 = 0;
    arg0->unk_144 = arg0->unk_142 + 1;
    M2C_FIELD(arg0, s16 *, 0x146) = (s16) arg0->unk_144;
    arg0->unk_14A[0] = 1;
    if (arg0->unk_15A == 0) {
        pshl_tbl_set((s32) arg0, 3);
    } else {
        pshl_tbl_set((s32) arg0, 5);
    }
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(arg0, temp_v1 + M2C_FIELD(temp_v1, s32 *, 8), temp_s0->unk_142 + 9);
    M2C_FIELD(arg0, s32 *, 0x28) = 0;
    M2C_FIELD(arg0, s32 *, 0x6C) = 0x3F800000;
    M2C_FIELD(arg0, s32 *, 0x68) = 0x3F800000;
    M2C_FIELD(arg0, s32 *, 0x64) = 0x3F800000;
    M2C_FIELD(arg0, s32 *, 0x60) = 0x3F800000;
    M2C_FIELD(arg0, s32 *, 0x50) = 0x3F800000;
    M2C_FIELD(arg0, s32 *, 0x4C) = 0x3F800000;
    M2C_FIELD(arg0, s32 *, 0x48) = 0x3F800000;
    arg0->unk_01C[8] = 2;
    arg0->unk_0A5[0] = 1;
    M2C_FIELD(arg0, s16 *, 0xA6) = (s16) M2C_FIELD(temp_s0, s16 *, 0xA6);
    arg0->dir = temp_s0->dir;
    arg0->unk_002[0] = 1;
    M2C_FIELD(arg0, s16 *, 0x1C) = (s16) M2C_FIELD(temp_s0, s16 *, 0x1E);
    temp_a2 = temp_s0->unk_157;
    arg0->unk_01C[5] = temp_a2;
    arg0->unk_0A5[4] = 0x10;
    arg0->unk_0A5[3] = 0x10;
    arg0->unk_0A5[6] = 0x20;
    arg0->unk_0A5[5] = 0x20;
    arg0->unk_01C[0xA] = 4;
    arg0->unk_01C[0xB] = 1;
    pshl26_04_pos((s32) arg0, 0x10, (s32) temp_a2, 1);
}

INCLUDE_ASM("asm/nonmatchings/pshl26", pshl26_04_pos);

INCLUDE_ASM("asm/nonmatchings/pshl26", pshl26_04_mov);

INCLUDE_ASM("asm/nonmatchings/pshl26", pshl26_04_mov0);

INCLUDE_ASM("asm/nonmatchings/pshl26", pshl26_04_mov1);

void pshl26_04_mov2();
void pshl26_04_mov2(PLW *wk) {
    M2C_FIELD(wk, s32 *, 0x3C) = (s32) (M2C_FIELD(wk, s32 *, 0x3C) + wk->unk_090);
    M2C_FIELD(wk, s32 *, 0x40) = (s32) (M2C_FIELD(wk, s32 *, 0x40) + wk->unk_094);
}

extern void (*pshl26_04_die_tbl__385[2])();
void pshl26_04_die();
void pshl26_04_die(PLW *wk) {
    pshl26_04_die_tbl__385[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl26", pshl26_04_die0);

void pshl26_04_die1();
void pshl26_04_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
        wk->unk_002[0] = 0;
    }
    shell_char_move();
}

void pshl26_ers(PLW *wk) {
    Push_hitck();
}
