#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK Push_hitck();
void pshl1c_ers();

INCLUDE_ASM("asm/nonmatchings/pshl1c", pshl1c_00_set);

extern void (*pshl1c_00_jmp_tbl__45[])();
void pshl1c_00_move();
void pshl1c_00_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl1c_00_jmp_tbl__45[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl1c", pshl1c_00_int);

INCLUDE_ASM("asm/nonmatchings/pshl1c", pshl1c_00_mov);

extern void (*pshl1c_00_die_tbl__87[2])();
void pshl1c_00_die();
void pshl1c_00_die(PLW *wk) {
    pshl1c_00_die_tbl__87[wk->unk_005]();
}

void pshl1c_00_die0();
void pshl1c_00_die0(PLW *wk) {
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_s0_3AC;
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_s1_3AC;
    PLW *temp_s0;
    PLW *temp_s1;
    u8 *temp_v1;

    temp_s0 = wk->owner;

    fa_temp_s0_3AC = (void *)temp_s0;
    temp_s1 = temp_s0->opp;
    fa_temp_s1_3AC = (void *)temp_s1;
    wk->unk_005 += 1;
    if ((wk->unk_153 == 1) && (wk->unk_144 < 0)) {
        wk->unk_153 = 0;
        CpSnd_cm_vo_Req(temp_s1, 2);
    }
    if (wk->unk_14F[2] != 0) {
        temp_s1->unk_1D6 -= 1;
        if (M2C_FIELD(temp_s1, PLW **, 0x3AC) == wk) {
            fa_temp_s1_3AC->v = 0;
        }
    } else {
        temp_s0->unk_1D6 -= 1;
        fa_temp_s0_3AC->v = 0;
    }
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], 0xF);
}

M2C_UNK shell_char_move();
void pshl1c_00_die1();
void pshl1c_00_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
        wk->unk_002[0] = 0;
    }
    shell_char_move();
}

INCLUDE_ASM("asm/nonmatchings/pshl1c", pshl1c_01_int);

extern void (*pshl1c_02_jmp_tbl__119[])();
void pshl1c_02_move();
void pshl1c_02_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl1c_02_jmp_tbl__119[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl1c", pshl1c_02_mov);

extern void (*pshl1c_02_die_tbl__140[2])();
void pshl1c_02_die();
void pshl1c_02_die(PLW *wk) {
    pshl1c_02_die_tbl__140[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl1c", pshl1c_02_die0);

void pshl1c_02_die1();
void pshl1c_02_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
    }
    shell_char_move();
}

extern void (*pshl1c_03_jmp_tbl__161[])();
void pshl1c_03_move();
void pshl1c_03_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl1c_03_jmp_tbl__161[wk->unk_004]();
}

void pshl1c_03_int();
void pshl1c_03_int(PLW *wk) {
    pshl1c_01_int(wk);
    wk->unk_154[0] = 1;
    wk->unk_155 = 1;
    wk->unk_156 = 1;
}

INCLUDE_ASM("asm/nonmatchings/pshl1c", pshl1c_03_mov);

void pshl1c_03_die();
void pshl1c_03_die(PLW *wk) {
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_s0_3AC;
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_s1_3AC;
    PLW *temp_s0;
    PLW *temp_s1;

    temp_s0 = wk->owner;

    fa_temp_s0_3AC = (void *)temp_s0;
    temp_s1 = temp_s0->opp;
    fa_temp_s1_3AC = (void *)temp_s1;
    shell_char_move();
    if (((s8) wk->frm_flags < 0) || (wk->unk_002[0] == 0)) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
        wk->unk_002[0] = 0;
        if (wk->unk_14F[2] != 0) {
            temp_s1->unk_1D6 -= 1;
            if (M2C_FIELD(temp_s1, PLW **, 0x3AC) == wk) {
                fa_temp_s1_3AC->v = 0;
            }
        } else {
            temp_s0->unk_1D6 -= 1;
            fa_temp_s0_3AC->v = 0;
        }
    }
}

extern void (*pshl1c_04_jmp_tbl__198[])();
void pshl1c_04_move();
void pshl1c_04_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl1c_04_jmp_tbl__198[wk->unk_004]();
}

void pshl1c_04_int();
void pshl1c_04_int(PLW *wk) {
    pshl1c_01_int(wk);
    wk->unk_154[0] = 0;
    wk->unk_155 = 0;
    wk->unk_156 = 0;
    M2C_FIELD(wk, s16 *, 0x1C) = (s16) (wk->unk_142 + 1);
}

INCLUDE_ASM("asm/nonmatchings/pshl1c", pshl1c_04_mov);

extern void (*pshl1c_05_jmp_tbl__224[])();
void pshl1c_05_move();
void pshl1c_05_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl1c_05_jmp_tbl__224[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl1c", pshl1c_05_int);

void pshl1c_05_mov();
void pshl1c_05_mov(PLW *wk) {
    if (pshl_hit_stop_ck() == 0) {
        if (screen_lr_ck(wk) == 0) {
            wk->unk_004 += 1;
            wk->unk_002[0] = 0;
        } else if ((s8) wk->frm_flags < 0) {
            wk->unk_004 += 1;
        }
        shell_char_move(wk);
    }
}

void pshl1c_die();
void pshl1c_die(PLW *wk) {
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_a1_3AC;
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_a2_3AC;
    PLW *temp_a1;
    PLW *temp_a2;

    temp_a1 = wk->owner;

    fa_temp_a1_3AC = (void *)temp_a1;
    temp_a2 = temp_a1->opp;
    fa_temp_a2_3AC = (void *)temp_a2;
    wk->unk_004 += 1;
    wk->unk_005 = 0;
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

void pshl1c_ers(PLW *wk) {
    Push_hitck();
}
