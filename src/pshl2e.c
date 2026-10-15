#include "common.h"
#include "plw.h"
#include "m2c.h"
extern void (*pshl2e_00_jmp_tbl__52[])();
void pshl2e_00_move();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK Push_hitck();
void pshl2e_ers();

void pshl2e_move();
s32 pshl2e_set();
s32 pshl2e_set(PLW *arg0, s32 arg1) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = pshl2e_move;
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
        M2C_FIELD(arg0, void **, 0x14) = temp_v0;
        arg0->unk_1D6 += 1;
    }
    M2C_FIELD(arg0, void **, 0x3AC) = temp_v0;
    return (s32) temp_v0;
}

extern void (*pshl2e_jmp_tbl__44[])();
void pshl2e_move();
void pshl2e_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl2e_jmp_tbl__44[wk->unk_01C[4]]();
}

void pshl2e_00_move(PLW *wk) {
    pshl2e_00_jmp_tbl__52[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl2e", pshl2e_00_int);

void pshl2e_00_mov();
void pshl2e_00_mov(PLW *wk) {
    PLW *temp_s1;

    temp_s1 = wk->owner;
    if (pshl_hit_stop_ck() == 0) {
        M2C_FIELD(wk, s32 *, 0x3C) = (s32) (M2C_FIELD(wk, s32 *, 0x3C) + wk->unk_090);
        if (screen_lr_ck(wk) == 0) {
            wk->unk_004 += 1;
            wk->unk_002[0] = 0;
        } else if (temp_s1->unk_004 != 1) {
            if (temp_s1->unk_005 != 1) {
                wk->unk_004 += 1;
            }
        }
        shell_char_move(wk);
    }
}

extern void (*pshl2e_00_die_tbl__85[2])();
void pshl2e_00_die();
void pshl2e_00_die(PLW *wk) {
    pshl2e_00_die_tbl__85[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl2e", pshl2e_00_die0);

M2C_UNK shell_char_move();
void pshl2e_00_die1();
void pshl2e_00_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
        wk->unk_002[0] = 0;
    }
    shell_char_move();
}

extern void (*pshl2e_01_jmp_tbl__110[])();
void pshl2e_01_move();
void pshl2e_01_move(PLW *wk) {
    pshl2e_01_jmp_tbl__110[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl2e", pshl2e_01_int);

INCLUDE_ASM("asm/nonmatchings/pshl2e", pshl2e_01_mov);

extern void (*pshl2e_01_die_tbl__145[2])();
void pshl2e_01_die();
void pshl2e_01_die(PLW *wk) {
    pshl2e_01_die_tbl__145[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl2e", pshl2e_01_die0);

void pshl2e_01_die1();
void pshl2e_01_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
        wk->unk_002[0] = 0;
    }
    shell_char_move();
}

extern void (*pshl2e_02_jmp_tbl__170[])();
void pshl2e_02_move();
void pshl2e_02_move(PLW *wk) {
    pshl2e_02_jmp_tbl__170[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl2e", pshl2e_02_int);

s32 pshl_hit_stop_ck();
extern void (*pshl2e_02_mov_tbl__186[2])();
void pshl2e_02_mov();
void pshl2e_02_mov(PLW *wk) {
    if (pshl_hit_stop_ck() == 0) {
        pshl2e_02_mov_tbl__186[wk->unk_005](wk);
    }
}

INCLUDE_ASM("asm/nonmatchings/pshl2e", pshl2e_02_mov0);

void pshl2e_02_mov1();
void pshl2e_02_mov1(PLW *wk) {
    PLW *temp_a2;
    s16 temp_v1;

    temp_a2 = wk->owner;
    temp_v1 = M2C_FIELD(wk, s16 *, 0x1C) - 1;
    M2C_FIELD(wk, s16 *, 0x1C) = temp_v1;
    if ((s16) temp_v1 <= 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
        return;
    }
    if (((u8) temp_a2->unk_190[2] != 0) || (temp_a2->unk_006 != 7) || ((u16) temp_a2->unk_200 != 2)) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
        return;
    }
    pshl2e_02_pos(wk);
    shell_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pshl2e", pshl2e_02_pos);

extern void (*pshl2e_02_die_tbl__225[2])();
void pshl2e_02_die();
void pshl2e_02_die(PLW *wk) {
    pshl2e_02_die_tbl__225[wk->unk_006]();
}

INCLUDE_ASM("asm/nonmatchings/pshl2e", pshl2e_02_die0);

void pshl2e_02_die1();
void pshl2e_02_die1(s32 a0) {
    void *temp_a1;

    temp_a1 = M2C_FIELD(a0, void **, 0x18);
    M2C_FIELD(a0, s32 *, 0x90) = (s32) (M2C_FIELD(a0, s32 *, 0x90) - 1);
    M2C_FIELD(a0, f32 *, 0x48) -= (0.05f * M2C_FIELD(temp_a1, f32 *, 0x4C));
    M2C_FIELD(a0, f32 *, 0x4C) -= (0.05f * M2C_FIELD(temp_a1, f32 *, 0x4C));
    if (M2C_FIELD(a0, s32 *, 0x90) == 0) {
        M2C_FIELD(a0, s8 *, 4) += 1;
        M2C_FIELD(a0, s8 *, 5) = 0;
        M2C_FIELD(a0, s8 *, 6) = 0;
        M2C_FIELD(a0, s8 *, 2) = 0;
        M2C_FIELD(temp_a1, u8 *, 0x1D6) -= 1;
        M2C_FIELD(temp_a1, s32 *, 0x3AC) = 0;
    }
    shell_char_move(a0, (s32) temp_a1);
}

extern void (*pshl2e_03_jmp_tbl__249[])();
void pshl2e_03_move();
void pshl2e_03_move(PLW *wk) {
    pshl2e_03_jmp_tbl__249[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl2e", pshl2e_03_int);

extern void (*pshl2e_03_jmp_tblb__264[2])();
void pshl2e_03_mov();
void pshl2e_03_mov(PLW *wk) {
    if (pshl_hit_stop_ck() == 0) {
        pshl2e_03_jmp_tblb__264[wk->step](wk);
    }
}

INCLUDE_ASM("asm/nonmatchings/pshl2e", pshl2e_03_mov00);

INCLUDE_ASM("asm/nonmatchings/pshl2e", pshl2e_03_mov01);

void pshl2e_03_die();
void pshl2e_03_die(PLW *wk) {
    struct { s8 p[0x14]; s32 v; } *fa_temp_a1_14;
    PLW *temp_a1;

    temp_a1 = wk->owner;

    fa_temp_a1_14 = (void *)temp_a1;
    if (wk == M2C_FIELD(temp_a1, PLW **, 0x14)) {
        fa_temp_a1_14->v = 0;
    }
    wk->unk_004 += 1;
    temp_a1->unk_1D6 -= 1;
}

extern void (*pshl2e_04_jmp_tbl__319[])();
void pshl2e_04_move();
void pshl2e_04_move(PLW *wk) {
    pshl2e_04_jmp_tbl__319[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl2e", pshl2e_04_int);

INCLUDE_ASM("asm/nonmatchings/pshl2e", pshl2e_04_mov);

void pshl2e_04_die();
void pshl2e_04_die(PLW *wk) {
    struct { s8 p[0x14]; s32 v; } *fa_temp_a1_14;
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_a1_3AC;
    PLW *temp_a1;

    temp_a1 = wk->owner;

    fa_temp_a1_3AC = (void *)temp_a1;

    fa_temp_a1_14 = (void *)temp_a1;
    if (wk == M2C_FIELD(temp_a1, PLW **, 0x14)) {
        fa_temp_a1_14->v = 0;
    }
    wk->unk_004 += 1;
    temp_a1->unk_1D6 -= 1;
    fa_temp_a1_3AC->v = 0;
}

extern void (*pshl2e_05_jmp_tbl__361[])();
void pshl2e_05_move();
void pshl2e_05_move(PLW *wk) {
    pshl2e_05_jmp_tbl__361[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl2e", pshl2e_05_int);

void pshl2e_05_mov();
void pshl2e_05_mov(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    if (pshl_hit_stop_ck() == 0) {
        if (screen_lr_ck(wk) == 0) {
            wk->unk_004 += 1;
        } else {
            wk->unk_090 -= 1;
        }
        if (wk->unk_090 < 0x1C) {
            M2C_FIELD(wk, f32 *, 0x48) *= 0.8f;
        }
        if (wk->unk_090 < 0x30) {
            M2C_FIELD(wk, f32 *, 0x4C) *= 1.2f;
        }
        if (((u8) temp_s0->unk_190[2] != 0) || (wk->unk_090 == 0)) {
            wk->unk_004 += 1;
            wk->unk_002[0] = 0;
        }
        shell_char_move(wk);
    }
}

void pshl2e_05_die();
void pshl2e_05_die(PLW *wk) {
    struct { s8 p[0x14]; s32 v; } *fa_temp_a1_14;
    PLW *temp_a1;

    temp_a1 = wk->owner;

    fa_temp_a1_14 = (void *)temp_a1;
    if (wk == M2C_FIELD(temp_a1, PLW **, 0x14)) {
        fa_temp_a1_14->v = 0;
    }
    wk->unk_004 += 1;
    temp_a1->unk_1D6 -= 1;
}

extern void (*pshl2e_06_jmp_tbl__398[])();
void pshl2e_06_move();
void pshl2e_06_move(PLW *wk) {
    pshl2e_06_jmp_tbl__398[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl2e", pshl2e_06_int);

void pshl2e_ers(PLW *wk) {
    Push_hitck();
}
