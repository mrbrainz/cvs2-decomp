#include "common.h"
#include "plw.h"
void efct13_die();
s32 Push_work();
void efct13_ers();

INCLUDE_ASM("asm/nonmatchings/efct13", efct13_set);

INCLUDE_ASM("asm/nonmatchings/efct13", efct13_main);

INCLUDE_ASM("asm/nonmatchings/efct13", efct13_int);

INCLUDE_ASM("asm/nonmatchings/efct13", efct13_mov);

INCLUDE_ASM("asm/nonmatchings/efct13", type_0000_001815E0);

void efct13_die(PLW *wk) {
    wk->unk_004 += 1;
    wk->unk_002[0] = 0;
}

void efct13_ers(PLW *wk) {
    Push_work();
}
