#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 Push_hitck();
void pshl10_00_ers();

INCLUDE_ASM("asm/nonmatchings/pshl10", pshl10_set);

extern void (*pshl10_00_jmp_tbl__45[])();
void pshl10_00_move();
void pshl10_00_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl10_00_jmp_tbl__45[wk->unk_004]();
}

extern void (*pshl10_01_jmp_tbl__53[])();
void pshl10_01_move();
void pshl10_01_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl10_01_jmp_tbl__53[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl10", pshl10_00_int);

INCLUDE_ASM("asm/nonmatchings/pshl10", pshl10_01_int);

INCLUDE_ASM("asm/nonmatchings/pshl10", pshl10_00_mov);

INCLUDE_ASM("asm/nonmatchings/pshl10", pshl10_01_mov);

extern void (*pshl10_00_die_tbl__106[2])();
void pshl10_00_die();
void pshl10_00_die(PLW *wk) {
    pshl10_00_die_tbl__106[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl10", pshl10_00_die0);

void pshl10_00_die1();
void pshl10_00_die1(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
    }
    shell_char_move(wk);
    wk->pos_x = temp_s0->pos_x;
}

extern void (*pshl10_01_die_tbl__123[2])();
void pshl10_01_die();
void pshl10_01_die(PLW *wk) {
    pshl10_01_die_tbl__123[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl10", pshl10_01_die0);

M2C_UNK shell_char_move();
void pshl10_01_die1();
void pshl10_01_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
    }
    shell_char_move();
}

void pshl10_00_ers(PLW *wk) {
    Push_hitck();
}
