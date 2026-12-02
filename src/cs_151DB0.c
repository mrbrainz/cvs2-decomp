#include "common.h"
#include "plw.h"
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
void cs_main_menu00();
extern void (*cs_menu_move_jp__432[])();
static void cs_menu_move();
#include "m2c.h"
typedef struct { f32 a, b, c, d; } V4f;
typedef struct { f32 x, y, z; } V3f;
extern V4f op_argb_tbl[];
extern V3f op_p3_tbl[];
extern V3f cs_menu_001_pos[];
s32 joy_ok_ck_sub();

void draw_dm23();
extern void (*cs_main_menu_jmp__66[])();
void MainMenu();
void MainMenu(void) {
    if (CS_SoftResetCheck(1) == 0) {
        cs_main_menu_jmp__66[Sys->unk_000[1]]();
        if (Sys->unk_000[1] != 7) {
            Work_move(5);
            Work_move(3);
            GameTransSet((s32 *) draw_dm23);
        }
    }
}

void cs_main_menu00(void) {
    Sys->unk_000[1] = 1;
    M2C_FIELD(Sys, s16 *, 0x16) = 1;
}

extern s8 result_flag;
extern s8 cursor;
extern CS_OPTION_WORK CS_Option_Work;
void menu_model_set00(void);
void mode_cover_set(void);
s8 mode_enable_sub(s8 dir, s8 cur);
extern s16 lever;
extern s8 mode_nml_tbl[];
extern s8 mode_sec_tbl[];
extern s8 modemax;
extern s8 *modetbl;
void cs_main_menu01(void);
void cs_main_menu01(void) {
    s32 var_a0;
    s8 *var_a1;

    Sys->unk_000[1] = 2;
    M2C_FIELD(Sys, s16 *, 8) = 0x28;
    Sys->unk_000[4] = 0;
    Sys->unk_000[5] = 0;
    M2C_FIELD(Sys, s16 *, 0xA) = 0;
    M2C_FIELD(Sys, s16 *, 0xC) = 0;
    M2C_FIELD(Sys, s16 *, 0xE) = 0;
    M2C_FIELD(Sys, s16 *, 0x10) = 0;
    Sys->unk_03B[0xB] = 0;
    Sys->unk_03B[0x1B] = -1;
    Sys->unk_03B[0x1C] = -1;
    result_flag = 0;
    lever = 0;
    cursor = 0;
    if (CS_Option_Work.unk_00[0xD] != 0) {
        modemax = 8;
        modetbl = mode_sec_tbl;
    } else {
        modemax = 7;
        modetbl = mode_nml_tbl;
    }
    var_a1 = modetbl;
    var_a0 = 0;
    while (var_a0 < modemax) {
        if (Sys->unk_03B[0xB] == *var_a1) {
            break;
        }
        var_a1 += 1;
        var_a0 += 1;
        cursor += 1;
    }
    mode_enable_sub(0, cursor);
    Palette_Init();
    Texture_Init();
    Work_init_all();
    Replay_stop();
    CS_ConfigSet();
    CS_PauseInit();
    nfInit(0);
    LoadReqKill();
    camera_init(4);
    bg_set(0);
    fog_init(0);
    light_set(0);
    load(0x2E);
    load(7);
    sel_item00_set();
    menu_model_set00();
    mode_cover_set();
    screen_fade_set(-1, M2C_FIELD(Sys, s16 *, 8), 0);
}

void cs_main_menu02();
void cs_main_menu02(void) {
    s16 temp_v1;

    temp_v1 = M2C_FIELD(Sys, s16 *, 8) - 1;
    M2C_FIELD(Sys, s16 *, 8) = temp_v1;
    if ((s16) temp_v1 == 0) {
        if (M2C_FIELD(Sys, s16 *, 0x16) != 0) {
            sdStreamStopN();
            CpSnd_stream_play(29);
        }
        Sys->unk_000[1] = 3;
        Sys->unk_000[2] = 0;
    }
}

extern u16 Psw[];
extern s8 menu_up_tbl[];
extern s8 menu_down_tbl[];
extern s8 menu_left_tbl[];
extern s8 menu_right_tbl[];
void dc00_mes_disp(void);
void menu_model_set01(s32 arg0);
static s8 mode_pad_enable_sub(void);
static s8 cs_menu_in_check(void);
void cs_main_menu03(void) {
    s32 sw;
    s32 in;

    Rnd();
    dc00_mes_disp();
    mode_pad_enable_sub();
    Sys->unk_000[4] = 0;
    if (M2C_FIELD(Sys, s16 *, 0xE) == 0) {
        M2C_FIELD(Sys, s16 *, 0x10) = 0;
        sw = ((s16)Psw[0xC] | ((s16)Psw[0x2] | ((s16)Psw[0x8] | (s16)Psw[0x12]))) & 0xF;
        if (sw != 0) {
            M2C_FIELD(Sys, s16 *, 0xE) = 8;
            CpSnd_cm_sd_Req(0x90, 8);
            sw = (u16)sw;
            if (sw & 1) {
                cursor = menu_up_tbl[cursor];
                Sys->unk_000[4] = mode_enable_sub(0, cursor);
            }
            if (sw & 2) {
                cursor = menu_down_tbl[cursor];
                Sys->unk_000[4] = mode_enable_sub(1, cursor);
            }
            if (sw & 4) {
                cursor = menu_left_tbl[cursor];
                Sys->unk_000[4] = mode_enable_sub(2, cursor);
            }
            if (sw & 8) {
                cursor = menu_right_tbl[cursor];
                Sys->unk_000[4] = mode_enable_sub(3, cursor);
            }
        }
        if (joy_cancel_ck() != 0) {
            Sys->unk_000[1] = 5;
            M2C_FIELD(Sys, s16 *, 8) = 0x5A;
            CpSnd_cm_sd_Req(0x93, 8);
            return;
        }
        in = cs_menu_in_check();
        if (in != 0) {
            if (Sys->unk_000[4] != 0) {
                CpSnd_cm_sd_Req(0x94, 8);
                return;
            }
            switch (Sys->unk_03B[0xB]) {
            case 0:
            case 1:
            case 2:
                Sys->unk_000[1] = 4;
                CpSnd_cm_sd_Req(0x92, 8);
                M2C_FIELD(Sys, s16 *, 0xA) = 1;
                Sys->unk_03B[0x13] = 0;
                M2C_FIELD(Sys, s16 *, 0xE) = 0x1E;
                M2C_FIELD(Sys, s16 *, 0x10) = 1;
                menu_model_set01(1);
                return;
            case 5:
                if ((s8)in & 2) {
                    CpSnd_cm_sd_Req(0x94, 8);
                    return;
                }
                Sys->unk_000[1] = 4;
                CpSnd_cm_sd_Req(0x92, 8);
                M2C_FIELD(Sys, s16 *, 0xA) = 1;
                M2C_FIELD(Sys, s16 *, 0xE) = 0x1E;
                M2C_FIELD(Sys, s16 *, 0x10) = 1;
                M2C_FIELD(Sys, s16 *, 0x12) = 0;
                return;
            case 4:
            case 6:
                Sys->unk_000[1] = 4;
                CpSnd_cm_sd_Req(0x92, 8);
                M2C_FIELD(Sys, s16 *, 0xA) = 1;
                M2C_FIELD(Sys, s16 *, 0xE) = 0x1E;
                M2C_FIELD(Sys, s16 *, 0x10) = 1;
                M2C_FIELD(Sys, s16 *, 0x12) = 1;
                return;
            default:
                CpSnd_cm_sd_Req(0x92, 8);
                Sys->unk_000[1] = 6;
                M2C_FIELD(Sys, s16 *, 8) = 0x3C;
                Sys->unk_000[0x2D] = in;
                return;
            }
        }
    } else {
        M2C_FIELD(Sys, s16 *, 0xE) -= 1;
    }
}

