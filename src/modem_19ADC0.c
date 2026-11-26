#include "common.h"
#include "plw.h"

extern u8 COM_R_No_5;
extern u8 COM_R_No_0;
void call_init(void);
void call_init(void) {
    COM_R_No_5 = 0;
    COM_R_No_0 = 0x11;
}

void call_select(void);
void call_select(void) {

}

void dial_select(void);
void dial_select(void) {

}

typedef struct {
    s32 unk_00;
    u8 unk_04;
    u8 unk_05;
    u8 unk_06;
    u8 unk_07;
} COM_OPEN_PARAM;
s32 ComInitialize(void);
s32 ComOpen(void *);
extern u8 tsgModemFound;
void modem_initialize(void);
void modem_initialize(void) {
    COM_OPEN_PARAM param;

    if (ComInitialize() == -2) {
        tsgModemFound = 0;
        return;
    }
    param.unk_04 = 1;
    param.unk_05 = 0;
    param.unk_06 = 0;
    param.unk_07 = 6;
    param.unk_00 = 0;
    if ((u32)(ComOpen(&param) + 2) < 2U) {
        tsgModemFound = 0;
        return;
    }
    tsgModemFound = 1;
}

extern u8 COMconnect;
s32 ComClose(s32);
s32 ComFinish();
extern u8 COM_R_No_7;
extern s8 COMdmconnect;
extern s32 modemhandle;
extern u8 tsgModemFound;
s32 modem_finish(void);
s32 modem_finish(void) {
    if (tsgModemFound == 0) {
        return 0;
    }
    switch (COM_R_No_7) {
    case 0:
        if (ComClose(modemhandle) != -2) {
            COM_R_No_7 += 1;
        case 1:
            if (ComFinish() != -2) {
                COM_R_No_7 += 1;
            case 2:
                COMdmconnect = 0;
                COMconnect = 0;
                tsgModemFound = 0;
            }
        }
        break;
    }
    return COMconnect;
}

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", modem_connect_init);

extern u8 COM_R_No_0;
void dummy_00(void);
void dummy_00(void) {
    COM_R_No_0 = 1;
}

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", modem_connect_00);

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", modem_connect_00R);

s32 ComReflush(s32);
extern u8 comopen_wait;
extern s32 modemhandle;
void modem_connect_10(void);
void modem_connect_10(void) {
    if (comopen_wait != 0) {
        comopen_wait -= 1;
        return;
    }
    if (ComReflush(modemhandle) == 0) {
        COM_R_No_0 += 1;
    }
}

extern s8 COM_RET;
extern u8 COM_R_No_6;
extern s8 at_retry_ctr;
void atcom_reopen_check(void);
void atcom_reopen_check(void) {
    s8 temp_v1;
    u8 var_v1;

    temp_v1 = at_retry_ctr - 1;
    at_retry_ctr = temp_v1;
    var_v1 = 0x13;
    if ((s8) temp_v1 < 0) {
        COM_RET = -0xA;
        var_v1 = 0x15;
        COM_R_No_0 = var_v1;
    } else {
        COM_R_No_6 = 0;
        COM_R_No_0 = var_v1;
    }
}

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", modem_connect_20);

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", modem_connect_30);

s32 ComCarrierCheck(s32);
s32 ComWrite(s32, char *, s32);
extern s8 SEL_PLAYER;
extern char anon_356_003CC468[];
extern s8 com_ping_ctr;
extern u16 com_ping_timer[];
extern s8 inputbuffer_ctr;
extern s16 timeout_ctr;
void modem_connect_40(void);
void modem_connect_40(void) {
    char buf[8];
    u16 *p;
    s32 i;

    if (ComCarrierCheck(modemhandle) != 0) {
        com_ping_ctr = 0;
        COMdmconnect = 1;
        COMconnect = 1;
        if (SEL_PLAYER == 1) {
            strcpy(buf, anon_356_003CC468);
            if ((u32)(ComWrite(modemhandle, buf, strlen(buf)) + 2) < 2U) {
                COM_RET = -0x12;
                COM_R_No_0 = 0x15;
                return;
            }
            p = com_ping_timer;
            for (i = 0; i < 8; i++) {
                *p++ = 0;
            }
            COM_R_No_0 += 1;
        } else {
            timeout_ctr = 0x960;
            COM_R_No_0 += 2;
        }
    } else {
        timeout_ctr -= 1;
        if (timeout_ctr <= 0) {
            COM_RET = -0x10;
            COM_R_No_0 = 0x15;
            return;
        }
    }
    COM_RET = 0;
    inputbuffer_ctr = 0;
}

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", modem_connect_50);

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", modem_connect_60);

extern u16 com_ping_timer[];
void modem_connect_70(void);
void modem_connect_70(void) {
    if (--com_ping_timer[0] <= 0) {
        COM_R_No_0 = 0x10;
        COM_RET = 3;
    }
}

void modem_connect_wait(void);
void modem_connect_wait(void) {

}

extern s8 NET_FLAG;
s32 modem_finish(void);
void modem_connect_err_10(void);
void modem_connect_err_10(void) {
    if (modem_finish() == 0) {
        COM_R_No_0 = 0;
        NET_FLAG = 3;
    }
}

void GTrPrint(s16 x, s16 y, s32 col, char *fmt, ...);
extern char anon_432_003CC4A0[];
extern char anon_433_003CC4B0[];
void dummy_function(void);
void dummy_function(void) {
    GTrPrint(0xA0, 0x100, 5, anon_432_003CC4A0, COM_R_No_0);
    GTrPrint(0xA0, 0x110, 5, anon_433_003CC4B0, COM_RET);
}

