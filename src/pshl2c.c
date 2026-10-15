#include "common.h"
#include "plw.h"
#include "m2c.h"
void pshl2c_201();
extern void (*pshl2c_02_jmp_tbl__242[])();
void pshl2c_02_mov();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK Push_hitck();
void pshl2c_ers();

INCLUDE_ASM("asm/nonmatchings/pshl2c", pshl2c_set);

extern void (*pshl2c_jmp_tbl__44[])();
void pshl2c_move();
void pshl2c_move(PLW *wk) {
    pshl2c_jmp_tbl__44[wk->unk_01C[4]]();
}

extern void (*pshl2c_00_jmp_tbl__49[])();
void pshl2c_00_move();
void pshl2c_00_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl2c_00_jmp_tbl__49[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl2c", pshl2c_00_int);

extern void (*pshl2c_00_jmp_tbl__71[])();
void pshl2c_00_mov();
void pshl2c_00_mov(PLW *wk) {
    wk->unk_002[0] = wk->owner->unk_002[0];
    pshl2c_00_jmp_tbl__71[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pshl2c", pshl2c_000);

void pshl2c_001();
void pshl2c_001(PLW *wk) {
    shell_char_move();
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->unk_090 = -wk->unk_090;
        wk->unk_094 = -wk->unk_094;
        M2C_FIELD(wk, s16 *, 0x1C) = 0x1E;
    }
}

void pshl2c_002();
void pshl2c_002(PLW *wk) {
    s16 temp_v1;

    shell_char_move();
    M2C_FIELD(wk, s32 *, 0x3C) = (s32) (M2C_FIELD(wk, s32 *, 0x3C) + wk->unk_090);
    M2C_FIELD(wk, s32 *, 0x40) = (s32) (M2C_FIELD(wk, s32 *, 0x40) + wk->unk_094);
    temp_v1 = M2C_FIELD(wk, s16 *, 0x1C) - 1;
    M2C_FIELD(wk, s16 *, 0x1C) = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->unk_004 += 1;
        wk->step = 0;
        wk->unk_002[0] = 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/pshl2c", pshl2c_003);

INCLUDE_ASM("asm/nonmatchings/pshl2c", pshl2c_004);

M2C_UNK shell_char_move();
void pshl2c_005();
void pshl2c_005(PLW *wk) {
    shell_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->step = 0;
        wk->unk_002[0] = 0;
    }
}

extern void (*pshl2c_00_die_tbl__138[2])();
void pshl2c_00_die();
void pshl2c_00_die(PLW *wk) {
    pshl2c_00_die_tbl__138[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl2c", pshl2c_00_die0);

M2C_UNK shell_char_move();
void pshl2c_00_die1();
void pshl2c_00_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
    }
    shell_char_move();
}

extern void (*pshl2c_01_jmp_tbl__158[])();
void pshl2c_01_move();
void pshl2c_01_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl2c_01_jmp_tbl__158[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl2c", pshl2c_01_int);

extern void (*pshl2c_01_jmp_tbl__176[])();
void pshl2c_01_mov();
void pshl2c_01_mov(PLW *wk) {
    wk->unk_002[0] = wk->owner->unk_002[0];
    pshl2c_01_jmp_tbl__176[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pshl2c", pshl2c_100);

INCLUDE_ASM("asm/nonmatchings/pshl2c", pshl2c_101);

void pshl2c_102();
void pshl2c_102(PLW *wk) {
    s16 temp_v1;

    shell_char_move();
    pshl2c_se_set(wk);
    if (wk->frm_03 == 0) {
        M2C_FIELD(wk, s32 *, 0x3C) = (s32) (M2C_FIELD(wk, s32 *, 0x3C) + wk->unk_090);
        M2C_FIELD(wk, s32 *, 0x40) = (s32) (M2C_FIELD(wk, s32 *, 0x40) + wk->unk_094);
    }
    temp_v1 = M2C_FIELD(wk, s16 *, 0x1C) - 1;
    M2C_FIELD(wk, s16 *, 0x1C) = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->unk_004 += 1;
        wk->step = 0;
        wk->unk_002[0] = 0;
    }
}

extern void (*pshl2c_00_die_tbl__207[2])();
void pshl2c_01_die();
void pshl2c_01_die(PLW *wk) {
    pshl2c_00_die_tbl__207[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl2c", pshl2c_01_die0);

void pshl2c_01_die1();
void pshl2c_01_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
    }
    shell_char_move();
}

extern void (*pshl2c_02_jmp_tbl__227[])();
void pshl2c_02_move();
void pshl2c_02_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl2c_02_jmp_tbl__227[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl2c", pshl2c_02_int);

void pshl2c_02_mov(PLW *wk) {
    pshl2c_02_jmp_tbl__242[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pshl2c", pshl2c_200);

void pshl2c_201(PLW *wk) {
    wk->unk_002[0] = 0;
    wk->unk_004 = 2;
    wk->unk_000 = 2;
}

void pshl2c_02_die();
void pshl2c_02_die(PLW *wk) {
    PLW *temp_a1;

    temp_a1 = wk->owner;
    wk->unk_004 += 1;
    wk->unk_002[0] = 0;
    temp_a1->unk_1D6 -= 1;
    M2C_FIELD(temp_a1, s32 *, 0x3AC) = 0;
}

void pshl2c_ers(PLW *wk) {
    Push_hitck();
}

void pshl2c_char_set();
void pshl2c_char_set(PLW *arg0, s32 arg1) {
    u8 *temp_v1;

    temp_v1 = arg0->owner->cd->anim;
    shell_char_set(arg0, temp_v1 + M2C_FIELD(temp_v1, s32 *, 8), arg1);
}

INCLUDE_ASM("asm/nonmatchings/pshl2c", pshl2c_char_set2);

INCLUDE_ASM("asm/nonmatchings/pshl2c", pshl2c_se_set);
