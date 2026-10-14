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
void pshl2d_00_ers();

INCLUDE_ASM("asm/nonmatchings/pshl2d", pshl2d_set);

extern void (*pshl2d_00_jmp_tbl__45[])();
void pshl2d_00_move();
void pshl2d_00_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl2d_00_jmp_tbl__45[wk->unk_004]();
}

extern void (*pshl2d_01_jmp_tbl__53[])();
void pshl2d_01_move();
void pshl2d_01_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl2d_01_jmp_tbl__53[wk->unk_004]();
}

extern void (*pshl2d_02_jmp_tbl__61[])();
void pshl2d_02_move();
void pshl2d_02_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl2d_02_jmp_tbl__61[wk->unk_004]();
}

extern void (*pshl2d_05_jmp_tbl__69[])();
void pshl2d_05_move();
void pshl2d_05_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl2d_05_jmp_tbl__69[wk->unk_004]();
}

extern void (*pshl2d_08_jmp_tbl__77[])();
void pshl2d_08_move();
void pshl2d_08_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl2d_08_jmp_tbl__77[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl2d", pshl2d_00_int);

INCLUDE_ASM("asm/nonmatchings/pshl2d", pshl2d_01_int);

INCLUDE_ASM("asm/nonmatchings/pshl2d", pshl2d_02_int);

INCLUDE_ASM("asm/nonmatchings/pshl2d", pshl2d_05_int);

INCLUDE_ASM("asm/nonmatchings/pshl2d", pshl2d_08_int);

INCLUDE_ASM("asm/nonmatchings/pshl2d", pshl2d_00_mov);

extern void (*pshl2d_00_die_tbl__146[2])();
void pshl2d_00_die();
void pshl2d_00_die(PLW *wk) {
    pshl2d_00_die_tbl__146[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl2d", pshl2d_00_die0);

M2C_UNK shell_char_move();
void pshl2d_00_die1();
void pshl2d_00_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
    }
    shell_char_move();
}

void pshl2d_00_ers(PLW *wk) {
    Push_hitck();
}
