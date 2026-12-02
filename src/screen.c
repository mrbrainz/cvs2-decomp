#include "common.h"
#include "plw.h"
#include "m2c.h"
void screen_stop_here();
extern s32 ScreenWork[];
s32 screen_fade_ck();

s32 screen_init();
s32 screen_init(void) {
    memset((s32) ScreenWork, 0, 0x20);
    return Work_chain_init(9);
}

void draw_screen();
void screen_fade_set(s32 arg0, s32 arg1, s32 arg2);
void screen_fade_set(s32 arg0, s32 arg1, s32 arg2) {
    ScreenWork[0x0] = 1;
    ScreenWork[0x2] = arg0;
    ScreenWork[0x3] = arg1;
    ScreenWork[0x4] = arg1;
    ScreenWork[0x1] = arg2;
    ScreenWork[0x5] = 0;
    if (arg2 >= 2) {
        SysTransSet((s32 *) draw_screen);
    }
}

void screen_fade_in(void);
void screen_fade_in(void) {
#pragma divbyzerocheck on
    u32 v;

    if ((u32)ScreenWork[3] != 0) {
        ScreenWork[3] = ScreenWork[3] - 1;
    }
    if (ScreenWork[3] == 0) {
        ScreenWork[0] = 0;
    } else {
        v = (ScreenWork[3] * 255) / (u32)ScreenWork[4];
        ScreenWork[2] = ScreenWork[2] & 0xFFFFFF;
        ScreenWork[2] = ScreenWork[2] | ((v & 0xFF) << 24);
        SysTransSet((s32 *)draw_screen);
    }
}
#pragma divbyzerocheck off

void screen_fade_out(void);
void screen_fade_out(void) {
#pragma divbyzerocheck on
    u32 v;

    if ((u32)ScreenWork[3] != 0) {
        ScreenWork[3] = ScreenWork[3] - 1;
    }
    v = ((ScreenWork[4] - ScreenWork[3]) * 255) / (u32)ScreenWork[4];
    ScreenWork[2] = ScreenWork[2] & 0xFFFFFF;
    ScreenWork[2] = ScreenWork[2] | ((v & 0xFF) << 24);
    SysTransSet((s32 *)draw_screen);
}
#pragma divbyzerocheck off

void screen_stop_in(void);
void screen_stop_in(void) {
#pragma divbyzerocheck on
    u32 v;

    if ((u32)ScreenWork[3] != 0) {
        ScreenWork[3] = ScreenWork[3] - 1;
    }
    if (ScreenWork[3] == 0) {
        ScreenWork[0] = 0;
    } else {
        v = (ScreenWork[3] * 255) / (u32)ScreenWork[4];
        ScreenWork[2] = ScreenWork[2] & 0xFFFFFF;
        ScreenWork[2] = ScreenWork[2] | ((v & 0xFF) << 24);
    }
}
#pragma divbyzerocheck off

void screen_stop_out(void);
void screen_stop_out(void) {
#pragma divbyzerocheck on
    u32 v;

    if ((u32)ScreenWork[3] != 0) {
        ScreenWork[3] = ScreenWork[3] - 1;
    }
    if (ScreenWork[3] == 0) {
        ScreenWork[0] = 0;
    } else {
        v = ((ScreenWork[4] - ScreenWork[3]) * 255) / (u32)ScreenWork[4];
        ScreenWork[2] = ScreenWork[2] & 0xFFFFFF;
        ScreenWork[2] = ScreenWork[2] | ((v & 0xFF) << 24);
    }
}
#pragma divbyzerocheck off

void screen_stop_here(void) {

}

void draw_wipe();
extern void (*wipe_in_jmp__87[])();
void screen_wipe_in();
void screen_wipe_in(void) {
    Sys->unk_000[0x2E] = 1;
    wipe_in_jmp__87[ScreenWork[0x5]](1);
    SysTransSet((s32 *) draw_wipe);
}

static void wipe_screen_mv(PLW *wk);
void wipe_in00(void);
void wipe_in00(void) {
    s32 var_s0;
    void *temp_v0;

    Work_chain_init(9);
    var_s0 = 0;
loop_1:
    temp_v0 = (void *) (Pull_work(0, 9, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)wipe_screen_mv;
        M2C_FIELD(temp_v0, s8 *, 0x20) = var_s0;
        var_s0 += 1;
        M2C_FIELD(temp_v0, s8 *, 0x23) = 0;
        if (var_s0 >= 9) {
            ScreenWork[0x3] = 0x20;
            ScreenWork[0x5] = (s32) (ScreenWork[0x5] + 1);
            Work_move(9);
        } else {
            goto loop_1;
        }
    }
}

void wipe_in01(void);
void wipe_in01(void) {
    if ((u32)ScreenWork[0xC / 4] < 2U) {
        ScreenWork[0x14 / 4]++;
    } else {
        ScreenWork[0xC / 4]--;
    }
    Work_move(9);
}

