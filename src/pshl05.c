#include "common.h"
#include "plw.h"
extern void (*type00_jmp_tbl__52[])();
void type00_move_0029D350();
s32 Push_hitck();
void pshl05_ers();

INCLUDE_ASM("asm/nonmatchings/pshl05", pshl05_set);

INCLUDE_ASM("asm/nonmatchings/pshl05", pshl05_move);

void type00_move_0029D350(PLW *wk) {
    type00_jmp_tbl__52[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl05", type00_int_0029D370);

INCLUDE_ASM("asm/nonmatchings/pshl05", type00_mov_0029D520);

INCLUDE_ASM("asm/nonmatchings/pshl05", type01_move_0029D580);

INCLUDE_ASM("asm/nonmatchings/pshl05", type01_int_0029D5A0);

INCLUDE_ASM("asm/nonmatchings/pshl05", type01_mov_0029D6B0);

INCLUDE_ASM("asm/nonmatchings/pshl05", type02_move_0029D7A0);

INCLUDE_ASM("asm/nonmatchings/pshl05", type02_int_0029D7C0);

INCLUDE_ASM("asm/nonmatchings/pshl05", type02_mov_0029D8D0);

INCLUDE_ASM("asm/nonmatchings/pshl05", type03_move_0029D9C0);

INCLUDE_ASM("asm/nonmatchings/pshl05", type03_int_0029D9E0);

INCLUDE_ASM("asm/nonmatchings/pshl05", type03_mov_0029DB10);

INCLUDE_ASM("asm/nonmatchings/pshl05", type04_move_0029DC60);

INCLUDE_ASM("asm/nonmatchings/pshl05", type04_int_0029DC80);

INCLUDE_ASM("asm/nonmatchings/pshl05", type04_mov_0029DDB0);

INCLUDE_ASM("asm/nonmatchings/pshl05", type05_move_0029DF00);

INCLUDE_ASM("asm/nonmatchings/pshl05", type05_int_0029DF20);

INCLUDE_ASM("asm/nonmatchings/pshl05", type05_mov_0029E050);

INCLUDE_ASM("asm/nonmatchings/pshl05", pshl05_die);

INCLUDE_ASM("asm/nonmatchings/pshl05", pshl05_die_int);

INCLUDE_ASM("asm/nonmatchings/pshl05", pshl05_die_mov);

INCLUDE_ASM("asm/nonmatchings/pshl05", type01_die_0029E2A0);

INCLUDE_ASM("asm/nonmatchings/pshl05", type01_die_int);

void pshl05_ers(PLW *wk) {
    wk->unk_002[0] = 0;
    Push_hitck();
}

INCLUDE_ASM("asm/nonmatchings/pshl05", type01_pos_set);

INCLUDE_ASM("asm/nonmatchings/pshl05", type02_pos_set);

INCLUDE_ASM("asm/nonmatchings/pshl05", type03_pos_set_0029E480);

INCLUDE_ASM("asm/nonmatchings/pshl05", type04_pos_set);

INCLUDE_ASM("asm/nonmatchings/pshl05", type05_pos_set_0029E5B0);
