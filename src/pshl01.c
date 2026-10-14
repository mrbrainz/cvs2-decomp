#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 Push_hitck();
void pshl01_00_ers();

INCLUDE_ASM("asm/nonmatchings/pshl01", pshl01_set);

extern void (*pshl01_00_jmp_tbl__45[])();
void pshl01_00_move();
void pshl01_00_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl01_00_jmp_tbl__45[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl01", pshl01_00_int);

INCLUDE_ASM("asm/nonmatchings/pshl01", pshl01_00_mov);

extern void (*pshl01_00_die_tbl__72[2])();
void pshl01_00_die();
void pshl01_00_die(PLW *wk) {
    pshl01_00_die_tbl__72[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl01", pshl01_00_die0);

M2C_UNK shell_char_move();
void pshl01_00_die1();
void pshl01_00_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
    }
    shell_char_move();
}

void pshl01_00_ers(PLW *wk) {
    Push_hitck();
}