void wipe_in02();
void wipe_in02(void) {
    ScreenWork[0x5] = 0;
    ScreenWork[0x3] = 0;
    ScreenWork[0x0] = 0;
    if (Sys->unk_03B[0xC8] != 0) {
        Sys->unk_000[0x2E] = 0;
    }
    screen_init();
}

extern void (*wipe_out_jmp__119[])();
void screen_wipe_out();
void screen_wipe_out(void) {
    Sys->unk_000[0x2E] = 1;
    wipe_out_jmp__119[ScreenWork[0x5]](1);
    SysTransSet((s32 *) draw_wipe);
}

M2C_UNK sdRequestDisableN();
void wipe_out00(void);
void wipe_out00(void) {
    s32 var_s0;
    void *temp_v0;

    Work_chain_init(9);
    var_s0 = 0;
loop_1:
    temp_v0 = (void *) (Pull_work(0, 9, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)wipe_screen_mv;
        M2C_FIELD(temp_v0, s8 *, 0x20) = var_s0;
        var_s0 += 1;
        M2C_FIELD(temp_v0, s8 *, 0x23) = 1;
        if (var_s0 >= 9) {
            sdAllSeOffN();
            CpSnd_cm_sd_Req(0x9E, 8);
            sdRequestDisableN();
            ScreenWork[0x3] = 0x28;
            ScreenWork[0x5] = (s32) (ScreenWork[0x5] + 1);
            Work_move(9);
        } else {
            goto loop_1;
        }
    }
}

void wipe_out01(void);
void wipe_out01(void) {
    if ((u32)ScreenWork[0xC / 4] < 2U) {
        ScreenWork[0x14 / 4]++;
    } else {
        ScreenWork[0xC / 4]--;
    }
    Work_move(9);
}

M2C_UNK sdRequestEnableN();
void wipe_out02();
void wipe_out02(void) {
    sdRequestEnableN();
    ScreenWork[0x3] = 0;
    Work_move(9);
}

extern void (*screen_move_jmp__148[])();
void screen_move();
void screen_move(void) {
    if (ScreenWork[0x0] != 0) {
        screen_move_jmp__148[ScreenWork[0x1]]();
    }
}

s32 screen_fade_ck(void) {
    return ScreenWork[3];
}

typedef struct { f32 x, y, z; } WIPE_POS;
extern WIPE_POS wipe_pos_tbl__159[9];
extern s16 wipe_wait_tbl__160[9];
extern s16 wipe_wait_tbl2__161[2][9];
extern u8 model_work[];
static void wipe_screen_mv(PLW *wk) {
    if (wk->unk_023 != 0) {
        switch (wk->routine_0) {
        case 0:
            wk->timer = 0;
            wk->timer2 = 0;
            wk->routine_0++;
            wk->disp_on = 1;
            wk->disp_flags |= 1;
            wk->model_id = 0;
            wk->model = model_work + 0xC0;
            *(WIPE_POS *)&wk->pos3d_x = wipe_pos_tbl__159[7];
            if (wk->unk_020 > 6) {
                wk->routine_0 = 3;
                break;
            }
            wk->unk_054 = (wipe_pos_tbl__159[wk->unk_020].x - wk->pos3d_x) / 5.0f;
            wk->timer = wipe_wait_tbl__160[wk->unk_020];
            wk->timer2 = 5;
            break;
        case 1:
            if (--wk->timer < 0) {
                wk->routine_0++;
            }
            break;
        case 2:
            wk->pos3d_x += wk->unk_054;
            if (--wk->timer2 <= 0) {
                wk->routine_0++;
            }
            break;
        case 3:
            break;
        }
    } else {
        switch (wk->routine_0) {
        case 0:
            wk->timer = 0;
            wk->timer2 = 0;
            wk->routine_0++;
            wk->disp_on = 1;
            wk->disp_flags |= 1;
            wk->model_id = 0;
            wk->model = model_work + 0xC0;
            *(WIPE_POS *)&wk->pos3d_x = wipe_pos_tbl__159[wk->unk_020];
            if (wk->unk_020 > 6) {
                wk->routine_0 = 3;
                break;
            }
            wk->timer = wipe_wait_tbl2__161[0][wk->unk_020] * 2;
            wk->timer2 = (0x18 - wipe_wait_tbl2__161[1][wk->unk_020] * 2) / 2;
            if (wk->unk_020 > 3) {
                wk->unk_054 = (wipe_pos_tbl__159[8].x - wk->pos3d_x) / (f32)wk->timer2;
            } else {
                wk->unk_054 = (wipe_pos_tbl__159[7].x - wk->pos3d_x) / (f32)wk->timer2;
            }
            break;
        case 1:
            if (--wk->timer < 0) {
                wk->routine_0++;
            }
            break;
        case 2:
            wk->pos3d_x += wk->unk_054;
            if (--wk->timer2 <= 0) {
                wk->routine_0++;
            }
            break;
        case 3:
            break;
        }
    }
}
