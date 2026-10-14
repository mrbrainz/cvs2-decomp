#include "common.h"
#include "plw.h"
extern void (*eff_move_tbl__58_003934F0[])();
void pl20_eff_move();
void pl20_eff_die();
s32 Push_work();
void pl20_eff_erase();

INCLUDE_ASM("asm/nonmatchings/move_284F70", pl20_eff_set);

INCLUDE_ASM("asm/nonmatchings/move_284F70", pl20_eff_main);

INCLUDE_ASM("asm/nonmatchings/move_284F70", pl20_eff_init);

void pl20_eff_move(PLW *wk) {
    eff_move_tbl__58_003934F0[wk->unk_01C[4]]();
}

INCLUDE_ASM("asm/nonmatchings/move_284F70", type_0000_00285130);

INCLUDE_ASM("asm/nonmatchings/move_284F70", move_0000_00285150);

INCLUDE_ASM("asm/nonmatchings/move_284F70", move_0001_00285240);

INCLUDE_ASM("asm/nonmatchings/move_284F70", type_1000);

INCLUDE_ASM("asm/nonmatchings/move_284F70", move_1000);

INCLUDE_ASM("asm/nonmatchings/move_284F70", type_2000);

INCLUDE_ASM("asm/nonmatchings/move_284F70", move_2000);

INCLUDE_ASM("asm/nonmatchings/move_284F70", move_2001);

INCLUDE_ASM("asm/nonmatchings/move_284F70", type_3000);

INCLUDE_ASM("asm/nonmatchings/move_284F70", move_3000);

INCLUDE_ASM("asm/nonmatchings/move_284F70", move_3001);

INCLUDE_ASM("asm/nonmatchings/move_284F70", type_4000);

INCLUDE_ASM("asm/nonmatchings/move_284F70", move_4000);

INCLUDE_ASM("asm/nonmatchings/move_284F70", move_4001);

INCLUDE_ASM("asm/nonmatchings/move_284F70", type_5000);

INCLUDE_ASM("asm/nonmatchings/move_284F70", move_5000);

INCLUDE_ASM("asm/nonmatchings/move_284F70", move_5001);

INCLUDE_ASM("asm/nonmatchings/move_284F70", type_7000);

INCLUDE_ASM("asm/nonmatchings/move_284F70", move_7000);

INCLUDE_ASM("asm/nonmatchings/move_284F70", move_7001);

void pl20_eff_die(PLW *wk) {
    wk->unk_004 += 1;
    wk->unk_002[0] = 0;
}

void pl20_eff_erase(PLW *wk) {
    Push_work();
}
