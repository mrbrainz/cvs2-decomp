#include "common.h"
#include "plw.h"
s32 Push_work();
void ef_fire_ers();

INCLUDE_ASM("asm/nonmatchings/ef_179780", ef_fire_set);

INCLUDE_ASM("asm/nonmatchings/ef_179780", status_check);

INCLUDE_ASM("asm/nonmatchings/ef_179780", ef_fire_move);

INCLUDE_ASM("asm/nonmatchings/ef_179780", ef_fire_int);

INCLUDE_ASM("asm/nonmatchings/ef_179780", ef_fire_mov);

INCLUDE_ASM("asm/nonmatchings/ef_179780", ef_fire_pl_die);

INCLUDE_ASM("asm/nonmatchings/ef_179780", ef_fire_die);

void ef_fire_ers(void) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/ef_179780", ef_fire_sub_ini);
