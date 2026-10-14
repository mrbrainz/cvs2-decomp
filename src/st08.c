#include "common.h"
#include "plw.h"
#include "m2c.h"
void st08_00_move();

extern void (*st08_wk_jmp_tbl__38[])();
void st08_wk_move();
void st08_wk_move(void *arg0) {
    M2C_FIELD(arg0, s8 *, 2) = 1;
    st08_wk_jmp_tbl__38[M2C_FIELD(arg0, s8 *, 0x20)]();
}

void st08_00_move(void) {

}

INCLUDE_ASM("asm/nonmatchings/st08", st08_01_move_002D28A0);

INCLUDE_ASM("asm/nonmatchings/st08", st08_02_move);

INCLUDE_ASM("asm/nonmatchings/st08", st08_03_move);

INCLUDE_ASM("asm/nonmatchings/st08", st08_04_move);

INCLUDE_ASM("asm/nonmatchings/st08", st08_05_move);

INCLUDE_ASM("asm/nonmatchings/st08", st08_06_move);

INCLUDE_ASM("asm/nonmatchings/st08", st08_07_move);

INCLUDE_ASM("asm/nonmatchings/st08", st08_08_move);
