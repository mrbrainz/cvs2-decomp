#include "common.h"
#include "plw.h"
#include "m2c.h"
void pshl14_0a_die();
void pshl14_04_die();
void pshl14_02_die();
extern void (*pshl14_00_jmp_tbl__52[])();
void pshl14_00_move();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK Push_hitck();
void pshl14_ers();

void pshl14_move();
s32 pshl14_00_set();
s32 pshl14_00_set(PLW *arg0, s32 arg1) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = pshl14_move;
        M2C_FIELD(temp_v0, PLW **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) arg0->unk_001;
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) arg0->unk_548;
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x20) = (s8) arg1;
        M2C_FIELD(temp_v0, u8 *, 0x142) = (u8) arg0->unk_142;
        M2C_FIELD(temp_v0, u8 *, 0x15C) = (u8) arg0->unk_15C;
        M2C_FIELD(temp_v0, s8 *, 0xAF) = (s8) arg0->unk_0AF;
        M2C_FIELD(temp_v0, s16 *, 0x15A) = (s16) arg0->unk_15A;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x24) = 2;
        arg0->unk_1D6 += 1;
    }
    M2C_FIELD(arg0, void **, 0x3AC) = temp_v0;
    return (s32) temp_v0;
}

extern void (*pshl14_jmp_tbl__44[])();
void pshl14_move();
void pshl14_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl14_jmp_tbl__44[wk->unk_020[0]]();
}

void pshl14_00_move(PLW *wk) {
    pshl14_00_jmp_tbl__52[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl14", pshl14_00_int);

INCLUDE_ASM("asm/nonmatchings/pshl14", pshl14_00_mov);

void pshl14_00_die();
void pshl14_00_die(PLW *wk) {
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_a1_3AC;
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_a2_3AC;
    PLW *temp_a1;
    PLW *temp_a2;
    u8 *temp_v1;

    temp_a1 = wk->owner;

    fa_temp_a1_3AC = (void *)temp_a1;
    temp_a2 = temp_a1->opp;
    fa_temp_a2_3AC = (void *)temp_a2;
    if (wk->unk_153 != 0) {
        wk->unk_004 = 1;
        wk->unk_153 = 0;
        temp_v1 = temp_a1->cd->anim;
        shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], 3);
        wk->unk_090 = -0x20000;
        wk->unk_098 = 0;
        wk->unk_094 = 0x20000;
        wk->unk_09C = -0x8000;
        if (wk->dir == 0) {
            wk->unk_090 = -wk->unk_090;
        }
    } else {
        if (wk->unk_14F[2] != 0) {
            temp_a2->unk_1D6 -= 1;
            if (M2C_FIELD(temp_a2, PLW **, 0x3AC) == wk) {
                fa_temp_a2_3AC->v = 0;
            }
        } else {
            temp_a1->unk_1D6 -= 1;
            fa_temp_a1_3AC->v = 0;
        }
        wk->unk_004 += 1;
    }
}

void pshl14_ers(PLW *wk) {
    Push_hitck();
}

