#include "common.h"
#include "plw.h"
#include "m2c.h"
extern void (*type00_move_jmp_tbl__52_003952C0[])();
void type00_move_002B77D0();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK Push_hitck();
void pshl29_ers();

void pshl29_move();
void pshl29_set(void *arg0, s8 arg1, s8 arg2);
void pshl29_set(void *arg0, s8 arg1, s8 arg2) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, void (**)(), 0x10) = pshl29_move;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg1;
        M2C_FIELD(temp_v0, s8 *, 0x21) = arg2;
        M2C_FIELD(temp_v0, u8 *, 0x142) = (u8) M2C_FIELD(arg0, u8 *, 0x142);
        M2C_FIELD(temp_v0, u8 *, 0x15C) = (u8) M2C_FIELD(arg0, u8 *, 0x15C);
        M2C_FIELD(temp_v0, s8 *, 0xAF) = (s8) M2C_FIELD(arg0, s8 *, 0xAF);
        M2C_FIELD(temp_v0, s16 *, 0x15A) = (s16) M2C_FIELD(arg0, s16 *, 0x15A);
        M2C_FIELD(arg0, u8 *, 0x1D6) += 1;
        M2C_FIELD(temp_v0, s8 *, 0x24) = 2;
    }
    M2C_FIELD(arg0, void **, 0x3AC) = temp_v0;
}

extern void (*pshl29_move_jmp_tbl__44[])();
void pshl29_move();
void pshl29_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl29_move_jmp_tbl__44[wk->unk_020]();
}

void type00_move_002B77D0(PLW *wk) {
    type00_move_jmp_tbl__52_003952C0[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl29", type00_int_002B77F0);

INCLUDE_ASM("asm/nonmatchings/pshl29", type00_mov_002B79A0);

extern void (*type01_move_jmp_tbl__81[])();
void type01_move_002B7A00();
void type01_move_002B7A00(PLW *wk) {
    type01_move_jmp_tbl__81[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl29", type01_int_002B7A20);

void type01_mov_002B7B70();
void type01_mov_002B7B70(PLW *wk) {
    PLW *temp_s1;
    s16 temp_v1;
    u8 *temp_s2;

    temp_s1 = wk->owner;
    temp_s2 = temp_s1->unk_3C0;
    if ((pshl_hit_stop_ck() == 0) && ((shell_char_move(wk), (M2C_FIELD(temp_s2, u8 *, 6) == 1)) || (temp_v1 = wk->timer - 1, wk->timer = temp_v1, ((s16) temp_v1 == 0)) || ((u8) temp_s1->unk_190[2] != 0))) {
        wk->unk_004 += 1;
        wk->unk_000 = 2;
    }
}

extern void (*type02_move_jmp_tbl__106[])();
void type02_move_002B7C10();
void type02_move_002B7C10(PLW *wk) {
    type02_move_jmp_tbl__106[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl29", type02_int_002B7C30);

void type02_mov_002B7DB0();
void type02_mov_002B7DB0(PLW *wk) {
    PLW *temp_s1;
    s16 temp_a0;
    u8 *temp_s2;

    temp_s1 = wk->owner;
    temp_s2 = temp_s1->unk_3C0;
    if (pshl_hit_stop_ck() == 0) {
        if (M2C_FIELD(temp_s2, u8 *, 5) != 0) {
            wk->unk_004 += 1;
            wk->unk_002 = 0;
            wk->unk_000 = 2;
            goto block_9;
        }
        temp_a0 = wk->timer;
        wk->timer = temp_a0 - 1;
        if (temp_a0 == 0) {
            wk->unk_004 += 1;
            wk->unk_000 = 2;
            goto block_9;
        }
        if ((temp_s1->unk_004 != 1) || (temp_s1->unk_005 != 0) || (temp_s1->unk_006 != 8)) {
            wk->unk_004 += 1;
            wk->unk_000 = 2;
block_9:;
        }
    }
}

extern void (*type03_move_jmp_tbl__136[])();
void type03_move_002B7E90();
void type03_move_002B7E90(PLW *wk) {
    type03_move_jmp_tbl__136[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl29", type03_int_002B7EB0);

INCLUDE_ASM("asm/nonmatchings/pshl29", type03_mov_002B8010);

M2C_UNK ef_delshl29_set(PLW *);
extern s8 die_type_tbl__168[4];
void pshl29_die(PLW *wk);
void pshl29_die(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_s1;
    s8 temp_a1;

    temp_s0 = wk->owner;
    temp_s1 = temp_s0->opp;
    wk->unk_004 += 1;
    if ((wk->unk_153 != 0) || (wk->unk_002 == 0)) {
        temp_a1 = wk->unk_020;
        if (die_type_tbl__168[temp_a1] != -1) {
            ef_delshl29_set(wk);
        }
    }
    if (wk->unk_14F[2] != 0) {
        temp_s1->unk_1D6 -= 1;
        if (temp_s1->shell == wk) {
            temp_s1->shell = 0;
        }
    } else {
        temp_s0->unk_1D6 -= 1;
        temp_s0->shell = 0;
    }
}

void pshl29_ers(PLW *wk) {
    wk->unk_002 = 0;
    Push_hitck();
}
