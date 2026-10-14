#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 Push_hitck();
void pshl0e_001_ers();

INCLUDE_ASM("asm/nonmatchings/pshl0e_2A17F0", pshl0e_01_set);

INCLUDE_ASM("asm/nonmatchings/pshl0e_2A17F0", pshl0e_esj_set);

extern void (*pshl0e_001_jmp_tbl__50[])();
void pshl0e_001_move();
void pshl0e_001_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl0e_001_jmp_tbl__50[wk->unk_004]();
}

extern void (*pshl0e_esj_jmp_tbl__58[])();
void pshl0e_esj_move();
void pshl0e_esj_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl0e_esj_jmp_tbl__58[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl0e_2A17F0", pshl0e_001_int);

INCLUDE_ASM("asm/nonmatchings/pshl0e_2A17F0", pshl0e_esj_int);

INCLUDE_ASM("asm/nonmatchings/pshl0e_2A17F0", pshl0e_001_mov);

INCLUDE_ASM("asm/nonmatchings/pshl0e_2A17F0", pshl0e_esj_mov);

extern void (*pshl0e_001_die_tbl__124[2])();
void pshl0e_001_die();
void pshl0e_001_die(PLW *wk) {
    pshl0e_001_die_tbl__124[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl0e_2A17F0", pshl0e_001_die0);

M2C_UNK shell_char_move();
void pshl0e_001_die1();
void pshl0e_001_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
        wk->unk_002[0] = 0;
    }
    shell_char_move();
}

void pshl0e_001_ers(PLW *wk) {
    Push_hitck();
}
