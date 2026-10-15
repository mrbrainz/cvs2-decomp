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
void pshl22_00_ers();

INCLUDE_ASM("asm/nonmatchings/pshl22", pshl22_set);

extern void (*pshl22_00_jmp_tbl__45[])();
void pshl22_00_move();
void pshl22_00_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl22_00_jmp_tbl__45[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl22", pshl22_00_int);

INCLUDE_ASM("asm/nonmatchings/pshl22", pshl22_00_mov);

extern void (*pshl22_01_jmp_tbl__81[])();
void pshl22_01_move();
void pshl22_01_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl22_01_jmp_tbl__81[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl22", pshl22_01_int);

INCLUDE_ASM("asm/nonmatchings/pshl22", pshl22_01_mov);

extern void (*pshl22_02_jmp_tbl__107[])();
void pshl22_02_move();
void pshl22_02_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl22_02_jmp_tbl__107[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl22", pshl22_02_int);

INCLUDE_ASM("asm/nonmatchings/pshl22", pshl22_02_mov);

extern void (*pshl22_03_jmp_tbl__140[])();
void pshl22_03_move();
void pshl22_03_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl22_03_jmp_tbl__140[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl22", pshl22_03_int);

INCLUDE_ASM("asm/nonmatchings/pshl22", pshl22_03_mov);

s32 pshl_hit_stop_ck();
extern void (*pshl22_00_die_tbl__175[2])();
void pshl22_00_die();
void pshl22_00_die(PLW *wk) {
    if (pshl_hit_stop_ck() == 0) {
        pshl22_00_die_tbl__175[wk->unk_005](wk);
    }
}

INCLUDE_ASM("asm/nonmatchings/pshl22", pshl22_00_die0);

M2C_UNK shell_char_move();
void pshl22_00_die1();
void pshl22_00_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
    }
    shell_char_move();
}

void pshl22_00_ers(PLW *wk) {
    Push_hitck();
}

void pshl22_char_set();
void pshl22_char_set(PLW *arg0, s32 arg1) {
    u8 *temp_v1;

    temp_v1 = arg0->owner->cd->anim;
    shell_char_set(arg0, temp_v1 + M2C_FIELD(temp_v1, s32 *, 8), arg1);
}

INCLUDE_ASM("asm/nonmatchings/pshl22", pshl22_init_comn);
