#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 Push_hitck();
void pshl0e_000_ers();

INCLUDE_ASM("asm/nonmatchings/pshl0e_2A0D80", pshl0e_00_set);

INCLUDE_ASM("asm/nonmatchings/pshl0e_2A0D80", pshl0e_es_set);

extern void (*pshl0e_000_jmp_tbl__50[])();
void pshl0e_000_move();
void pshl0e_000_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl0e_000_jmp_tbl__50[wk->unk_004]();
}

extern void (*pshl0e_es_jmp_tbl__58[])();
void pshl0e_es_move();
void pshl0e_es_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl0e_es_jmp_tbl__58[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl0e_2A0D80", pshl0e_000_int);

INCLUDE_ASM("asm/nonmatchings/pshl0e_2A0D80", pshl0e_es_int);

INCLUDE_ASM("asm/nonmatchings/pshl0e_2A0D80", pshl0e_000_mov);

INCLUDE_ASM("asm/nonmatchings/pshl0e_2A0D80", pshl0e_es_mov);

extern void (*pshl0e_000_die_tbl__126[2])();
void pshl0e_000_die();
void pshl0e_000_die(PLW *wk) {
    pshl0e_000_die_tbl__126[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl0e_2A0D80", pshl0e_000_die0);

M2C_UNK shell_char_move();
void pshl0e_000_die1();
void pshl0e_000_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
        wk->unk_002[0] = 0;
    }
    shell_char_move();
}

extern void (*pshl0e_es_die_tbl__152[2])();
void pshl0e_es_die();
void pshl0e_es_die(PLW *wk) {
    pshl0e_es_die_tbl__152[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl0e_2A0D80", pshl0e_es_die0);

void pshl0e_000_ers(PLW *wk) {
    Push_hitck();
}
