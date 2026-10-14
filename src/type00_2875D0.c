#include "common.h"
#include "plw.h"
extern void (*type00_jmp_tbl__133[])();
void type00_move_002875D0();
#include "m2c.h"

void type00_move_002875D0(void *arg0) {
    type00_jmp_tbl__133[M2C_FIELD(arg0, s8 *, 4)]();
}

INCLUDE_ASM("asm/nonmatchings/type00_2875D0", type00_int_002875F0);

void type00_mov_002876D0();
void type00_mov_002876D0(void *arg0) {
    ef_char_move();
    if (M2C_FIELD(arg0, s8 *, 0xB3) < 0) {
        M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
    }
}

extern void (*type01_jmp_tbl__149[])();
void type01_move_00287710();
void type01_move_00287710(void *arg0) {
    type01_jmp_tbl__149[M2C_FIELD(arg0, s8 *, 4)]();
}

INCLUDE_ASM("asm/nonmatchings/type00_2875D0", type01_int_00287730);

INCLUDE_ASM("asm/nonmatchings/type00_2875D0", type01_mov_00287800);