static s8 mode_pad_enable_sub(void);
static s8 cs_menu_in_check(void);
s32 joy_cancel_ck();
typedef struct { f32 x, y, z; } WinV3;
typedef struct { f32 x, y; } WinV2;
M2C_UNK spr_window_set(WinV3 *, WinV2);
void cs_main_menu31(void);
void cs_main_menu31(void) {
    s32 moved;
    u16 sw;
    s8 in;
    WinV3 pos;
    WinV2 size;

    Rnd();
    dc00_mes_disp();
    if (mode_pad_enable_sub()) {
        Sys->unk_000[1] = 3;
        M2C_FIELD(Sys, s16 *, 0xE) = 0x1E;
        M2C_FIELD(Sys, s16 *, 0xA) = 0;
        return;
    }
    moved = 0;
    Sys->unk_000[4] = 0;
    sw = (s16)Psw[0xC] | ((s16)Psw[0x2] | ((s16)Psw[0x8] | (s16)Psw[0x12]));
    if (M2C_FIELD(Sys, s16 *, 0xE) == 0) {
        M2C_FIELD(Sys, s16 *, 0x10) = 1;
        if (joy_cancel_ck() != 0) {
            Sys->unk_000[1] = 3;
            switch (Sys->unk_03B[0xB]) {
            case 5:
            case 6:
            case 4:
                M2C_FIELD(Sys, s16 *, 0xE) = 0;
                break;
            default:
                M2C_FIELD(Sys, s16 *, 0xE) = 0x1E;
                break;
            }
            M2C_FIELD(Sys, s16 *, 0xA) = 0;
            CpSnd_cm_sd_Req(0x93, 8);
            return;
        }
        switch (Sys->unk_03B[0xB]) {
        case 0:
        case 2:
            if (sw & 3) {
                M2C_FIELD(Sys, s16 *, 0xE) = 8;
                CpSnd_cm_sd_Req(0x90, 8);
                if (sw & 1) {
                    Sys->unk_03B[0x13]--;
                }
                if (sw & 2) {
                    Sys->unk_03B[0x13]++;
                }
                moved = 1;
                Sys->unk_03B[0x13] = (Sys->unk_03B[0x13] + 3) % 3;
            }
            break;
        case 1:
            if (sw & 3) {
                M2C_FIELD(Sys, s16 *, 0xE) = 8;
                CpSnd_cm_sd_Req(0x90, 8);
                if (sw & 1) {
                    Sys->unk_03B[0x13]--;
                }
                if (sw & 2) {
                    Sys->unk_03B[0x13]++;
                }
                moved = 1;
                Sys->unk_03B[0x13] &= 1;
            }
            break;
        case 5:
            if (sw & 0xC) {
                M2C_FIELD(Sys, s16 *, 0xE) = 8;
                CpSnd_cm_sd_Req(0x90, 8);
                if (sw & 4) {
                    M2C_FIELD(Sys, s16 *, 0x12)--;
                }
                if (sw & 8) {
                    M2C_FIELD(Sys, s16 *, 0x12)++;
                }
                moved = 1;
                M2C_FIELD(Sys, s16 *, 0x12) &= 1;
            }
            break;
        }
        if (moved == 0) {
            in = cs_menu_in_check();
            if (in != 0) {
                if (Sys->unk_03B[0xB] == 5) {
                    Sys->unk_000[0x2D] = 1;
                    CpSnd_cm_sd_Req(0x92, 8);
                    if (M2C_FIELD(Sys, s16 *, 0x12) != 0) {
                        Sys->unk_000[1] = 6;
                        M2C_FIELD(Sys, s16 *, 8) = 0x3C;
                    } else {
                        Sys->unk_000[1] = 8;
                        M2C_FIELD(Sys, s16 *, 8) = 0x1F;
                        screen_fade_set(-1, 0x1E, 1);
                    }
                } else {
                    CpSnd_cm_sd_Req(0x92, 8);
                    Sys->unk_000[1] = 6;
                    M2C_FIELD(Sys, s16 *, 8) = 0x3C;
                    Sys->unk_000[0x2D] = in;
                }
            }
        }
    } else {
        M2C_FIELD(Sys, s16 *, 0xE)--;
    }
    switch (Sys->unk_03B[0xB]) {
    case 5:
    case 6:
    case 4:
        pos.x = 95.0f;
        pos.y = 105.0f;
        pos.z = 9.7f;
        size.x = 315.0f;
        size.y = 210.0f;
        spr_window_set(&pos, size);
        break;
    }
}

void cs_main_menu04();
void cs_main_menu04(void) {
    s16 temp_v1;

    if (M2C_FIELD(Sys, s16 *, 8) == 0x1F) {
        screen_fade_set(-1, 0x1E, 1);
        sdStreamFadeOutN(0x3C);
    }
    temp_v1 = M2C_FIELD(Sys, s16 *, 8) - 1;
    M2C_FIELD(Sys, s16 *, 8) = temp_v1;
    if ((s16) temp_v1 == 0) {
        Sys->unk_030 = 0x40;
        Sys->unk_000[0] = 1;
        Sys->unk_000[7] = 0;
        Sys->unk_000[6] = 0;
        Sys->unk_000[5] = 0;
        Sys->unk_000[4] = 0;
        Sys->unk_000[3] = 0;
        Sys->unk_000[2] = 0;
        Sys->unk_000[1] = 0;
        M2C_FIELD(Sys, s16 *, 0x16) = 0;
        M2C_FIELD(Sys, s16 *, 0x14) = 0;
        M2C_FIELD(Sys, s16 *, 0x12) = 0;
        M2C_FIELD(Sys, s16 *, 0x10) = 0;
        M2C_FIELD(Sys, s16 *, 0xE) = 0;
        M2C_FIELD(Sys, s16 *, 0xC) = 0;
        M2C_FIELD(Sys, s16 *, 0xA) = 0;
        M2C_FIELD(Sys, s16 *, 8) = 0;
        Sys->unk_000[0x27] = 5;
    }
}

