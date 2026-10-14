#include "common.h"
#include "plw.h"

INCLUDE_ASM("asm/nonmatchings/pl0c_17D6B0", pl0c_eff_set);

INCLUDE_ASM("asm/nonmatchings/pl0c_17D6B0", pl0c_eff_main);

INCLUDE_ASM("asm/nonmatchings/pl0c_17D6B0", pl0c_eff_init);

extern void (*eff_move_tbl__58[2])();
void pl0c_eff_move();
void pl0c_eff_move(PLW *wk) {
    eff_move_tbl__58[wk->unk_01C[4]]();
}
