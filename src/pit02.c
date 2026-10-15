#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/pit02", pl_gp_calc);

INCLUDE_ASM("asm/nonmatchings/pit02", gp_judge);

INCLUDE_ASM("asm/nonmatchings/pit02", Pit02_set);

INCLUDE_ASM("asm/nonmatchings/pit02", pit02_mv00);

INCLUDE_ASM("asm/nonmatchings/pit02", pit02_mv01);

INCLUDE_ASM("asm/nonmatchings/pit02", pit02_mv02);

INCLUDE_ASM("asm/nonmatchings/pit02", pit02_mv02_sub);

extern u8 model_work[];
void pit02_mv03();
void pit02_mv03(void *arg0) {
    M2C_FIELD(arg0, s8 *, 2) = 1;
    M2C_FIELD(arg0, s16 *, 0x88) = 0x13;
    M2C_FIELD(arg0, void **, 0x2C) = (void *) (model_work + 0x40);
}

INCLUDE_ASM("asm/nonmatchings/pit02", pit02_mv04);

INCLUDE_ASM("asm/nonmatchings/pit02", pit02_mv05);

INCLUDE_ASM("asm/nonmatchings/pit02", pit02_mv06);

INCLUDE_ASM("asm/nonmatchings/pit02", pit02_mv07);

INCLUDE_ASM("asm/nonmatchings/pit02", pit02_mv08);