extern SYS SystemWork;
M2C_UNK CS_GameConfigSet();
M2C_UNK GameEntrance();
M2C_UNK TrainingInit();
M2C_UNK to_game_init(PLW *);
void cs_main_menu05(void);
void cs_main_menu05(void) {
    s16 temp_v1_2;
    s8 temp_a0;
    s8 temp_a0_2;
    s8 temp_v1;
    s8 temp_v1_3;

    if (M2C_FIELD(Sys, s16 *, 8) == 0x1F) {
        screen_fade_set(-1, 0x1E, 1);
        temp_v1 = Sys->unk_03B[0xB];
        if (temp_v1 != 0) {
            if ((u32) (temp_v1 - 1) < 3U) {
                goto block_4;
            }
        } else {
block_4:
            sdStreamFadeOutN(0x3C);
        }
    }
    temp_v1_2 = M2C_FIELD(Sys, s16 *, 8) - 1;
    M2C_FIELD(Sys, s16 *, 8) = temp_v1_2;
    if ((s16) temp_v1_2 == 0) {
        Sys->unk_000[1] = 7;
        Sys->unk_000[7] = 0;
        Sys->unk_000[6] = 0;
        Sys->unk_000[5] = 0;
        Sys->unk_000[4] = 0;
        Sys->unk_000[3] = 0;
        Sys->unk_000[2] = 0;
        M2C_FIELD(Sys, s16 *, 0x16) = 0;
        Sys->unk_000[0x2C] = Sys->unk_000[0x2D];
        memset((s32) &SystemWork.unk_03B[0xC5], 0, 0x100);
        temp_v1_3 = Sys->unk_03B[0xB];
        switch (temp_v1_3) {
        case 0:
            temp_a0 = Sys->unk_03B[0x13];
            if (temp_a0 == 1) {
                Sys->unk_03B[0x13] = 2;
            } else if (temp_a0 == 2) {
                Sys->unk_03B[0x13] = 1;
            }
            GameEntrance(Sys->unk_000[0x2D]);
            return;
        case 1:
            Sys->unk_03B[4] = 1;
            Sys->unk_03B[3] = 0;
            GameEntrance(Sys->unk_000[0x2D]);
            return;
        case 2:
            temp_a0_2 = Sys->unk_03B[0x13];
            if (temp_a0_2 == 1) {
                Sys->unk_03B[0x13] = 2;
            } else if (temp_a0_2 == 2) {
                Sys->unk_03B[0x13] = 1;
            }
            Sys->unk_03B[4] = 1;
            Sys->unk_033[3] = 1;
            Sys->unk_03B[3] = 0;
            sdStreamStopN();
            GameEntrance(3);
            return;
        case 3:
            TrainingInit();
            Sys->unk_03B[4] = 1;
            Sys->unk_03B[3] = 0;
            Sys->unk_033[6] = 3;
            Sys->unk_03B[0x13] = 0;
            GameEntrance(Sys->unk_000[0x2D]);
            return;
        case 6:
            CS_GameConfigSet();
            Player_work_init(0);
            Player_work_init(1);
            to_game_init(player_work);
            to_game_init(&player_work[1]);
            return;
        case 5:
            Sys->unk_03B[0x1A] = 0;
            break;
        case 8:
        default:
            break;
        }
    }
}

M2C_UNK ColorEditModeMain();
void cs_main_menu06(void);
void cs_main_menu06(void) {
    s8 temp_v1;

    temp_v1 = Sys->unk_03B[0xB];
    switch (temp_v1) {
    case 7:
        ReplayModeMain();
        break;
    case 6:
        ColorEditModeMain();
        break;
    case 4:
        GrooveEditMain();
        break;
    case 5:
        NetworkModeMain();
        break;
    case 8:
        OptionModeMain();
        break;
    case 0:
    case 1:
    case 2:
    case 3:
    default:
        break;
    }
}

void cs_main_menu08();
void cs_main_menu08(void) {
    M2C_FIELD(Sys, s16 *, 8) = (s16) (M2C_FIELD(Sys, s16 *, 8) - 1);
    if (M2C_FIELD(Sys, s16 *, 8) <= 0) {
        Sys->unk_000[1] = 9;
        memory_card_move_init();
    }
}

s32 memory_card_move(M2C_UNK);
void cs_main_menu09();
void cs_main_menu09(void) {
    if (memory_card_move(1) != 0) {
        Sys->unk_000[1] = 6;
        M2C_FIELD(Sys, s16 *, 8) = 2;
    }
}

extern s8 CS_PadInfo[];
extern s8 enable_mode_tbl[];
extern s8 *mode_udlr_tbl[];
s8 mode_enable_sub(s8 dir, s8 cur) {
    s8 i;
    s8 org;
    s8 *row;
    s8 k;
    s8 j;
    s8 *p;

    if (cur == 2) {
        if (CS_PadInfo[0] == 0 || CS_PadInfo[4] == 0) {
            cur = 1;
        }
    }
    org = cur;
    for (i = 0; i < modemax; i++) {
        if (cur == modetbl[i]) {
            goto found;
        }
    }
    for (k = j = 0; enable_mode_tbl[k] != -1;) {
        if (enable_mode_tbl[k] == cur) {
            j++;
            k = 0;
            cur = (row = mode_udlr_tbl[dir])[cur];
            if (j >= 3) {
                cur = org;
                break;
            }
        } else {
            k++;
        }
    }
    if (cur == 2) {
        if (CS_PadInfo[0] == 0 || CS_PadInfo[4] == 0) {
            cur = 1;
        }
    }
    for (j = 0; j < 3; j++) {
        for (i = 0, p = modetbl; i < modemax; i++, p++) {
            if (cur == *p) {
                goto found;
            }
        }
        cur = mode_udlr_tbl[dir][cur];
    }
    cur = *modetbl;
found:
    Sys->unk_03B[0xB] = cur;
    cursor = cur;
    return 0;
}

extern s8 CS_PadInfo[];
extern s8 cursor;
static s8 mode_pad_enable_sub(void) {
    if (Sys->unk_03B[0xB] == 2) {
        if (CS_PadInfo[0] == 0 || CS_PadInfo[4] == 0) {
            Sys->unk_03B[0xB] = 1;
            cursor = 1;
            M2C_FIELD(Sys, s16 *, 0xA) = 0;
            return 1;
        }
    }
    return 0;
}

