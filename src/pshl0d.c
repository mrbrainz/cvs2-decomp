#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 Push_hitck();
void pshl0d_00_ers();

INCLUDE_ASM("asm/nonmatchings/pshl0d", pshl0d_set);

extern void (*pshl0d_00_jmp_tbl__45[])();
void pshl0d_00_move();
void pshl0d_00_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl0d_00_jmp_tbl__45[wk->unk_004]();
}

extern void (*pshl0d_01_jmp_tbl__53[])();
void pshl0d_01_move();
void pshl0d_01_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl0d_01_jmp_tbl__53[wk->unk_004]();
}

extern void (*pshl0d_02_jmp_tbl__61[])();
void pshl0d_02_move();
void pshl0d_02_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl0d_02_jmp_tbl__61[wk->unk_004]();
}

extern void (*pshl0d_05_jmp_tbl__69[])();
void pshl0d_05_move();
void pshl0d_05_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl0d_05_jmp_tbl__69[wk->unk_004]();
}

extern void (*pshl0d_08_jmp_tbl__77[])();
void pshl0d_08_move();
void pshl0d_08_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl0d_08_jmp_tbl__77[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl0d", pshl0d_00_int);

INCLUDE_ASM("asm/nonmatchings/pshl0d", pshl0d_01_int);

INCLUDE_ASM("asm/nonmatchings/pshl0d", pshl0d_02_int);

INCLUDE_ASM("asm/nonmatchings/pshl0d", pshl0d_05_int);

INCLUDE_ASM("asm/nonmatchings/pshl0d", pshl0d_08_int);

INCLUDE_ASM("asm/nonmatchings/pshl0d", pshl0d_00_mov);

extern void (*pshl0d_00_die_tbl__146[2])();
void pshl0d_00_die();
void pshl0d_00_die(PLW *wk) {
    pshl0d_00_die_tbl__146[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl0d", pshl0d_00_die0);

M2C_UNK shell_char_move();
void pshl0d_00_die1();
void pshl0d_00_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
    }
    shell_char_move();
}

void pshl0d_00_ers(PLW *wk) {
    Push_hitck();
}
