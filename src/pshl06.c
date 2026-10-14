#include "common.h"
#include "plw.h"
s32 Push_hitck();
void pshl06_ers();

INCLUDE_ASM("asm/nonmatchings/pshl06", pshl06_set);

INCLUDE_ASM("asm/nonmatchings/pshl06", pshl06_move);

INCLUDE_ASM("asm/nonmatchings/pshl06", type00_move_0029E750);

INCLUDE_ASM("asm/nonmatchings/pshl06", type00_int_0029E770);

INCLUDE_ASM("asm/nonmatchings/pshl06", type00_mov_0029E860);

INCLUDE_ASM("asm/nonmatchings/pshl06", move_free);

INCLUDE_ASM("asm/nonmatchings/pshl06", move_damg);

INCLUDE_ASM("asm/nonmatchings/pshl06", pshl06_die);

void pshl06_ers(PLW *wk) {
    Push_hitck();
}
