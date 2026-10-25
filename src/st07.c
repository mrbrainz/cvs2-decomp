#include "common.h"
#include "plw.h"
#include "m2c.h"
void st07_0d_move();
void st07_00_move();

extern void (*st07_wk_jmp_tbl__38[])();
void st07_wk_move();
void st07_wk_move(void *arg0) {
    M2C_FIELD(arg0, s8 *, 2) = 1;
    st07_wk_jmp_tbl__38[M2C_FIELD(arg0, s8 *, 0x20)]();
}

void st07_00_move(void) {

}

void st07_01_check_sub();
void st07_01_check_sub(void *arg0, void *arg1) {
    if ((M2C_FIELD(arg1, u8 *, 0x192) != 0) && (M2C_FIELD(arg1, s8 *, 0x157) == 0) && (M2C_FIELD(arg1, u8 *, 0x1E0) != 0)) {
        M2C_FIELD(arg0, s16 *, 0x1E) = 0xA;
    }
}

INCLUDE_ASM("asm/nonmatchings/st07", st07_01_move);

INCLUDE_ASM("asm/nonmatchings/st07", st07_02_move);

extern s8 scroll_work[];
void st07_03_move(void *arg0, s8 arg1);
void st07_03_move(void *arg0, s8 arg1) {
    s8 var_a1;

    var_a1 = arg1;
    if (M2C_FIELD(arg0, s8 *, 0x22) != 0) {
        if ((Sys->unk_03B[0xC6] >= 2) || (var_a1 = scroll_work[0x3d], (var_a1 == 3))) {
            M2C_FIELD(arg0, s8 *, 2) = 0;
            Push_work();
            return;
        }
        goto block_7;
    }
    if ((Sys->unk_03B[0xC6] < 2) && (scroll_work[0x3d] != 3)) {
        M2C_FIELD(arg0, s8 *, 2) = 0;
    }
block_7:
    M2C_FIELD(arg0, s16 *, 0x1C) = (s16) (M2C_FIELD(arg0, s16 *, 0x1C) - 1);
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) ((f32) M2C_FIELD(arg0, s16 *, 0x1C) / 10.0f);
}

INCLUDE_ASM("asm/nonmatchings/st07", st07_04_move);

INCLUDE_ASM("asm/nonmatchings/st07", st07_05_move);

INCLUDE_ASM("asm/nonmatchings/st07", st07_06_move);

INCLUDE_ASM("asm/nonmatchings/st07", st07_07_move);

INCLUDE_ASM("asm/nonmatchings/st07", st07_08_move);

INCLUDE_ASM("asm/nonmatchings/st07", st07_09_move);

INCLUDE_ASM("asm/nonmatchings/st07", st07_0a_move);

INCLUDE_ASM("asm/nonmatchings/st07", st07_0b_move);

INCLUDE_ASM("asm/nonmatchings/st07", st07_0c_pull_sub);

INCLUDE_ASM("asm/nonmatchings/st07", st07_0c_move);

void st07_0d_move(void) {

}

INCLUDE_ASM("asm/nonmatchings/st07", st07_0e_move);

INCLUDE_ASM("asm/nonmatchings/st07", st07_0f_move);