s32 joy_ok_ck_each(s32 arg0);
s32 joy_ok_ck_each(s32 arg0);
extern u16 Psw[];
static s8 cs_menu_in_check(void) {
    s8 var_s0 = 0;

    if (joy_ok_ck_each(0) != 0 || (Psw[0x2] & 0x8000)) {
        var_s0 += 1;
    } else if (joy_ok_ck_each(1) != 0 || (Psw[0xc] & 0x8000)) {
        var_s0 += 2;
    }
    return var_s0;
}

extern u8 model_work[];
void *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);
void mode_cover_set(void) {
    void *wk;
    s8 *p;

    if (CS_Option_Work.unk_00[0xD] == 0) {
        wk = Pull_work(0, 3, 0);
        if (wk == 0) {
            return;
        }
        *(void (**)())((u8 *)wk + 0x10) = cs_menu_move;
        *(s8 *)((u8 *)wk + 2) = 0;
        *(s32 *)((u8 *)wk + 0x90) = 2;
        *(s16 *)((u8 *)wk + 0x88) = *(s16 *)((u8 *)wk + 0x90);
        *(u8 **)((u8 *)wk + 0x2C) = model_work + 0x40;
        *(s8 *)((u8 *)wk + 0x23) = 0;
        *(s8 *)((u8 *)wk + 0x21) = 4;
        *(V3f *)((u8 *)wk + 0x30) = cs_menu_001_pos[4];
        *(s32 *)((u8 *)wk + 0x38) = 0xC295FAE1;
        *(V3f *)((u8 *)wk + 0x7C) = op_p3_tbl[1];
        *(V4f *)((u8 *)wk + 0x60) = op_argb_tbl[0];
        *(V3f *)((u8 *)wk + 0x48) = op_p3_tbl[1];
        *(s32 *)((u8 *)wk + 0x28) = 1;
    }
    for (p = enable_mode_tbl; *p != -1; p++) {
        if (*p == 5) {
            continue;
        }
        wk = Pull_work(0, 3, 0);
        if (wk == 0) {
            return;
        }
        *(void (**)())((u8 *)wk + 0x10) = cs_menu_move;
        *(s8 *)((u8 *)wk + 2) = 0;
        *(s32 *)((u8 *)wk + 0x90) = 2;
        *(s16 *)((u8 *)wk + 0x88) = *(s16 *)((u8 *)wk + 0x90);
        *(u8 **)((u8 *)wk + 0x2C) = model_work + 0x40;
        *(s8 *)((u8 *)wk + 0x23) = 0;
        *(s8 *)((u8 *)wk + 0x21) = *p;
        *(V3f *)((u8 *)wk + 0x30) = cs_menu_001_pos[*p];
        *(s32 *)((u8 *)wk + 0x38) = 0xC295FAE1;
        *(V3f *)((u8 *)wk + 0x7C) = op_p3_tbl[1];
        *(V4f *)((u8 *)wk + 0x60) = op_argb_tbl[0];
        *(V3f *)((u8 *)wk + 0x48) = op_p3_tbl[1];
        *(s32 *)((u8 *)wk + 0x28) = 1;
    }
    wk = Pull_work(0, 3, 0);
    if (wk == 0) {
        return;
    }
    *(void (**)())((u8 *)wk + 0x10) = cs_menu_move;
    *(s8 *)((u8 *)wk + 2) = 0;
    *(s32 *)((u8 *)wk + 0x90) = 0xD;
    *(s16 *)((u8 *)wk + 0x88) = *(s16 *)((u8 *)wk + 0x90);
    *(u8 **)((u8 *)wk + 0x2C) = model_work + 0x40;
    *(s8 *)((u8 *)wk + 0x23) = 0;
    *(s8 *)((u8 *)wk + 0x21) = 5;
    *(V3f *)((u8 *)wk + 0x30) = cs_menu_001_pos[5];
    *(s32 *)((u8 *)wk + 0x38) = 0xC295FAE1;
    *(V3f *)((u8 *)wk + 0x7C) = op_p3_tbl[1];
    *(V4f *)((u8 *)wk + 0x60) = op_argb_tbl[0];
    *(V3f *)((u8 *)wk + 0x48) = op_p3_tbl[1];
    *(s32 *)((u8 *)wk + 0x28) = 1;
}

s32 joy_ok_ck_sub(void) {
    return 0x10;
}

extern u16 Psw[];
s32 joy_ok_ck_each(s32 arg0) {
    return (*(Psw + 2 + ((s8)arg0 * 0xA)) & (joy_ok_ck_sub() & 0xFFFF)) != 0;
}

s32 joy_ok_ck();
s32 joy_ok_ck(void) {
    if (joy_ok_ck_each(0) == 0) {
        if (joy_ok_ck_each(1) == 0) {
            return 0;
        }
    }
    return 1;
}

extern u16 Psw[];
s32 joy_cancel_ck_each(s8 arg0);
s32 joy_cancel_ck_each(s8 arg0) {
    return (Psw[arg0 * 10 + 2] & 0x20) != 0;
}

s32 joy_cancel_ck_each(s8 arg0);
s32 joy_cancel_ck(void) {
    if (joy_cancel_ck_each(0) == 0) {
        if (joy_cancel_ck_each(1) == 0) {
            return 0;
        }
    }
    return 1;
}

void demo_exit_sub();
void demo_exit_sub(void) {
    Sys->unk_030 = -0x80;
    Sys->unk_000[0] = 3;
    Sys->unk_000[1] = 1;
    Sys->unk_000[7] = 0;
    Sys->unk_000[6] = 0;
    Sys->unk_000[5] = 0;
    Sys->unk_000[4] = 0;
    Sys->unk_000[3] = 0;
    Sys->unk_000[2] = 0;
    M2C_FIELD(Sys, s16 *, 0x16) = 0;
    M2C_FIELD(Sys, s16 *, 0x14) = 0;
    M2C_FIELD(Sys, s16 *, 0x12) = 0;
    M2C_FIELD(Sys, s16 *, 0x10) = 0;
    M2C_FIELD(Sys, s16 *, 0xE) = 0;
    M2C_FIELD(Sys, s16 *, 0xC) = 0;
    M2C_FIELD(Sys, s16 *, 0xA) = 0;
    M2C_FIELD(Sys, s16 *, 8) = 0;
}

static void cs_menu_move(void *arg0) {
    cs_menu_move_jp__432[M2C_FIELD(arg0, s8 *, 0x23)]();
}

void cs_menu_000(PLW *wk);
void cs_menu_000(PLW *wk) {
    s8 temp_v1;

    temp_v1 = wk->routine_0;
    switch (temp_v1) {                              /* irregular */
    case 0:
        wk->routine_0 = temp_v1 + 1;
        M2C_FIELD(wk, s8 *, 2) = 1;
        M2C_FIELD(wk, s32 *, 0x28) = (s32) (M2C_FIELD(wk, s32 *, 0x28) | 0x400);
        /* fallthrough */
    case 1:
        if (M2C_FIELD(Sys, s16 *, 0x10) != 0) {
            *(V4f *)((u8 *)wk + 0x60) = op_argb_tbl[5];
        } else {
            *(V4f *)((u8 *)wk + 0x60) = op_argb_tbl[0];
        }
        break;
    }
}

