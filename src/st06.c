#include "common.h"
#include "plw.h"
#include "m2c.h"
void st06_00_move();

extern void (*st06_wk_jmp_tbl__38[])();
void st06_wk_move();
void st06_wk_move(void *arg0) {
    M2C_FIELD(arg0, s8 *, 2) = 1;
    st06_wk_jmp_tbl__38[M2C_FIELD(arg0, s8 *, 0x20)]();
}

void st06_00_move(void) {

}

INCLUDE_ASM("asm/nonmatchings/st06", st06_01_pull_sub);

INCLUDE_ASM("asm/nonmatchings/st06", st06_01_move);

INCLUDE_ASM("asm/nonmatchings/st06", st06_02_move);

INCLUDE_ASM("asm/nonmatchings/st06", st06_03_pull_sub);

INCLUDE_ASM("asm/nonmatchings/st06", st06_03_move);

INCLUDE_ASM("asm/nonmatchings/st06", st06_04_move);

INCLUDE_ASM("asm/nonmatchings/st06", st06_05_move);

INCLUDE_ASM("asm/nonmatchings/st06", st06_06_move);

INCLUDE_ASM("asm/nonmatchings/st06", st06_07_move);

INCLUDE_ASM("asm/nonmatchings/st06", st06_08_move);

INCLUDE_ASM("asm/nonmatchings/st06", st06_09_move);
