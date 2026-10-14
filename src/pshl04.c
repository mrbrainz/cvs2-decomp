#include "common.h"
#include "plw.h"
s32 Push_hitck();
void pshl04_ers();

INCLUDE_ASM("asm/nonmatchings/pshl04", pshl04_set);

INCLUDE_ASM("asm/nonmatchings/pshl04", pshl04_move);

INCLUDE_ASM("asm/nonmatchings/pshl04", type00_move_0029CFE0);

INCLUDE_ASM("asm/nonmatchings/pshl04", type00_int_0029D000);

INCLUDE_ASM("asm/nonmatchings/pshl04", type00_mov_0029D0F0);

INCLUDE_ASM("asm/nonmatchings/pshl04", pshl04_die);

void pshl04_ers(PLW *wk) {
    Push_hitck();
}
