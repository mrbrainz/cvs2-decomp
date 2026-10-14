#include "common.h"
#include "plw.h"
extern void (*ef_piyo_jmp_tbl__54[])();
void ef_piyo_move();
#include "m2c.h"
s32 Push_work();
void ef_piyo_ers();

INCLUDE_ASM("asm/nonmatchings/ef_179D00", ef_piyo_set);

void ef_piyo_move(void *arg0) {
    ef_piyo_jmp_tbl__54[M2C_FIELD(arg0, s8 *, 4)]();
}

INCLUDE_ASM("asm/nonmatchings/ef_179D00", ef_piyo_int);

INCLUDE_ASM("asm/nonmatchings/ef_179D00", ef_piyo_mov);

INCLUDE_ASM("asm/nonmatchings/ef_179D00", pos_set);

INCLUDE_ASM("asm/nonmatchings/ef_179D00", ef_piyo_die);

void ef_piyo_ers(void) {
    Push_work();
}
