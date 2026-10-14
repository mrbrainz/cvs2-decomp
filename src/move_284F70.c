#include "common.h"
#include "plw.h"
s32 Push_work();
void pl20_eff_erase();

INCLUDE_ASM("asm/nonmatchings/move_284F70", pl20_eff_set);

INCLUDE_ASM("asm/nonmatchings/move_284F70", pl20_eff_main);

INCLUDE_ASM("asm/nonmatchings/move_284F70", pl20_eff_init);

INCLUDE_ASM("asm/nonmatchings/move_284F70", pl20_eff_move);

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

INCLUDE_ASM("asm/nonmatchings/move_284F70", pl20_eff_die);

void pl20_eff_erase(PLW *wk) {
    Push_work();
}
