#include "common.h"
#include "plw.h"
extern void (*dm09_01_move_jp__38[])();
void dm09_01_move();

void dm09_01_move(PLW *wk) {
    dm09_01_move_jp__38[wk->unk_020[0]]();
}

INCLUDE_ASM("asm/nonmatchings/dm09_16EC20", dm09_01_0000);

INCLUDE_ASM("asm/nonmatchings/dm09_16EC20", dm09_01_0001);

INCLUDE_ASM("asm/nonmatchings/dm09_16EC20", dm09_01_0002);

INCLUDE_ASM("asm/nonmatchings/dm09_16EC20", dm09_01_0003);

INCLUDE_ASM("asm/nonmatchings/dm09_16EC20", dm09_spko_set);