extern V3f cs_menu_001_pos[];
extern V3f cs_menu_001_pos2[];
static void lozenge_reset();
static void lozenge_sub();
void cs_menu_001(PLW *wk);
void cs_menu_001(PLW *wk) {
    s8 step;
    f32 d, a;

    step = wk->routine_0;
    switch (step) {
    case 0:
        wk->routine_0++;
        M2C_FIELD(wk, s8 *, 2) = 1;
        M2C_FIELD(wk, s32 *, 0x28) |= 0x410;
        lozenge_reset(wk);
        /* fallthrough */
    case 1:
        if (M2C_FIELD(Sys, s16 *, 0xA) != 0) {
            switch (Sys->unk_03B[0xB]) {
            case 0:
            case 1:
            case 2:
                wk->routine_0++;
                *(V3f *)((u8 *)wk + 0x30) = cs_menu_001_pos2[0];
                M2C_FIELD(wk, f32 *, 0x48) = 1.0f;
                M2C_FIELD(wk, f32 *, 0x4C) = 0.0f;
                M2C_FIELD(wk, s16 *, 0x1C) = 30;
                M2C_FIELD(wk, f32 *, 0x74) = 1.0f / M2C_FIELD(wk, s16 *, 0x1C);
                break;
            case 4:
            case 5:
            case 6:
                wk->routine_0 = 5;
                M2C_FIELD(wk, f32 *, 0x4C) = 1.0f;
                lozenge_reset(wk);
                *(V3f *)((u8 *)wk + 0x30) = cs_menu_001_pos[Sys->unk_03B[0xB]];
                break;
            }
        } else {
            *(V3f *)((u8 *)wk + 0x30) = cs_menu_001_pos[Sys->unk_03B[0xB]];
            M2C_FIELD(wk, s8 *, 0x21) = Sys->unk_03B[0xB];
            lozenge_sub(wk);
        }
        break;
    case 2:
        M2C_FIELD(wk, s16 *, 0x1C)--;
        if (M2C_FIELD(wk, s16 *, 0x1C) < 0) {
            wk->routine_0++;
            M2C_FIELD(wk, f32 *, 0x4C) = 1.0f;
        } else {
            a = M2C_FIELD(wk, f32 *, 0x4C); d = M2C_FIELD(wk, f32 *, 0x74); M2C_FIELD(wk, f32 *, 0x4C) = a + d;
        }
        break;
    case 3:
        if (M2C_FIELD(Sys, s16 *, 0xA) == 0) {
            wk->routine_0 = step + 1;
            M2C_FIELD(wk, s16 *, 0x1C) = 30;
        } else {
            lozenge_sub(wk);
        }
        break;
    case 4:
        M2C_FIELD(wk, s16 *, 0x1C)--;
        if (M2C_FIELD(wk, s16 *, 0x1C) < 0) {
            wk->routine_0 = 1;
            M2C_FIELD(wk, f32 *, 0x4C) = 1.0f;
            lozenge_reset(wk);
            *(V3f *)((u8 *)wk + 0x30) = cs_menu_001_pos[Sys->unk_03B[0xB]];
        } else {
            a = M2C_FIELD(wk, f32 *, 0x4C); M2C_FIELD(wk, f32 *, 0x4C) = a - M2C_FIELD(wk, f32 *, 0x74);
        }
        break;
    case 5:
        if (M2C_FIELD(Sys, s16 *, 0xA) == 0) {
            wk->routine_0 = 1;
        }
        break;
    }
}

static void lozenge_reset();
static void lozenge_reset(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x1E) = 0x3C;
    M2C_FIELD(arg0, s32 *, 0x64) = 0;
    M2C_FIELD(arg0, s32 *, 0x68) = 0;
    M2C_FIELD(arg0, s32 *, 0x6C) = 0;
    M2C_FIELD(arg0, s32 *, 0x48) = 0x3F800000;
    M2C_FIELD(arg0, s32 *, 0x4C) = 0x3F800000;
    M2C_FIELD(arg0, s32 *, 0x50) = 0x3F800000;
    M2C_FIELD(arg0, f32 *, 0x54) = (f32) (0.15f / (f32) M2C_FIELD(arg0, s16 *, 0x1E));
    M2C_FIELD(arg0, f32 *, 0x5C) = (f32) (1.0f / (f32) M2C_FIELD(arg0, s16 *, 0x1E));
}

static void lozenge_sub();
static void lozenge_sub(void *arg0) {
    f32 temp_f0;
    f32 temp_f0_2;

    M2C_FIELD(arg0, s16 *, 0x1E) = (s16) (M2C_FIELD(arg0, s16 *, 0x1E) - 1);
    if (M2C_FIELD(arg0, s16 *, 0x1E) <= 0) {
        ((struct { s8 p[0x1e]; s16 v; } *)arg0)->v = 0x3C;
        M2C_FIELD(arg0, f32 *, 0x54) = (f32) -M2C_FIELD(arg0, f32 *, 0x54);
        M2C_FIELD(arg0, f32 *, 0x5C) = (f32) -M2C_FIELD(arg0, f32 *, 0x5C);
        return;
    }
    if (M2C_FIELD(arg0, s8 *, 4) < 2) {
        temp_f0 = M2C_FIELD(arg0, f32 *, 0x48) + M2C_FIELD(arg0, f32 *, 0x54);
        M2C_FIELD(arg0, f32 *, 0x48) = temp_f0;
        M2C_FIELD(arg0, f32 *, 0x4C) = temp_f0;
    }
    temp_f0_2 = M2C_FIELD(arg0, f32 *, 0x64) + M2C_FIELD(arg0, f32 *, 0x5C);
    M2C_FIELD(arg0, f32 *, 0x64) = temp_f0_2;
    M2C_FIELD(arg0, f32 *, 0x6C) = temp_f0_2;
    M2C_FIELD(arg0, f32 *, 0x68) = temp_f0_2;
}

