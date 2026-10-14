#include "common.h"
#include "plw.h"
extern u8 cmd_buff[];
void CmdBuffInit();

INCLUDE_ASM("asm/nonmatchings/traininginit", TrainingInit);

INCLUDE_ASM("asm/nonmatchings/traininginit", TrainingControll);

INCLUDE_ASM("asm/nonmatchings/traininginit", TrainingWorkSet);

INCLUDE_ASM("asm/nonmatchings/traininginit", TrainingTurboSet);

INCLUDE_ASM("asm/nonmatchings/traininginit", training_disp);

void CmdBuffInit(void) {
    memset((s32) (void *)cmd_buff, 0, 0x28);
}

INCLUDE_ASM("asm/nonmatchings/traininginit", CmdBuffPut);

INCLUDE_ASM("asm/nonmatchings/traininginit", draw_cmdbuff);

INCLUDE_ASM("asm/nonmatchings/traininginit", cmdbuffsubput);

INCLUDE_ASM("asm/nonmatchings/traininginit", cmd_buff_set);

INCLUDE_ASM("asm/nonmatchings/traininginit", cmddraw);

INCLUDE_ASM("asm/nonmatchings/traininginit", subsprset);
