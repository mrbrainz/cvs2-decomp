#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 Push_hitck();
void pshl03_00_ers();

INCLUDE_ASM("asm/nonmatchings/pshl03", pshl03_00_set);

extern void (*pshl03_00_jmp_tbl__47[])();
void pshl03_00_move();
void pshl03_00_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl03_00_jmp_tbl__47[wk->unk_004]();
}

extern void (*pshl03_01_jmp_tbl__55[])();
void pshl03_01_move();
void pshl03_01_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl03_01_jmp_tbl__55[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl03", pshl03_00_int);

INCLUDE_ASM("asm/nonmatchings/pshl03", pshl03_01_int);

INCLUDE_ASM("asm/nonmatchings/pshl03", pshl03_00_mov);

INCLUDE_ASM("asm/nonmatchings/pshl03", pshl03_01_mov);

extern void (*pshl03_00_die_tbl__122[2])();
void pshl03_00_die();
void pshl03_00_die(PLW *wk) {
    pshl03_00_die_tbl__122[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl03", pshl03_00_die0);

M2C_UNK shell_char_move();
void pshl03_00_die1();
void pshl03_00_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
    }
    shell_char_move();
}

void pshl03_00_ers(PLW *wk) {
    Push_hitck();
}
