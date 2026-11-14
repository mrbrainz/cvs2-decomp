#include "common.h"
#include "plw.h"
#include "m2c.h"

s32 SerifuInit(void);
s32 SerifuInit(void) {
    player_work[0].unk_542 = 0;
    player_work[1].unk_542 = 0;
    player_work[0].unk_540 = 0xB4;
    player_work[1].unk_540 = 0xB4;
    return nfInit(1);
}

M2C_UNK serifu_move_sub(M2C_UNK);
extern s8 CS_Pause_Work[];
void SerifuMove();
void SerifuMove(void) {
    s8 temp_a0;

    temp_a0 = Sys->unk_030;
    if ((temp_a0 == 0x60) && (CS_Pause_Work[0] == 0) && (screen_fade_ck(temp_a0) == 0) && (Sys->unk_152[0] != 0) && (Sys->unk_03B[0xB] == 5)) {
        serifu_move_sub(0);
        serifu_move_sub(1);
    }
}

INCLUDE_ASM("asm/nonmatchings/serifu", SerifuDraw);

INCLUDE_ASM("asm/nonmatchings/serifu", serifu_move_sub);

INCLUDE_ASM("asm/nonmatchings/serifu", serifu_window);

static void serifu_window_sub(f32 arg0, f32 arg1, f32 arg2, s32 arg3, f32 arg4, f32 arg5);
static void serifu_window_sub(f32 arg0, f32 arg1, f32 arg2, s32 arg3, f32 arg4, f32 arg5) {
    union {
        f32 f[12];
        s32 i[12];
    } u;

    u.f[0] = arg0;
    u.f[1] = arg1;
    u.f[6] = arg0 + arg4;
    u.f[7] = arg1 + arg5;
    u.f[8] = arg2;
    u.f[2] = arg2;
    u.i[11] = arg3;
    u.i[5] = arg3;
    cpBeta(u.f);
}
