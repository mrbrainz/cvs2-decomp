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

static void serifu_move_sub(s8 pl);
extern CS_PAUSE_WORK CS_Pause_Work;
void SerifuMove();
void SerifuMove(void) {
    s8 temp_a0;

    temp_a0 = Sys->unk_030;
    if ((temp_a0 == 0x60) && (CS_Pause_Work.unk_00 == 0) && (screen_fade_ck(temp_a0) == 0) && (Sys->unk_152[0] != 0) && (Sys->unk_03B[0xB] == 5)) {
        serifu_move_sub(0);
        serifu_move_sub(1);
    }
}

INCLUDE_ASM("asm/nonmatchings/serifu", SerifuDraw);

static void serifu_move_sub(s8 pl) {
    PLW *wk = &player_work[pl];
    s32 sw;
    s8 n = 0;

    sw = (u16)((s16)wk->unk_4EC[2] & 0x770);
    if (sw != 0 && (wk->unk_4EC[0] & 0x8000)) {
        u16 t = sw;
        if (t & 0x100) {
            n = 1;
        }
        if (t & 0x200) {
            n = 2;
        }
        if (t & 0x400) {
            n = 5;
        }
        if (t & 0x10) {
            n = 3;
        }
        if (t & 0x20) {
            n = 4;
        }
        if (t & 0x40) {
            n = 6;
        }
        wk->unk_542 = n;
        wk->unk_540 = 0xB4;
    } else if (wk->unk_540 != 0) {
        wk->unk_540--;
    } else {
        wk->unk_542 = 0;
    }
}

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
