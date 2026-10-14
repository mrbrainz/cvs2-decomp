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
void pshl1b_00_ers();

INCLUDE_ASM("asm/nonmatchings/pshl1b", pshl1b_set);

extern void (*pshl1b_00_jmp_tbl__45[])();
void pshl1b_00_move();
void pshl1b_00_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl1b_00_jmp_tbl__45[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl1b", pshl1b_00_int);

INCLUDE_ASM("asm/nonmatchings/pshl1b", pshl1b_00_mov);

extern void (*pshl1b_01_jmp_tbl__90[])();
void pshl1b_01_move();
void pshl1b_01_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl1b_01_jmp_tbl__90[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl1b", pshl1b_01_int);

INCLUDE_ASM("asm/nonmatchings/pshl1b", pshl1b_01_mov);

extern void (*pshl1b_02_jmp_tbl__142[])();
void pshl1b_02_move();
void pshl1b_02_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl1b_02_jmp_tbl__142[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl1b", pshl1b_02_int);

INCLUDE_ASM("asm/nonmatchings/pshl1b", pshl1b_02_mov);

extern void (*pshl1b_00_die_tbl__184[2])();
void pshl1b_00_die();
void pshl1b_00_die(PLW *wk) {
    pshl1b_00_die_tbl__184[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl1b", pshl1b_00_die0);

M2C_UNK shell_char_move();
void pshl1b_00_die1();
void pshl1b_00_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
    }
    shell_char_move();
}

void pshl1b_00_ers(PLW *wk) {
    wk->unk_14C = 0;
    Push_hitck();
}

INCLUDE_ASM("asm/nonmatchings/pshl1b", pls1b_pos_set_002AA7C0);
