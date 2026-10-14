#include "common.h"
#include "plw.h"
extern f32 scroll_work[];
void st01_01_move();
#include "m2c.h"
void st01_00_move();

extern void (*st01_wk_jmp_tbl__38[])();
void st01_wk_move();
void st01_wk_move(void *arg0) {
    M2C_FIELD(arg0, s8 *, 2) = 1;
    st01_wk_jmp_tbl__38[M2C_FIELD(arg0, s8 *, 0x20)]();
}

void st01_00_move(void) {

}

void st01_01_move(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x28) = 4;
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) scroll_work[18];
}

INCLUDE_ASM("asm/nonmatchings/st01", st01_02_move);

INCLUDE_ASM("asm/nonmatchings/st01", st01_03_move);

INCLUDE_ASM("asm/nonmatchings/st01", st01_04_move);

INCLUDE_ASM("asm/nonmatchings/st01", st01_05_move);
