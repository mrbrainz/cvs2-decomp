#include "common.h"
#include "plw.h"
#include "m2c.h"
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

extern s8 CS_Train_Work[];
void draw_cmdbuff();
M2C_UNK cmd_buff_set(PLW *);
void CmdBuffPut();
void CmdBuffPut(void) {
    if (CS_Train_Work[0x11] == 0) {
        if (Sys->unk_000[0x2D] & 1) {
            cmd_buff_set(player_work);
        }
        if (Sys->unk_000[0x2D] & 2) {
            cmd_buff_set(&player_work[1]);
        }
        SysTransSet((s32 *) draw_cmdbuff);
    }
}

M2C_UNK cmdbuffsubput(PLW *);
void draw_cmdbuff();
void draw_cmdbuff(void) {
    if (Sys->unk_000[0x2D] & 1) {
        cmdbuffsubput(player_work);
    }
    if (Sys->unk_000[0x2D] & 2) {
        cmdbuffsubput(&player_work[1]);
    }
}

INCLUDE_ASM("asm/nonmatchings/traininginit", cmdbuffsubput);

INCLUDE_ASM("asm/nonmatchings/traininginit", cmd_buff_set);

INCLUDE_ASM("asm/nonmatchings/traininginit", cmddraw);

INCLUDE_ASM("asm/nonmatchings/traininginit", subsprset);
