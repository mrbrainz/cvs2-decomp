#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 Push_hitck();
void pshl0b_00_ers();

INCLUDE_ASM("asm/nonmatchings/pshl0b", pshl0b_set);

extern void (*pshl0b_00_jmp_tbl__45[])();
void pshl0b_00_move();
void pshl0b_00_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl0b_00_jmp_tbl__45[wk->unk_004]();
}

extern void (*pshl0b_01_jmp_tbl__53[])();
void pshl0b_01_move();
void pshl0b_01_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl0b_01_jmp_tbl__53[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl0b", pshl0b_00_int);

INCLUDE_ASM("asm/nonmatchings/pshl0b", pshl0b_01_int);

INCLUDE_ASM("asm/nonmatchings/pshl0b", pshl0b_00_mov);

INCLUDE_ASM("asm/nonmatchings/pshl0b", pshl0b_01_mov);

extern void (*pshl0b_04_jmp_tbl__124[])();
void pshl0b_04_move();
void pshl0b_04_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl0b_04_jmp_tbl__124[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl0b", pshl0b_04_int);

INCLUDE_ASM("asm/nonmatchings/pshl0b", pshl0b_04_mov);

extern void (*pshl0b_00_die_tbl__157[2])();
void pshl0b_00_die();
void pshl0b_00_die(PLW *wk) {
    pshl0b_00_die_tbl__157[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl0b", pshl0b_00_die0);

M2C_UNK shell_char_move();
void pshl0b_00_die1();
void pshl0b_00_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
    }
    shell_char_move();
}

extern void (*pshl0b_01_die_tbl__178[2])();
void pshl0b_01_die();
void pshl0b_01_die(PLW *wk) {
    pshl0b_01_die_tbl__178[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl0b", pshl0b_01_die0);

void pshl0b_01_die1();
void pshl0b_01_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
    }
    shell_char_move();
}

extern void (*pshl0b_04_die_tbl__202[2])();
void pshl0b_04_die();
void pshl0b_04_die(PLW *wk) {
    pshl0b_04_die_tbl__202[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl0b", pshl0b_04_die0);

INCLUDE_ASM("asm/nonmatchings/pshl0b", pshl0b_04_die1);

void pshl0b_00_ers(PLW *wk) {
    Push_hitck();
}
