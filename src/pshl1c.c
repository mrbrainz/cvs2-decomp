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

INCLUDE_ASM("asm/nonmatchings/pshl1c", pshl1c_00_die0);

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

INCLUDE_ASM("asm/nonmatchings/pshl1c", pshl1c_03_die);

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

INCLUDE_ASM("asm/nonmatchings/pshl1c", pshl1c_die);

void pshl1c_ers(PLW *wk) {
    Push_hitck();
}
