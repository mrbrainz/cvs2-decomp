#include "common.h"
#include "plw.h"
#include "m2c.h"

M2C_UNK ef_zanzo_set(s32, M2C_UNK);
M2C_UNK pl_spcom_ef2();
void pl_spcom_ef();
void pl_spcom_ef(s32 arg0) {
    pl_spcom_ef2();
    ef_zanzo_set(arg0, 0);
}

INCLUDE_ASM("asm/nonmatchings/set04", pl_spcom_ef2);

INCLUDE_ASM("asm/nonmatchings/set04", pl_oricom_ef);

INCLUDE_ASM("asm/nonmatchings/set04", ef_comn_set);

INCLUDE_ASM("asm/nonmatchings/set04", set04_mv);

INCLUDE_ASM("asm/nonmatchings/set04", set04_type00);

INCLUDE_ASM("asm/nonmatchings/set04", set04_type01);

INCLUDE_ASM("asm/nonmatchings/set04", set04_type02);

INCLUDE_ASM("asm/nonmatchings/set04", set04_type03);

INCLUDE_ASM("asm/nonmatchings/set04", set04_type04);

INCLUDE_ASM("asm/nonmatchings/set04", set04_type07);

INCLUDE_ASM("asm/nonmatchings/set04", set04_type08);
