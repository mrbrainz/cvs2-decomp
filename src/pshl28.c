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

INCLUDE_ASM("asm/nonmatchings/pshl28", pshl28_set);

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

INCLUDE_ASM("asm/nonmatchings/pshl28", pshl28_00_die0);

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

INCLUDE_ASM("asm/nonmatchings/pshl28", pshl28_03_die0);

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