extern void (*matching_connect_jmp__437[])();
s32 modem_connect(void);
s32 modem_connect(void) {
    matching_connect_jmp__437[COM_R_No_0]();
    return COM_RET;
}

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", modem_IO_sync_init);

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", match_IO_sync);

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", match_IO_read_out);

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", match_IO_read_in);

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", match_IO_read);

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", match_IO_get);

extern s8 *CS_net_rule;
extern u16 BATTLE_CNT;
extern u16 WIN_CNT;
extern u16 LOSE_CNT;
extern u16 DRAW_CNT;
extern u16 USER_BATTLE;
extern u16 USER_WIN;
extern u16 USER_LOSE;
extern u16 USER_DRAW;
extern u16 VS_USER_WIN;
extern u16 VS_USER_LOSE;
extern u16 VS_USER_DRAW;
extern s8 USER_PL_ID;
s32 win_player_ck(void);
void Add_BattleCount(void);
void Add_BattleCount(void) {
    s32 w;

    BATTLE_CNT++;
    if (CS_net_rule[0x12] == 0) {
        USER_BATTLE++;
    }
    w = win_player_ck();
    if (w != -1) {
        if (w == USER_PL_ID) {
            WIN_CNT++;
            if (CS_net_rule[0x12] == 0) {
                USER_WIN++;
                VS_USER_LOSE++;
            }
        } else {
            LOSE_CNT++;
            if (CS_net_rule[0x12] == 0) {
                USER_LOSE++;
                VS_USER_WIN++;
            }
        }
    } else {
        DRAW_CNT++;
        if (CS_net_rule[0x12] == 0) {
            USER_DRAW++;
            VS_USER_DRAW++;
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", ReBattle_Rule_Check);

extern u8 MAX_REBATTLE;
extern s8 *CS_net_rule;
void ReBattle_Max_Set(void);
void ReBattle_Max_Set(void) {
    if (CS_net_rule[0x11] != 0) {
        MAX_REBATTLE = 1;
    } else {
        MAX_REBATTLE = 10;
    }
}

extern s16 Vs_Cnt_1;
extern u16 BATTLE_CNT;
extern s8 Play_Junle;
void screen_fade_set(s32, s32, s32);
void Add_BattleCount(void);
void Dcon_Work_Init(void);
void net_char_load(s32);
void result_char_set(void);
void CpSnd_stream_play(s32);
void CpSnd_BGM_fade_in(s32, s32);
void com_load_set(s32);
extern s8 net_cursor[8];
extern s8 net_push_on[8];
extern s16 rebattle_timer;
extern s8 shut_cnt0;
void rebattle_check00(void);
void rebattle_check00(void) {
    COM_R_No_5 += 1;
    screen_fade_set(0, 0, 5);
    Add_BattleCount();
    Vs_Cnt_1 = 0x10;
    net_push_on[1] = 0;
    net_push_on[0] = 0;
    shut_cnt0 = 0x1E;
    if (BATTLE_CNT >= MAX_REBATTLE || Play_Junle != 0) {
        net_cursor[1] = 1;
        net_cursor[0] = 1;
    } else {
        net_cursor[1] = 0;
        net_cursor[0] = 0;
    }
    rebattle_timer = 0x708;
    Dcon_Work_Init();
    net_char_load(3);
    result_char_set();
    CpSnd_stream_play(0x1D);
    CpSnd_BGM_fade_in(0x1E, 0);
    com_load_set(0);
}

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", rebattle_button_ck);

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", rebattle_select_sub);

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", rebattle_check01);

void rebattle_check02(void);
void rebattle_check02(void) {
    if (modem_finish() == 0) {
        COM_R_No_6 = 0;
        NET_FLAG = 2;
        COM_R_No_5 += 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", bookmark);

void tk_sw_set(void);
void bookmark(void);
extern s16 Vs_Cnt_0;
void rebattle_check03(void);
void rebattle_check03(void) {
    tk_sw_set();
    bookmark();
    if (COM_R_No_6 == 0xA) {
        COM_R_No_6 = 2;
        COM_R_No_5 += 1;
        Vs_Cnt_0 = 0x20;
    }
}

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", tk_replay_save);

s32 tk_replay_save(void);
extern u8 bgm_play_flag;
void CpSnd_BGM_fade_out2(s32, s32);
void rebattle_check04(void);
void rebattle_check04(void) {
    tk_sw_set();
    if (tk_replay_save() != 0) {
        COM_R_No_5 += 1;
        Vs_Cnt_0 = 0x20;
        COM_R_No_6 = 0;
        CpSnd_BGM_fade_out2(0x1E, 0);
        bgm_play_flag = 0;
    }
}

extern s8 Play_Junle;
extern u16 BATTLE_CNT;
extern u16 WIN_CNT;
extern u16 LOSE_CNT;
extern u16 DRAW_CNT;
extern u16 Today_Battle;
extern u16 Today_Win;
extern u16 Today_Lose;
extern u16 Today_Draw;
extern u8 rebattle_flag;
void rebattle_check06(void);
void rebattle_check06(void) {
    if (Play_Junle == 0) {
        Today_Battle += BATTLE_CNT;
        Today_Win += WIN_CNT;
        Today_Lose += LOSE_CNT;
        Today_Draw += DRAW_CNT;
    }
    ret_lobby_init((PLW *)1);
    rebattle_flag = 4;
}

extern u8 rebattle_flag;
extern void (*rebattle_jump_tbl__919[])();
s32 rebattle_check(void);
s32 rebattle_check(void) {
    rebattle_flag = 0;
    rebattle_jump_tbl__919[(u8) COM_R_No_5]();
    return (s32) rebattle_flag;
}

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", get_modem_one);
