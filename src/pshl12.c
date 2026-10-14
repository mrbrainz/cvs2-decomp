#include "common.h"
#include "plw.h"
#include "m2c.h"
extern void (*pshl12_00_jmp_tbl__52[])();
void pshl12_00_move();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK Push_hitck();
void pshl12_ers();

INCLUDE_ASM("asm/nonmatchings/pshl12", pshl12_00_set);

extern void (*pshl12_jmp_tbl__44[])();
void pshl12_move();
void pshl12_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl12_jmp_tbl__44[wk->unk_01C[4]]();
}

void pshl12_00_move(PLW *wk) {
    pshl12_00_jmp_tbl__52[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl12", pshl12_00_int);

INCLUDE_ASM("asm/nonmatchings/pshl12", pshl12_00_mov);

M2C_UNK shell_char_move();
void pshl12_00_die();
void pshl12_00_die(PLW *wk) {
    PLW *temp_v1;

    temp_v1 = wk->owner;
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_002[0] = 0;
        temp_v1->unk_1D6 -= 1;
        M2C_FIELD(temp_v1, s32 *, 0x3AC) = 0;
    } else {
        wk->unk_14C = 1;
    }
    shell_char_move();
}

void pshl12_ers(PLW *wk) {
    Push_hitck();
}

extern void (*pshl12_08_jmp_tbl__91[])();
void pshl12_08_move();
void pshl12_08_move(PLW *wk) {
    pshl12_08_jmp_tbl__91[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl12", pshl12_08_int);

void pshl12_08_mov();
void pshl12_08_mov(PLW *wk) {
    if (pshl_hit_stop_ck() == 0) {
        M2C_FIELD(wk, s32 *, 0x3C) = (s32) (M2C_FIELD(wk, s32 *, 0x3C) + wk->unk_090);
        if (screen_lr_ck(wk) == 0) {
            wk->unk_004 += 1;
            wk->unk_002[0] = 0;
        }
        shell_char_move(wk);
    }
}

extern void (*pshl12_08_die_tbl__118[2])();
void pshl12_08_die();
void pshl12_08_die(PLW *wk) {
    pshl12_08_die_tbl__118[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl12", pshl12_08_die0);

M2C_UNK shell_char_move();
void pshl12_08_die1();
void pshl12_08_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
    }
    shell_char_move();
}
