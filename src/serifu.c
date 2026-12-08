#include "common.h"
#include "plw.h"
#include "m2c.h"

s32 SerifuInit(void);
s32 SerifuInit(void) {
    player_work[0].serifu_id = 0;
    player_work[1].serifu_id = 0;
    player_work[0].serifu_timer = 0xB4;
    player_work[1].serifu_timer = 0xB4;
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

typedef struct { s8 s[16]; } SERIFU_STR;
extern SERIFU_STR SerifuWork[6];
extern SERIFU_STR *CS_net_vsconf;
extern s8 USER_PL_ID;
void serifu_window(s8 arg0);
void nfSetColor(PLW *col);
void nfDisp(s8 *str, f32 x, f32 y, f32 z);
void SerifuDraw(void);
void SerifuDraw(void) {
    s8 n;
    s32 i;
    s8 *p;
    s32 j;
    s32 k;
    s8 buf[17];

    n = Sys->unk_030;
    if (n != 0x60) return;
    if (CS_Pause_Work.unk_00 != 0) return;
    if (screen_fade_ck(n) != 0) return;
    if (Sys->unk_03B[0xB] != 5) return;
    if (Sys->unk_152[0] == 0) return;
    {
        for (i = 0; i < 2; i++) {
            k = player_work[i].serifu_id;
            if (k != 0 && player_work[i].is_cpu == 0) {
                if (USER_PL_ID == i) {
                    p = SerifuWork[(s8)k - 1].s;
                } else {
                    p = CS_net_vsconf[(s8)k - 1].s;
                }
                for (j = 0; j < 16; j++) {
                    buf[j] = p[j];
                }
                buf[16] = 0;
                nfSetColor(0);
                nfDisp(buf, (f32)(i * 0x118 + 0x64), 90.0f, 3.9f);
                serifu_window(i);
            }
        }
    }
}

static void serifu_move_sub(s8 pl) {
    PLW *wk = &player_work[pl];
    s32 sw;
    s8 n = 0;

    sw = (u16)((s16)wk->psw_src[2] & 0x770);
    if (sw != 0 && (wk->psw_src[0] & 0x8000)) {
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
        wk->serifu_id = n;
        wk->serifu_timer = 0xB4;
    } else if (wk->serifu_timer != 0) {
        wk->serifu_timer--;
    } else {
        wk->serifu_id = 0;
    }
}

static void serifu_window_sub(f32 arg0, f32 arg1, f32 arg2, s32 arg3, f32 arg4, f32 arg5);
void serifu_window(s8 arg0) {
    extern void serifu_window_sub(f32 arg0, f32 arg1, f32 arg2, s32 arg3, f32 arg4, f32 arg5);
    s32 temp_s0;
    f32 y;
    f32 h;
    f32 z;
    f32 w;

    temp_s0 = arg0 * 0x118;
    z = 4.0f;
    y = 84.0f;
    serifu_window_sub((f32) (temp_s0 + 0x60), y, z, 0xFF000000, 168.0f, 32.0f);
    y = 82.0f;
    w = 172.0f;
    h = 36.0f;
    serifu_window_sub((f32) (temp_s0 + 0x5E), y, 4.1f, -1, w, h);
}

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