extern void (*pshl14_04_jmp_tbl__99[])();
void pshl14_04_move();
void pshl14_04_move(PLW *wk) {
    pshl14_04_jmp_tbl__99[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl14", pshl14_04_int);

INCLUDE_ASM("asm/nonmatchings/pshl14", pshl14_04_mov);

void pshl14_04_die(PLW *wk) {
    PLW *temp_a1;

    temp_a1 = wk->owner;
    wk->unk_004 += 1;
    temp_a1->unk_1D6 -= 1;
}

extern void (*pshl14_06_jmp_tbl__131[])();
void pshl14_06_move();
void pshl14_06_move(PLW *wk) {
    pshl14_06_jmp_tbl__131[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl14", pshl14_06_int);

INCLUDE_ASM("asm/nonmatchings/pshl14", pshl14_06_mov);

void pshl14_06_die();
void pshl14_06_die(PLW *wk) {
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_a1_3AC;
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_a2_3AC;
    PLW *temp_a1;
    PLW *temp_a2;
    u8 *temp_v1;

    temp_a1 = wk->owner;

    fa_temp_a1_3AC = (void *)temp_a1;
    temp_a2 = temp_a1->opp;
    fa_temp_a2_3AC = (void *)temp_a2;
    if (wk->unk_153 != 0) {
        wk->unk_004 = 1;
        wk->unk_153 = 0;
        temp_v1 = temp_a1->cd->anim;
        shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], 3);
        wk->unk_090 = -0x20000;
        wk->unk_098 = 0;
        wk->unk_094 = 0x20000;
        wk->unk_09C = -0x8000;
        if (wk->dir == 0) {
            wk->unk_090 = -wk->unk_090;
            wk->unk_098 = -wk->unk_098;
        }
    } else {
        if (wk->unk_14F[2] != 0) {
            temp_a2->unk_1D6 -= 1;
            if (M2C_FIELD(temp_a2, PLW **, 0x3AC) == wk) {
                fa_temp_a2_3AC->v = 0;
            }
        } else {
            temp_a1->unk_1D6 -= 1;
            fa_temp_a1_3AC->v = 0;
        }
        wk->unk_004 += 1;
    }
}

extern void (*pshl14_08_jmp_tbl__197[])();
void pshl14_08_move();
void pshl14_08_move(PLW *wk) {
    pshl14_08_jmp_tbl__197[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl14", pshl14_08_int);

INCLUDE_ASM("asm/nonmatchings/pshl14", pshl14_08_mov);

void pshl14_08_die();
void pshl14_08_die(PLW *wk) {
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_a1_3AC;
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_a2_3AC;
    PLW *temp_a1;
    PLW *temp_a2;
    u8 *temp_v1;

    temp_a1 = wk->owner;

    fa_temp_a1_3AC = (void *)temp_a1;
    temp_a2 = temp_a1->opp;
    fa_temp_a2_3AC = (void *)temp_a2;
    if (wk->unk_153 != 0) {
        wk->unk_004 = 1;
        wk->unk_153 = 0;
        temp_v1 = temp_a1->cd->anim;
        shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], 3);
        wk->unk_090 = -0x20000;
        wk->unk_098 = 0;
        wk->unk_094 = 0x20000;
        wk->unk_09C = -0x8000;
        if (wk->dir == 0) {
            wk->unk_090 = -wk->unk_090;
            wk->unk_098 = -wk->unk_098;
        }
    } else {
        if (wk->unk_14F[2] != 0) {
            temp_a2->unk_1D6 -= 1;
            if (M2C_FIELD(temp_a2, PLW **, 0x3AC) == wk) {
                fa_temp_a2_3AC->v = 0;
            }
        } else {
            temp_a1->unk_1D6 -= 1;
            fa_temp_a1_3AC->v = 0;
        }
        wk->unk_004 += 1;
    }
}

extern void (*pshl14_0a_jmp_tbl__245[])();
void pshl14_0a_move();
void pshl14_0a_move(PLW *wk) {
    pshl14_0a_jmp_tbl__245[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl14", pshl14_0a_int);

INCLUDE_ASM("asm/nonmatchings/pshl14", pshl14_0a_mov);

extern void (*pshl14_02_jmp_tbl__269[])();
void pshl14_02_move();
void pshl14_02_move(PLW *wk) {
    pshl14_02_jmp_tbl__269[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl14", pshl14_02_int);

INCLUDE_ASM("asm/nonmatchings/pshl14", pshl14_02_mov);

void pshl14_02_die(PLW *wk) {
    PLW *temp_a1;

    temp_a1 = wk->owner;
    wk->unk_004 += 1;
    temp_a1->unk_1D6 -= 1;
}

void pshl14_0a_die(PLW *wk) {
    PLW *temp_a1;

    temp_a1 = wk->owner;
    wk->unk_004 += 1;
    temp_a1->unk_1D6 -= 1;
}
