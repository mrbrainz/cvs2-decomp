#include "common.h"
#include "plw.h"
extern void (*ef_fire_jmp_tbl__65[])();
void ef_fire_move();
#include "m2c.h"
s32 Push_work();
void ef_fire_ers();

INCLUDE_ASM("asm/nonmatchings/ef_179780", ef_fire_set);

INCLUDE_ASM("asm/nonmatchings/ef_179780", status_check);

void ef_fire_move(void *arg0) {
    ef_fire_jmp_tbl__65[M2C_FIELD(arg0, s8 *, 4)]();
}

INCLUDE_ASM("asm/nonmatchings/ef_179780", ef_fire_int);

INCLUDE_ASM("asm/nonmatchings/ef_179780", ef_fire_mov);

INCLUDE_ASM("asm/nonmatchings/ef_179780", ef_fire_pl_die);

INCLUDE_ASM("asm/nonmatchings/ef_179780", ef_fire_die);

void ef_fire_ers(void) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/ef_179780", ef_fire_sub_ini);
