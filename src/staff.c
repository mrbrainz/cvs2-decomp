#include "common.h"
#include "plw.h"
extern void (*staff_mv_jmp__243[])();
void staff_mv();
#include "m2c.h"
void staff_mv03();

INCLUDE_ASM("asm/nonmatchings/staff", StaffrollMain);

INCLUDE_ASM("asm/nonmatchings/staff", staff_roll00);

INCLUDE_ASM("asm/nonmatchings/staff", staff_roll01);

INCLUDE_ASM("asm/nonmatchings/staff", staff_roll02);

INCLUDE_ASM("asm/nonmatchings/staff", staff_roll03);

INCLUDE_ASM("asm/nonmatchings/staff", staff_end);

INCLUDE_ASM("asm/nonmatchings/staff", staff_model_set);

INCLUDE_ASM("asm/nonmatchings/staff", staff_model_set2);

INCLUDE_ASM("asm/nonmatchings/staff", thunder_set0);

INCLUDE_ASM("asm/nonmatchings/staff", thunder_set1);

INCLUDE_ASM("asm/nonmatchings/staff", staff_model_sub);

INCLUDE_ASM("asm/nonmatchings/staff", staff_model_sub2);

INCLUDE_ASM("asm/nonmatchings/staff", staff_model_sub3);

INCLUDE_ASM("asm/nonmatchings/staff", staff_model_sub4);

INCLUDE_ASM("asm/nonmatchings/staff", staff_name_set);

void staff_mv(void *arg0) {
    staff_mv_jmp__243[M2C_FIELD(arg0, s8 *, 0x23)]();
}

INCLUDE_ASM("asm/nonmatchings/staff", staff_mv00);

INCLUDE_ASM("asm/nonmatchings/staff", staff_mv01);

INCLUDE_ASM("asm/nonmatchings/staff", staff_mv02);

void staff_mv03(void) {

}

INCLUDE_ASM("asm/nonmatchings/staff", staff_mv04);

INCLUDE_ASM("asm/nonmatchings/staff", work_pos_calc);

INCLUDE_ASM("asm/nonmatchings/staff", eplogue_mv);

INCLUDE_ASM("asm/nonmatchings/staff", staff_mv06);

INCLUDE_ASM("asm/nonmatchings/staff", staff_mv07);

INCLUDE_ASM("asm/nonmatchings/staff", staff_mv08);

INCLUDE_ASM("asm/nonmatchings/staff", staff_mv09);

INCLUDE_ASM("asm/nonmatchings/staff", staff_mv0a);
