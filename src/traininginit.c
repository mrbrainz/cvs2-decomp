#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef union { s8 a[0x1000]; struct { s8 p18_s8[0x18]; s8 f18_s8; }; struct { s8 p19_s8[0x19]; s8 f19_s8; }; struct { s8 p1A_s8[0x1A]; s8 f1A_s8; }; struct { s8 p1B_s8[0x1B]; s8 f1B_s8; }; struct { s8 p1C_s16[0x1C]; s16 f1C_s16; }; struct { s8 p1E_s16[0x1E]; s16 f1E_s16; }; struct { s8 p20_s16[0x20]; s16 f20_s16; }; struct { s8 p22_s16[0x22]; s16 f22_s16; }; struct { s8 p24_s16[0x24]; s16 f24_s16; }; struct { s8 p26_s16[0x26]; s16 f26_s16; }; struct { s8 p28_s16[0x28]; s16 f28_s16; }; struct { s8 p2A_s16[0x2A]; s16 f2A_s16; }; struct { s8 p2C_s16[0x2C]; s16 f2C_s16; }; struct { s8 p2E_s16[0x2E]; s16 f2E_s16; }; struct { s8 p30_s8[0x30]; s8 f30_s8; }; struct { s8 p31_s8[0x31]; s8 f31_s8; }; struct { s8 p32_s8[0x32]; s8 f32_s8; }; struct { s8 p33_s8[0x33]; s8 f33_s8; }; struct { s8 p34_s8[0x34]; s8 f34_s8; }; } CS_Train_Work_W;
extern u8 cmd_buff[];
void CmdBuffInit();

extern CS_Train_Work_W CS_Train_Work;
M2C_UNK CS_TrainInit();
void TrainingInit(void);
void TrainingInit(void) {
    CS_TrainInit();
    CS_Train_Work.f18_s8 = 0;
    CS_Train_Work.f19_s8 = 0;
    CS_Train_Work.f1A_s8 = 0;
    CS_Train_Work.f30_s8 = 0;
    CS_Train_Work.f1B_s8 = 0;
    CS_Train_Work.f1C_s16 = 0;
    CS_Train_Work.f1E_s16 = 0;
    CS_Train_Work.f20_s16 = 0;
    CS_Train_Work.f22_s16 = 0;
    CS_Train_Work.f24_s16 = 0;
    CS_Train_Work.f26_s16 = 0;
    CS_Train_Work.f28_s16 = 0;
    CS_Train_Work.f2A_s16 = 0;
    CS_Train_Work.f2C_s16 = 0;
    CS_Train_Work.f2E_s16 = 0;
    CS_Train_Work.f31_s8 = 0;
    CS_Train_Work.f32_s8 = 0;
    CS_Train_Work.f33_s8 = 0;
    CS_Train_Work.f34_s8 = 0;
    TrainingWorkSet();
}

INCLUDE_ASM("asm/nonmatchings/traininginit", TrainingControll);

INCLUDE_ASM("asm/nonmatchings/traininginit", TrainingWorkSet);

extern s8 turbo_tbl__237[5];
void turbo_init(void);
void TrainingTurboSet(void);
void TrainingTurboSet(void) {
    if (Sys->unk_03B[0xB] == 3) {
        Sys->unk_03B[2] = CS_Train_Work.a[0x14];
        Sys->unk_03B[0xDC] = turbo_tbl__237[CS_Train_Work.a[0x14]];
        turbo_init();
    }
}

INCLUDE_ASM("asm/nonmatchings/traininginit", training_disp);

void CmdBuffInit(void) {
    memset((s32) (void *)cmd_buff, 0, 0x28);
}

extern CS_Train_Work_W CS_Train_Work;
static void draw_cmdbuff();
M2C_UNK cmd_buff_set(PLW *);
void CmdBuffPut();
void CmdBuffPut(void) {
    if (CS_Train_Work.a[0x11] == 0) {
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
static void draw_cmdbuff();
static void draw_cmdbuff(void) {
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
