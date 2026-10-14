#include "common.h"
#include "plw.h"
s32 Push_hitck();
void pshl0e_000_ers();

INCLUDE_ASM("asm/nonmatchings/pshl0e_2A0D80", pshl0e_00_set);

INCLUDE_ASM("asm/nonmatchings/pshl0e_2A0D80", pshl0e_es_set);

INCLUDE_ASM("asm/nonmatchings/pshl0e_2A0D80", pshl0e_000_move);

INCLUDE_ASM("asm/nonmatchings/pshl0e_2A0D80", pshl0e_es_move);

INCLUDE_ASM("asm/nonmatchings/pshl0e_2A0D80", pshl0e_000_int);

INCLUDE_ASM("asm/nonmatchings/pshl0e_2A0D80", pshl0e_es_int);

INCLUDE_ASM("asm/nonmatchings/pshl0e_2A0D80", pshl0e_000_mov);

INCLUDE_ASM("asm/nonmatchings/pshl0e_2A0D80", pshl0e_es_mov);

INCLUDE_ASM("asm/nonmatchings/pshl0e_2A0D80", pshl0e_000_die);

INCLUDE_ASM("asm/nonmatchings/pshl0e_2A0D80", pshl0e_000_die0);

INCLUDE_ASM("asm/nonmatchings/pshl0e_2A0D80", pshl0e_000_die1);

INCLUDE_ASM("asm/nonmatchings/pshl0e_2A0D80", pshl0e_es_die);

INCLUDE_ASM("asm/nonmatchings/pshl0e_2A0D80", pshl0e_es_die0);

void pshl0e_000_ers(PLW *wk) {
    Push_hitck();
}
