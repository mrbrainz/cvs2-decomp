#include "common.h"
#include "plw.h"
extern void (*type00_jmp_tbl__133[])();
void type00_move_002875D0();
#include "m2c.h"

void type00_move_002875D0(void *arg0) {
    type00_jmp_tbl__133[M2C_FIELD(arg0, s8 *, 4)]();
}

INCLUDE_ASM("asm/nonmatchings/type00_2875D0", type00_int_002875F0);

INCLUDE_ASM("asm/nonmatchings/type00_2875D0", type00_mov_002876D0);

INCLUDE_ASM("asm/nonmatchings/type00_2875D0", type01_move_00287710);

INCLUDE_ASM("asm/nonmatchings/type00_2875D0", type01_int_00287730);

INCLUDE_ASM("asm/nonmatchings/type00_2875D0", type01_mov_00287800);
