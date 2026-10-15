#include "common.h"
#include "plw.h"
#include "m2c.h"
extern void (*pshl2b_00_jmp_tbl__52[])();
void pshl2b_00_move();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK Push_hitck();
void pshl2b_ers();

INCLUDE_ASM("asm/nonmatchings/pshl2b", pshl2b_set);

extern void (*pshl2b_jmp_tbl__44[2])();
void pshl2b_move();
void pshl2b_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl2b_jmp_tbl__44[wk->unk_020[0]]();
}

void pshl2b_00_move(PLW *wk) {
    pshl2b_00_jmp_tbl__52[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl2b", pshl2b_00_int);

INCLUDE_ASM("asm/nonmatchings/pshl2b", pshl2b_00_mov);

extern void (*pshl2b_00_die_tbl__85[2])();
void pshl2b_00_die();
void pshl2b_00_die(PLW *wk) {
    pshl2b_00_die_tbl__85[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl2b", pshl2b_00_die0);

M2C_UNK shell_char_move();
void pshl2b_00_die1();
void pshl2b_00_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
    }
    shell_char_move();
}

void pshl2b_ers(PLW *wk) {
    Push_hitck();
}
