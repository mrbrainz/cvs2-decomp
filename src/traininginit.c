#include "common.h"
#include "plw.h"
#include "m2c.h"
void TrainingWorkSet(void);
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

void TrainingTurboSet(void);
extern s16 vital_buff0[2];
extern s16 vital_total[2];
void TrainingWorkSet(void) {
    s8 p;

    if (Sys->unk_03B[0xB] == 3) {
        p = (Sys->unk_000[0x2D] & 1) ? 1 : 0;
        if (CS_Train_Work.a[0] == 0) {
            Sys->unk_000[p + 0x132] = 2;
        } else if (player_work[p].unk_1E9 == 3) {
            Sys->unk_000[p + 0x132] = 1;
        } else {
            CS_Train_Work.a[0] = 0;
            Sys->unk_000[p + 0x132] = 2;
        }
        Sys->unk_000[p + 0x130] = CS_Train_Work.a[1];
        Sys->unk_000[p + 0x12C] = CS_Train_Work.a[2];
        Sys->unk_000[p + 0x12E] = CS_Train_Work.a[3];
        Sys->unk_000[p + 0x158] = CS_Train_Work.a[4];
        Sys->unk_000[p + 0x182] = CS_Train_Work.a[6];
        Sys->unk_000[p + 0x14E] = CS_Train_Work.a[5];
        if (CS_Train_Work.a[8] == 0) {
            Sys->unk_000[(p ^ 1) + 0x132] = 2;
        } else if (player_work[p ^ 1].unk_1E9 == 3) {
            Sys->unk_000[(p ^ 1) + 0x132] = 1;
        } else {
            CS_Train_Work.a[8] = 0;
            Sys->unk_000[(p ^ 1) + 0x132] = 2;
        }
        Sys->unk_000[(p ^ 1) + 0x130] = CS_Train_Work.a[9];
        Sys->unk_000[(p ^ 1) + 0x12C] = CS_Train_Work.a[0xA];
        Sys->unk_000[(p ^ 1) + 0x12E] = CS_Train_Work.a[0xB];
        Sys->unk_000[(p ^ 1) + 0x158] = CS_Train_Work.a[0xC];
        Sys->unk_000[(p ^ 1) + 0x182] = 0;
        Sys->unk_000[(p ^ 1) + 0x14E] = 0;
        CS_Train_Work.f18_s8 = 0;
        TrainingTurboSet();
        Sys->unk_03B[0x19] = CS_Train_Work.a[0x12];
        Sys->unk_03A = CS_Train_Work.a[0x13];
        nando_init();
        CmdBuffInit();
        if (CS_Train_Work.a[0x10] == 0) {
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
            vital_buff0[0] = 0;
            vital_total[0] = 0;
            vital_buff0[1] = 0;
            vital_total[1] = 0;
        }
    }
}

extern s8 turbo_tbl__237[5];
void turbo_init(void);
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

typedef struct { f32 x, y, w; s32 r0, r1, col; } CDSpr;
static void subsprset(void *arg0, s32 arg1);
void cpSprPut(s32, void *);
void cpSprPut();
static void cmddraw(s8 *str, s32 arg1, s32 arg2, s8 arg3);
static void cmddraw(s8 *str, s32 arg1, s32 arg2, s8 arg3) {
    CDSpr a[2];
    s32 i;

    a[0].x = a[1].x = (f32) arg1;
    a[0].y = a[1].y = (f32) arg2;
    a[1].w = 10.0f;
    a[0].w = 10.0f;
    a[1].col = -1;
    a[0].col = -1;
    i = 0;
    a[1].x = 32.0f + a[0].x;
    a[1].y = 32.0f + a[0].y;
    while (str[i] >= 0) {
        subsprset(a, str[i]);
        cpSprPut(0x870, a);
        i++;
        if (arg3 == 0) {
            a[0].x = 32.0f + a[0].x;
        } else {
            a[0].x = a[0].x - 32.0f;
        }
        a[1].x = 32.0f + a[0].x;
    }
}

static void subsprset(void *arg0, s32 arg1) {
    s32 m;
    s32 d;

    arg1 = (s8)arg1;
    m = arg1 % 4;
    M2C_FIELD(arg0, f32 *, 0xC) = (f32) m / 4.0f;
    d = arg1 / 4;
    M2C_FIELD(arg0, f32 *, 0x10) = (f32) d / 4.0f;
    M2C_FIELD(arg0, f32 *, 0x24) = (f32) (m + 1) / 4.0f;
    M2C_FIELD(arg0, f32 *, 0x28) = (f32) (d + 1) / 4.0f;
}
