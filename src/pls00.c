#include "common.h"
#include "plw.h"
s32 Push_work();
void pls00_ers();

INCLUDE_ASM("asm/nonmatchings/pls00", oricom_atck_ck);

INCLUDE_ASM("asm/nonmatchings/pls00", oricom_jatck_ck);

INCLUDE_ASM("asm/nonmatchings/pls00", pls00_set);

INCLUDE_ASM("asm/nonmatchings/pls00", free_set_00275410);

INCLUDE_ASM("asm/nonmatchings/pls00", pls00_move);

INCLUDE_ASM("asm/nonmatchings/pls00", pls00_int);

INCLUDE_ASM("asm/nonmatchings/pls00", pls00_mov);

INCLUDE_ASM("asm/nonmatchings/pls00", pls00_die);

void pls00_ers(PLW *wk) {
    Push_work();
}
