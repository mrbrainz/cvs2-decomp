#include "common.h"
#include "plw.h"
s32 Push_work();
void pl0e_eff_erase();

INCLUDE_ASM("asm/nonmatchings/move_2788C0", pl0e_eff_set);

INCLUDE_ASM("asm/nonmatchings/move_2788C0", pl0e_eff_main);

INCLUDE_ASM("asm/nonmatchings/move_2788C0", pl0e_eff_init);

INCLUDE_ASM("asm/nonmatchings/move_2788C0", pl0e_eff_move);

INCLUDE_ASM("asm/nonmatchings/move_2788C0", type_0000_00278A60);

INCLUDE_ASM("asm/nonmatchings/move_2788C0", pos_set_00);

INCLUDE_ASM("asm/nonmatchings/move_2788C0", move_0000);

INCLUDE_ASM("asm/nonmatchings/move_2788C0", move_0001);

INCLUDE_ASM("asm/nonmatchings/move_2788C0", move_0002);

INCLUDE_ASM("asm/nonmatchings/move_2788C0", type_0004);

INCLUDE_ASM("asm/nonmatchings/move_2788C0", move_0400);

INCLUDE_ASM("asm/nonmatchings/move_2788C0", move_0401);

INCLUDE_ASM("asm/nonmatchings/move_2788C0", move_0402);

INCLUDE_ASM("asm/nonmatchings/move_2788C0", type_0005);

INCLUDE_ASM("asm/nonmatchings/move_2788C0", type_0006);

INCLUDE_ASM("asm/nonmatchings/move_2788C0", move_0600);

INCLUDE_ASM("asm/nonmatchings/move_2788C0", move_0601);

INCLUDE_ASM("asm/nonmatchings/move_2788C0", type_0007);

INCLUDE_ASM("asm/nonmatchings/move_2788C0", move_0700);

INCLUDE_ASM("asm/nonmatchings/move_2788C0", type_0008);

INCLUDE_ASM("asm/nonmatchings/move_2788C0", move_0800);

INCLUDE_ASM("asm/nonmatchings/move_2788C0", move_0801);

INCLUDE_ASM("asm/nonmatchings/move_2788C0", pl0e_eff_die);

void pl0e_eff_erase(PLW *wk) {
    Push_work();
}
