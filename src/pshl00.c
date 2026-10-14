#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 Push_hitck();
void pshl00_00_ers();

INCLUDE_ASM("asm/nonmatchings/pshl00", pshl00_set);

extern void (*pshl00_00_jmp_tbl__47[])();
void pshl00_00_move();
void pshl00_00_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl00_00_jmp_tbl__47[wk->unk_004]();
}

extern void (*pshl00_01_jmp_tbl__55[])();
void pshl00_01_move();
void pshl00_01_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl00_01_jmp_tbl__55[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl00", pshl00_00_int);

INCLUDE_ASM("asm/nonmatchings/pshl00", pshl00_00_mov);

INCLUDE_ASM("asm/nonmatchings/pshl00", pshl00_01_mov);

extern void (*pshl00_00_die_tbl__129[2])();
void pshl00_00_die();
void pshl00_00_die(PLW *wk) {
    pshl00_00_die_tbl__129[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl00", pshl00_00_die0);

M2C_UNK shell_char_move();
void pshl00_00_die1();
void pshl00_00_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
    }
    shell_char_move();
}

void pshl00_00_ers(PLW *wk) {
    Push_hitck();
}
