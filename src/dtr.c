#include "common.h"
#include "plw.h"

INCLUDE_ASM("asm/nonmatchings/dtr", DTR_ExecHndl);

INCLUDE_ASM("asm/nonmatchings/dtr", DTR_ExecServer);

INCLUDE_ASM("asm/nonmatchings/dtr", DTR_Init);

extern s32 dtr_init_cnt;
s32 DTR_Finish(void);
s32 DTR_Finish(void) {
    return --dtr_init_cnt;
}

INCLUDE_ASM("asm/nonmatchings/dtr", DTR_Create);

INCLUDE_ASM("asm/nonmatchings/dtr", DTR_Destroy);

INCLUDE_ASM("asm/nonmatchings/dtr", DTR_Start);

INCLUDE_ASM("asm/nonmatchings/dtr", DTR_Stop);
