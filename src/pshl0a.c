#include "common.h"
#include "plw.h"
s32 Push_hitck();
void pshl0a_ers();

INCLUDE_ASM("asm/nonmatchings/pshl0a", pshl0a_set);

INCLUDE_ASM("asm/nonmatchings/pshl0a", pshl0a_move);

INCLUDE_ASM("asm/nonmatchings/pshl0a", pshl0a_int);

INCLUDE_ASM("asm/nonmatchings/pshl0a", pshl0a_mov);

INCLUDE_ASM("asm/nonmatchings/pshl0a", pshl0a_die);

void pshl0a_ers(PLW *wk) {
    Push_hitck();
}
