#include "common.h"
#include "plw.h"
void efct13_die();
s32 Push_work();
void efct13_ers();

INCLUDE_ASM("asm/nonmatchings/efct13", efct13_set);

INCLUDE_ASM("asm/nonmatchings/efct13", efct13_main);

INCLUDE_ASM("asm/nonmatchings/efct13", efct13_int);

extern void (*efct13_mov_jp__56[2])();
void efct13_mov();
void efct13_mov(PLW *wk) {
    if (wk->unk_001 != wk->owner->unk_001) {
        Push_work();
        return;
    }
    efct13_mov_jp__56[wk->unk_01C[4]]();
}

INCLUDE_ASM("asm/nonmatchings/efct13", type_0000_001815E0);

void efct13_die(PLW *wk) {
    wk->unk_004 += 1;
    wk->unk_002[0] = 0;
}

void efct13_ers(PLW *wk) {
    Push_work();
}
