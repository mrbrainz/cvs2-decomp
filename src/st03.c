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

extern f32 scroll_work[];
void st03_01_move();
void st03_01_move(void *arg0) {
    M2C_FIELD(arg0, f32 *, 0x7C) = (f32) (M2C_FIELD(arg0, f32 *, 0x70) + (0.1f * scroll_work[0x12]));
}

INCLUDE_ASM("asm/nonmatchings/st03", st03_02_move);

void st03_03_move();
void st03_03_move(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x28) = 0xD;
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (-0.016666668f * scroll_work[0x12]);
}

INCLUDE_ASM("asm/nonmatchings/st03", st03_04_move);

INCLUDE_ASM("asm/nonmatchings/st03", st03_05_move);

INCLUDE_ASM("asm/nonmatchings/st03", st03_06_move);
