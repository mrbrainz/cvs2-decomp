#include "common.h"
#include "plw.h"
s32 Push_hitck();
void dark_ers();

INCLUDE_ASM("asm/nonmatchings/dark", darkness_set);

INCLUDE_ASM("asm/nonmatchings/dark", dark_move);

INCLUDE_ASM("asm/nonmatchings/dark", dark_int);

INCLUDE_ASM("asm/nonmatchings/dark", dark_mov);

INCLUDE_ASM("asm/nonmatchings/dark", dark_set_pos);

INCLUDE_ASM("asm/nonmatchings/dark", dark_die);

void dark_ers(void) {
    Push_hitck();
}