void cs_menu_002(PLW *wk);
void cs_menu_002(PLW *wk) {
    s8 temp_v1;
    PLW *temp_a2;

    temp_v1 = wk->routine_0;
    temp_a2 = wk->owner;
    switch (temp_v1) {                              /* irregular */
    case 0:
        wk->routine_0 = temp_v1 + 1;
        M2C_FIELD(wk, s8 *, 2) = 1;
        M2C_FIELD(wk, s32 *, 0x38) = 0xC295F0A4;
        M2C_FIELD(wk, s32 *, 0x28) = (s32) (M2C_FIELD(wk, s32 *, 0x28) | 0x410);
        /* fallthrough */
    case 1:
        *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_a2 + 0x60);
        M2C_FIELD(wk, f32 *, 0x30) = (f32) M2C_FIELD(temp_a2, f32 *, 0x30);
        M2C_FIELD(wk, f32 *, 0x34) = (f32) M2C_FIELD(temp_a2, f32 *, 0x34);
        M2C_FIELD(wk, f32 *, 0x48) = (f32) M2C_FIELD(temp_a2, f32 *, 0x48);
        M2C_FIELD(wk, f32 *, 0x4C) = (f32) M2C_FIELD(temp_a2, f32 *, 0x4C);
        break;
    }
}

void cs_menu_003(PLW *wk);
void cs_menu_003(PLW *wk) {
    s8 temp_v1;
    PLW *temp_a2;

    temp_v1 = wk->routine_0;
    temp_a2 = wk->owner;
    switch (temp_v1) {                              /* irregular */
    case 0:
        wk->routine_0 = temp_v1 + 1;
        M2C_FIELD(wk, s8 *, 2) = 1;
        M2C_FIELD(wk, s32 *, 0x38) = 0xC295EB85;
        M2C_FIELD(wk, s32 *, 0x28) = (s32) (M2C_FIELD(wk, s32 *, 0x28) | 0x10);
        /* fallthrough */
    case 1:
        *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_a2 + 0x60);
        M2C_FIELD(wk, f32 *, 0x30) = (f32) M2C_FIELD(temp_a2, f32 *, 0x30);
        M2C_FIELD(wk, f32 *, 0x34) = (f32) M2C_FIELD(temp_a2, f32 *, 0x34);
        M2C_FIELD(wk, f32 *, 0x48) = (f32) M2C_FIELD(temp_a2, f32 *, 0x48);
        M2C_FIELD(wk, f32 *, 0x4C) = (f32) M2C_FIELD(temp_a2, f32 *, 0x4C);
        break;
    }
}

void cs_menu_004(PLW *wk);
void cs_menu_004(PLW *wk);
void cs_menu_004(PLW *wk) {
    s8 temp_a1;
    PLW *temp_v1;
    s8 mode;
    s16 q;

    temp_a1 = wk->routine_0;
    temp_v1 = wk->owner;
    switch (temp_a1) {                              /* irregular */
    case 0:
        wk->routine_0 = temp_a1 + 1;
        M2C_FIELD(wk, s8 *, 2) = 1;
        M2C_FIELD(wk, s32 *, 0x38) = 0xC295E666;
        M2C_FIELD(wk, s32 *, 0x28) = (s32) (M2C_FIELD(wk, s32 *, 0x28) | 0x4010);
        /* fallthrough */
    case 1:
        M2C_FIELD(wk, f32 *, 0x30) = M2C_FIELD(temp_v1, f32 *, 0x30);
        M2C_FIELD(wk, f32 *, 0x34) = M2C_FIELD(temp_v1, f32 *, 0x34);
        mode = Sys->unk_03B[0xB];
        q = Sys->unk_03B[0xB] / 3;
        M2C_FIELD(wk, f32 *, 0x100) = 85.0f * (s16)(mode % 3) / 256.0f;
        M2C_FIELD(wk, f32 *, 0x104) = 55.0f * q / 256.0f;
        if (temp_v1->routine_0 < 2) {
            *(V3f *)((u8 *)wk + 0x48) = op_p3_tbl[1];
        } else {
            M2C_FIELD(wk, f32 *, 0x48) = M2C_FIELD(temp_v1, f32 *, 0x48);
            M2C_FIELD(wk, f32 *, 0x4C) = M2C_FIELD(temp_v1, f32 *, 0x4C);
        }
        break;
    }
}

void dm09_dist_calc();
void dm09_sp_calc_ss();
void dm09_sp_calc_as();
void dm09_pos_add();
void Push_work();
void cs_menu_005(PLW *wk);
void cs_menu_005(PLW *wk);
void cs_menu_005(PLW *wk) {
    f32 d0[4];
    f32 d1[4];
    s8 step;

    step = wk->routine_0;
    switch (step) {
    case 0:
        wk->routine_0++;
        wk->disp_on = 1;
        wk->disp_flags |= 0x20;
        wk->alpha = 1.0f;
        *(V3f *)(&wk->unk_070) = *(V3f *)((u8 *)wk + 0x30);
        wk->unk_070 = 0.0f;
        wk->timer = 30;
        dm09_dist_calc(d0, &wk->pos3d_x, &wk->unk_070);
        dm09_sp_calc_ss(d0, &wk->unk_054, (u8 *)wk + 0x70, wk->timer);
        if (M2C_FIELD(Sys, s8 *, 0x4E) != M2C_FIELD(wk, u8 *, 0x21)) {
            wk->color_r = 0.5f;
            wk->alpha = 1.0f;
        }
        /* fallthrough */
    case 1:
        wk->timer--;
        if (wk->timer < 0) {
            wk->routine_0++;
            wk->timer = 30;
            wk->unk_070 = 1.0f / wk->timer;
            break;
        }
        dm09_pos_add(&wk->pos3d_x, &wk->unk_054, &wk->unk_070);
        break;
    case 2:
        if (M2C_FIELD(Sys, s16 *, 0xA) == 0) {
            wk->routine_0 = step + 1;
            *(V3f *)(&wk->unk_070) = *(V3f *)((u8 *)wk + 0x30);
            wk->unk_070 = 150.0f;
            wk->timer = 30;
            dm09_dist_calc(d1, &wk->pos3d_x, &wk->unk_070);
            dm09_sp_calc_as(d1, &wk->unk_054, (u8 *)wk + 0x70, wk->timer);
            break;
        }
        if (M2C_FIELD(Sys, s8 *, 0x4E) == M2C_FIELD(wk, u8 *, 0x21)) {
            if (wk->routine_1 == 0) {
                wk->routine_1++;
                wk->color_r = 1.0f;
                wk->alpha = 1.0f;
                wk->timer = 30;
                wk->unk_070 = -1.0f / wk->timer;
            }
            wk->timer--;
            if (wk->timer <= 0) {
                wk->timer = 30;
                wk->unk_070 = -wk->unk_070;
                break;
            }
            wk->alpha = wk->alpha + wk->unk_070;
            break;
        }
        wk->routine_1 = 0;
        wk->color_r = 0.5f;
        wk->alpha = 1.0f;
        break;
    case 3:
        wk->timer--;
        if (wk->timer < 0) {
            wk->routine_0++;
            wk->disp_on = 0;
            break;
        }
        dm09_pos_add(&wk->pos3d_x, &wk->unk_054, &wk->unk_070);
        break;
    case 4:
        wk->routine_0 = step + 1;
        break;
    case 5:
        Push_work(wk);
        break;
    }
}

