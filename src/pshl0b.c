#include "common.h"
#include "plw.h"
s32 Push_hitck();
void pshl0b_00_ers();

INCLUDE_ASM("asm/nonmatchings/pshl0b", pshl0b_set);

INCLUDE_ASM("asm/nonmatchings/pshl0b", pshl0b_00_move);

INCLUDE_ASM("asm/nonmatchings/pshl0b", pshl0b_01_move);

INCLUDE_ASM("asm/nonmatchings/pshl0b", pshl0b_00_int);

INCLUDE_ASM("asm/nonmatchings/pshl0b", pshl0b_01_int);

INCLUDE_ASM("asm/nonmatchings/pshl0b", pshl0b_00_mov);

INCLUDE_ASM("asm/nonmatchings/pshl0b", pshl0b_01_mov);

INCLUDE_ASM("asm/nonmatchings/pshl0b", pshl0b_04_move);

INCLUDE_ASM("asm/nonmatchings/pshl0b", pshl0b_04_int);

INCLUDE_ASM("asm/nonmatchings/pshl0b", pshl0b_04_mov);

INCLUDE_ASM("asm/nonmatchings/pshl0b", pshl0b_00_die);

INCLUDE_ASM("asm/nonmatchings/pshl0b", pshl0b_00_die0);

INCLUDE_ASM("asm/nonmatchings/pshl0b", pshl0b_00_die1);

INCLUDE_ASM("asm/nonmatchings/pshl0b", pshl0b_01_die);

INCLUDE_ASM("asm/nonmatchings/pshl0b", pshl0b_01_die0);

INCLUDE_ASM("asm/nonmatchings/pshl0b", pshl0b_01_die1);

INCLUDE_ASM("asm/nonmatchings/pshl0b", pshl0b_04_die);

INCLUDE_ASM("asm/nonmatchings/pshl0b", pshl0b_04_die0);

INCLUDE_ASM("asm/nonmatchings/pshl0b", pshl0b_04_die1);

void pshl0b_00_ers(PLW *wk) {
    Push_hitck();
}
