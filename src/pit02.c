#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/pit02", pl_gp_calc);

extern s8 efct_req_flag;
extern s8 efct_req_type;
void gp_judge(void *arg0, s8 arg1);
void gp_judge(void *arg0, s8 arg1) {
    if ((M2C_FIELD(arg0, s8 *, 0x549) == 0) && (Sys->unk_03B[0xD5] == 0) && (Sys->unk_03B[0xB] != 3)) {
        efct_req_type = arg1;
        efct_req_flag = 1;
    }
}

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
