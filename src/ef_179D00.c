#include "common.h"
#include "plw.h"
s32 Push_work();
void ef_piyo_ers();

INCLUDE_ASM("asm/nonmatchings/ef_179D00", ef_piyo_set);

INCLUDE_ASM("asm/nonmatchings/ef_179D00", ef_piyo_move);

INCLUDE_ASM("asm/nonmatchings/ef_179D00", ef_piyo_int);

INCLUDE_ASM("asm/nonmatchings/ef_179D00", ef_piyo_mov);

INCLUDE_ASM("asm/nonmatchings/ef_179D00", pos_set);

INCLUDE_ASM("asm/nonmatchings/ef_179D00", ef_piyo_die);

void ef_piyo_ers(void) {
    Push_work();
}