void cs_menu_006(PLW *wk);
void cs_menu_006(PLW *wk);
void cs_menu_006(PLW *wk) {
    s8 temp_a2;
    PLW *temp_a3;

    temp_a2 = wk->routine_0;
    temp_a3 = wk->owner;
    switch (temp_a2) {                              /* irregular */
    case 0:
        wk->routine_0 = temp_a2 + 1;
        M2C_FIELD(wk, s8 *, 2) = 1;
        M2C_FIELD(wk, s32 *, 0x28) |= 0x400;
        /* fallthrough */
    case 1:
        if (temp_a3->routine_0 >= 4) {
            wk->routine_0++;
            M2C_FIELD(wk, s8 *, 2) = 0;
            break;
        }
        M2C_FIELD(wk, f32 *, 0x30) = M2C_FIELD(temp_a3, f32 *, 0x30);
        if (M2C_FIELD(Sys, s8 *, 0x4E) == M2C_FIELD(wk, u8 *, 0x21)) {
            *(V4f *)((u8 *)wk + 0x60) = op_argb_tbl[0];
            break;
        }
        M2C_FIELD(wk, s32 *, 0x6C) = 0x3F19999A;
        M2C_FIELD(wk, s32 *, 0x68) = 0x3F19999A;
        M2C_FIELD(wk, s32 *, 0x64) = 0x3F19999A;
        break;
    case 2:
        Push_work(wk);
        break;
    }
}

void cs_menu_007(PLW *wk) {
    s8 temp_v1;

    temp_v1 = wk->routine_0;
    switch (temp_v1) {
    case 0:
        wk->routine_0 = temp_v1 + 1;
        M2C_FIELD(wk, s8 *, 2) = 0;
        M2C_FIELD(wk, s32 *, 0x28) = M2C_FIELD(wk, s32 *, 0x28) | 0x400;
        *(V3f *)((u8 *)wk + 0x30) = cs_menu_001_pos[(u8) wk->unk_021];
        M2C_FIELD(wk, f32 *, 0x38) = -74.99f;
        /* fallthrough */
    case 1:
        if (M2C_FIELD(Sys, s16 *, 0x10) != 0) {
            *(V4f *)((u8 *)wk + 0x60) = op_argb_tbl[5];
        } else {
            *(V4f *)((u8 *)wk + 0x60) = op_argb_tbl[0];
        }
        if (M2C_FIELD(wk, s8 *, 0x20) != 0) {
            if (CS_PadInfo[0] == 0) {
                M2C_FIELD(wk, s8 *, 2) = 1;
            } else {
                M2C_FIELD(wk, s8 *, 2) = 0;
            }
        } else {
            if (CS_PadInfo[0] == 0 || CS_PadInfo[4] == 0) {
                M2C_FIELD(wk, s8 *, 2) = 1;
            } else {
                M2C_FIELD(wk, s8 *, 2) = 0;
            }
        }
        break;
    case 2:
        break;
    }
}

typedef struct { s8 state; s8 model; s8 kind; u8 id; s8 pos; } MenuModel;
extern MenuModel menu_model_set00_tbl[3];
extern V3f cs_menu_pos[];
void menu_model_set00(void) {
    s32 i;
    MenuModel *tbl;
    void *wk;
    u8 *parent;

    tbl = menu_model_set00_tbl;
    for (i = 0; i < sizeof(menu_model_set00_tbl) / sizeof(menu_model_set00_tbl[0]); i++) {
        wk = Pull_work(0, 3, 0);
        if (wk == 0) {
            return;
        }
        *(void (**)())((u8 *)wk + 0x10) = cs_menu_move;
        *(s8 *)((u8 *)wk + 2) = 0;
        *(s32 *)((u8 *)wk + 0x90) = tbl->model;
        *(s16 *)((u8 *)wk + 0x88) = *(s16 *)((u8 *)wk + 0x90);
        *(u8 **)((u8 *)wk + 0x2C) = model_work + 0x40;
        *(s8 *)((u8 *)wk + 0x23) = tbl->state;
        *(s8 *)((u8 *)wk + 0x20) = tbl->kind;
        *(u8 *)((u8 *)wk + 0x21) = tbl->id;
        *(V3f *)((u8 *)wk + 0x30) = cs_menu_pos[tbl->pos];
        *(V3f *)((u8 *)wk + 0x7C) = op_p3_tbl[1];
        *(V4f *)((u8 *)wk + 0x60) = op_argb_tbl[0];
        *(s32 *)((u8 *)wk + 0x28) |= 1;
        *(s16 *)((u8 *)wk + 0x1C) = 0;
        *(s16 *)((u8 *)wk + 0x1E) = 0;
        *(s8 *)((u8 *)wk + 0x22) = 0;
        tbl++;
    }
    if ((parent = Pull_work(0, 3, 0)) == 0) {
        return;
    }
    *(void (**)())((u8 *)parent + 0x10) = cs_menu_move;
    *(s8 *)((u8 *)parent + 2) = 0;
    *(s32 *)((u8 *)parent + 0x90) = 3;
    *(s16 *)((u8 *)parent + 0x88) = *(s16 *)((u8 *)parent + 0x90);
    *(u8 **)((u8 *)parent + 0x2C) = model_work + 0x40;
    *(s8 *)((u8 *)parent + 0x23) = 1;
    *(s8 *)((u8 *)parent + 0x20) = 0;
    *(s8 *)((u8 *)parent + 0x21) = 0;
    *(V3f *)((u8 *)parent + 0x30) = cs_menu_001_pos[Sys->unk_03B[0xB]];
    *(V3f *)((u8 *)parent + 0x7C) = op_p3_tbl[1];
    *(V4f *)((u8 *)parent + 0x60) = op_argb_tbl[0];
    *(V3f *)((u8 *)parent + 0x48) = op_p3_tbl[1];
    *(s32 *)((u8 *)parent + 0x28) |= 0x11;
    *(s16 *)((u8 *)parent + 0x1C) = 0;
    *(s16 *)((u8 *)parent + 0x1E) = 0;
    *(s8 *)((u8 *)parent + 0x22) = 0;
    for (i = 0; i < 3; i++) {
        wk = Pull_work((s32)parent, 3, 2);
        if (wk == 0) {
            return;
        }
        *(void (**)())((u8 *)wk + 0x10) = cs_menu_move;
        *(s8 *)((u8 *)wk + 2) = 0;
        *(s32 *)((u8 *)wk + 0x90) = i + 4;
        *(s16 *)((u8 *)wk + 0x88) = *(s16 *)((u8 *)wk + 0x90);
        *(u8 **)((u8 *)wk + 0x2C) = model_work + 0x40;
        *(s8 *)((u8 *)wk + 0x23) = i + 2;
        *(s8 *)((u8 *)wk + 0x20) = 0;
        *(s8 *)((u8 *)wk + 0x21) = 0;
        *(V3f *)((u8 *)wk + 0x30) = *(V3f *)(parent + 0x30);
        *(V3f *)((u8 *)wk + 0x7C) = op_p3_tbl[1];
        *(V4f *)((u8 *)wk + 0x60) = op_argb_tbl[0];
        *(V3f *)((u8 *)wk + 0x48) = op_p3_tbl[1];
        *(s32 *)((u8 *)wk + 0x28) |= 1;
        *(s16 *)((u8 *)wk + 0x1C) = 0;
        *(s16 *)((u8 *)wk + 0x1E) = 0;
        *(s8 *)((u8 *)wk + 0x22) = 0;
        *(void **)((u8 *)wk + 0x18) = parent;
    }
}

