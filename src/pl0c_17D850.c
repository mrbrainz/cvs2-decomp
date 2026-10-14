#include "common.h"
#include "plw.h"
void pl0c_eff_die();
s32 Push_work();
void pl0c_eff_erase();

INCLUDE_ASM("asm/nonmatchings/pl0c_17D850", type_0000);

void pl0c_eff_die(PLW *wk) {
    wk->unk_004 += 1;
    wk->unk_002[0] = 0;
}

void pl0c_eff_erase(PLW *wk) {
    Push_work();
}
