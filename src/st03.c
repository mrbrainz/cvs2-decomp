#include "common.h"
#include "plw.h"
#include "m2c.h"
void st03_00_move();

extern void (*st03_wk_jmp_tbl__38[])();
void st03_wk_move();
void st03_wk_move(void *arg0) {
    M2C_FIELD(arg0, s8 *, 2) = 1;
    st03_wk_jmp_tbl__38[M2C_FIELD(arg0, s8 *, 0x20)]();
}

void st03_00_move(void) {

}

INCLUDE_ASM("asm/nonmatchings/st03", st03_01_move);

INCLUDE_ASM("asm/nonmatchings/st03", st03_02_move);

INCLUDE_ASM("asm/nonmatchings/st03", st03_03_move);

INCLUDE_ASM("asm/nonmatchings/st03", st03_04_move);

INCLUDE_ASM("asm/nonmatchings/st03", st03_05_move);

INCLUDE_ASM("asm/nonmatchings/st03", st03_06_move);