extern V3f cs_submenu_pos2[];
extern V3f cs_submenu_pos3[];
extern u8 set01_arc_id[3];
void menu_model_set01(s32 arg0) {
    void *wk;
    s32 i;
    s32 n;
    s32 base;
    void *wk2;

    if (Sys->unk_03B[0xB] == 1) {
        n = 2;
        base = 0xB;
    } else {
        n = 3;
        base = 8;
    }
    for (i = 0; i < n; i++) {
        if ((wk = Pull_work(0, 3, 0)) == 0) {
            return;
        }
        *(void (**)())((u8 *)wk + 0x10) = cs_menu_move;
        *(s8 *)((u8 *)wk + 2) = 0;
        *(s32 *)((u8 *)wk + 0x28) |= 0x401;
        *(s32 *)((u8 *)wk + 0x90) = 7;
        *(s16 *)((u8 *)wk + 0x88) = *(s16 *)((u8 *)wk + 0x90);
        *(u8 **)((u8 *)wk + 0x2C) = model_work + 0x40;
        *(s8 *)((u8 *)wk + 0x23) = 5;
        if (Sys->unk_03B[0xB] == 1) {
            *(V3f *)((u8 *)wk + 0x30) = cs_submenu_pos2[i];
            *(u8 *)((u8 *)wk + 0x21) = i;
        } else {
            *(V3f *)((u8 *)wk + 0x30) = cs_submenu_pos3[i];
            *(u8 *)((u8 *)wk + 0x21) = set01_arc_id[i];
        }
        *(V3f *)((u8 *)wk + 0x7C) = op_p3_tbl[1];
        *(s32 *)((u8 *)wk + 0x64) = 0x3F800000;
        *(s32 *)((u8 *)wk + 0x68) = 0x3E2C0831;
        *(s32 *)((u8 *)wk + 0x6C) = 0;
        wk2 = Pull_work(0, 3, 0);
        if (wk2 == 0) {
            return;
        }
        *(void (**)())((u8 *)wk2 + 0x10) = cs_menu_move;
        *(s8 *)((u8 *)wk2 + 2) = 0;
        *(s32 *)((u8 *)wk2 + 0x90) = base + i;
        *(s16 *)((u8 *)wk2 + 0x88) = *(s16 *)((u8 *)wk2 + 0x90);
        *(u8 **)((u8 *)wk2 + 0x2C) = model_work + 0x40;
        *(s8 *)((u8 *)wk2 + 0x23) = 6;
        if (Sys->unk_03B[0xB] == 1) {
            *(u8 *)((u8 *)wk2 + 0x21) = i;
        } else {
            *(u8 *)((u8 *)wk2 + 0x21) = set01_arc_id[i];
        }
        *(V3f *)((u8 *)wk2 + 0x30) = op_p3_tbl[0];
        *(V3f *)((u8 *)wk2 + 0x7C) = op_p3_tbl[1];
        *(V4f *)((u8 *)wk2 + 0x60) = op_argb_tbl[0];
        *(V3f *)((u8 *)wk2 + 0x48) = op_p3_tbl[1];
        *(s32 *)((u8 *)wk2 + 0x28) = 1;
        *(void **)((u8 *)wk2 + 0x18) = wk;
    }
}

void nfSetColor();
void nfDisp(char *, f32, f32, f32);
u32 strlen(const char *);
char *strcpy(char *, const char *);
void yes_no_disp_yu(s8, s32);
extern char **menu_mes_tbl[];
void dc00_mes_disp(void) {
    char **mes;
    char buf[0x50];

    nfSetColor(0);
    if (M2C_FIELD(Sys, s16 *, 0xA) != 0 && M2C_FIELD(Sys, s16 *, 0x10) != 0) {
        switch (Sys->unk_03B[0xB]) {
        case 1:
            mes = menu_mes_tbl[12 + Sys->unk_03B[0x13]];
            break;
        case 0:
        case 2:
            mes = menu_mes_tbl[9 + Sys->unk_03B[0x13]];
            break;
        case 4:
        case 6:
            if (M2C_FIELD(Sys, s16 *, 0x10) != 0) {
                mes = menu_mes_tbl[14];
                strcpy(buf, mes[0]);
                nfDisp(buf, (f32)(u32)(0x140 - (strlen(buf) >> 1) * 10), 180.0f, 9.7f);
                strcpy(buf, mes[1]);
                nfDisp(buf, 0x140 - (strlen(buf) >> 1) * 10, 208.0f, 9.7f);
                strcpy(buf, mes[2]);
                nfDisp(buf, (f32) (0x140 - (strlen(buf) >> 1) * 10), 236.0f, 9.7f);
            }
            mes = menu_mes_tbl[Sys->unk_03B[0xB]];
            break;
        case 5:
            if (M2C_FIELD(Sys, s16 *, 0x10) != 0) {
                mes = menu_mes_tbl[15];
                strcpy(buf, mes[0]);
                nfDisp(buf, (f32) (0x140 - (strlen(buf) >> 1) * 10), 150.0f, 9.7f);
                strcpy(buf, mes[1]);
                nfDisp(buf, (f32) (0x140 - (strlen(buf) >> 1) * 10), 178.0f, 9.7f);
                strcpy(buf, mes[2]);
                nfDisp(buf, (f32) (0x140 - (strlen(buf) >> 1) * 10), 206.0f, 9.7f);
                yes_no_disp_yu(Sys->unk_000[0x12], 0x106);
            }
            mes = menu_mes_tbl[Sys->unk_03B[0xB]];
            break;
        }
    } else {
        mes = menu_mes_tbl[Sys->unk_03B[0xB]];
    }
    strcpy(buf, mes[0]);
    nfDisp(buf, (f32) (0x140 - (strlen(buf) >> 1) * 10), 378.0f, 11.91f);
    strcpy(buf, mes[1]);
    nfDisp(buf, (f32) (0x140 - (strlen(buf) >> 1) * 10), 406.0f, 11.91f);
}
