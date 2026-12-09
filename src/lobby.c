#include "common.h"
#include "plw.h"
#include "m2c.h"
void Send_BattleResultTournament(void);
static void Send_BattleResult(void);
extern union { u8 v_u8[0x28C / 1]; s8 v_s8[0x28C / 1]; } user_prof;
extern s8 Shot_ptr;
typedef struct { u16 unk0; u16 unk2; u16 unk4; u8 unk6; char unk7[0x81]; } SITE_INFO;
void lobby_act_01_00();
static void GetAnserString();
extern u8 TOURNAMENT_GAME_RULE[];
static void Acc_TrGameRule();
extern u8 TOURNAMENT_TITLE[];
static void Acc_TourTitle();
extern u8 warning_message[];
static void Acc_ShotDown();
static void Acc_RoomRemove();
static void Acc_PlazaRemove();
extern u8 YouTelNo[];
static void Acc_MatchingTelNumber();
static void Acc_LobbyRemove();
extern s32 BATTLE_CODE[];
static void Acc_BattleCode();
static void Acc_Ans_RegurationAgree();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
void *GetRecvDataString(void *arg0, void *arg1);
extern u8 anser_string[];
extern u8 recv_work[];
static void Acc_Ans_InvitationAgree();
extern s8 recv_header[];
static s32 Check_RequestResult();
extern s8 COM_R_No_Disconnect;
extern s8 COM_R_No_Logout;
void tk_logout_init();
static s32 Send_Req_InvitationAgree(u8 arg0);
extern u8 COM_R_No_3;
void nwReq_InvitationRequest(u8 arg0);
void lobby_act_18_01();
s32 chat_msg_clean();
extern u8 COM_R_No_2;
void lobby_act_11_00();
static void *GetRecvData8();
extern s8 VS_USER_FAIL;
static void Acc_VsUserLost();
static void Acc_RegurationFooter();

extern void (*lobby_act_16_jmp__1525[])();
extern void (*lobby_act_00_jmp__3345[])();
extern void (*lobby_act_01_jmp__3350[])();
extern void (*lobby_act_02_jmp__3355[])();
extern void (*lobby_act_03_jmp__3360[])();
extern void (*lobby_act_04_jmp__3365[])();
extern void (*lobby_act_05_jmp__3370[])();
extern void (*lobby_act_06_jmp__3375[])();
extern void (*lobby_act_07_jmp__3380[])();
extern void (*lobby_act_08_jmp__3385[])();
extern void (*lobby_act_11_jmp__3390[])();
extern void (*lobby_act_13_jmp__3395[])();
extern void (*lobby_act_14_jmp__3400[])();
extern void (*lobby_act_17_jmp__3405[])();
extern void (*lobby_act_18_jmp__3410[])();
extern void (*lobby_act_19_jmp__3415[])();
extern void (*lobby_act_20_jmp__3420[])();
extern void (*lobby_act_21_jmp__3425[])();
extern void (*lobby_act_22_jmp__3430[2])();
extern void (*lobby_act_23_jmp__3435[])();
extern void (*lobby_act_24_jmp__3440[])();
extern void (*lobby_act_25_jmp__3445[])();
extern void (*lobby_act_26_jmp__3450[])();
extern void (*lobby_act_27_jmp__3455[])();
extern void (*lobby_act_28_jmp__3460[])();
extern void (*lobby_act_10_jmp__3465[])();
extern void (*lobby_act_10x_jmp__3466[])();
extern void (*lobby_act_10xx_jmp__3467[])();
extern void (*lobby_act_jmp__3477[])();
extern u8 tmp_user_handle[];
extern u8 manager_message_flag;
extern u8 invitation_page_suu;
extern u8 invitation_tag_buffer[];
extern u8 invitation_text_buffer[];
extern s32 isp_rest_timer;
extern s8 lobby_cursor[8];
extern u8 net_char_change;
extern u8 form_tournament;
extern s32 VS_SEARCH_FLAG;
extern u8 BATTLE_DATA[];
extern s32 VS_USER_HANDLE[];
extern s32 VS_USER_COMMENT[];
extern s32 CHAT_SEND_MESSAGE[];
extern s16 ROOM_EXIT_FLAG;
extern u8 Hear_Come_Enable;
extern s8 TASK_ACT_FLAG;
extern u8 Net_mode_state;
extern s8 rest_entry_ctr;
extern u16 rest_entry_time;
extern u16 wait_join;
extern u8 PLAZA_JOIN[];
extern u16 LOBBY_JOIN[];
extern u8 publicity_req_timer;
extern s8 PUB_R_No_0;
extern s8 HC_ng_flag;
extern s8 HC_input_ok;
extern s8 HC_input_signal;
extern s16 HC_ng_timer;
extern s8 HC_cursor;
extern s8 HC_cursor1;
extern s8 HC_R_No_0;
extern s8 HC_R_No_1;
extern s8 HC_R_No_2;
extern s8 HC_R_No_3;
extern u8 CHAT_HANDLE[];
extern u8 CHAT_MESSAGE[];
extern u8 ENTRY_MAX;
extern u8 ENTRY_SUU;
extern s8 PUB_R_No_1;
extern s8 PUB_R_No_2;
extern s8 Read_pub_ctr;
extern s8 TASK_ENABLE;
extern u8 TOURNAMENT_INFOMATION[];
extern s16 Today_Battle;
extern s16 Today_Draw;
extern s16 Today_Lose;
extern s16 Today_Win;
extern u8 Tour_reentry_flag;
extern s8 Tour_start_flag;
extern s8 isp_connect_flag;
extern s32 isp_connect_timer;
extern u8 tmp_user_id[];
extern M2C_UNK reguration_version_now;
M2C_UNK data_init_1line();
void lobby_act_00_00(void);
void lobby_act_00_00(void) {
    COM_R_No_2++;
    memset((s32) (void *)tmp_user_id, 0, 0x18);
    memset((s32) tmp_user_handle, 0, 0x36);
    memset((s32) warning_message, 0, 0x300);
    manager_message_flag = 0;
    invitation_page_suu = 0;
    memset((s32) invitation_tag_buffer, 0, 0x80);
    memset((s32) invitation_text_buffer, 0, 0x300);
    memset((s32) &reguration_version_now, 0, 8);
    isp_connect_flag = 1;
    isp_rest_timer = 0xD2F0;
    lobby_cursor[2] = 0;
    lobby_cursor[1] = 0;
    net_char_change = 0;
    isp_connect_timer = 0;
    lobby_cursor[0] = 0;
    form_tournament = 0;
    VS_SEARCH_FLAG = 0;
    VS_USER_FAIL = 0;
    memset((s32) BATTLE_DATA, 0, 0xFA);
    memset((s32) VS_USER_HANDLE, 0, 0x12);
    memset((s32) VS_USER_COMMENT, 0, 0x80);
    memset((s32) (void *)CHAT_HANDLE, 0, 0x12);
    memset((s32) CHAT_SEND_MESSAGE, 0, 0x80);
    memset((s32) (void *)CHAT_MESSAGE, 0, 0x80);
    ROOM_EXIT_FLAG = TASK_ACT_FLAG = 0;
    TASK_ENABLE = 1;
    Hear_Come_Enable = 1;
    if (Net_mode_state != 3) {
        Today_Battle = 0;
        Today_Draw = 0;
        Today_Lose = 0;
        Today_Win = 0;
    }
    rest_entry_ctr = 0x3C;
    Tour_reentry_flag = 0x80;
    Tour_start_flag = 0;
    ENTRY_SUU = 0;
    ENTRY_MAX = 0;
    rest_entry_time = 0;
    memset((s32) (void *)TOURNAMENT_INFOMATION, 0, 0x80);
    wait_join = 0;
    memset((s32) PLAZA_JOIN, 0, 0x14);
    memset((s32) LOBBY_JOIN, 0, 0x14);
    publicity_req_timer = 0x1E;
    PUB_R_No_0 = 0;
    PUB_R_No_1 = 0;
    PUB_R_No_2 = 0;
    Read_pub_ctr = 0;
    data_init_1line();
    HC_ng_flag = 0;
    HC_input_ok = 0;
    HC_input_signal = 0;
    HC_ng_timer = 0;
    HC_cursor = 0;
    HC_cursor1 = 0;
    HC_R_No_0 = 0;
    HC_R_No_1 = 0;
    HC_R_No_2 = 0;
    HC_R_No_3 = 0;
}

s32 Check_RecvData(u16 *arg0);
s32 recv_data_lost(u16 *arg0);
s32 Check_RecvData(u16 *arg0);
s32 recv_data_lost(u16 *arg0);
s32 Check_RecvData(u16 *arg0);
s32 recv_data_lost(u16 *arg0);
s32 Check_RecvData(u16 *arg0);
s32 recv_data_lost(u16 *arg0);
s32 Scrap_RecvData(void);
s32 Scrap_RecvData(void);
s32 Scrap_RecvData(void);
s32 tk_sw_on_ck(s32);
void nwSetEff_FreeDialog(s32, u8 *);
static void To_ErrorLogOut(s8 arg0);
M2C_UNK tk_erase_dialog(M2C_UNK);
void nfSetScale(f32, f32);
void nfDisp(f32, f32, f32, char *);
static void Send_Ans_ConnectionId();
static void Send_Ans_WarningMessage();
extern s16 dcon_tk_w[];
extern s8 warning_message_ctr;
extern u16 warning_message_timer;
extern u8 warning_status;
extern char anon_98_003DF920[];
void lobby_act_00_01(void);
static void Acc_WarningMessage(void);
void lobby_act_00_01(void);
void lobby_act_00_01(void) {
    u16 sp1E;

    switch (COM_R_No_3) {
    case 0:
        COM_R_No_3 += 1;
        break;
    case 1:
        if (Check_RecvData(&sp1E) != 0) {
            switch (sp1E) {
            case 0x6101:
                Send_Ans_ConnectionId();
                break;
            case 0x6103:
                Acc_WarningMessage();
                if ((s8)warning_message[0] == 0) {
                    COM_R_No_3 = 5;
                } else {
                    COM_R_No_3 += 1;
                    warning_message_ctr = 0x3C;
                    dcon_tk_w[4] = 0xC;
                    tk_erase_dialog(0x18);
                }
                break;
            case 0x6110:
                COM_R_No_3 = 5;
                break;
            default:
                recv_data_lost(&sp1E);
                break;
            }
        }
        break;
    case 2:
        Scrap_RecvData();
        dcon_tk_w[4] -= 1;
        if (dcon_tk_w[4] < 0) {
            COM_R_No_3 += 1;
            if (warning_status == 0) {
                dcon_tk_w[4] = 0x138;
                nwSetEff_FreeDialog(0x14, warning_message);
            } else {
                To_ErrorLogOut(3);
            }
        }
        break;
    case 3:
        Scrap_RecvData();
        if (warning_message_timer != 0) {
            warning_message_ctr -= 1;
            if (warning_message_ctr <= 0) {
                warning_message_timer -= 1;
                warning_message_ctr = 0x3C;
                if ((s16)warning_message_timer < 0) {
                    warning_message_timer = 0;
                }
            }
        } else {
            if (tk_sw_on_ck(0x20) != 0) {
                COM_R_No_3 += 1;
                Send_Ans_WarningMessage();
            }
            nfSetColor(4);
            nfSetScale(1.0f, 1.0f);
            nfDisp(188.0f, 372.0f, 2.0f, anon_98_003DF920);
        }
        break;
    case 4:
        if (Check_RecvData(&sp1E) != 0) {
            switch (sp1E) {
            case 0x6110:
                COM_R_No_3 = 5;
                break;
            default:
                recv_data_lost(&sp1E);
                break;
            }
        }
        break;
    case 5:
        COM_R_No_2 += 1;
        COM_R_No_3 = 0;
        break;
    }
}

M2C_UNK nwSetMenu_RulesAndRegulation(M2C_UNK *);
void nwReload_LobbyChar(s32 arg0);
s32 strncmp(u8 *, M2C_UNK, M2C_UNK);
static void Send_LoginType();
void Acc_RegurationHeader(void);
static void Send_RegurationAgree();
extern s16 dcon_tk_w[];
extern u8 network_work[];
extern u8 reguration_read_num;
extern s8 reguration_renew_flag;
extern M2C_UNK reguration_version_agree;
void lobby_act_00_02(void);
static void Acc_RegurationText(s32 arg0);
static void Send_Req_RegurationHeader(void);
void lobby_act_00_02(void);
void lobby_act_00_02(void) {
    u16 sp1E;

    switch (COM_R_No_3) {
    case 0:
        COM_R_No_3 += 1;
        reguration_renew_flag = 0;
        Send_Req_RegurationHeader();
        break;
    case 1:
        if (Check_RecvData(&sp1E) != 0) {
            switch (sp1E) {
            case 0x6820:
                reguration_read_num = 0;
                if (Check_RequestResult() == 0) {
                    Acc_RegurationHeader();
                } else {
                    COM_R_No_3 = 7;
                }
                break;
            case 0x6821:
                Acc_RegurationText(reguration_read_num);
                reguration_read_num += 1;
                break;
            case 0x6822:
                Acc_RegurationFooter();
                if (Net_mode_state == 3 || strncmp((u8 *)&reguration_version_now, (s32)&reguration_version_agree, 4) == 0) {
                    COM_R_No_3 = 7;
                } else {
                    COM_R_No_3 += 1;
                    reguration_renew_flag = 1;
                }
                break;
            default:
                recv_data_lost(&sp1E);
                break;
            }
        }
        break;
    case 2:
        COM_R_No_3 += 1;
        Dcon_Work_Init();
        memset((s32) (void *)network_work, 0, 0x34);
        network_work[6] = 1;
        nwSetMenu_RulesAndRegulation((void *)network_work);
        break;
    case 3:
        Scrap_RecvData();
        switch ((s16)nwSetMenu_RulesAndRegulation((void *)network_work)) {
        case 0:
            COM_R_No_3 += 1;
            Send_RegurationAgree();
            break;
        case 1:
            To_ErrorLogOut(0);
            break;
        case -1:
            break;
        }
        break;
    case 4:
        if (Check_RecvData(&sp1E) != 0) {
            switch (sp1E) {
            case 0x6823:
                Acc_Ans_RegurationAgree();
                COM_R_No_3 += 1;
                dcon_tk_w[4] = 0x14;
                screen_fade_set(0xFF000000, 0x14, 1);
                break;
            default:
                recv_data_lost(&sp1E);
                break;
            }
        }
        break;
    case 5:
        Scrap_RecvData();
        dcon_tk_w[4] -= 1;
        if (dcon_tk_w[4] < 0) {
            COM_R_No_3 += 1;
            nwReload_LobbyChar(0);
            tk_bg_set();
            dcon_tk_w[4] = 0xD4;
            nwSetEff_FreeDialog(0x14, anser_string);
            screen_fade_set(0xFF000000, 0x14, 0);
        }
        break;
    case 6:
        Scrap_RecvData();
        dcon_tk_w[4] -= 1;
        if (dcon_tk_w[4] < 0 || (dcon_tk_w[4] < 0x78 && tk_sw_on_ck(0x20) != 0)) {
            COM_R_No_3 += 1;
        }
        break;
    case 7:
        COM_R_No_3 += 1;
        break;
    case 8:
        Scrap_RecvData();
        COM_R_No_3 += 1;
        break;
    case 9:
        Send_LoginType();
        switch (Net_mode_state) {
        case 0:
            COM_R_No_2 = 4;
            COM_R_No_3 = 0;
            break;
        case 1:
        case 2:
            COM_R_No_2 = 3;
            COM_R_No_3 = 0;
            break;
        case 3:
            COM_R_No_2 = 7;
            COM_R_No_3 = 0;
            break;
        }
        break;
    }
}

void nwInit_ProgressBar(u8 arg0);
void nwAdd_ProgressBar();
void nwSetMax_ProgressBar();
M2C_UNK tk_disp_dialog(M2C_UNK);
M2C_UNK tk_disp_dialog(M2C_UNK);
static void Send_EncodeStart();
void Send_UserTelephone(void);
void Send_UserName(void);
void Send_UserAddress(void);
void Send_UserAddress(void);
void Send_UserCallNumber(void);
static void Send_UserAge();
void Send_UserMailAddress(void);
static void Send_UserDirectMail();
void Send_UserWork(void);
static void Send_EndUserRegist();
extern s16 dcon_tk_w[];
void lobby_act_00_03(void);
void lobby_act_00_03(void) {
    u16 sp1E;

    switch (COM_R_No_3) {
    case 0:
        COM_R_No_3 += 1;
        dcon_tk_w[4] = 0x14;
        screen_fade_set(-0x01000000, 0x14, 1);
        break;
    case 1:
        dcon_tk_w[4] -= 1;
        if (dcon_tk_w[4] < 0) {
            COM_R_No_3 += 1;
            Dcon_Work_Init();
            tk_bg_set();
            dcon_tk_w[4] = 0x20;
            tk_disp_dialog(0x51);
            screen_fade_set(-0x01000000, 0x14, 0);
        }
        break;
    case 2:
        dcon_tk_w[4] -= 1;
        if (dcon_tk_w[4] < 0) {
            COM_R_No_3 += 1;
            nwInit_ProgressBar(9);
        }
        break;
    case 3:
        if (Check_RecvData(&sp1E) != 0) {
            switch (sp1E) {
            case 0x6131:
                Send_EncodeStart();
                Send_UserTelephone();
                nwAdd_ProgressBar();
                break;
            case 0x6132:
                Send_UserName();
                nwAdd_ProgressBar();
                break;
            case 0x6133:
                Send_UserAddress();
                nwAdd_ProgressBar();
                break;
            case 0x6134:
                Send_UserCallNumber();
                nwAdd_ProgressBar();
                break;
            case 0x6135:
                Send_UserAge();
                nwAdd_ProgressBar();
                break;
            case 0x6136:
                Send_UserMailAddress();
                nwAdd_ProgressBar();
                break;
            case 0x6137:
                Send_UserDirectMail();
                nwAdd_ProgressBar();
                break;
            case 0x6138:
                Send_UserWork();
                nwAdd_ProgressBar();
                break;
            case 0x6139:
                Send_EndUserRegist();
                nwSetMax_ProgressBar();
                COM_R_No_2 += 1;
                COM_R_No_3 = 0;
                break;
            default:
                recv_data_lost(&sp1E);
                break;
            }
        }
        break;
    }
}

void Acc_UserHandle(void);
extern u8 network_work[];
extern u8 select_handle;
extern M2C_UNK USER_ID;
extern s32 USER_HANDLE[];
extern u8 user_handle_suu;
void lobby_act_00_04(void);
void lobby_act_00_04(void) {
    u16 sp1E;

    switch (COM_R_No_3) {
    case 0:
        COM_R_No_3 += 1;
        select_handle = 0;
        break;
    case 1:
        if (Check_RecvData(&sp1E) != 0) {
            switch (sp1E) {
            case 0x6111:
                Acc_UserHandle();
                COM_R_No_3 += 1;
                dcon_tk_w[4] = 0x14;
                screen_fade_set(0xFF000000, 0x14, 1);
                return;
            default:
                recv_data_lost(&sp1E);
                break;
            }
        }
        break;
    case 2:
        Scrap_RecvData();
        dcon_tk_w[4] -= 1;
        if (dcon_tk_w[4] < 0) {
            COM_R_No_3 += 1;
            Dcon_Work_Init();
            screen_fade_set(0xFF000000, 0x14, 0);
        }
        break;
    case 3:
        if (Net_mode_state == 1 || user_handle_suu == 0) {
            COM_R_No_3 = 0;
            COM_R_No_2 = 5;
        } else {
            COM_R_No_3 += 1;
            Dcon_Work_Init();
            memset((s32) (void *)network_work, 0, 0x34);
            nwSetMenu_SelectHandleName((void *)network_work);
        }
        break;
    case 4:
        Scrap_RecvData();
        switch (nwSetMenu_SelectHandleName((void *)network_work)) {
        case 0:
            select_handle = network_work[8];
            COM_R_No_2 = 7;
            COM_R_No_3 = 0;
            strncpy(&USER_ID, &tmp_user_id[select_handle * 8], 6);
            strcpy(USER_HANDLE, &tmp_user_handle[select_handle * 0x12]);
            break;
        case 1:
            COM_R_No_2 += 1;
            select_handle = network_work[8];
            COM_R_No_3 = 0;
            strncpy(&USER_ID, &tmp_user_id[select_handle * 8], 6);
            strcpy(USER_HANDLE, &tmp_user_handle[select_handle * 0x12]);
            break;
        case -1:
            break;
        case -2:
            break;
        }
        break;
    case 5:
        break;
    }
}

static void Send_UserHandle();
extern u8 network_work[];
extern u8 Net_mode_state;
extern u8 select_handle;
extern u8 tmp_user_id[];
extern M2C_UNK USER_ID;
extern s32 USER_HANDLE[];
extern s32 inp_user_handle[];
extern char anon_227_003DF9D8[];
void lobby_act_00_05(void);
void lobby_act_00_05(void);
void lobby_act_00_05(void) {
    Scrap_RecvData();
    switch (COM_R_No_3) {
    case 0:
        COM_R_No_3 += 1;
        Dcon_Work_Init();
        memset((s32) (void *)network_work, 0, 0x34);
        nwSetMenu_InputHandleName((void *)network_work);
        break;
    case 1:
        switch (nwSetMenu_InputHandleName((void *)network_work)) {
        case 1:
            COM_R_No_2 = 6;
            COM_R_No_3 = 0;
            switch (Net_mode_state) {
            case 0:
            case 2:
                if ((s8) tmp_user_id[select_handle * 8] != 0) {
                    strncpy(&USER_ID, &tmp_user_id[select_handle * 8], 6);
                } else {
                    strncpy(&USER_ID, anon_227_003DF9D8, 6);
                }
                strcpy(USER_HANDLE, inp_user_handle);
                Send_UserHandle();
                break;
            case 1:
                strncpy(&USER_ID, anon_227_003DF9D8, 6);
                strcpy(USER_HANDLE, inp_user_handle);
                Send_UserHandle();
                break;
            }
            break;
        case -1:
            break;
        case 0:
        case -2:
            COM_R_No_2 = 4;
            COM_R_No_3 = 3;
            break;
        }
        break;
    case 2:
        break;
    }
}

static void Acc_UserRegistResult(void);
void lobby_act_00_06(void);
void lobby_act_00_06(void) {
    u16 sp1E;

    switch ((u8)COM_R_No_3) {
    case 0:
        if (Check_RecvData(&sp1E) != 0) {
            switch (sp1E) {
            case 0x6112:
                COM_R_No_3 += 1;
                Acc_UserRegistResult();
                break;
            default:
                recv_data_lost(&sp1E);
                break;
            }
        }
        break;
    case 1:
        COM_R_No_3 = 0;
        COM_R_No_2 += 1;
        break;
    }
}

static void Send_StartLogin();
static void Send_PlatformCode();
static void Send_CountryCode();
static void Send_GameVersion();
void Send_ReplayData(u16 arg0);
static void Send_ReplayFooter();
static void Send_ReplayPing();
typedef struct { u8 b0; u8 pad[3]; s32 *p4; } CRULE_WORK;
extern CRULE_WORK crule;
extern u8 ReplayWork[];
extern u8 *download_ptr;
extern s32 download_data_length;
extern s32 download_checksum;
extern s16 download_split;
extern u16 read_download_num;
extern u16 upload_surplus;
extern u16 upload_one_length;
static void Send_GameCode(u8 arg0);
static void Send_ReplayHeader(void);
void lobby_act_00_07(void);
void lobby_act_00_07(void) {
    u16 sp1E;
    u32 i;

    switch (COM_R_No_3) {
    case 0:
        COM_R_No_3 += 1;
        dcon_tk_w[4] = 0x14;
        screen_fade_set(-0x01000000, 0x14, 1);
        break;
    case 1:
        dcon_tk_w[4] -= 1;
        if (dcon_tk_w[4] < 0) {
            COM_R_No_3 += 1;
            Dcon_Work_Init();
            tk_bg_set();
            dcon_tk_w[4] = 0x20;
            tk_disp_dialog(0x51);
            screen_fade_set(-0x01000000, 0x14, 0);
        }
        break;
    case 2:
        dcon_tk_w[4] -= 1;
        if (dcon_tk_w[4] < 0) {
            COM_R_No_3 += 1;
            Send_StartLogin();
            nwInit_ProgressBar(0x11);
        }
        break;
    case 3:
        if (Check_RecvData(&sp1E) != 0) {
            switch (sp1E) {
            case 0x6114:
                Send_PlatformCode();
                nwAdd_ProgressBar();
                break;
            case 0x6115:
                Send_CountryCode();
                nwAdd_ProgressBar();
                break;
            case 0x6116:
                Send_GameCode(crule.b0);
                nwAdd_ProgressBar();
                break;
            case 0x6117:
                Send_GameVersion();
                nwAdd_ProgressBar();
                break;
            case 0x6120:
                Send_BattleResult();
                nwAdd_ProgressBar();
                break;
            case 0x6121:
                COM_R_No_3 += 1;
                download_ptr = ReplayWork;
                download_data_length = 0x3980;
                download_checksum = 0;
                read_download_num = 0;
                upload_surplus = 0;
                for (i = 0; i < 0x3980; i++) {
                    download_checksum += *download_ptr++;
                }
                download_ptr = ReplayWork;
                upload_one_length = 0x200;
                download_split = 0x1C;
                upload_surplus = 0x180;
                Send_ReplayHeader();
                break;
            case 0x6118:
                COM_R_No_2 += 1;
                COM_R_No_3 = 0;
                nwAdd_ProgressBar();
                break;
            default:
                recv_data_lost(&sp1E);
                break;
            }
        }
        break;
    case 4:
        if (Check_RecvData(&sp1E) != 0) {
            switch (sp1E) {
            case 0x6118:
                COM_R_No_2 += 1;
                COM_R_No_3 = 0;
                return;
            default:
                recv_data_lost(&sp1E);
                break;
            }
        }
        Send_ReplayData(upload_one_length);
        read_download_num += 1;
        if (read_download_num >= (u16) download_split) {
            if (upload_surplus == 0) {
                COM_R_No_3 = 3;
                Send_ReplayFooter();
            } else {
                upload_one_length = upload_surplus;
                upload_surplus = 0;
            }
        } else if ((read_download_num & 3) == 0) {
            COM_R_No_3 = 5;
            Send_ReplayPing();
        }
        break;
    case 5:
        if (Check_RecvData(&sp1E) != 0) {
            switch (sp1E) {
            case 0x6118:
                COM_R_No_2 += 1;
                COM_R_No_3 = 0;
                break;
            case 0x6124:
                COM_R_No_3 = 4;
                break;
            default:
                recv_data_lost(&sp1E);
                break;
            }
        }
        break;
    }
}

static void Send_Req_TrEntryJoin();
static void Send_Req_TopRankingTag();
void Acc_TopRankingTag(void);
void Acc_WinLose(void);
static void Acc_RankRanking(void);
static void Send_Req_RankRanking(u8 arg0);
static void Send_Req_WinLose(u8 arg0);
static void Send_Req_DownLoadTag();
void Acc_DownLoadTag(void);
static void Send_GameParamater();
void Acc_TourEntryJoin(void);
void Acc_TrInfomation(void);
static void Send_Req_TrInfomation(void);
static void Acc_KDDICharges();
static void Send_Req_KDDICharges();
static void Send_DeviceData();
void Acc_NewsTag(void);
static void Send_Req_NewsTag();
static void Acc_PatchInfomation(void);
void Acc_PatchData(void);
static void Send_Req_PatchData();
static void Send_PatchPing();
void Acc_InvitationTag(void);
static void Send_Req_InvitationTag();
extern u8 news_suu;
extern u8 read_news_num;
extern char news_tag_buffer[][0x40];
extern u8 news_text_buffer[];
extern s32 warning_message_tag[];
extern s32 USER_GAME_PARAM[];
extern u8 PATCH_AREA[];
extern s8 top_rank_now;
extern s8 Play_Junle;
static void Send_Req_NewsText(u8 arg0);
static void Acc_PatchHeader(void);
static void Acc_PatchPing(void);
u8 Acc_TrEntryAgain(void);
static void Acc_NewsText(void);
void lobby_act_00_08(void);
void lobby_act_00_08(void) {
    u16 sp1E;

    switch (COM_R_No_3) {
    case 0:
        COM_R_No_3 += 1;
        Send_Req_NewsTag();
        nwAdd_ProgressBar();
        break;
    case 1:
        if (Check_RecvData(&sp1E) != 0) {
            switch (sp1E) {
            case 0x6801:
                Acc_NewsTag();
                if (news_suu != 0) {
                    read_news_num = 0;
                    Send_Req_NewsText(0);
                    nwAdd_ProgressBar();
                } else {
                    Send_Req_KDDICharges();
                    nwAdd_ProgressBar();
                }
                break;
            case 0x6802:
                Acc_NewsText();
                read_news_num += 1;
                if (read_news_num < news_suu) {
                    Send_Req_NewsText(read_news_num);
                } else {
                    if ((s8) warning_message[0] != 0) {
                        strcpy(news_tag_buffer[news_suu], warning_message_tag);
                        strcpy(news_text_buffer + news_suu * 0x300, warning_message);
                        news_suu += 1;
                    }
                    Send_Req_KDDICharges();
                    nwAdd_ProgressBar();
                }
                break;
            case 0x6142:
                Acc_KDDICharges();
                Send_Req_DownLoadTag();
                nwAdd_ProgressBar();
                break;
            case 0x6841:
                Acc_DownLoadTag();
                set_net_vsconf((u8 *) USER_GAME_PARAM);
                Send_GameParamater();
                Send_Req_InvitationTag();
                nwAdd_ProgressBar();
                break;
            case 0x6810:
                if (Check_RequestResult() == 0) {
                    Acc_InvitationTag();
                }
                Send_Req_PatchData();
                nwAdd_ProgressBar();
                break;
            case 0x6861:
                if (Check_RequestResult() != 0) {
                    Send_Req_TrInfomation();
                    nwAdd_ProgressBar();
                } else {
                    download_ptr = PATCH_AREA;
                    Acc_PatchInfomation();
                }
                break;
            case 0x6862:
                Acc_PatchHeader();
                break;
            case 0x6863:
                if ((u32) download_data_length <= 0x800) {
                    Acc_PatchData();
                }
                break;
            case 0x6865:
                Acc_PatchPing();
                Send_PatchPing();
                break;
            case 0x6864:
                if (Calc_DownloadChecksum(PATCH_AREA) == 0) {
                    Send_Req_PatchData();
                } else {
                    net_patch_start();
                    Send_Req_TrInfomation();
                    nwAdd_ProgressBar();
                }
                break;
            case 0x700C:
                Acc_TrInfomation();
                Send_Req_TrEntryJoin();
                nwAdd_ProgressBar();
                break;
            case 0x7007:
                Acc_TourEntryJoin();
                top_rank_now = 0;
                Send_Req_RankRanking(0);
                nwAdd_ProgressBar();
                break;
            case 0x6144:
                Acc_RankRanking();
                top_rank_now = 0;
                Send_Req_WinLose(0);
                nwAdd_ProgressBar();
                break;
            case 0x6145:
                Acc_WinLose();
                Send_DeviceData();
                Send_Req_TopRankingTag();
                nwAdd_ProgressBar();
                break;
            case 0x6851:
                Acc_TopRankingTag();
                if (Play_Junle != 0 && Net_mode_state == 3) {
                    Send_BattleResultTournament();
                } else {
                    COM_R_No_3 += 1;
                }
                break;
            case 0x7001:
                COM_R_No_3 += 1;
                Acc_TrEntryAgain();
                break;
            default:
                recv_data_lost(&sp1E);
                break;
            }
        }
        break;
    case 2:
        nwSetMax_ProgressBar();
        COM_R_No_2 += 1;
        COM_R_No_3 = 0;
        break;
    }
}

static void Send_StartLobby();
extern s16 dcon_tk_w[];
void lobby_act_00_09(void);
void lobby_act_00_09(void);
void lobby_act_00_09(void) {
    Scrap_RecvData();
    switch (COM_R_No_3) {
    case 0:
        COM_R_No_3 += 1;
        dcon_tk_w[4] = 0x14;
        screen_fade_set(-0x01000000, 0x14, 1);
        break;
    case 1:
        dcon_tk_w[4] -= 1;
        if (dcon_tk_w[4] < 0) {
            COM_R_No_3 += 1;
        }
        break;
    case 2:
        COM_R_No_3 += 1;
        Dcon_Work_Init();
        nwSetEff_CapcomInfomation();
        dcon_tk_w[4] = 0x14;
        screen_fade_set(-0x01000000, 0x14, 0);
        break;
    case 3:
        dcon_tk_w[4] -= 1;
        if (dcon_tk_w[4] < 0) {
            COM_R_No_3 += 1;
            dcon_tk_w[4] = 0x12C;
        }
        break;
    case 4:
        dcon_tk_w[4] -= 1;
        if (dcon_tk_w[4] < 0 || (dcon_tk_w[4] < 0xF0 && tk_sw_on_ck(0x20) != 0)) {
            COM_R_No_3 += 1;
        }
        break;
    case 5:
        Send_StartLobby();
        COM_R_No_2 += 1;
        COM_R_No_3 = 0;
        break;
    }
}

static void Send_Req_TrEntryTime();
M2C_UNK To_tournament_reentry(s32 arg0);
extern u8 USER_RANK;
extern u8 Rank_Old;
extern u8 COM_R_No_1;
extern s8 lobby_sound;
void lobby_act_00_10(void);
void lobby_act_00_10(void) {
    Scrap_RecvData();
    switch (COM_R_No_3) {
    case 0:
        COM_R_No_3 += 1;
        dcon_tk_w[4] = 0x14;
        screen_fade_set(-0x01000000, 0x14, 1);
        break;
    case 1:
        if (--dcon_tk_w[4] <= 0) {
            if (USER_RANK < 0x14 && USER_RANK != Rank_Old && Net_mode_state == 3) {
                Dcon_Work_Init();
                screen_init();
                if (USER_RANK > Rank_Old) {
                    nwSetEff_RankUpDown(0);
                } else {
                    nwSetEff_RankUpDown(1);
                }
                COM_R_No_3 += 1;
                dcon_tk_w[4] = 0x12C;
            } else {
                COM_R_No_3 = 4;
            }
        }
        break;
    case 2:
        dcon_tk_w[4] -= 1;
        if (dcon_tk_w[4] < 0) {
            COM_R_No_3 += 1;
            dcon_tk_w[4] = 0x14;
            screen_fade_set(-0x01000000, 0x14, 1);
        }
        break;
    case 3:
        if (--dcon_tk_w[4] > 0) {
            break;
        }
        COM_R_No_3 += 1;
    case 4:
        Dcon_Work_Init();
        Net_mode_state = 3;
        Rank_Old = USER_RANK;
        net_rule_default(BATTLE_DATA);
        lobby_sound = 0;
        CpSnd_stream_play(0x1D);
        if (!(Tour_reentry_flag & 0x80)) {
            if (Tour_reentry_flag != 4) {
                To_tournament_reentry(0);
            } else {
                To_tournament_reentry(2);
            }
        } else {
            Send_Req_TrEntryJoin();
            Send_Req_TrEntryTime();
            COM_R_No_1 = 0x15;
            COM_R_No_2 = 0;
            COM_R_No_3 = 0;
            screen_fade_set(-0x01000000, 0x14, 0);
        }
        break;
    }
}

extern u8 form_tournament;
s32 nwSetMenu_LobbyTop(M2C_UNK *);
extern u8 network_work[];
s32 lobby_act_21_00(void) {
    COM_R_No_2 = 1;
    form_tournament = 0;
    Dcon_Work_Init();
    memset((s32) (void *)network_work, 0, 0x34);
    return nwSetMenu_LobbyTop((void *)network_work);
}

static s32 Check_CallSign();
void lobby_act_21_01(void);
void lobby_act_21_01(void) {
    if (Check_CallSign() == 0) {
        Scrap_RecvData();
        switch (nwSetMenu_LobbyTop((void *)network_work)) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            COM_R_No_2++;
            COM_R_No_3 = 0;
            break;
        case -1:
            break;
        }
    }
}

extern s8 lobby_cursor[8];
extern u8 COM_R_No_1;
void lobby_act_21_02(void);
void lobby_act_21_02(void) {
    Scrap_RecvData();
    lobby_cursor[1] = 0;
    switch (lobby_cursor[0]) {
    case 0:
        COM_R_No_1 = 0xD;
        COM_R_No_2 = 0;
        COM_R_No_3 = 0;
        break;
    case 1:
        COM_R_No_1 = 0x16;
        COM_R_No_2 = 0;
        COM_R_No_3 = 0;
        break;
    case 2:
        COM_R_No_1 = 0x17;
        COM_R_No_2 = 0;
        COM_R_No_3 = 0;
        break;
    case 3:
        COM_R_No_1 = 0x18;
        COM_R_No_2 = 0;
        COM_R_No_3 = 0;
        break;
    case 4:
        COM_R_No_1 = 0x1C;
        COM_R_No_2 = 0;
        COM_R_No_3 = 0;
        break;
    }
}

s32 lobby_act_21_00();
extern s8 lobby_cursor[8];
void lobby_act_21_03();
void lobby_act_21_03(void) {
    lobby_cursor[2] = 0;
    lobby_cursor[1] = 0;
    lobby_cursor[0] = 0;
    lobby_act_21_00();
}

M2C_UNK nwSetMenu_Infomation(M2C_UNK *);
extern u8 network_work[];
extern u8 read_news_num;
extern s8 write_news_num;
void lobby_act_22_00();
void lobby_act_22_00(void) {
    COM_R_No_3 = 0;
    read_news_num = 0;
    write_news_num = 0;
    COM_R_No_2 += 1;
    Dcon_Work_Init();
    memset((s32) (void *)network_work, 0, 0x34);
    nfInit(3);
    nwSetMenu_Infomation((void *)network_work);
}

void lobby_act_22_01(void);
void lobby_act_22_01(void) {
    if (Check_CallSign() == 0) {
        Scrap_RecvData();
        switch (nwSetMenu_Infomation((void *)network_work)) {
        case 0:
            COM_R_No_2 = 0;
            COM_R_No_3 = 0;
            COM_R_No_1 = 0x15;
            break;
        case -1:
            break;
        }
    }
}

extern u8 network_work[];
void lobby_act_23_00();
void lobby_act_23_00(void) {
    COM_R_No_2 += 1;
    memset((s32) (void *)network_work, 0, 0x34);
    nfInit(3);
    nwSetMenu_RulesAndRegulation((void *)network_work);
}

extern s16 dcon_tk_w[];
void lobby_act_23_01(void);
void lobby_act_23_01(void) {
    if (Check_CallSign() == 0) {
        Scrap_RecvData();
        switch ((s16)nwSetMenu_RulesAndRegulation((void *)network_work)) {
        case 0:
            dcon_tk_w[0x4] = 0x14;
            COM_R_No_2 += 1;
            screen_fade_set(-0x01000000, 0x14, 1);
            break;
        case -1:
            break;
        }
    }
}

extern s16 dcon_tk_w[];
extern u8 COM_R_No_1;
void lobby_act_23_02();
void lobby_act_23_02(void) {
    dcon_tk_w[0x4] = (s16) (dcon_tk_w[0x4] - 1);
    if (dcon_tk_w[0x4] < 0) {
        nwReload_LobbyChar(1);
        COM_R_No_1 = 0x15;
        COM_R_No_2 = 0;
        COM_R_No_3 = 0;
        screen_fade_set(-0x01000000, 0x14, 0);
    }
}

M2C_UNK nwSetMenu_DataBase(void *);
void lobby_act_24_00(void);
void lobby_act_24_00(void) {
    COM_R_No_2 = 1;
    Dcon_Work_Init();
    memset((s32)(void *)network_work, 0, 0x34);
    network_work[8] = lobby_cursor[1];
    nwSetMenu_DataBase((void *)network_work);
}

void lobby_act_24_01(void);
void lobby_act_24_01(void);
void lobby_act_24_01(void) {
    if (Check_CallSign() == 0) {
        Scrap_RecvData();
        switch (nwSetMenu_DataBase((void *)network_work)) {
        case -1:
            break;
        case 0:
        case 1:
        case 2:
            lobby_cursor[1] = network_work[8];
            COM_R_No_2 += 1;
            COM_R_No_3 = 0;
            break;
        case -2:
        case 3:
            COM_R_No_1 = 0x15;
            COM_R_No_2 = 0;
            COM_R_No_3 = 0;
            break;
        }
    }
}

void lobby_act_24_02(void);
void lobby_act_24_02(void) {
    switch (lobby_cursor[1]) {
    case 0:
        COM_R_No_2 = 0;
        COM_R_No_3 = 0;
        COM_R_No_1 = 0x19;
        break;
    case 1:
        COM_R_No_2 = 0;
        COM_R_No_3 = 0;
        COM_R_No_1 = 0x1A;
        break;
    case 2:
        COM_R_No_2 = 0;
        COM_R_No_3 = 0;
        COM_R_No_1 = 0x1B;
        break;
    }
}

M2C_UNK nwSetMenu_DbRanking(M2C_UNK *);
void lobby_act_25_00();
void lobby_act_25_00(void) {
    COM_R_No_3 = 0;
    COM_R_No_2 += 1;
    Dcon_Work_Init();
    memset((s32) (void *)network_work, 0, 0x34);
    nfInit(3);
    nwSetMenu_DbRanking((void *)network_work);
}

void lobby_act_25_01(void);
void lobby_act_25_01(void) {
    if (Check_CallSign() == 0) {
        Scrap_RecvData();
        switch (nwSetMenu_DbRanking((void *)network_work)) {
        case -1:
            break;
        case -2:
            COM_R_No_1 = 0x18;
            COM_R_No_2 = 0;
            COM_R_No_3 = 0;
            break;
        }
    }
}

void Send_Req_TopRanking(u8 arg0, u16 arg1, u16 arg2);
extern u16 read_top_ranker_num;
extern u16 read_top_ranker_suu;
void lobby_act_25_02(void);
void lobby_act_25_02(void) {
    u16 sp1E;

    switch ((u8)COM_R_No_3) {
    case 0:
        COM_R_No_3 = (u8)COM_R_No_3 + 1;
        Send_Req_TopRankingTag();
        break;
    case 1:
        if (Check_RecvData(&sp1E) != 0) {
            switch (sp1E) {
            case 0x6851:
                Acc_TopRankingTag();
                COM_R_No_2 = 1;
                read_top_ranker_num = 1;
                read_top_ranker_suu = 5;
                COM_R_No_3 = 0;
                Send_Req_TopRanking(0, 1, 1);
                break;
            default:
                recv_data_lost(&sp1E);
                break;
            }
        }
        break;
    case 2:
        break;
    }
}

void Send_Req_TopRankingSuu(u8 arg0);
extern s8 top_rank_now;
void nwReq_TopRankingSuu(u8 arg0);
void nwReq_TopRankingSuu(u8 arg0) {
    top_rank_now = arg0;
    COM_R_No_2 = 3;
    COM_R_No_3 = 0;
    Send_Req_TopRankingSuu(arg0);
}

extern u16 read_top_ranker_num;
extern u16 read_top_ranker_suu;
extern u8 top_ranker_buffer[];
void nwReq_TopRankingData(u16 arg0);
void nwReq_TopRankingData(u16 arg0) {
    COM_R_No_2 = 3;
    read_top_ranker_suu = (s16)arg0 + 4;
    read_top_ranker_num = arg0;
    COM_R_No_3 = 0;
    memset((s32) (void *)top_ranker_buffer, 0, 0xF00);
    Send_Req_TopRanking((u8)top_rank_now, read_top_ranker_num, 1);
}

static void Acc_TopRankingSuu();
void Acc_TopRanking(void);
void lobby_act_25_03(void);
void lobby_act_25_03(void) {
    u16 sp1E;

    switch ((u8)COM_R_No_3) {
    case 0:
        if (Check_RecvData(&sp1E) != 0) {
            switch (sp1E) {
            case 0x6852:
                Acc_TopRankingSuu();
                Send_Req_RankRanking((u8)top_rank_now);
                break;
            case 0x6144:
                Acc_RankRanking();
                Send_Req_WinLose((u8)top_rank_now);
                break;
            case 0x6145:
                Acc_WinLose();
                COM_R_No_3 = 0;
                COM_R_No_2 = 1;
                break;
            case 0x6853:
                if (Check_RequestResult() == 0) {
                    Acc_TopRanking();
                    read_top_ranker_num += 1;
                    if (read_top_ranker_num > read_top_ranker_suu) {
                        COM_R_No_3 = 0;
                        COM_R_No_2 = 1;
                    } else {
                        Send_Req_TopRanking((u8)top_rank_now, read_top_ranker_num, 1);
                    }
                } else {
                    COM_R_No_3 = 0;
                    COM_R_No_2 = 1;
                }
                break;
            default:
                recv_data_lost(&sp1E);
                break;
            }
        }
        break;
    case 2:
        break;
    }
}

M2C_UNK nwSetMenu_DbDownLoad(M2C_UNK *);
void lobby_act_26_00();
void lobby_act_26_00(void) {
    COM_R_No_2 += 1;
    Dcon_Work_Init();
    memset((s32) (void *)network_work, 0, 0x34);
    nwSetMenu_DbDownLoad((void *)network_work);
}

extern u8 Hear_Come_Enable;
void lobby_act_26_01(void);
void lobby_act_26_01(void) {
    if (Check_CallSign() == 0) {
        Scrap_RecvData();
        switch (nwSetMenu_DbDownLoad((void *)network_work)) {
        case -1:
            break;
        case 1:
        case -2:
            Hear_Come_Enable = 1;
            COM_R_No_2 = 0;
            COM_R_No_3 = 0;
            COM_R_No_1 = 0x18;
            break;
        }
    }
}

void lobby_act_26_02(void);
void lobby_act_26_02(void) {
    u16 sp1E;

    switch ((u8)COM_R_No_3) {
    case 0:
        COM_R_No_3 = (u8)COM_R_No_3 + 1;
        Send_Req_DownLoadTag();
        break;
    case 1:
        if (Check_RecvData(&sp1E) != 0) {
            switch (sp1E) {
            case 0x6841:
                COM_R_No_2 = 1;
                COM_R_No_3 = 0;
                Acc_DownLoadTag();
                break;
            default:
                recv_data_lost(&sp1E);
                break;
            }
        }
        break;
    case 2:
        break;
    }
}

static void Send_Req_DownLoadData();
extern u8 *download_ptr;
extern u8 *RAM_FREE_WORK_START;
extern u16 read_download_num;
void nwReq_DownLoadData(s32 arg0);
void nwReq_DownLoadData(s32 arg0) {
    COM_R_No_2 = 3;
    COM_R_No_3 = 0;
    download_ptr = RAM_FREE_WORK_START + 0x10000;
    read_download_num = 0;
    Send_Req_DownLoadData(arg0);
}

void Acc_DownLoadPing(void);
static void Send_DownLoadPing();
void Acc_DownLoadData(void);
extern s16 download_split;
static void Acc_DownLoadHeader(void);
void lobby_act_26_03(void);
void lobby_act_26_03(void) {
    u16 sp1E;

    switch ((u8)COM_R_No_3) {
    case 0:
        if (Check_RecvData(&sp1E) != 0) {
            switch (sp1E) {
            case 0x6842:
                if (Check_RequestResult() == 0) {
                    Acc_DownLoadHeader();
                    nwInit_ProgressBar(download_split);
                } else {
                    COM_R_No_3 = 0;
                    network_work[0x11] = 1;
                    COM_R_No_2 = 1;
                }
                break;
            case 0x6843:
                if (Check_RequestResult() == 0) {
                    Acc_DownLoadData();
                    nwAdd_ProgressBar();
                } else {
                    COM_R_No_3 = 0;
                    network_work[0x11] = 1;
                    COM_R_No_2 = 1;
                }
                break;
            case 0x6844:
                COM_R_No_2 = 1;
                COM_R_No_3 = 0;
                nwSetMax_ProgressBar();
                break;
            case 0x6845:
                Acc_DownLoadPing();
                Send_DownLoadPing();
                break;
            default:
                recv_data_lost(&sp1E);
                break;
            }
        }
        break;
    case 2:
        break;
    }
}

M2C_UNK nwSetMenu_BalloonMessage(M2C_UNK *);
void lobby_act_27_00();
void lobby_act_27_00(void) {
    COM_R_No_2 += 1;
    Dcon_Work_Init();
    memset((s32) (void *)network_work, 0, 0x34);
    nwSetMenu_BalloonMessage((void *)network_work);
}

void lobby_act_27_01(void);
void lobby_act_27_01(void);
void lobby_act_27_01(void) {
    if (Check_CallSign() == 0) {
        Scrap_RecvData();
        switch ((s16)nwSetMenu_BalloonMessage((void *)network_work)) {
        case -1:
            break;
        case 0:
        case 1:
            COM_R_No_2 += 1;
            COM_R_No_3 = 0;
            break;
        case -2:
            COM_R_No_1 = 0x18;
            COM_R_No_2 = 0;
            COM_R_No_3 = 0;
            break;
        }
    }
}

void draw_dm23();
extern s32 USER_GAME_PARAM[];
extern u8 net_char_change;
extern u8 net_draw_skip;
void lobby_act_27_02(void);
void lobby_act_27_02(void);
void lobby_act_27_02(void) {
    Scrap_RecvData();
    switch (COM_R_No_3) {
    case 0:
        COM_R_No_3 += 1;
        set_net_vsconf((u8 *) USER_GAME_PARAM);
        Send_GameParamater();
        memory_card_move_init();
        dcon_tk_w[0x4] = 0x14;
        screen_fade_set(-1, 0x14, 1);
        break;
    case 1:
        dcon_tk_w[0x4] -= 1;
        if (dcon_tk_w[0x4] < 0) {
            COM_R_No_3 += 1;
        }
        break;
    case 2:
        net_char_change = 1;
        if (memory_card_move(1) != 0) {
            COM_R_No_3 += 1;
            Dcon_Work_Init();
            nwReload_LobbyChar(1);
            memset((s32) (void *)network_work, 0, 0x34);
            network_work[8] = lobby_cursor[1];
            nwSetMenu_DataBase((void *)network_work);
            dcon_tk_w[0x4] = 0x14;
            screen_fade_set(-1, 0x14, 0);
        } else {
            net_draw_skip = 1;
            GameTransSet((s32 *) draw_dm23);
        }
        break;
    case 3:
        dcon_tk_w[0x4] -= 1;
        if (dcon_tk_w[0x4] < 0) {
            COM_R_No_1 = 0x18;
            COM_R_No_2 = 1;
            COM_R_No_3 = 0;
        }
        break;
    }
}

M2C_UNK nwSetMenu_Invitation(u8 *);
extern u8 invitation_button[5];
extern u8 invitation_button_string[];
extern u8 invitation_button_suu;
extern u8 invitation_text_buffer[];
void lobby_act_28_00();
void lobby_act_28_00(void) {
    COM_R_No_2 = 2;
    COM_R_No_3 = 0;
    Dcon_Work_Init();
    memset((s32) network_work, 0, 0x34);
    memset((s32) (void *)invitation_text_buffer, 0, 0x300);
    memset((s32) invitation_button, 0, 5);
    memset((s32) (void *)invitation_button_string, 0, 0x280);
    invitation_button_suu = 0;
    nfInit(3);
    nwSetMenu_Invitation(network_work);
}

void lobby_act_28_01(void);
void lobby_act_28_01(void) {
    if (Check_CallSign() == 0) {
        Scrap_RecvData();
        switch (nwSetMenu_Invitation((void *)network_work)) {
        case -1:
            break;
        case -2:
            COM_R_No_1 = 0x15;
            COM_R_No_2 = 0;
            COM_R_No_3 = 0;
            break;
        }
    }
}

static void Send_Req_InvitationText(u8 arg0);
extern u8 invitation_button[5];
extern u8 invitation_button_string[];
extern u8 invitation_button_suu;
extern u8 invitation_text_buffer[];
void nwReq_InvitationText(u8 arg0);
void nwReq_InvitationText(u8 arg0) {
    COM_R_No_2 = 2;
    COM_R_No_3 = 1;
    memset((s32) (void *)invitation_text_buffer, 0, 0x300);
    memset((s32) invitation_button, 0, 5);
    memset((s32) (void *)invitation_button_string, 0, 0x280);
    invitation_button_suu = 0;
    Send_Req_InvitationText(arg0);
}

void Acc_InvitationText(void);
extern u8 free_request_num;
static void Acc_InvitationButton(void);
static void Send_Req_InvitationButton(u8 arg0);
void lobby_act_28_02(void);
void lobby_act_28_02(void) {
    u16 sp1E;

    switch (COM_R_No_3) {
    case 0:
        COM_R_No_3 += 1;
        Send_Req_InvitationText(0);
        break;
    case 1:
        if (Check_RecvData(&sp1E) != 0) {
            switch (sp1E) {
            case 0x6811:
                Acc_InvitationText();
                if ((u8)invitation_button_suu != 0) {
                    COM_R_No_3 += 1;
                    free_request_num = 1;
                    Send_Req_InvitationButton(invitation_button[0]);
                } else {
                    COM_R_No_2 = 1;
                    COM_R_No_3 = 0;
                }
                break;
            default:
                recv_data_lost(&sp1E);
                break;
            }
        }
        break;
    case 2:
        if (Check_RecvData(&sp1E) != 0) {
            switch (sp1E) {
            case 0x6813:
                Acc_InvitationButton();
                free_request_num += 1;
                if (free_request_num <= (u8)invitation_button_suu) {
                    Send_Req_InvitationButton(invitation_button[free_request_num - 1]);
                } else {
                    COM_R_No_2 = 1;
                    COM_R_No_3 = 0;
                }
                break;
            default:
                recv_data_lost(&sp1E);
                break;
            }
        }
        break;
    }
}

void nwReq_InvitationRequest(u8 arg0) {
    COM_R_No_2 = 3;
    COM_R_No_3 = 0;
    Send_Req_InvitationAgree(arg0);
}

void lobby_act_28_03(void);
void lobby_act_28_03(void) {
    u16 sp1E;

    switch ((u8)COM_R_No_3) {
    case 0:
        if (Check_RecvData(&sp1E) != 0) {
            switch (sp1E) {
            case 0x6812:
                Acc_Ans_InvitationAgree();
                COM_R_No_3 = 0;
                COM_R_No_2 = 1;
                break;
            default:
                recv_data_lost(&sp1E);
                break;
            }
        }
        break;
    case 2:
        break;
    }
}

static void Send_Req_PlazaJoin(u16 arg0);
M2C_UNK tk_dcon_junle_sel();
extern u8 COM_R_No_4;
extern s8 lobby_sound;
s32 lobby_act_13_00();
s32 lobby_act_13_00(void) {
    Scrap_RecvData();
    Dcon_Work_Init();
    COM_R_No_2 = 1;
    COM_R_No_3 = 0;
    COM_R_No_4 = 0;
    Shot_ptr = 0;
    lobby_sound = 0;
    form_tournament = 0;
    tk_dcon_junle_sel();
    set_rest_time();
    Send_Req_PlazaJoin(1);
    Send_Req_TrEntryJoin();
    Send_Req_TrEntryTime();
    return Send_Req_TournamentStatus();
}

static void Acc_TournamentStatus();
s32 tk_lever_ck(u8 *, s32, s32);
static void Acc_PlazaJoin();
extern u8 Tournament_status;
extern u16 rest_entry_time;
s32 Task_bar_ck(void);
void lobby_act_13_01(void);
void lobby_act_13_01(void) {
    u16 sp1E;

    if (Check_CallSign() == 0) {
        dcon_tk_w[0x4] = 0;
        if (Check_RecvData(&sp1E) != 0) {
            switch (sp1E) {
            case 0x7006:
                Acc_TournamentStatus();
                if (Tournament_status != 1) {
                    rest_entry_time = 0;
                }
                Send_Req_TrInfomation();
                Send_Req_TrEntryJoin();
                break;
            case 0x700C:
                Acc_TrInfomation();
                break;
            case 0x7007:
                Acc_TourEntryJoin();
                break;
            case 0x6205:
                Acc_PlazaJoin();
                break;
            default:
                recv_data_lost(&sp1E);
                break;
            }
        }
        if (Task_bar_ck() == 0) {
            if (tk_sw_on_ck(0x20) != 0) {
                Sound_Heart_SYSTEM(0, 0x92);
                COM_R_No_2 += 1;
                Shot_ptr = 1;
                dcon_tk_w[0x4] = 0;
            } else if (tk_sw_on_ck(0x10) != 0) {
                Sound_Heart_SYSTEM(0, 0x93);
                COM_R_No_1 = 0x15;
                COM_R_No_2 = 0;
                COM_R_No_3 = 0;
            } else {
                tk_lever_ck((u8 *)&lobby_cursor[1], 1, 2);
            }
        }
    }
}

extern s8 My_Partner_Type;
extern s8 Play_Junle;
static void Send_Req_PlazaEntry(u16 arg0);
void lobby_act_13_02(void);
void lobby_act_13_02(void) {
    s32 entry;

    Scrap_RecvData();
    My_Partner_Type = 0;
    dcon_tk_w[0x4] = 0;
    Play_Junle = lobby_cursor[1];
    switch (lobby_cursor[1]) {
    case 0:
    case 1:
        entry = (u16) lobby_cursor[1];
        entry += 1;
        Send_Req_PlazaEntry(entry);
        COM_R_No_3 = 0;
        COM_R_No_2 += 1;
        break;
    }
}

static s32 Send_Req_TournamentStatus();
void lobby_act_13_03(void);
void lobby_act_13_03(void) {
    u16 sp1E;

    if (Check_RecvData(&sp1E) != 0) {
        switch (sp1E) {
        case 0x6207:
            if (Check_RequestResult() == 0) {
                if (Play_Junle == 0) {
                    COM_R_No_1 = 1;
                    COM_R_No_2 = 0;
                    COM_R_No_3 = 0;
                    COM_R_No_4 = 0;
                } else {
                    COM_R_No_2 += 1;
                    Send_Req_TournamentStatus();
                }
            } else {
                COM_R_No_1 = 0xD;
                COM_R_No_2 = 0;
                COM_R_No_3 = 0;
                COM_R_No_4 = 0;
                lobby_cursor[1] = 0;
            }
            break;
        default:
            recv_data_lost(&sp1E);
            break;
        }
    }
}

void lobby_act_13_04(void);
void lobby_act_13_04(void) {
    u16 sp1E;

    if (Check_RecvData(&sp1E) != 0) {
        switch (sp1E) {
        case 0x7006:
            Acc_TournamentStatus();
            COM_R_No_2 = 0;
            COM_R_No_3 = 0;
            COM_R_No_4 = 0;
            COM_R_No_1 = 0x11;
            break;
        default:
            recv_data_lost(&sp1E);
            break;
        }
    }
}

s32 lobby_act_13_00();
extern u8 form_tournament;
extern s8 lobby_cursor[8];
void lobby_act_13_05();
void lobby_act_13_05(void) {
    if (form_tournament == 0) {
        lobby_cursor[2] = 0;
        lobby_cursor[1] = 0;
        lobby_cursor[0] = 0;
    } else {
        lobby_cursor[0] = 0;
        lobby_cursor[1] = 1;
        lobby_cursor[2] = 0;
    }
    lobby_act_13_00();
}

void lobby_act_01_00(void) {
    Shot_ptr = 0;
    COM_R_No_2 += 1;
}

static void Send_Req_LobbyJoin(u16 arg0);
static void Send_Req_PlazaJoin(u16 arg0);
M2C_UNK tk_dcon_in_junle();
extern u16 LOBBY_JOIN[];
void lobby_act_01_01();
void lobby_act_01_01(void) {
    Scrap_RecvData();
    COM_R_No_2 += 1;
    Dcon_Work_Init();
    tk_dcon_in_junle();
    Send_Req_PlazaJoin(1);
    memset((s32) (void *)LOBBY_JOIN, 0, 0x14);
    Send_Req_LobbyJoin(2);
    Send_Req_LobbyJoin(3);
}

void lobby_act_01_02();
void lobby_act_01_02(void) {
    Scrap_RecvData();
    COM_R_No_2 += 1;
}

static void Acc_CallSign();
static void Acc_CallSign();
static void Acc_LobbyJoin();
static void Acc_LobbyJoin();
static void Acc_LobbyJoin();
static void Acc_LobbyJoin();
extern u16 USER_WIN;
extern u16 USER_LOSE;
extern u8 menu_sel_tbl__776[];
void tk_lever_ck4(s8 *, s32, s32, u8 *);
void lobby_act_01_03(void);
void lobby_act_01_03(void) {
    u16 sp1E;

    if (Check_CallSign() != 0) {
        return;
    }
    if (Check_RecvData(&sp1E) != 0) {
        switch (sp1E) {
        case 0x6708:
            Acc_CallSign();
            return;
        case 0x6205:
            Acc_PlazaJoin();
            break;
        case 0x6303:
            Acc_LobbyJoin();
            break;
        case 0x6307:
            Acc_PlazaRemove();
            COM_R_No_3 = 0;
            COM_R_No_2 = 6;
            return;
        default:
            recv_data_lost(&sp1E);
            break;
        }
    }
    if (Task_bar_ck() == 0) {
        if (tk_sw_on_ck(0x20) != 0) {
            Sound_Heart_SYSTEM(0, 0x92);
            Shot_ptr = 1;
            COM_R_No_2 += 1;
            dcon_tk_w[4] = 0x10;
        } else if (tk_sw_on_ck(0x10) != 0) {
            Sound_Heart_SYSTEM(0, 0x93);
            COM_R_No_2 = 6;
            COM_R_No_3 = 2;
        } else if ((USER_WIN + USER_LOSE) >= 50) {
            tk_lever_ck4(&lobby_cursor[2], 4, 2, &menu_sel_tbl__776[5]);
        } else {
            tk_lever_ck4(&lobby_cursor[2], 4, 2, menu_sel_tbl__776);
        }
    }
}

extern s8 Cursor_ptr;
M2C_UNK nwSetEff_AutoFight(M2C_UNK, s8 *);
extern s8 Wait_cancel_flag;
static void Send_Req_LobbyEntry(u16 arg0);
void lobby_act_08_00();
M2C_UNK search_init();
M2C_UNK search_move();
void lobby_act_01_04();
void lobby_act_01_04(void) {
    Scrap_RecvData();
    if (lobby_cursor[2] == 0) {
        COM_R_No_3 = 0;
        COM_R_No_2 += 1;
        Send_Req_LobbyEntry(1);
        return;
    }
    dcon_tk_w[0x4] = (s16) (dcon_tk_w[0x4] - 1);
    if (dcon_tk_w[0x4] < 0) {
        dcon_tk_w[0x4] = 0;
        Dcon_Work_Init();
        switch (lobby_cursor[2]) {                  /* irregular */
        case 1:
            COM_R_No_1 = 5;
            COM_R_No_2 = 0;
            COM_R_No_3 = 0;
            Cursor_ptr = 0;
            Shot_ptr = 0;
            Wait_cancel_flag = 0;
            nwSetEff_AutoFight(1, &Cursor_ptr);
            return;
        case 2:
            COM_R_No_1 = 6;
            COM_R_No_2 = 0;
            COM_R_No_3 = 0;
            Cursor_ptr = 0;
            Shot_ptr = 0;
            Wait_cancel_flag = 0;
            nwSetEff_AutoFight(2, &Cursor_ptr);
            return;
        case 3:
            COM_R_No_1 = 7;
            COM_R_No_2 = 0;
            COM_R_No_3 = 0;
            Cursor_ptr = 0;
            Shot_ptr = 0;
            VS_USER_FAIL = 0;
            search_init();
            search_move();
            return;
        case 4:
            COM_R_No_1 = 8;
            COM_R_No_2 = 0;
            COM_R_No_3 = 0;
            Cursor_ptr = 0;
            Shot_ptr = 0;
            lobby_act_08_00();
            break;
        }
    }
}

extern s8 RoomErrorFlag;
extern s8 FirstRoomNo;
extern s8 RoomDispCount;
extern s8 RoomPageNo;
extern u16 wait_join;
void lobby_act_01_05(void);
void lobby_act_01_05(void) {
    u16 sp1E;

    if (Check_RecvData(&sp1E) != 0) {
        switch (sp1E) {
        case 0x6305:
            if (Check_RequestResult() == 0) {
                COM_R_No_1 = 2;
                COM_R_No_2 = 0;
                COM_R_No_3 = 0;
                COM_R_No_4 = 0;
                RoomDispCount = 0;
                RoomPageNo = 0;
                RoomErrorFlag = 0;
                Cursor_ptr = 0;
                Shot_ptr = 0;
                wait_join = 0;
                FirstRoomNo = 1;
            } else {
                COM_R_No_2 = 0;
                COM_R_No_3 = 0;
                lobby_cursor[2] = 0;
                dcon_tk_w[0x4] = 0;
            }
            break;
        default:
            recv_data_lost(&sp1E);
            break;
        }
    }
}

static void Send_Req_PlazaExit();
void lobby_act_01_06(void);
void lobby_act_01_06(void) {
    u16 sp1E;

    switch ((u8)COM_R_No_3) {
    case 0:
        COM_R_No_3 += 1;
        dcon_tk_w[4] = 0x5C;
        nwSetEff_FreeDialog(0x14, anser_string);
    case 1:
        Scrap_RecvData();
        dcon_tk_w[4] -= 1;
        if (dcon_tk_w[4] > 0) {
            break;
        }
    case 2:
        COM_R_No_3 += 1;
        Send_Req_PlazaExit();
        break;
    case 3:
        if (Check_RecvData(&sp1E) != 0) {
            switch (sp1E) {
            case 0x6306:
                if (Check_RequestResult() == 0) {
                    COM_R_No_1 = 0xD;
                    COM_R_No_2 = 0;
                    COM_R_No_3 = 0;
                    lobby_cursor[2] = 0;
                    dcon_tk_w[4] = 0;
                } else {
                    COM_R_No_2 = 0;
                    COM_R_No_3 = 0;
                    lobby_cursor[2] = 0;
                    dcon_tk_w[4] = 0;
                    tk_erase_dialog(0x14);
                }
                break;
            default:
                recv_data_lost(&sp1E);
                break;
            }
        }
        break;
    }
}

extern u16 wait_join;
static void Send_Req_RoomMax();
extern u8 COM_R_No_3;
extern u8 COM_R_No_2;
extern u8 COM_R_No_4;
extern s8 RoomErrorFlag;
extern s8 Shot_ptr;
M2C_UNK net_vs_room_obj();
extern s8 Cursor_ptr;
extern s8 FirstRoomNo;
extern s8 RoomDispCount;
extern u8 RoomInfo[];
extern s8 RoomPageNo;

void lobby_act_02_00(void) {
    Scrap_RecvData();
    COM_R_No_3 = 0;
    COM_R_No_2 += 1;
    FirstRoomNo = (RoomPageNo * 0xA) + 1;
    COM_R_No_4 = 0;
    RoomDispCount = 0;
    RoomErrorFlag = 0;
    Cursor_ptr = 0;
    Shot_ptr = 0;
    wait_join = 0;
    memset((s32) (void *)RoomInfo, 0, 0x2D0);
    Send_Req_RoomMax();
    Dcon_Work_Init();
    net_vs_room_obj_init();
    net_vs_room_obj();
}

static void Acc_RoomMax();
extern s16 ROOM_SUU;
extern u8 RoomPageMax;
void lobby_act_02_01(void);
void lobby_act_02_01(void);
void lobby_act_02_01(void) {
    u16 sp1E;

    if (Check_RecvData(&sp1E) != 0) {
        switch (sp1E) {
        case 0x6401:
            COM_R_No_2 += 1;
            Acc_RoomMax();
            RoomPageMax = ((s16) ROOM_SUU - 1) / 10;
            if (FirstRoomNo > (s16) ROOM_SUU - 9) {
                FirstRoomNo = (s16) ROOM_SUU - (s16) ROOM_SUU % 10 + 1;
            }
            if ((s8) RoomPageMax < RoomPageNo) {
                RoomPageNo = RoomPageMax;
                FirstRoomNo = RoomPageNo * 10 + 1;
            }
            break;
        default:
            recv_data_lost(&sp1E);
            break;
        }
    }
}

void Acc_RoomJoin(void);
void Acc_RoomJoin(void);
void Acc_RoomJoin(void);
void Acc_RoomTitle(void);
void Acc_RoomTitle(void);
void Acc_RoomStatus(void);
static void Send_Req_RoomJoin(u16 arg0);
static s32 Unit2ClientUnit(u8 arg0, u16 arg1);
static void Send_Req_RoomTitle(u16 arg0);
static void Send_Req_RoomStatus(u16 arg0);
void lobby_act_02_02(void);
void lobby_act_02_02(void) {
    u16 sp3E;
    s32 ok;
    s32 i;
    s32 no;

    switch (COM_R_No_3) {
    case 0:
        COM_R_No_3 += 1;
        RoomDispCount = 0;
        memset((s32) (void *)RoomInfo, 0, 0x2D0);
        no = FirstRoomNo;
        for (i = 0; i < 10; i++) {
            *(u16 *)(RoomInfo + i * 0x48) = no++;
            *(RoomInfo + 6 + i * 0x48) = 0;
        }
        dcon_tk_w[4] = RoomDispCount;
    case 1:
        no = FirstRoomNo + dcon_tk_w[4];
        Send_Req_RoomJoin(no);
        Send_Req_RoomStatus(no);
        Send_Req_RoomTitle(no);
        no += 1;
        dcon_tk_w[4] += 1;
        i = no - FirstRoomNo;
        if (no > (s16) ROOM_SUU || i > 9) {
            dcon_tk_w[4] = 0;
            COM_R_No_3 += 1;
        }
        break;
    case 2:
        if (Check_RecvData(&sp3E) != 0) {
            switch (sp3E) {
            case 0x6403:
                if (Check_RequestResult() == 0) {
                    Acc_RoomJoin();
                } else {
                    COM_R_No_3 += 1;
                    return;
                }
                break;
            case 0x6404:
                if (Check_RequestResult() == 0) {
                    Acc_RoomStatus();
                } else {
                    COM_R_No_3 += 1;
                    return;
                }
                break;
            case 0x6402:
                if (Check_RequestResult() == 0) {
                    Acc_RoomTitle();
                } else {
                    COM_R_No_3 += 1;
                    return;
                }
                break;
            default:
                recv_data_lost(&sp3E);
                break;
            }
            ok = 1;
            RoomDispCount = 0;
            for (i = 0; i < 10; i++) {
                no = FirstRoomNo + i;
                if (no > (s16) ROOM_SUU) {
                    break;
                }
                if ((*(RoomInfo + 6 + (u16) Unit2ClientUnit(0xA, no) * 0x48) & 7) != 7) {
                    ok = 0;
                    break;
                }
                RoomDispCount += 1;
            }
            if (ok != 0) {
                FirstRoomNo += 10;
                if (FirstRoomNo > (s16) ROOM_SUU) {
                    FirstRoomNo = (s16) ROOM_SUU;
                }
                COM_R_No_2 += 1;
                COM_R_No_3 = 0;
            }
        }
        break;
    case 3:
        FirstRoomNo += 10;
        if (FirstRoomNo > (s16) ROOM_SUU) {
            FirstRoomNo = (s16) ROOM_SUU;
        }
        COM_R_No_2 += 1;
        COM_R_No_3 = 0;
        break;
    }
}

void Send_Req_RoomEntry(u16 arg0);
extern u8 COM_R_No_5;
extern s16 Vs_Cnt_0;
extern s16 CHAT_LOG_VIEW;
extern s8 RoomInNo;
extern u8 RoomPageMax;
void lobby_act_02_03(void);
void lobby_act_02_03(void) {
    u16 sp1E;
    u8 state;

    if (Check_CallSign() == 0) {
        if (Check_RecvData(&sp1E) != 0) {
            switch (sp1E) {
            case 0x6404:
                Acc_RoomStatus();
                break;
            case 0x6403:
                Acc_RoomJoin();
                break;
            case 0x6402:
                Acc_RoomTitle();
                break;
            case 0x6708:
                Acc_CallSign();
                return;
            case 0x640C:
                Acc_LobbyRemove();
                COM_R_No_3 = 0;
                COM_R_No_2 = 6;
                return;
            default:
                recv_data_lost(&sp1E);
                break;
            }
        }
        if (Task_bar_ck() == 0) {
            if (tk_sw_on_ck(0x20) != 0) {
                state = *(RoomInfo + 4 + (Cursor_ptr * 0x48));
                if (state == 4) {
                    Sound_Heart_SYSTEM(0, 0x92);
                    COM_R_No_2 = 5;
                    RoomErrorFlag = 1;
                    Shot_ptr = 1;
                    COM_R_No_3 = 0;
                    Vs_Cnt_0 = 0;
                    tk_disp_dialog(0x48);
                } else if (state == 7) {
                    Sound_Heart_SYSTEM(0, 0x92);
                    COM_R_No_2 = 5;
                    RoomErrorFlag = 2;
                    Shot_ptr = 1;
                    COM_R_No_3 = 0;
                    Vs_Cnt_0 = 0;
                    tk_disp_dialog(0x47);
                } else {
                    Sound_Heart_SYSTEM(0, 0x92);
                    Send_Req_RoomEntry(*(u16 *)(RoomInfo + (Cursor_ptr * 0x48)));
                    COM_R_No_2 += 1;
                    Shot_ptr = 1;
                    COM_R_No_3 = 0;
                    COM_R_No_4 = 0;
                    COM_R_No_5 = 0;
                    RoomErrorFlag = 0;
                    CHAT_LOG_VIEW = 0;
                    dcon_tk_w[0x4] = 0;
                    RoomInNo = Cursor_ptr;
                }
            } else if (tk_sw_on_ck(0x10) != 0) {
                Sound_Heart_SYSTEM(0, 0x93);
                COM_R_No_2 = 6;
                COM_R_No_3 = 2;
            } else if (tk_lever_ck((u8 *)&RoomPageNo, RoomPageMax, 3) != 0) {
                COM_R_No_2 = 2;
                COM_R_No_3 = 0;
                Cursor_ptr = 0;
                FirstRoomNo = (RoomPageNo * 0xA) + 1;
                RoomDispCount = 0;
            } else { s32 c = RoomDispCount; if (c != 0) { tk_lever_ck((u8 *)&Cursor_ptr, (u8)((s8)c - 1), 2); } }
        }
    }
}

extern s16 Vs_Cnt_0;
void lobby_act_02_04(void);
void lobby_act_02_04(void) {
    u16 sp1E;

    if (Check_RecvData(&sp1E) != 0) {
        switch (sp1E) {
        case 0x6406:
            if (Check_RequestResult() == 0) {
                COM_R_No_1 = 0xB;
                COM_R_No_2 = 0;
                COM_R_No_3 = 0;
            } else {
                GetAnserString();
                COM_R_No_2 = 5;
                RoomErrorFlag = 3;
                COM_R_No_3 = 0;
                Shot_ptr = 0;
                Vs_Cnt_0 = 0;
                nwSetEff_FreeDialog(0x14, anser_string);
            }
            break;
        default:
            recv_data_lost(&sp1E);
            break;
        }
    }
}

M2C_UNK Acc_ChatMessage(void);
M2C_UNK Acc_ChatMessage(void);
M2C_UNK Acc_ChatMessage(void);
void lobby_act_02_05(void);
void lobby_act_02_05(void) {
    u16 sp1E;

    if (Check_CallSign() == 0) {
        if (Check_RecvData(&sp1E) != 0) {
            switch (sp1E) {
            case 0x6702:
                Acc_ChatMessage();
                break;
            case 0x7006:
                Acc_TournamentStatus();
                break;
            case 0x6403:
                Acc_RoomJoin();
                break;
            case 0x6708:
                Acc_CallSign();
                RoomErrorFlag = 0;
                Vs_Cnt_0 = 0x258;
                return;
            default:
                recv_data_lost(&sp1E);
                break;
            }
        }
        if ((Vs_Cnt_0++ >= 0x258) || ((Vs_Cnt_0 >= 0x3C) && (tk_sw_on_ck(0x30) != 0))) {
            COM_R_No_2 = 3;
            COM_R_No_3 = 0;
            Shot_ptr = 0;
            if ((s8)RoomErrorFlag == 1) {
                tk_erase_dialog(0x48);
            } else if ((s8)RoomErrorFlag == 2) {
                tk_erase_dialog(0x47);
            } else {
                tk_erase_dialog(0x14);
            }
            RoomErrorFlag = 0;
        }
    }
}

static void Send_Req_LobbyExit();
void lobby_act_02_06(void);
void lobby_act_02_06(void) {
    u16 sp1E;

    switch ((u8)COM_R_No_3) {
    case 0:
        COM_R_No_3 += 1;
        dcon_tk_w[4] = 0x5C;
        nwSetEff_FreeDialog(0x14, anser_string);
    case 1:
        Scrap_RecvData();
        dcon_tk_w[4] -= 1;
        if (dcon_tk_w[4] > 0) {
            break;
        }
    case 2:
        COM_R_No_3 += 1;
        Send_Req_LobbyExit();
        break;
    case 3:
        if (Check_RecvData(&sp1E) != 0) {
            switch (sp1E) {
            case 0x6408:
                if (Check_RequestResult() == 0) {
                    COM_R_No_1 = 1;
                    COM_R_No_2 = 0;
                    COM_R_No_3 = 0;
                    lobby_cursor[2] = 0;
                    dcon_tk_w[4] = 0;
                } else {
                    COM_R_No_2 = 0;
                    COM_R_No_3 = 0;
                    lobby_cursor[2] = 0;
                    dcon_tk_w[4] = 0;
                    tk_erase_dialog(0x14);
                }
                break;
            default:
                recv_data_lost(&sp1E);
                break;
            }
        }
        break;
    }
}

void lobby_act_11_00(void) {
    COM_R_No_2 += 1;
    chat_msg_clean();
}

extern u16 wait_join;
extern u8 COM_R_No_2;
M2C_UNK net_vs_room_set();
extern s8 Cursor_ptr;

void lobby_act_11_01(void) {
    COM_R_No_2 += 1;
    Dcon_Work_Init();
    Cursor_ptr = 0;
    wait_join = 0;
    net_vs_room_set();
}

M2C_UNK chat_msg_disp();
M2C_UNK chat_msg_disp();
M2C_UNK chat_msg_disp();
static void Send_Req_WaitJoin();
extern s16 CHAT_LOG_VIEW;
extern s8 RoomInNo;
void lobby_act_11_02(void);
void lobby_act_11_02(void) {
    chat_msg_disp();
    COM_R_No_3 = 0;
    COM_R_No_4 = 0;
    CHAT_LOG_VIEW = 0;
    Shot_ptr = 0;
    COM_R_No_2 += 1;
    dcon_tk_w[0x4] = 0;
    Send_Req_TournamentStatus();
    Send_Req_RoomJoin(*(u16 *)(RoomInfo + (RoomInNo * 0x48)));
    Send_Req_WaitJoin();
}

static void Acc_WaitJoin();
static void Acc_WaitJoin();
void edit_chat_msg(void);
s32 kb_input_ck();
extern s8 kbd[8];
void lobby_act_11_03(void);
void lobby_act_11_03(void);
void lobby_act_11_03(void) {
    u16 sp1E;

    if (Check_CallSign() == 0) {
        chat_msg_disp();
        if (Check_RecvData(&sp1E) != 0) {
            switch (sp1E) {
            case 0x7006:
                Acc_TournamentStatus();
                break;
            case 0x6702:
                Acc_ChatMessage();
                break;
            case 0x6402:
                Acc_RoomTitle();
                break;
            case 0x6403:
                Acc_RoomJoin();
                break;
            case 0x6506:
                Acc_WaitJoin();
                break;
            case 0x6708:
                Acc_CallSign();
                return;
            case 0x6505:
                Acc_RoomRemove();
                COM_R_No_2 = 6;
                COM_R_No_3 = 0;
                return;
            default:
                recv_data_lost(&sp1E);
                break;
            }
        }
        if (Task_bar_ck() == 0) {
            if (COM_R_No_4 == 0) {
                if (tk_sw_on_ck(0x800) != 0 || ((u8)kbd[5] & 8) != 0) {
                    CHAT_LOG_VIEW ^= 1;
                } else if (CHAT_LOG_VIEW != 0 && tk_sw_on_ck(0x10) != 0) {
                    CHAT_LOG_VIEW = 0;
                    return;
                }
                if (CHAT_LOG_VIEW != 0) {
                    if (tk_sw_on_ck(0x10) == 0) {
                        return;
                    }
                    CHAT_LOG_VIEW = 0;
                }
                if (tk_sw_on_ck(0x20) != 0) {
                    Sound_Heart_SYSTEM(0, 0x92);
                    switch (Cursor_ptr) {
                    case 0:
                        COM_R_No_2 = 4;
                        COM_R_No_3 = 0;
                        Shot_ptr = 1;
                        dcon_tk_w[4] = 0x10;
                        break;
                    case 2:
                        COM_R_No_2 = 5;
                        COM_R_No_3 = 0;
                        Shot_ptr = 1;
                        dcon_tk_w[4] = 0x10;
                        break;
                    case 1:
                        COM_R_No_4 += 1;
                        COM_R_No_5 = 0;
                        break;
                    }
                } else if (tk_sw_on_ck(0x10) != 0) {
                    Sound_Heart_SYSTEM(0, 0x93);
                    COM_R_No_2 = 6;
                    COM_R_No_3 = 2;
                } else if (kb_input_ck() != 0) {
                    COM_R_No_4 += 1;
                    COM_R_No_5 = 0;
                    edit_chat_msg();
                } else if (tk_sw_on_ck(4) != 0) {
                    if (Cursor_ptr == 2) {
                        Cursor_ptr = 0;
                        Sound_Heart_SYSTEM(0, 0x90);
                    }
                } else if (tk_sw_on_ck(8) != 0) {
                    if (Cursor_ptr == 0) {
                        Cursor_ptr = 2;
                        Sound_Heart_SYSTEM(0, 0x90);
                    }
                }
            } else {
                edit_chat_msg();
                return;
            }
        }
    }
}

extern u8 COM_R_No_4;
extern s8 Cursor_ptr;
M2C_UNK search_init();
M2C_UNK search_move();
void lobby_act_11_04();
void lobby_act_11_04(void) {
    u16 sp1E;

    chat_msg_disp();
    if (Check_RecvData(&sp1E) != 0) {
        switch (sp1E) {                             /* irregular */
        case 0x7006:
            Acc_TournamentStatus();
            goto block_15;
        case 0x6702:
            Acc_ChatMessage();
            goto block_15;
        case 0x6402:
            Acc_RoomTitle();
            goto block_15;
        case 0x6403:
            Acc_RoomJoin();
            goto block_15;
        case 0x6506:
            Acc_WaitJoin();
            goto block_15;
        case 0x6505:
            Acc_RoomRemove();
            COM_R_No_3 = 0;
            COM_R_No_2 = 6;
            return;
        default:
            recv_data_lost(&sp1E);
            goto block_15;
        }
    } else {
block_15:
        dcon_tk_w[0x4] = (s16) (dcon_tk_w[0x4] - 1);
        if (dcon_tk_w[0x4] < 0) {
            COM_R_No_1 = 4;
            COM_R_No_2 = 0;
            COM_R_No_3 = 0;
            COM_R_No_4 = 0;
            Cursor_ptr = 0;
            Shot_ptr = 0;
            VS_USER_FAIL = 0;
            Dcon_Work_Init();
            search_init();
            search_move();
            dcon_tk_w[0x4] = 0;
        }
    }
}

extern u8 COM_R_No_3;
extern u8 COM_R_No_2;
extern s16 dcon_tk_w[];
extern u8 COM_R_No_1;
extern s8 Shot_ptr;
extern s8 VS_USER_FAIL;
static void Send_Req_MatchingEntry(void);
extern s8 Cursor_ptr1;
extern s8 PS_shot_flag;
extern u16 wait_join;

void lobby_act_11_05(void) {
    u16 sp1E;

    chat_msg_disp();
    if (Check_RecvData(&sp1E) != 0) {
        switch (sp1E) {                             /* irregular */
        case 0x7006:
            Acc_TournamentStatus();
            goto block_15;
        case 0x6702:
            Acc_ChatMessage();
            goto block_15;
        case 0x6402:
            Acc_RoomTitle();
            goto block_15;
        case 0x6403:
            Acc_RoomJoin();
            goto block_15;
        case 0x6506:
            Acc_WaitJoin();
            goto block_15;
        case 0x6505:
            Acc_RoomRemove();
            COM_R_No_3 = 0;
            COM_R_No_2 = 6;
            return;
        default:
            recv_data_lost(&sp1E);
            goto block_15;
        }
    } else {
block_15:
        dcon_tk_w[0x4] = (s16) (dcon_tk_w[0x4] - 1);
        if (dcon_tk_w[0x4] < 0) {
            COM_R_No_1 = 3;
            COM_R_No_2 = 0;
            Shot_ptr = 0;
            Cursor_ptr1 = 0;
            PS_shot_flag = 0;
            VS_USER_FAIL = 0;
            Send_Req_MatchingEntry();
            wait_join += 1;
        }
    }
}

static void Send_Req_RoomExit();
void lobby_act_11_06(void);
void lobby_act_11_06(void);
void lobby_act_11_06(void) {
    u16 sp1E;

    switch (COM_R_No_3) {
    case 0:
        COM_R_No_3 += 1;
        dcon_tk_w[4] = 0x5C;
        nwSetEff_FreeDialog(0x14, anser_string);
        /* fallthrough */
    case 1:
        Scrap_RecvData();
        dcon_tk_w[4] -= 1;
        if (dcon_tk_w[4] > 0) {
            break;
        }
        /* fallthrough */
    case 2:
        COM_R_No_3 += 1;
        Send_Req_RoomExit();
        break;
    case 3:
        if (Check_RecvData(&sp1E) != 0) {
            switch (sp1E) {
            case 0x7006:
                Acc_TournamentStatus();
                break;
            case 0x6702:
                Acc_ChatMessage();
                break;
            case 0x6402:
                Acc_RoomTitle();
                break;
            case 0x6501:
                if (Check_RequestResult() == 0) {
                    COM_R_No_1 = 2;
                    COM_R_No_2 = 0;
                    COM_R_No_3 = 0;
                } else {
                    COM_R_No_2 = 0;
                    COM_R_No_3 = 0;
                    tk_erase_dialog(0x14);
                }
                break;
            case 0x6403:
                Acc_RoomJoin();
                break;
            case 0x6506:
                Acc_WaitJoin();
                break;
            default:
                recv_data_lost(&sp1E);
                break;
            }
        }
        break;
    }
}

static void To_ReadyBattle();
static void To_VsUserLost();
static void To_VsUserLost();
static void To_VsUserLost();
static void To_VsUserLost();
static void To_ReadyBattle();
static void Send_Req_MatchingEntryCancel();
void lobby_act_03_00(void);
void lobby_act_03_00(void) {
    u16 sp1E;

    chat_msg_disp();
    if (Check_RecvData(&sp1E) != 0) {
        switch (sp1E) {
        case 0x6702:
            Acc_ChatMessage();
            break;
        case 0x7006:
            Acc_TournamentStatus();
            break;
        case 0x6403:
            Acc_RoomJoin();
            break;
        case 0x6506:
            Acc_WaitJoin();
            break;
        case 0x6901:
            To_ReadyBattle();
            return;
        case 0x6504:
            if (Check_RequestResult() != 0) {
                COM_R_No_1 = 0xB;
                COM_R_No_3 = 0;
                COM_R_No_2 = 2;
            }
            break;
        case 0x6505:
            Acc_RoomRemove();
            COM_R_No_3 = 0;
            COM_R_No_2 = 2;
            return;
        default:
            if (VS_USER_FAIL != 0) {
                To_VsUserLost();
                return;
            }
            recv_data_lost(&sp1E);
            break;
        }
    }
    if (COM_R_No_4 != 0) {
        edit_chat_msg();
    } else if ((tk_sw_on_ck(0x20) != 0) && (Cursor_ptr1 == 2)) {
        Send_Req_MatchingEntryCancel();
        COM_R_No_2 += 1;
        PS_shot_flag = 1;
        Sound_Heart_SYSTEM(0, 0x92);
    } else if (kb_input_ck() != 0) {
        COM_R_No_4 += 1;
        COM_R_No_5 = 0;
    } else if (tk_sw_on_ck(4) != 0) {
        if (Cursor_ptr1 == 2) {
            Cursor_ptr1 = 0;
            Sound_Heart_SYSTEM(0, 0x90);
        }
    } else if (((tk_sw_on_ck(8) != 0) || (tk_sw_on_ck(0x10) != 0)) && (Cursor_ptr1 == 0)) {
        Cursor_ptr1 = 2;
        Sound_Heart_SYSTEM(0, 0x90);
    }
}

extern u16 wait_join;
extern u8 COM_R_No_1;
extern u8 COM_R_No_3;
extern u8 COM_R_No_2;
extern s8 VS_USER_FAIL;

void lobby_act_03_01(void) {
    u16 sp1E;

    chat_msg_disp();
    if (Check_RecvData(&sp1E) != 0) {
        switch (sp1E) {                             /* irregular */
        case 0x6702:
            Acc_ChatMessage();
            return;
        case 0x7006:
            Acc_TournamentStatus();
            return;
        case 0x6403:
            Acc_RoomJoin();
            return;
        case 0x6901:
            To_ReadyBattle();
            return;
        case 0x6504:
            if (Check_RequestResult() == 0) {
                COM_R_No_1 = 0xB;
                COM_R_No_3 = 0;
                COM_R_No_2 = 2;
                if (wait_join != 0) {
                    wait_join -= 1;
                    return;
                }
            } else {
                COM_R_No_2 = 0;
                COM_R_No_3 = 0;
                return;
            }
            break;
        case 0x6505:
            Acc_RoomRemove();
            COM_R_No_3 = 0;
            COM_R_No_2 = 2;
            return;
        default:
            if (VS_USER_FAIL != 0) {
                To_VsUserLost();
                return;
            }
            recv_data_lost(&sp1E);
            break;
        }
    }
}

void lobby_act_03_02(void);
void lobby_act_03_02(void) {
    u16 sp1E;

    chat_msg_disp();
    if (Check_RecvData(&sp1E) != 0) {
        switch (sp1E) {
        case 0x7006:
            Acc_TournamentStatus();
            break;
        case 0x6702:
            Acc_ChatMessage();
            break;
        case 0x6506:
            Acc_WaitJoin();
            break;
        case 0x6402:
            Acc_RoomTitle();
            break;
        case 0x6403:
            Acc_RoomJoin();
            break;
        case 0x6901:
            To_ReadyBattle();
            return;
        case 0x6501:
            if (Check_RequestResult() == 0) {
                COM_R_No_1 = 2;
                COM_R_No_2 = 0;
                COM_R_No_3 = 0;
            } else {
                COM_R_No_1 = 0xB;
                COM_R_No_2 = 0;
                COM_R_No_3 = 0;
            }
            return;
        case 0x6504:
            if (Check_RequestResult() == 0) {
                COM_R_No_3 = 3;
            } else {
                COM_R_No_2 = 0;
                COM_R_No_3 = 0;
            }
            break;
        default:
            recv_data_lost(&sp1E);
            break;
        }
    }
    switch (COM_R_No_3) {
    case 0:
        COM_R_No_3 += 1;
        dcon_tk_w[4] = 0x5C;
        nwSetEff_FreeDialog(0x14, anser_string);
    case 1:
        dcon_tk_w[4] -= 1;
        if (dcon_tk_w[4] <= 0) {
            COM_R_No_3 += 1;
            tk_erase_dialog(0x14);
            Send_Req_MatchingEntryCancel();
        }
        break;
    case 2:
        break;
    case 3:
        COM_R_No_3 += 1;
        Send_Req_RoomExit();
        break;
    case 4:
        break;
    }
}

extern s8 SearchErrorNo;
void Send_CallRequest(u8 arg0);
void Hall_search_request();
void Hall_search_request(void) {
    Send_CallRequest(0);
    COM_R_No_3 = 0;
    SearchErrorNo = 0;
    COM_R_No_2 += 1;
}

extern s32 VS_SEARCH_FLAG;
extern s8 HC_R_No_0;
extern s8 HC_R_No_1;
void Koso_message_request();
void Koso_message_request(void) {
    Send_CallRequest(1);
    if (VS_SEARCH_FLAG == 0) {
        COM_R_No_3 = 0;
        COM_R_No_2 += 1;
    } else {
        HC_R_No_1 = 0;
        HC_R_No_0 += 1;
    }
    SearchErrorNo = 0;
}

static void Send_Req_UserSite();
extern u8 COM_R_No_3;
extern s8 SearchErrorNo;
extern u8 COM_R_No_2;

void Request_UserSite(void) {
    Send_Req_UserSite();
    COM_R_No_3 = 0;
    SearchErrorNo = 0;
    COM_R_No_2 += 1;
}

static s32 Send_Req_SiteMovement();
void Reqest_SiteMovement();
void Reqest_SiteMovement(void) {
    Send_Req_SiteMovement();
    COM_R_No_3 = 0;
    SearchErrorNo = 0;
    COM_R_No_2 = 4;
}

extern SITE_INFO Site_info;
void Move_PreferenceRoom(void);
void Move_PreferenceRoom(void) {
    u16 i;
    u16 no;

    COM_R_No_1 = 0xB;
    COM_R_No_2 = 0;
    COM_R_No_3 = 0;
    Cursor_ptr = 0;
    dcon_tk_w[4] = 0;
    wait_join = 0;
    RoomErrorFlag = 0;
    Dcon_Work_Init();
    net_vs_room_set();
    CHAT_LOG_VIEW = 0;
    chat_msg_clean();
    memset((s32) (void *)RoomInfo, 0, 0x2D0);
    i = Unit2ClientUnit(0xA, Site_info.unk4);
    no = Site_info.unk4;
    *(u16 *)(RoomInfo + i * 0x48) = no;
    *(RoomInfo + 6 + i * 0x48) = 0;
    RoomInNo = i;
    RoomPageNo = (no - 1) / 10;
    Send_Req_TournamentStatus();
    Send_Req_RoomTitle(Site_info.unk4);
    Send_Req_RoomJoin(Site_info.unk4);
}

M2C_UNK search_init();
M2C_UNK search_move();
void Return_BattleApplyMode();
void Return_BattleApplyMode(void) {
    COM_R_No_2 = 0;
    COM_R_No_3 = 0;
    SearchErrorNo = 0;
    search_init();
    search_move();
}

extern s16 ROOM_EXIT_FLAG;
void Hall_search_return(void);
void Hall_search_return(void) {
    if (VS_SEARCH_FLAG == 0) {
        if ((u8)COM_R_No_1 != 7) {
            COM_R_No_2 = 3;
            COM_R_No_3 = 0;
            wait_join = 0;
            Send_Req_TournamentStatus();
            Send_Req_WaitJoin();
        } else {
            COM_R_No_2 = 0;
            COM_R_No_3 = 0;
            COM_R_No_1 = 1;
        }
        ROOM_EXIT_FLAG = 0;
    } else if (VS_SEARCH_FLAG == 1) {
        HC_R_No_1 = 0;
        HC_R_No_0 = 3;
    } else {
        HC_R_No_1 = 0;
        HC_R_No_0 = 7;
    }
}

extern u8 Hear_Come_Enable;
static void Send_Ans_CallSigh();
void lobby_act_04_00(void);
void lobby_act_04_00(void) {
    u16 sp1E;

    if (Check_CallSign() == 0) {
        if (Check_RecvData(&sp1E) != 0) {
            switch (sp1E) {                         /* irregular */
            case 0x6702:
                Acc_ChatMessage();
                goto block_14;
            case 0x6708:
                if (Hear_Come_Enable != 0) {
                    Acc_CallSign();
                    return;
                }
                Send_Ans_CallSigh(2);
                goto block_14;
            default:
                if (VS_USER_FAIL != 0) {
                    To_VsUserLost();
                    return;
                }
                recv_data_lost(&sp1E);
                goto block_14;
            }
        } else {
block_14:
            search_move();
        }
    }
}

s32 tk_sw_CANCEL_ck();
s32 tk_sw_OK_ck();
static s8 Acc_SiteMovement();
static s32 Acc_Ans_CallRequest();
s32 Acc_UserSite(void);
void lobby_act_04_01(void);
void lobby_act_04_01(void);
void lobby_act_04_01(void) {
    u16 sp1E;

    switch (COM_R_No_3) {
    case 0:
        if (Check_RecvData(&sp1E) != 0) {
            switch (sp1E) {
            case 0x6702:
                Acc_ChatMessage();
                break;
            case 0x6901:
                To_ReadyBattle();
                return;
            case 0x6703:
                if (Acc_UserSite()) {
                    dcon_tk_w[4] = 0x258;
                    COM_R_No_3 = 1;
                    SearchErrorNo = 1;
                } else {
                    dcon_tk_w[4] = 0x258;
                    COM_R_No_2 = 4;
                    COM_R_No_3 = 0;
                    SearchErrorNo = 2;
                }
                return;
            case 0x6707:
                if (Acc_Ans_CallRequest()) {
                    dcon_tk_w[4] = 0x258;
                    COM_R_No_3 = 1;
                    SearchErrorNo = 1;
                } else {
                    dcon_tk_w[4] = 0x258;
                    COM_R_No_3 = 1;
                    SearchErrorNo = 1;
                }
                return;
            case 0x6209:
                if (Acc_SiteMovement()) {
                    dcon_tk_w[4] = 0x258;
                    COM_R_No_3 = 1;
                    SearchErrorNo = 1;
                } else {
                    dcon_tk_w[4] = 0x258;
                    COM_R_No_3 = 1;
                    SearchErrorNo = 1;
                }
                return;
            default:
                if (VS_USER_FAIL != 0) {
                    To_VsUserLost();
                    return;
                }
                recv_data_lost(&sp1E);
                break;
            }
        }
        break;
    case 1:
        if (Check_RecvData(&sp1E) != 0) {
            switch (sp1E) {
            case 0x6702:
                Acc_ChatMessage();
                break;
            default:
                if (VS_USER_FAIL != 0) {
                    To_VsUserLost();
                    return;
                }
                recv_data_lost(&sp1E);
                break;
            }
        }
        if (--dcon_tk_w[4] < 0 || (dcon_tk_w[4] < 0x21C && (tk_sw_OK_ck() != 0 || tk_sw_CANCEL_ck() != 0))) {
            COM_R_No_2 = 2;
            COM_R_No_3 = 0;
            VS_USER_FAIL = 0;
            return;
        }
        break;
    }
    search_move();
}

void CP_Fade_OUT(s32, s32, s32);
void lobby_act_04_02(void);
void lobby_act_04_02(void) {
    u16 sp1E;

    if (Check_RecvData(&sp1E) != 0) {
        switch (sp1E) {
        case 0x6702:
            Acc_ChatMessage();
            break;
        default:
            if (VS_USER_FAIL != 0) {
                To_VsUserLost();
                return;
            }
            recv_data_lost(&sp1E);
            break;
        }
    }
    switch (COM_R_No_3) {
    case 0:
        COM_R_No_3 += 1;
        dcon_tk_w[4] = 0;
        CP_Fade_OUT(0xFF000000, 0, 0x14);
        break;
    case 1:
        if (++dcon_tk_w[4] >= 0x14) {
            COM_R_No_3 += 1;
            dcon_tk_w[4] = 0;
            Dcon_Work_Init();
            search_init();
            search_move();
        }
        break;
    case 2:
        if (++dcon_tk_w[4] >= 0x14) {
            COM_R_No_2 = 0;
            COM_R_No_3 = 0;
        }
        break;
    }
}

void lobby_act_04_03(void);
void lobby_act_04_03(void) {
    u16 sp1E;

    if (Check_RecvData(&sp1E) != 0) {
        switch (sp1E) {
        case 0x6702:
            Acc_ChatMessage();
            break;
        default:
            if (VS_USER_FAIL != 0) {
                To_VsUserLost();
                return;
            }
            recv_data_lost(&sp1E);
            break;
        }
    }
    COM_R_No_1 = 0xB;
    COM_R_No_2 = 1;
    COM_R_No_3 = 0;
    Cursor_ptr = 0;
}

void lobby_act_04_04(void);
void lobby_act_04_04(void);
void lobby_act_04_04(void) {
    u16 sp1E;

    switch (COM_R_No_3) {
    case 0:
        if (Check_RecvData(&sp1E) != 0) {
            switch (sp1E) {
            case 0x6702:
                Acc_ChatMessage();
                break;
            case 0x6209:
                if (Acc_SiteMovement()) {
                    dcon_tk_w[4] = 0x258;
                    COM_R_No_3 = 1;
                    SearchErrorNo = 2;
                } else {
                    dcon_tk_w[4] = 0x258;
                    COM_R_No_3 = 1;
                    SearchErrorNo = 1;
                }
                return;
            default:
                if (VS_USER_FAIL != 0) {
                    To_VsUserLost();
                    return;
                }
                recv_data_lost(&sp1E);
                break;
            }
        }
        break;
    case 1:
        if (Check_RecvData(&sp1E) != 0) {
            switch (sp1E) {
            case 0x6702:
                Acc_ChatMessage();
                break;
            default:
                if (VS_USER_FAIL != 0) {
                    To_VsUserLost();
                    return;
                }
                recv_data_lost(&sp1E);
                break;
            }
        }
        if (--dcon_tk_w[4] < 0 || (dcon_tk_w[4] < 0x21C && (tk_sw_OK_ck() != 0 || tk_sw_CANCEL_ck() != 0))) {
            if (SearchErrorNo == 1) {
                Move_PreferenceRoom();
                VS_USER_FAIL = 0;
            } else {
                COM_R_No_2 = 0;
                COM_R_No_3 = 0;
                Dcon_Work_Init();
                search_init();
                search_move();
                VS_USER_FAIL = 0;
            }
            return;
        }
        break;
    }
    search_move();
}

void lobby_act_04_05(void);
void lobby_act_04_05(void);
void lobby_act_04_05(void) {
    u16 sp1E;

    if (Check_RecvData(&sp1E) != 0) {
        switch (sp1E) {
        case 0x6702:
            Acc_ChatMessage();
            break;
        default:
            if (VS_USER_FAIL != 0) {
                To_VsUserLost();
                return;
            }
            recv_data_lost(&sp1E);
            break;
        }
    }
    switch (COM_R_No_3) {
    case 0:
        COM_R_No_3 += 1;
        dcon_tk_w[0x4] = 0;
        CP_Fade_OUT(0xFF000000, 0, 0x14);
        break;
    case 1:
        if (++dcon_tk_w[0x4] >= 0x14) {
            COM_R_No_3 += 1;
            dcon_tk_w[0x4] = 0;
            Dcon_Work_Init();
            search_init();
            search_move();
        }
        break;
    case 2:
        if (++dcon_tk_w[0x4] >= 0x14) {
            COM_R_No_2 = 0;
            COM_R_No_3 = 0;
        }
        break;
    }
}

void lobby_act_05_00(void);
void lobby_act_05_00(void);
void lobby_act_05_00(void) {
    u16 sp1E;

    switch (COM_R_No_3) {
    case 0:
        COM_R_No_3 += 1;
        VS_USER_FAIL = 0;
        if (COM_R_No_1 == 5) {
            Site_info.unk0 = 1;
            Site_info.unk2 = 2;
            Site_info.unk4 = 1;
        } else {
            Site_info.unk0 = 1;
            Site_info.unk2 = 3;
            Site_info.unk4 = 1;
        }
        Send_Req_SiteMovement();
        break;
    case 1:
        if (Check_RecvData(&sp1E) != 0) {
            switch (sp1E) {
            case 0x6303:
                Acc_LobbyJoin();
                break;
            case 0x6209:
                if (Check_RequestResult() == 0) {
                    COM_R_No_2 += 1;
                    COM_R_No_3 = 0;
                    Send_Req_MatchingEntry();
                } else {
                    COM_R_No_1 = 1;
                    COM_R_No_2 = 0;
                    COM_R_No_3 = 0;
                }
                break;
            default:
                if (VS_USER_FAIL != 0) {
                    To_VsUserLost();
                    break;
                }
                recv_data_lost(&sp1E);
                break;
            }
        }
        break;
    }
}

void lobby_act_05_01(void);
void lobby_act_05_01(void) {
    u16 sp1E;

    if (Check_RecvData(&sp1E) != 0) {
        switch (sp1E) {                             /* irregular */
        case 0x6303:
            Acc_LobbyJoin();
            return;
        case 0x6901:
            To_ReadyBattle();
            return;
        case 0x6504:
            if (Check_RequestResult() == 0) {
                COM_R_No_3 = 1;
                return;
            }
            COM_R_No_3 = 0;
            dcon_tk_w[0x4] = 0;
            COM_R_No_2 = 3;
            return;
        default:
            if (VS_USER_FAIL != 0) {
                To_VsUserLost();
                return;
            }
            recv_data_lost(&sp1E);
            return;
        }
    } else {
        if (tk_sw_on_ck(4) != 0) {
            if (Cursor_ptr != 0) {
                Cursor_ptr = 0;
                Sound_Heart_SYSTEM(0, 0x90);
                return;
            }
            goto block_20;
        }
block_20:
        if (tk_sw_on_ck(8) != 0) {
            if (Cursor_ptr != 0) {
                goto block_23;
            }
            goto block_26;
        }
block_23:
        if (tk_sw_on_ck(0x10) != 0) {
            if (Cursor_ptr == 0) {
block_26:
                Cursor_ptr = 1;
                Sound_Heart_SYSTEM(0, 0x90);
                return;
            }
            goto block_28;
        }
block_28:
        if ((tk_sw_on_ck(0x20) != 0) && (Cursor_ptr != 0) && ((u8) COM_R_No_3 != 0)) {
            Send_Req_MatchingEntryCancel();
            COM_R_No_2 = 2;
            COM_R_No_3 = 0;
            dcon_tk_w[0x4] = 0;
            Sound_Heart_SYSTEM(0, 0x92);
            Wait_cancel_flag = 1;
        }
    }
}

extern u8 COM_R_No_2;
extern u8 COM_R_No_3;
extern s16 dcon_tk_w[];
extern s8 VS_USER_FAIL;
extern s8 Wait_cancel_flag;

void lobby_act_05_02(void) {
    u16 sp1E;

    if (Check_RecvData(&sp1E) != 0) {
        switch (sp1E) {                             /* irregular */
        case 0x6303:
            Acc_LobbyJoin();
            return;
        case 0x6901:
            To_ReadyBattle();
            return;
        case 0x6504:
            if (Check_RequestResult() == 0) {
                COM_R_No_2 = 3;
                COM_R_No_3 = 0;
                dcon_tk_w[0x4] = 0;
                Wait_cancel_flag = 2;
                return;
            }
            Wait_cancel_flag = 0;
            COM_R_No_2 -= 1;
            return;
        default:
            if (VS_USER_FAIL != 0) {
                To_VsUserLost();
                return;
            }
            recv_data_lost(&sp1E);
            break;
        }
    }
}

void lobby_act_05_03(void);
void lobby_act_05_03(void);
void lobby_act_05_03(void) {
    u16 sp1E;

    switch (COM_R_No_3) {
    case 0:
        COM_R_No_3 += 1;
        Site_info.unk0 = 1;
        Site_info.unk2 = 0;
        Site_info.unk4 = 0;
        Send_Req_SiteMovement();
        break;
    case 1:
        if (Check_RecvData(&sp1E) != 0) {
            switch (sp1E) {
            case 0x6303:
                Acc_LobbyJoin();
                break;
            case 0x6209:
                if (Check_RequestResult() == 0) {
                    COM_R_No_1 = 1;
                    COM_R_No_2 = 0;
                    COM_R_No_3 = 0;
                }
                break;
            default:
                if (VS_USER_FAIL != 0) {
                    To_VsUserLost();
                    break;
                }
                recv_data_lost(&sp1E);
                break;
            }
        }
        break;
    }
}

extern u8 COM_R_No_1;
extern s16 BATTLE_CNT;
extern s32 BATTLE_SCORE;
extern s16 DRAW_CNT;
extern s16 LOSE_CNT;
extern u16 WIN_CNT;
static void To_ReadyBattle(void) {
    COM_R_No_2 = 0;
    COM_R_No_3 = 0;
    DRAW_CNT = 0;
    LOSE_CNT = 0;
    WIN_CNT = 0;
    BATTLE_CNT = 0;
    BATTLE_SCORE = 0;
    COM_R_No_1 = 0x10;
}

void lobby_act_16();
void lobby_act_16(void) {
    lobby_act_16_jmp__1525[COM_R_No_2]();
}

void tk_disp_dialog5(s8 *);
void lobby_act_16_00(void);
void lobby_act_16_00(void) {
    u16 sp1E;

    COM_R_No_2++;
    Cursor_ptr = 3;
    dcon_tk_w[4] = 600;
    PS_shot_flag = 0;
    Dcon_Work_Init();
    tk_disp_dialog5(&Cursor_ptr);
    if (Check_RecvData(&sp1E) != 0) {
        recv_data_lost(&sp1E);
    }
    if (VS_USER_FAIL != 0) {
        To_VsUserLost();
    }
}

void lobby_act_16_01(void);
static void Send_Req_PlayerSide(u8 arg0);
void lobby_act_16_01(void);
void lobby_act_16_01(void) {
    u16 sp1E;

    dcon_tk_w[4] -= 1;
    if (tk_sw_on_ck(0x20) != 0 || dcon_tk_w[4] <= 0) {
        COM_R_No_2 += 1;
        PS_shot_flag = 1;
        Sound_Heart_SYSTEM(0, 0x92);
        Send_Req_PlayerSide((u8) Cursor_ptr);
    } else if (tk_sw_on_ck(4) != 0) {
        if (Cursor_ptr == 3) {
            Cursor_ptr = 1;
            Sound_Heart_SYSTEM(0, 0x90);
        } else if (Cursor_ptr == 2) {
            Cursor_ptr = 3;
            Sound_Heart_SYSTEM(0, 0x90);
        }
    } else if (tk_sw_on_ck(8) != 0) {
        if (Cursor_ptr == 3) {
            Cursor_ptr = 2;
            Sound_Heart_SYSTEM(0, 0x90);
        } else if (Cursor_ptr == 1) {
            Cursor_ptr = 3;
            Sound_Heart_SYSTEM(0, 0x90);
        }
    }
    if (Check_RecvData(&sp1E) != 0) {
        recv_data_lost(&sp1E);
    }
    if (VS_USER_FAIL != 0) {
        To_VsUserLost();
    }
}

static void Acc_PlayerSide(void);
M2C_UNK Acc_VsPlayerInfomation(void);
extern s8 USER_PL_ID;
static void Acc_RuleData();
static void Send_Req_BattleCode();
static void Send_Req_MatchingTelNumber();
static void Send_Req_RuleData();
static void Send_Req_VsPlayerInfomation();
void lobby_act_16_02();
void lobby_act_16_02(void) {
    u16 sp1E;

    if (Check_RecvData(&sp1E) != 0) {
        switch (sp1E) {                             /* irregular */
        case 0x6902:
            Acc_PlayerSide();
            Send_Req_VsPlayerInfomation();
            break;
        case 0x6903:
            Acc_VsPlayerInfomation();
            Send_Req_RuleData();
            break;
        case 0x6904:
            Acc_RuleData();
            Send_Req_BattleCode();
            break;
        case 0x6905:
            Acc_BattleCode();
            USER_PL_ID -= 1;
            if (USER_PL_ID == 0) {
                Send_Req_MatchingTelNumber();
            } else {
                dcon_tk_w[0x4] = 0x14;
                COM_R_No_2 += 1;
                screen_fade_set(-0x01000000, 0x14, 1);
            }
            break;
        case 0x6906:
            Acc_MatchingTelNumber();
            dcon_tk_w[0x4] = 0x14;
            COM_R_No_2 += 1;
            screen_fade_set(-0x01000000, 0x14, 1);
            break;
        default:
            recv_data_lost(&sp1E);
            break;
        }
    }
    if (VS_USER_FAIL != 0) {
        To_VsUserLost();
    }
}

static void To_DirectConnect();
void vs_char_set(void);
void lobby_act_16_03(void);
void lobby_act_16_03(void) {
    u16 sp1E;

    dcon_tk_w[0x4] = (s16) (dcon_tk_w[0x4] - 1);
    if (dcon_tk_w[0x4] < 0) {
        To_DirectConnect();
        Dcon_Work_Init();
        vs_char_set();
        dcon_tk_w[0x4] = 0x14;
        screen_fade_set(-0x01000000, 0x14, 0);
        return;
    }
    if (Check_RecvData(&sp1E) != 0) {
        recv_data_lost(&sp1E);
    }
    if (VS_USER_FAIL != 0) {
        To_VsUserLost();
    }
}

void lobby_act_search(void);
extern u8 Hear_Come_Enable;
extern u8 manager_message_flag;
static s32 Check_CallSign(void) {
    if (VS_SEARCH_FLAG != 0) {
        lobby_act_search();
        return 1;
    }
    if (manager_message_flag != 0) {
        if (Hear_Come_Enable != 0) {
            lobby_act_search();
            return 1;
        }
    }
    return 0;
}

s32 herecome_open(s32);
extern s16 HC_timer;
extern s16 HC_ng_timer;
void lobby_act_10_00(void);
void lobby_act_10_00(void) {
    switch (HC_R_No_1) {
    case 0:
        if (herecome_open(0) != 0) {
            HC_R_No_1 += 1; HC_timer = 0xA;
        }
        break;
    case 1:
        HC_timer -= 1;
        if (HC_timer == 0) {
            HC_R_No_0 += 1; HC_ng_timer = 0x708; HC_R_No_1 = 0; HC_timer = 0;
        }
        break;
    }
}

int sprintf(char *, const char *, ...);
extern f32 hc_tbl[];
extern char anon_1644[];
void lobby_act_10_01(void);
void lobby_act_10_01(void);
void lobby_act_10_01(void) {
    u16 sp3E;
    char buf[0x20];
    s8 c;

    if (Check_RecvData(&sp3E) != 0) {
        switch (sp3E) {
        case 0x6702:
            Acc_ChatMessage();
            break;
        case 0x6404:
            Acc_RoomStatus();
            break;
        case 0x6303:
            Acc_LobbyJoin();
            break;
        case 0x6403:
            Acc_RoomJoin();
            break;
        default:
            if (VS_USER_FAIL != 0) {
                To_VsUserLost();
                return;
            }
            recv_data_lost(&sp3E);
            break;
        }
    }
    if (tk_ns_lever_ck(&HC_cursor, 2, 3) != 0) {
        Sound_Heart_SYSTEM(0, 0x90);
    } else if (tk_sw_on_ck(0x10) != 0) {
        c = HC_cursor;
        if (c == 0 || c == 1) {
            HC_cursor = 2;
            Sound_Heart_SYSTEM(0, 0x90);
        }
    }
    nfSetColor(0);
    nfSetScale(1.0f, 1.0f);
    sprintf(buf, anon_1644, HC_ng_timer / 60);
    nfDisp(498.0f, hc_tbl[1], 1245.0f, buf);
    nfSetScale(1.0f, 1.0f);
    HC_ng_timer -= 1;
    if (HC_ng_timer <= 0) {
        HC_ng_flag = 1;
        HC_cursor = 2;
    }
    if (tk_sw_on_ck(0x20) != 0 || HC_ng_flag != 0) {
        HC_R_No_0 += 1;
        HC_input_signal = 1;
        dcon_tk_w[0x4] = 0x10;
        Sound_Heart_SYSTEM(0, 0x92);
    }
}

static void Send_Ans_CallSigh();
extern s8 HC_cursor;
extern s8 HC_input_signal;
extern s8 HC_ng_flag;
void lobby_act_10_02(void);
void lobby_act_10_02(void) {
    dcon_tk_w[4]--;
    if (dcon_tk_w[4] < 0) {
        HC_input_signal = 0;
        if (!HC_cursor && HC_ng_flag == 0) {
            To_ReadyBattle();
            Play_Junle = 0;
            Send_Ans_CallSigh(1);
        } else if (HC_cursor == 1 && HC_ng_flag == 0) {
            HC_R_No_0 = 4;
            HC_R_No_1 = 0;
            Send_Ans_CallSigh(0);
        } else if (HC_cursor == 2 || HC_ng_flag != 0) {
            HC_R_No_0 = 3;
            Send_Ans_CallSigh(0);
        }
    }
}

M2C_UNK Set_DispPrivateStatus();
void lobby_act_10_03(void);
void lobby_act_10_03(void);
void lobby_act_10_03(void) {
    dcon_tk_w[4] = 0;
    VS_SEARCH_FLAG = 0;
    HC_ng_flag = 0;
    HC_input_ok = 0;
    HC_input_signal = 0;
    HC_ng_timer = 0;
    HC_cursor = 0;
    HC_cursor1 = 0;
    HC_R_No_0 = 0;
    HC_R_No_1 = 0;
    HC_R_No_2 = 0;
    HC_R_No_3 = 0;
    Dcon_Work_Init();
    screen_init();
    switch (COM_R_No_1) {
    case 1:
        tk_dcon_in_junle();
        break;
    case 2:
        net_vs_room_obj_init();
        net_vs_room_obj();
        break;
    case 0xB:
        wait_join = 0;
        Send_Req_WaitJoin();
        net_vs_room_set();
        COM_R_No_4 = 0;
        COM_R_No_3 = 0;
        memset((s32)(void *)CHAT_SEND_MESSAGE, 0, 0x80);
        Send_Req_RoomJoin(*(u16 *)(RoomInfo + (RoomInNo * 0x48)));
        break;
    case 4:
    case 7:
        search_init();
        search_move();
        break;
    case 8:
        Set_DispPrivateStatus();
        break;
    case 0xD:
        tk_dcon_junle_sel();
        break;
    case 0x15:
        memset((s32)(void *)network_work, 0, 0x34);
        nwSetMenu_LobbyTop((void *)network_work);
        break;
    case 0x18:
        memset((s32)(void *)network_work, 0, 0x34);
        network_work[8] = lobby_cursor[1];
        nwSetMenu_DataBase((void *)network_work);
        break;
    case 0x16:
        memset((s32)(void *)network_work, 0, 0x34);
        nwSetMenu_Infomation((void *)network_work);
        break;
    case 0x17:
        memset((s32)(void *)network_work, 0, 0x34);
        network_work[2] = 1;
        nwSetChar_RulesAndRegulation((void *)network_work);
        break;
    case 0x19:
        memset((s32)(void *)network_work, 0, 0x34);
        nwSetMenu_DbRanking((void *)network_work);
        break;
    case 0x1A:
        memset((s32)(void *)network_work, 0, 0x34);
        nwSetMenu_DbDownLoad((void *)network_work);
        break;
    case 0x1B:
        memset((s32)(void *)network_work, 0, 0x34);
        nwSetMenu_BalloonMessage((void *)network_work);
        break;
    case 0:
    case 3:
    case 5:
    case 6:
    case 9:
    case 0xA:
    case 0xC:
    case 0xE:
    case 0xF:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x13:
    case 0x14:
        break;
    case 0x1C:
        COM_R_No_2 = 2;
        COM_R_No_3 = 0;
        memset((s32)(void *)network_work, 0, 0x34);
        memset((s32)(void *)invitation_text_buffer, 0, 0x300);
        memset((s32)(void *)invitation_button, 0, 5);
        memset((s32)(void *)invitation_button_string, 0, 0x280);
        invitation_button_suu = 0;
        nwSetMenu_Invitation((void *)network_work);
        break;
    }
}

extern s16 HC_timer;
extern s8 HC_cursor;
extern s32 VS_USER_ID;
extern M2C_UNK SEARCH_ID;
extern u8 anon_1706_003DFAD8[];
void lobby_act_10x_00(void);
void lobby_act_10x_00(void) {
    switch (HC_R_No_1) {
    case 0:
        if (herecome_open(0) != 0) {
            HC_R_No_1 += 1;
            HC_timer = 0xA;
            Send_Ans_CallSigh(1);
        }
        break;
    case 1:
        HC_timer -= 1;
        if (HC_timer == 0) {
            HC_R_No_0 += 1;
            HC_R_No_1 = 0;
            HC_timer = 0;
            if (strncmp((u8 *)&VS_USER_ID, (s32)(void *)anon_1706_003DFAD8, 6) != 0) {
                HC_cursor = 0;
            } else {
                HC_cursor = 2;
            }
            memcpy(&SEARCH_ID, &VS_USER_ID, 6);
        }
        break;
    }
}

void lobby_act_10x_01(void);
void lobby_act_10x_01(void) {
    u16 sp1E;

    switch (HC_R_No_1) {
    case 0:
        if (Check_RecvData(&sp1E) != 0) {
            switch (sp1E) {
            case 0x6702:
                Acc_ChatMessage();
                break;
            case 0x6404:
                Acc_RoomStatus();
                break;
            case 0x6403:
                Acc_RoomJoin();
                break;
            case 0x6303:
                Acc_LobbyJoin();
                break;
            default:
                if (VS_USER_FAIL != 0) {
                    To_VsUserLost();
                    return;
                }
                recv_data_lost(&sp1E);
                break;
            }
        }
        if (strncmp((u8 *)&VS_USER_ID, (s32)(void *)anon_1706_003DFAD8, 6) != 0 && tk_ns_lever_ck(&HC_cursor, 2, 3) != 0) {
            Sound_Heart_SYSTEM(0, 0x90);
        } else if (tk_sw_on_ck(0x10) != 0) {
            if (!HC_cursor || HC_cursor == 1) {
                HC_cursor = 2;
                Sound_Heart_SYSTEM(0, 0x90);
            }
        }
        if (tk_sw_on_ck(0x20) != 0) {
            HC_R_No_1 += 1;
            HC_input_signal = 1;
            dcon_tk_w[4] = 0x10;
            Sound_Heart_SYSTEM(0, 0x92);
        }
        break;
    case 1:
        dcon_tk_w[4] -= 1;
        if (dcon_tk_w[4] < 0) {
            HC_input_signal = 0;
            switch (HC_cursor) {
            case 0:
                HC_R_No_0 += 1;
                HC_R_No_1 = 0;
                break;
            case 1:
                HC_R_No_0 = 6;
                HC_R_No_1 = 0;
                break;
            case 2:
                Hall_search_return();
                break;
            }
        }
        break;
    }
}

M2C_UNK message_move();
void lobby_act_10x_02(void);
void lobby_act_10x_02(void) {
    u16 sp1E;

    if (Check_RecvData(&sp1E) != 0) {
        switch (sp1E) {
        case 0x6702:
            Acc_ChatMessage();
            break;
        case 0x6404:
            Acc_RoomStatus();
            break;
        case 0x6403:
            Acc_RoomJoin();
            break;
        case 0x6303:
            Acc_LobbyJoin();
            break;
        default:
            if (VS_USER_FAIL != 0) {
                To_VsUserLost();
                return;
            }
            recv_data_lost(&sp1E);
            break;
        }
    }
    switch (HC_R_No_1) {
    case 0:
        HC_R_No_1 += 1;
        dcon_tk_w[4] = 0xC;
        break;
    case 1:
        if (--dcon_tk_w[4] <= 0) {
            HC_R_No_0 += 1;
            HC_R_No_1 = 0;
            HC_cursor = 0;
            search_init();
            message_move();
        }
        break;
    }
}

void lobby_act_10x_03();
void lobby_act_10x_03(void) {
    u16 sp1E;

    if (Check_RecvData(&sp1E) != 0) {
        switch (sp1E) {                             /* irregular */
        case 0x6702:
            Acc_ChatMessage();
            goto block_14;
        case 0x6404:
            Acc_RoomStatus();
            goto block_14;
        case 0x6403:
            Acc_RoomJoin();
            goto block_14;
        case 0x6303:
            Acc_LobbyJoin();
            goto block_14;
        default:
            if (VS_USER_FAIL != 0) {
                To_VsUserLost();
                return;
            }
            recv_data_lost(&sp1E);
            goto block_14;
        }
    } else {
block_14:
        message_move();
    }
}

void lobby_act_10x_04(void);
void lobby_act_10x_04(void) {
    u16 sp1E;

    switch (HC_R_No_1) {
    case 0:
        if (Check_RecvData(&sp1E) != 0) {
            switch (sp1E) {
            case 0x6707:
                if (Acc_Ans_CallRequest() != 0) {
                    HC_R_No_1 += 1;
                    SearchErrorNo = 2;
                    dcon_tk_w[4] = 0x12C;
                } else {
                    HC_R_No_1 += 1;
                    SearchErrorNo = 1;
                    dcon_tk_w[4] = 0x12C;
                }
                return;
            case 0x6702:
                Acc_ChatMessage();
                break;
            case 0x6404:
                Acc_RoomStatus();
                break;
            case 0x6403:
                Acc_RoomJoin();
                break;
            case 0x6303:
                Acc_LobbyJoin();
                break;
            default:
                if (VS_USER_FAIL != 0) {
                    To_VsUserLost();
                    return;
                }
                recv_data_lost(&sp1E);
                break;
            }
        }
        break;
    case 1:
        if (Check_RecvData(&sp1E) != 0) {
            switch (sp1E) {
            case 0x6702:
                Acc_ChatMessage();
                break;
            case 0x6404:
                Acc_RoomStatus();
                break;
            case 0x6303:
                Acc_LobbyJoin();
                break;
            case 0x6403:
                Acc_RoomJoin();
                break;
            default:
                if (VS_USER_FAIL != 0) {
                    To_VsUserLost();
                    return;
                }
                recv_data_lost(&sp1E);
                break;
            }
        }
        if (--dcon_tk_w[4] < 0 || (dcon_tk_w[4] < 0xF0 && (tk_sw_OK_ck() != 0 || tk_sw_CANCEL_ck() != 0))) {
            HC_R_No_0 += 1;
            HC_R_No_1 = 0;
            VS_USER_FAIL = 0;
            if (SearchErrorNo == 1) {
                Hall_search_return();
            }
            return;
        }
        break;
    }
    message_move();
}

void lobby_act_10x_05(void);
void lobby_act_10x_05(void) {
    u16 sp1E;

    if (Check_RecvData(&sp1E) != 0) {
        switch (sp1E) {
        case 0x6702:
            Acc_ChatMessage();
            break;
        case 0x6404:
            Acc_RoomStatus();
            break;
        case 0x6403:
            Acc_RoomJoin();
            break;
        case 0x6303:
            Acc_LobbyJoin();
            break;
        default:
            if (VS_USER_FAIL != 0) {
                To_VsUserLost();
                return;
            }
            recv_data_lost(&sp1E);
            break;
        }
    }
    switch (HC_R_No_1) {
    case 0:
        HC_R_No_1 += 1;
        dcon_tk_w[4] = 0;
        break;
    case 1:
        if (++dcon_tk_w[4] >= 0x14) {
            HC_R_No_1 += 1;
            dcon_tk_w[4] = 0;
            Dcon_Work_Init();
            search_init();
            message_move();
        }
        break;
    case 2:
        if (++dcon_tk_w[4] >= 0x14) {
            HC_R_No_1 = 0;
            HC_R_No_0 = 3;
        }
        break;
    }
}

static s32 tk_blacklist_add();
void tk_disp_dialog2(s32, u8 *);
extern u8 message_black_list[];
extern u8 search_black_list[];
extern s8 dialog_signal;
void lobby_act_10x_06(void);
void lobby_act_10x_06(void);
void lobby_act_10x_06(void) {
    u16 sp1E;

    if (Check_RecvData(&sp1E) != 0) {
        switch (sp1E) {
        case 0x6702:
            Acc_ChatMessage();
            break;
        case 0x6404:
            Acc_RoomStatus();
            break;
        case 0x6403:
            Acc_RoomJoin();
            break;
        case 0x6303:
            Acc_LobbyJoin();
            break;
        default:
            recv_data_lost(&sp1E);
            break;
        }
    }
    switch (HC_R_No_1) {
    case 0:
        HC_R_No_1 += 1;
        HC_cursor1 = 1;
        dcon_tk_w[4] = 0x20;
        if (VS_SEARCH_FLAG == 1) {
            tk_disp_dialog2(0x60, (u8 *)&HC_cursor1);
        } else {
            tk_disp_dialog2(0x5D, (u8 *)&HC_cursor1);
        }
        break;
    case 1:
        dcon_tk_w[4] -= 1;
        if (dcon_tk_w[4] < 0) {
            HC_R_No_1 += 1;
        }
        break;
    case 2:
        if (tk_ns_lever_ck(&HC_cursor1, 1, 2) != 0) {
            Sound_Heart_SYSTEM(0, 0x90);
        } else if (tk_sw_on_ck(0x10) != 0 && HC_cursor1 == 0) {
            HC_cursor1 = 1;
            Sound_Heart_SYSTEM(0, 0x90);
        }
        if (tk_sw_on_ck(0x20) != 0) {
            dialog_signal = 1;
            HC_R_No_1 += 1;
            dcon_tk_w[4] = 0x10;
            Sound_Heart_SYSTEM(0, 0x92);
        }
        break;
    case 3:
        dcon_tk_w[4] -= 1;
        if (dcon_tk_w[4] < 0) {
            if (HC_cursor1 == 0) {
                HC_R_No_1 = 4;
                dcon_tk_w[4] = 0xC;
                if (VS_SEARCH_FLAG == 1) {
                    tk_erase_dialog(0x60);
                } else {
                    tk_erase_dialog(0x5D);
                }
                if (VS_SEARCH_FLAG == 1) {
                    if (tk_blacklist_add(search_black_list, &VS_USER_ID) != 0) {
                        HC_R_No_1 = 5;
                    }
                } else {
                    if (tk_blacklist_add(message_black_list, &VS_USER_ID) != 0) {
                        HC_R_No_1 = 5;
                    }
                }
            } else {
                Hall_search_return();
            }
        }
        break;
    case 4:
        dcon_tk_w[4] -= 1;
        if (dcon_tk_w[4] == 0) {
            HC_R_No_1 = 6;
            dcon_tk_w[4] = 0x14C;
            if (VS_SEARCH_FLAG == 1) {
                tk_disp_dialog(0x61);
            } else {
                tk_disp_dialog(0x5E);
            }
        }
        break;
    case 5:
        dcon_tk_w[4] -= 1;
        if (dcon_tk_w[4] == 0) {
            HC_R_No_1 += 1;
            dcon_tk_w[4] = 0x14C;
            tk_disp_dialog(0x6F);
        }
        break;
    case 6:
        dcon_tk_w[4] -= 1;
        if (dcon_tk_w[4] < 0 || (dcon_tk_w[4] < 0x12A && tk_sw_on_ck(0x30) != 0)) {
            Hall_search_return();
        }
        break;
    }
}

void Send_Ans_ManagerMessage(u8 arg0);
M2C_UNK fight_appear();
void lobby_act_10xx_00(void);
void lobby_act_10xx_00(void);
void lobby_act_10xx_00(void) {
    char buf[0x20];

    switch (HC_R_No_1) {
    case 0:
        HC_R_No_1 += 1;
        fight_appear();
        Send_Ans_ManagerMessage(0);
        break;
    case 1:
        if (herecome_open(0) != 0) {
            HC_R_No_1 += 1;
            HC_timer = 0x258;
        }
        break;
    case 2:
        HC_timer -= 1;
        if (HC_timer == 0) {
            HC_R_No_0 += 1;
            HC_R_No_1 = 0;
            HC_timer = 0;
            HC_cursor = 0;
        }
        nfSetColor(0);
        nfSetScale(1.0f, 1.0f);
        sprintf(buf, anon_1644, HC_timer / 60);
        nfDisp(498.0f, hc_tbl[1], 1245.0f, buf);
        nfSetScale(1.0f, 1.0f);
        break;
    }
}

void lobby_act_10xx_01(void);
void lobby_act_10xx_01(void);
void lobby_act_10xx_01(void) {
    u16 sp1E;

    switch (HC_R_No_1) {
    case 0:
        if (Check_RecvData(&sp1E) != 0) {
            switch (sp1E) {
            case 0x6702:
                Acc_ChatMessage();
                break;
            case 0x6404:
                Acc_RoomStatus();
                break;
            case 0x6403:
                Acc_RoomJoin();
                break;
            case 0x6303:
                Acc_LobbyJoin();
                break;
            default:
                recv_data_lost(&sp1E);
                break;
            }
        }
        if (tk_ns_lever_ck(&HC_cursor, 1, 3) != 0) {
            Sound_Heart_SYSTEM(0, 0x90);
        } else if (tk_sw_on_ck(0x10) != 0 && HC_cursor == 0) {
            HC_cursor = 1;
            Sound_Heart_SYSTEM(0, 0x90);
        }
        if (tk_sw_on_ck(0x20) != 0 && HC_cursor == 1) {
            HC_input_signal = 1;
            HC_R_No_1 += 1;
            dcon_tk_w[4] = 0x10;
            Sound_Heart_SYSTEM(0, 0x92);
        }
        break;
    case 1:
        dcon_tk_w[4] -= 1;
        if (dcon_tk_w[4] < 0) {
            HC_input_signal = 0;
            Send_Ans_ManagerMessage(1);
            manager_message_flag = 0;
            lobby_act_10_03();
        }
        break;
    }
}

extern u8 message_black_list[];
extern u8 search_black_list[];
void tk_blacklist_init();
void tk_blacklist_init(void) {
    memset((s32) (void *)message_black_list, 0, 0x3C0);
    memset((s32) (void *)search_black_list, 0, 0x3C0);
}

static s32 tk_blacklist_check();
static s32 tk_blacklist_check(u8 *arg0, M2C_UNK arg1) {
    s32 var_s0;
    u8 *var_s1;

    var_s1 = arg0;
    var_s0 = 0;
loop_1:
    if ((*var_s1 != 0) && (strncmp(var_s1, arg1, 6) == 0)) {
        return 1;
    }
    var_s0 += 1;
    var_s1 += 0x20;
    if (var_s0 >= 0x1E) {
        return 0;
    }
    goto loop_1;
}

static s32 tk_blacklist_add(u8 *arg0, s32 arg1) {
    s32 var_v1;
    u8 *var_a2;

    var_v1 = 0;
    var_a2 = arg0;
loop_1:
    if (*var_a2 == 0) {
        strcpy(arg0 + (var_v1 << 5), arg1);
        return 0;
    }
    var_v1 += 1;
    var_a2 += 0x20;
    if (var_v1 >= 0x1E) {
        return 1;
    }
    goto loop_1;
}

void lobby_act_08_00();
void lobby_act_08_00(void) {
    COM_R_No_2 += 1;
    Dcon_Work_Init();
    Set_DispPrivateStatus();
}

void lobby_act_08_01(void);
void lobby_act_08_01(void);
void lobby_act_08_01(void) {
    u16 sp1E;

    if (Check_CallSign() == 0) {
        if (Check_RecvData(&sp1E) != 0) {
            switch (sp1E) {
            case 0x6708:
                Acc_CallSign();
                return;
            default:
                recv_data_lost(&sp1E);
                break;
            }
        }
        if (Task_bar_ck() == 0) {
            if (tk_sw_on_ck(0x20) != 0) {
                COM_R_No_2 += 1;
                Shot_ptr = 1;
                dcon_tk_w[0x4] = 0x10;
                Sound_Heart_SYSTEM(0, 0x92);
            } else if (tk_sw_on_ck(0x10) != 0) {
                COM_R_No_2 += 1;
                dcon_tk_w[0x4] = 0x10;
                Sound_Heart_SYSTEM(0, 0x93);
            }
        }
    }
}

extern s16 dcon_tk_w[];
void lobby_act_08_02();
void lobby_act_08_02(void) {
    s16 temp_v1;

    Scrap_RecvData();
    temp_v1 = dcon_tk_w[0x4] - 1;
    dcon_tk_w[0x4] = temp_v1;
    if ((s16) temp_v1 == 0) {
        COM_R_No_2 = 0;
        COM_R_No_3 = 0;
        dcon_tk_w[0x4] = 0;
        COM_R_No_1 = 1;
    }
}

s32 tk_logout();
M2C_UNK sdStrVolumeSetN(M2C_UNK);
void Set_ErrorDialog(s8 arg0);
extern s8 reset_NG_flag;
extern s16 Vs_Cnt_1;
extern s8 dialog_signal;
extern u8 COM_R_No_0;
extern s8 KEEP_RNO_0;
extern s8 KEEP_RNO_1;
extern s8 KEEP_RNO_2;
extern s8 KEEP_RNO_3;
extern s8 net_warning;
extern s8 bgm_play_flag;
extern s8 COM_RET;
void lobby_act_09_00(void);
void lobby_act_09_00(void);
void lobby_act_09_00(void) {
    reset_NG_flag = 1;
    Scrap_RecvData();
    switch (COM_R_No_4) {
    case 0:
        COM_R_No_4 += 1;
        COM_R_No_3 = 0;
        Vs_Cnt_0 = 1;
        screen_init();
        tk_disp_dialog2(0x21, (u8 *)&Vs_Cnt_0);
        dcon_tk_w[4] = 0;
    case 1:
        if (dcon_tk_w[4]++ < 0x20) {
            break;
        }
        COM_R_No_4 += 1;
    case 2:
        if (tk_sw_on_ck(0x20) != 0) {
            dialog_signal = 1;
            Sound_Heart_SYSTEM(0, 0x92);
            if (Vs_Cnt_0 != 0) {
                goto cancel;
            }
            COM_R_No_4 += 1;
        } else if (tk_sw_on_ck(0x10) != 0) {
            Sound_Heart_SYSTEM(0, 0x93);
cancel:
            COM_R_No_0 = KEEP_RNO_0;
            COM_R_No_1 = KEEP_RNO_1;
            COM_R_No_2 = KEEP_RNO_2;
            COM_R_No_3 = KEEP_RNO_3;
            COM_R_No_4 = 0;
            COM_R_No_5 = 0;
            ROOM_EXIT_FLAG = 0;
            tk_erase_dialog(0x21);
        } else {
            tk_lever_ck((u8 *)&Vs_Cnt_0, 1, 2);
        }
        break;
    case 3:
        COM_R_No_4 += 1;
        screen_init();
        if (net_warning == 0) {
            dcon_tk_w[4] = 0x14;
            CpSnd_BGM_fade_out(0x1E, 0);
            screen_fade_set(-1, 0x14, 1);
        } else {
            dcon_tk_w[4] = 1;
            sdStrVolumeSetN(0);
        }
        bgm_play_flag = 0;
    case 4:
        if (--dcon_tk_w[4] > 0) {
            break;
        }
        COM_R_No_4 += 1;
        Dcon_Work_Init();
        bg_set(1);
        tk_logout_init();
        break;
    case 5:
        COM_R_No_4 += 1;
        if (net_warning == 0) {
            Vs_Cnt_1 = 0xA;
        } else {
            Vs_Cnt_1 = 0x258;
            CP_Fade_IN(0xFF000000, 0, 0x14);
            tk_bg_set();
            Set_ErrorDialog(net_warning);
        }
        break;
    case 6:
        if (tk_logout() != 0) {
            COM_R_No_4 += 1;
        }
        break;
    case 7:
        if (net_warning == 0) {
            COM_R_No_0 = 0x10;
            COM_R_No_1 = 0;
            COM_R_No_2 = 0;
            COM_R_No_3 = 0;
            COM_R_No_4 = 0;
            bg_set(1);
            COM_RET = -0xB;
        } else if (tk_sw_on_ck(0x20) != 0) {
            COM_R_No_4 += 1;
            dcon_tk_w[4] = 0x14;
            screen_fade_set(-1, 0x14, 1);
        }
        break;
    case 8:
        if (--dcon_tk_w[4] > 0) {
            break;
        }
        COM_R_No_0 = 0x10;
        COM_R_No_1 = 0;
        COM_R_No_2 = 0;
        COM_R_No_3 = 0;
        COM_R_No_4 = 0;
        COM_RET = -9;
        net_warning = 0;
        bg_set(1);
        break;
    }
}

void tk_logout_init(void) {
    COM_R_No_Logout = 0;
    COM_R_No_Disconnect = 0;
}

extern s16 Vs_Cnt_0;
s32 disconnect(M2C_UNK);
M2C_UNK sock_close(s32);
extern s8 reset_NG_flag;
extern s32 sock;
static void Send_LogOut();
s32 tk_logout(void) {
    s16 temp_v0;
    s32 var_s0;

    var_s0 = 0;
    reset_NG_flag = 1;
    switch ((u8) COM_R_No_Logout) {                 /* irregular */
    case 0:
        COM_R_No_Logout = (u8) COM_R_No_Logout + 1;
        sdStreamStopN(1);
        break;
    case 1:
        COM_R_No_Logout = (u8) COM_R_No_Logout + 1;
        Send_LogOut(1);
        break;
    case 2:
        COM_R_No_Logout = (u8) COM_R_No_Logout + 1;
        Vs_Cnt_0 = 0x3C;
        sock_close(sock);
        break;
    case 3:
        temp_v0 = Vs_Cnt_0 - 1;
        Vs_Cnt_0 = temp_v0;
        if ((s16) temp_v0 < 0) {
            COM_R_No_Logout = (u8) COM_R_No_Logout + 1;
            COM_R_No_Disconnect = 0;
        }
        break;
    case 4:
        if (disconnect(1) != 0) {
            sdStreamStopN();
            var_s0 = 1;
        }
        break;
    }
    return var_s0;
}

extern s8 kbd_act_flag;
extern u8 COM_R_No_4;
extern u8 COM_R_No_5;
static void To_TopPage();
static void To_TopPage(void) {
    Dcon_Work_Init();
    COM_R_No_1 = 9;
    kbd_act_flag = 0;
    COM_R_No_3 = 0;
    COM_R_No_4 = 0;
    COM_R_No_5 = 0;
    COM_R_No_2 = 1;
}

static void Send_Req_GoToTop();
extern u8 COM_R_No_0;
extern s8 KEEP_RNO_0;
extern s8 KEEP_RNO_1;
extern s8 KEEP_RNO_2;
extern s8 KEEP_RNO_3;
M2C_UNK lobby_act_09_01(void);
M2C_UNK lobby_act_09_01(void) {
    u16 sp1E;

    switch (COM_R_No_3) {
    case 0:
        COM_R_No_3 += 1;
        Send_Req_GoToTop();
        break;
    case 1:
        if (Check_RecvData(&sp1E) != 0) {
            switch (sp1E) {
            case 0x6208:
                if (Check_RequestResult() == 0) {
                    COM_R_No_1 = 0x15;
                    COM_R_No_2 = 3;
                    COM_R_No_3 = 0;
                    ROOM_EXIT_FLAG = 0;
                } else {
                    To_ErrorLogOut(2);
                }
                break;
            default:
                recv_data_lost(&sp1E);
                break;
            }
        }
        break;
    case 2:
        dcon_tk_w[4]--;
        if (dcon_tk_w[4] < 0) {
            COM_R_No_3 += 1;
            dcon_tk_w[4] = 0xC;
            tk_erase_dialog(0x14);
        }
        break;
    case 3:
        dcon_tk_w[4]--;
        if (dcon_tk_w[4] < 0) {
            COM_R_No_0 = KEEP_RNO_0;
            COM_R_No_1 = KEEP_RNO_1;
            COM_R_No_2 = KEEP_RNO_2;
            COM_R_No_3 = KEEP_RNO_3;
            COM_R_No_4 = 0;
            COM_R_No_5 = 0;
            ROOM_EXIT_FLAG = 0;
        }
        break;
    }
}

static void To_JunleTopPage();
static void To_JunleTopPage(s32 arg0) {
    if (arg0 == 0) {
        Dcon_Work_Init();
        form_tournament = 0;
    } else {
        form_tournament = 1;
    }
    COM_R_No_1 = 9;
    kbd_act_flag = 0;
    COM_R_No_3 = 0;
    COM_R_No_4 = 0;
    COM_R_No_5 = 0;
    COM_R_No_2 = 2;
}

M2C_UNK lobby_act_09_02(void);
M2C_UNK lobby_act_09_02(void) {
    u16 sp1E;

    switch (COM_R_No_3) {
    case 0:
        COM_R_No_3 += 1;
        Send_Req_GoToTop();
        break;
    case 1:
        if (Check_RecvData(&sp1E) != 0) {
            switch (sp1E) {
            case 0x6208:
                if (Check_RequestResult() == 0) {
                    COM_R_No_1 = 0xD;
                    COM_R_No_2 = 5;
                    COM_R_No_3 = 0;
                    ROOM_EXIT_FLAG = 0;
                } else {
                    To_ErrorLogOut(2);
                }
                break;
            default:
                recv_data_lost(&sp1E);
                break;
            }
        }
        break;
    case 2:
        dcon_tk_w[4]--;
        if (dcon_tk_w[4] < 0) {
            COM_R_No_3 += 1;
            dcon_tk_w[4] = 0xC;
            tk_erase_dialog(0x14);
        }
        break;
    case 3:
        dcon_tk_w[4]--;
        if (dcon_tk_w[4] < 0) {
            COM_R_No_0 = KEEP_RNO_0;
            COM_R_No_1 = KEEP_RNO_1;
            COM_R_No_2 = KEEP_RNO_2;
            COM_R_No_3 = KEEP_RNO_3;
            COM_R_No_4 = 0;
            COM_R_No_5 = 0;
            ROOM_EXIT_FLAG = 0;
        }
        break;
    }
}

void lobby_act_09_00(void);
M2C_UNK lobby_act_09_01(void);
M2C_UNK lobby_act_09_02(void);
void lobby_act_09();
void lobby_act_09(void) {
    if (COM_R_No_2 == 0) {
        lobby_act_09_00();
        return;
    }
    if ((COM_R_No_2 & 0xFF) == 1) {
        lobby_act_09_01();
        return;
    }
    lobby_act_09_02();
}

extern s8 HC_R_No_2;
extern s8 HC_R_No_3;
extern s8 HC_cursor;
extern s8 HC_cursor1;
extern s8 HC_input_ok;
extern s8 HC_input_signal;
extern s8 HC_ng_flag;
extern s16 HC_ng_timer;
static void To_VsUserLost(void) {
    COM_R_No_2 = 0;
    COM_R_No_3 = 0;
    VS_SEARCH_FLAG = 0;
    VS_USER_FAIL = 0;
    HC_ng_flag = 0;
    HC_input_ok = 0;
    HC_input_signal = 0;
    HC_ng_timer = 0;
    HC_cursor = 0;
    HC_cursor1 = 0;
    HC_R_No_0 = 0;
    HC_R_No_1 = 0;
    HC_R_No_2 = 0;
    HC_R_No_3 = 0;
    COM_R_No_1 = 0xE;
}

extern s8 bgm_play_flag;
void lobby_act_14_00();
void lobby_act_14_00(void) {
    COM_R_No_2 += 1;
    sdStrVolumeSetN(0);
    bgm_play_flag = 0;
    screen_fade_set(-0x01000000, 1, 1);
}

extern s16 Vs_Cnt_0;
extern s16 dcon_tk_w[];
void lobby_act_14_01();
void lobby_act_14_01(void) {
    Vs_Cnt_0 = 0;
    COM_R_No_2 += 1;
    Dcon_Work_Init();
    tk_bg_set();
    tk_disp_dialog(0x4A);
    dcon_tk_w[0x4] = 0x14;
    screen_fade_set(-0x01000000, 0x14, 0);
}

void lobby_act_14_02(void);
void lobby_act_14_02(void) {
    if ((Vs_Cnt_0++ >= 0x258) || ((Vs_Cnt_0 >= 0x98) && (tk_sw_on_ck(0x30) != 0))) {
        dcon_tk_w[0x4] = 0x14;
        COM_R_No_2 += 1;
        CP_Fade_OUT(-0x01000000, 0, 0x14);
    }
}

extern s8 Play_Junle;
extern s8 lobby_sound;
void lobby_act_14_03();
void lobby_act_14_03(void) {
    s16 temp_v1;

    temp_v1 = dcon_tk_w[0x4] - 1;
    dcon_tk_w[0x4] = temp_v1;
    if ((s16) temp_v1 == 0) {
        if (Play_Junle != 0) {
            To_tournament_reentry(3);
            return;
        }
        To_TopPage();
        bgm_play_flag = 1;
        lobby_sound = 0;
        CpSnd_stream_play(0x1D);
    }
}

extern u8 COM_R_No_4;
extern u8 COM_R_No_5;
extern s8 COM_R_No_6;
extern s16 Vs_Cnt_0;
static void To_DirectConnect(void) {
    COM_R_No_1 = 0xF;
    COM_R_No_2 = 0;
    COM_R_No_3 = 0;
    COM_R_No_4 = 0;
    COM_R_No_5 = 0;
    COM_R_No_6 = 0;
    Vs_Cnt_0 = 0x12C;
}

extern u8 COM_R_No_0;
extern u8 VS_GAME_PARAM[];
extern u8 BATTLE_DATA[];
M2C_UNK ReBattle_Max_Set();
extern s8 NET_FLAG;
M2C_UNK net_rule_set();
void lobby_act_15();
void lobby_act_15(void) {
    s16 temp_v1;
    s16 temp_v1_2;

    Scrap_RecvData();
    switch ((u8) COM_R_No_3) {                      /* irregular */
    case 0:
        if (--Vs_Cnt_0 < 0) {
            COM_R_No_3 = (u8) COM_R_No_3 + 1;
            Vs_Cnt_0 = 0xF;
            CpSnd_BGM_fade_out2(0xF, 0);
            bgm_play_flag = 0;
        case 1:
            temp_v1_2 = Vs_Cnt_0 - 1;
            Vs_Cnt_0 = temp_v1_2;
            if ((s16) temp_v1_2 < 0) {
                if (Play_Junle == 0) {
                    lobby_sound = 0;
                    CpSnd_stream_play(0x1D);
                    sdStrVolumeSetN(0);
                }
                COM_R_No_0 = 4;
                COM_R_No_6 = 0;
                COM_R_No_5 = 0;
                COM_R_No_4 = 0;
                COM_R_No_3 = 0;
                COM_R_No_2 = 0;
                COM_R_No_1 = 0;
                VS_SEARCH_FLAG = 0;
                Send_LogOut();
                NET_FLAG = 1;
                DRAW_CNT = 0;
                LOSE_CNT = 0;
                WIN_CNT = 0;
                BATTLE_CNT = 0;
                BATTLE_SCORE = 0;
                get_net_vsconf(VS_GAME_PARAM);
                net_rule_set(BATTLE_DATA);
                ReBattle_Max_Set();
            }
        }
        return;
    }
}

extern char anon_2208[];
void DispTourEntranceString(void);
void DispTourEntranceString(void) {
    nfSetScale(1.0f, 1.0f);
    nfSetColor(0x10);
    if (Tournament_status != 0) {
        nfDisp(394.0f, 48.0f, 1245.0f, anon_2208);
    }
    nfSetScale(1.0f, 1.0f);
}

static void To_TournamentGallery();
static void Send_Req_TrTitle();
extern u8 BlockInfo[];
extern u8 BlockInfo2[];
extern u8 BlockInfo3[];
extern u8 TOURNAMENT_RESULT[];
extern u8 EntryInfo[];
extern u8 Tournament_status;
extern s8 Tour_exit_flag;
extern s8 Tr_matching_chat;
extern s8 Tour_start_flag;
extern u8 EntryDispCount;
extern s8 EntryPageNo;
extern u8 FirstEntryNo;
void tk_tournament_entrance();
void lobby_act_17_00(void);
void lobby_act_17_00(void) {
    Scrap_RecvData();
    COM_R_No_2 += 1;
    Dcon_Work_Init();
    memset((s32) (void *)BlockInfo, 0, 0x1000);
    memset((s32) (void *)BlockInfo2, 0, 0x200);
    memset((s32) (void *)BlockInfo3, 0, 0x100);
    memset((s32) (void *)TOURNAMENT_RESULT, 0, 0x80);
    memset((s32) (void *)EntryInfo, 0, 0x140);
    memset((s32) (void *)TOURNAMENT_TITLE, 0, 0x80);
    memset((s32) (void *)TOURNAMENT_GAME_RULE, 0, 0x80);
    Cursor_ptr = 0;
    Shot_ptr = 0;
    Tour_exit_flag = 0;
    Tr_matching_chat = 0;
    Tour_start_flag = 0;
    lobby_sound = 0;
    EntryDispCount = 0;
    EntryPageNo = 0;
    FirstEntryNo = 1;
    switch (Tournament_status) {
    case 0:
    case 1:
        Send_Req_TrTitle();
        tk_tournament_entrance();
        break;
    case 2:
    case 3:
        To_TournamentGallery();
        break;
    }
}

void DispTourEntranceString(void);
static void Send_Req_TrGameRule();
void lobby_act_17_01();
void lobby_act_17_01(void) {
    u16 sp1E;

    DispTourEntranceString();
    if (Check_RecvData(&sp1E) != 0) {
        switch (sp1E) {                             /* irregular */
        case 0x700D:
            Acc_TourTitle();
            Send_Req_TrGameRule();
            return;
        case 0x700E:
            Acc_TrGameRule();
            COM_R_No_2 += 1;
            return;
        default:
            recv_data_lost(&sp1E);
            break;
        }
    }
}

extern u8 Tournament_status;
void DispTourEntranceString(void);
static void Send_Req_TrEntryList(u8 arg0);
extern u8 FirstEntryNo;
void lobby_act_17_02();
void lobby_act_17_02(void) {
    DispTourEntranceString();
    if (Tournament_status == 1) {
        COM_R_No_2 += 1;
        Send_Req_TrEntryList(FirstEntryNo);
        return;
    }
    COM_R_No_2 += 2;
    Send_Req_TournamentStatus();
}

void Acc_TrEntryListAuto(s32 arg0);
static void Acc_TrStartSignal();
static void To_TournamentFailure(void);
static void Acc_TrEntryList(s32 arg0);
void lobby_act_17_03(void);
void lobby_act_17_03(void) {
    u16 sp1E;
    DispTourEntranceString();
    if (Check_RecvData(&sp1E) != 0) {
        switch (sp1E) {
        case 0x7008:
            Acc_TrEntryList(0);
            FirstEntryNo += 1;
            EntryDispCount += 1;
            if ((FirstEntryNo > ENTRY_MAX) || (EntryDispCount > 7)) {
                COM_R_No_2 += 1;
            } else {
                COM_R_No_2 -= 1;
            }
            break;
        case 0x7013:
            Acc_TrEntryListAuto(0);
            break;
        case 0x7006:
            Acc_TournamentStatus();
            if (Tournament_status == 0) {
                To_TournamentFailure();
            }
            break;
        case 0x7011:
            Acc_TrStartSignal();
            To_TournamentGallery();
            break;
        default:
            recv_data_lost(&sp1E);
            return;
        }
    }
}

void To_TournamentExit(void);
extern s8 EntryPageMax;
void lobby_act_17_04(void);
static void Send_Req_TourEntry();
void lobby_act_17_04(void);
void lobby_act_17_04(void) {
    u16 sp2E;
    u8 old;

    DispTourEntranceString();
    if (Check_RecvData(&sp2E) != 0) {
        switch (sp2E) {
        case 0x7013:
            Acc_TrEntryListAuto(0);
            break;
        case 0x7006:
            old = Tournament_status;
            Acc_TournamentStatus();
            if (old == 1 && Tournament_status == 0) {
                To_TournamentFailure();
                return;
            }
            if (old == 0 && Tournament_status == 1) {
                COM_R_No_2 = 2;
                FirstEntryNo = 1;
                EntryDispCount = 0;
                EntryPageNo = 0;
                COM_R_No_3 = 0;
                memset((s32) (void *)EntryInfo, 0, 0x140);
                return;
            }
            if (Tournament_status == 2) {
                To_TournamentGallery();
            }
            return;
        case 0x7011:
            Acc_TrStartSignal();
            To_TournamentGallery();
            return;
        default:
            recv_data_lost(&sp2E);
            break;
        }
    }
    switch (Cursor_ptr) {
    case 0:
        if (tk_sw_OK_ck() != 0) {
            Shot_ptr = 1;
            dcon_tk_w[4] = 0x14;
            Sound_Heart_SYSTEM(0, 0x92);
            if (Tournament_status == 0) {
                COM_R_No_2 = 8;
                COM_R_No_3 = 0;
                RoomErrorFlag = 0x68;
                Vs_Cnt_0 = 0;
                tk_disp_dialog(0x68);
            } else {
                Send_Req_TourEntry();
                COM_R_No_2 += 2;
                COM_R_No_3 = 0;
            }
        } else if (tk_sw_CANCEL_ck() != 0) {
            Cursor_ptr = 1;
            Sound_Heart_SYSTEM(0, 0x93);
        } else if (tk_sw_on_ck(8) != 0 || (u8) kbd[2] == 0x4F || ((u8) kbd[2] == 0x2B && !((u8) kbd[3] & 0x22))) {
            Cursor_ptr = 1;
            Sound_Heart_SYSTEM(0, 0x90);
        } else if (tk_sw_on_ck(1) != 0 || (u8) kbd[2] == 0x52 || ((u8) kbd[2] == 0x2B && ((u8) kbd[3] & 0x22))) {
            Cursor_ptr = 2;
            Sound_Heart_SYSTEM(0, 0x90);
        }
        break;
    case 1:
        if (tk_sw_OK_ck() != 0) {
            Shot_ptr = 1;
            dcon_tk_w[4] = 0x14;
            To_TournamentExit();
            Sound_Heart_SYSTEM(0, 0x92);
        } else if (tk_sw_on_ck(4) != 0 || (u8) kbd[2] == 0x50 || ((u8) kbd[2] == 0x2B && ((u8) kbd[3] & 0x22))) {
            Cursor_ptr = 0;
            Sound_Heart_SYSTEM(0, 0x90);
        } else if (tk_sw_on_ck(1) != 0 || (u8) kbd[2] == 0x52 || ((u8) kbd[2] == 0x2B && !((u8) kbd[3] & 0x22))) {
            Cursor_ptr = 2;
            Sound_Heart_SYSTEM(0, 0x90);
        }
        break;
    case 2:
        if (tk_sw_on_ck(8) != 0 || (u8) kbd[2] == 0x4F) {
            if (Tournament_status == 1) {
                if (++EntryPageNo > EntryPageMax) {
                    EntryPageNo = EntryPageMax;
                } else {
                    FirstEntryNo = EntryPageNo * 8 + 1;
                    COM_R_No_2 = 2;
                    EntryDispCount = 0;
                    COM_R_No_3 = 0;
                    memset((s32) (void *)EntryInfo, 0, 0x140);
                    Sound_Heart_SYSTEM(0, 0x90);
                }
            }
        } else if (tk_sw_on_ck(4) != 0 || (u8) kbd[2] == 0x50) {
            if (Tournament_status == 1) {
                if (--EntryPageNo < 0) {
                    EntryPageNo = 0;
                } else {
                    FirstEntryNo = EntryPageNo * 8 + 1;
                    COM_R_No_2 = 2;
                    EntryDispCount = 0;
                    COM_R_No_3 = 0;
                    memset((s32) (void *)EntryInfo, 0, 0x140);
                    Sound_Heart_SYSTEM(0, 0x90);
                }
            }
        } else if (tk_sw_CANCEL_ck() != 0) {
            Cursor_ptr = 1;
            Sound_Heart_SYSTEM(0, 0x93);
        } else if (tk_sw_on_ck(2) != 0 || (u8) kbd[2] == 0x51 || ((u8) kbd[2] == 0x2B && !((u8) kbd[3] & 0x22))) {
            Cursor_ptr = 0;
            Sound_Heart_SYSTEM(0, 0x90);
        } else if ((u8) kbd[2] == 0x2B && ((u8) kbd[3] & 0x22)) {
            Cursor_ptr = 1;
            Sound_Heart_SYSTEM(0, 0x90);
        }
        break;
    }
}

void To_TournamentExit(void) {
    RoomErrorFlag = (u8)COM_R_No_1;
    COM_R_No_1 = 0x11;
    COM_R_No_2 = 5;
    COM_R_No_3 = 0;
    Send_Req_TournamentStatus();
}

M2C_UNK DispTourLobbyString();
void DispTourLobbyString2(void);
void DispGalleryString(void);
void lobby_act_17_05(void);
void lobby_act_17_05(void) {
    u16 sp1E;

    if ((s8) RoomErrorFlag == 0x11) {
        DispTourEntranceString();
    } else if ((s8) RoomErrorFlag == 0x12) {
        DispTourLobbyString();
    } else if ((s8) RoomErrorFlag == 0x13) {
        DispTourLobbyString2();
    } else if ((s8) RoomErrorFlag == 0x14) {
        DispGalleryString();
    }
    if (Check_RecvData(&sp1E) != 0) {
        switch (sp1E) {
        case 0x7006:
            Acc_TournamentStatus();
            Send_Req_TrInfomation();
            Send_Req_TrEntryJoin();
            return;
        case 0x700C:
            Acc_TrInfomation();
            if ((u8) lobby_sound != 0) {
                sdStrVolumeSetN(0);
                bgm_play_flag = 1;
                lobby_sound = 0;
                CpSnd_stream_play(0x1D);
            }
            To_JunleTopPage(1);
            RoomErrorFlag = 0;
            break;
        default:
            recv_data_lost(&sp1E);
            break;
        }
    }
}

void lobby_act_17_06(void);
void lobby_act_17_06(void);
void lobby_act_17_06(void) {
    u16 sp1E;

    DispTourEntranceString();
    if (Check_RecvData(&sp1E) != 0) {
        switch (sp1E) {
        case 0x7001:
            switch (Acc_TourEntry()) {
            case 1:
                COM_R_No_2 = 8;
                COM_R_No_3 = 0;
                RoomErrorFlag = 0x67;
                Vs_Cnt_0 = 0;
                tk_disp_dialog(0x67);
                break;
            case 0:
                Tournament_status = 1;
                COM_R_No_1 = 0x12;
                COM_R_No_2 = 0;
                COM_R_No_3 = 0;
                dcon_tk_w[0x4] = 0;
                return;
            case 2:
                COM_R_No_2 = 8;
                COM_R_No_3 = 0;
                RoomErrorFlag = 0x69;
                Vs_Cnt_0 = 0;
                tk_disp_dialog(0x69);
                break;
            case 3:
                Tournament_status = 0;
                COM_R_No_2 = 8;
                COM_R_No_3 = 0;
                RoomErrorFlag = 0x68;
                Vs_Cnt_0 = 0;
                tk_disp_dialog(0x68);
                break;
            case 4:
                break;
            }
            Send_Req_TournamentStatus();
            return;
        default:
            recv_data_lost(&sp1E);
            break;
        }
    }
}

void lobby_act_17_07();
void lobby_act_17_07(void) {
    Scrap_RecvData();
    COM_R_No_2 = 0;
    COM_R_No_3 = 0;
    COM_R_No_1 = 0x12;
}

void lobby_act_17_08(void);
void lobby_act_17_08(void) {
    u16 sp2E;
    u8 status;

    DispTourEntranceString();
    if (Check_RecvData(&sp2E) != 0) {
        switch (sp2E) {
        case 0x7013:
            Acc_TrEntryListAuto(0);
            break;
        case 0x7006:
            status = Tournament_status;
            Acc_TournamentStatus();
            if (status == 1 && Tournament_status == 0) {
                COM_R_No_3 = 2;
                dcon_tk_w[4] = 0x20;
                tk_erase_dialog((u8) RoomErrorFlag);
            } else if (status == 0 && Tournament_status == 1) {
                COM_R_No_3 = 3;
                dcon_tk_w[4] = 0x20;
                tk_erase_dialog((u8) RoomErrorFlag);
            } else if (Tournament_status == 2) {
                COM_R_No_3 = 1;
                dcon_tk_w[4] = 0x20;
                tk_erase_dialog((u8) RoomErrorFlag);
            }
            break;
        case 0x7011:
            Acc_TrStartSignal();
            COM_R_No_3 = 1;
            dcon_tk_w[4] = 0x20;
            tk_erase_dialog((u8) RoomErrorFlag);
            break;
        default:
            recv_data_lost(&sp2E);
            break;
        }
    }
    switch (COM_R_No_3) {
    case 0:
        if ((Vs_Cnt_0++ >= 0x12C) || ((Vs_Cnt_0 >= 0x3C) && ((tk_sw_OK_ck() != 0) || (tk_sw_CANCEL_ck() != 0)))) {
            COM_R_No_2 = 4;
            COM_R_No_3 = 0;
            tk_erase_dialog((u8) RoomErrorFlag);
            Send_Req_TournamentStatus();
            Shot_ptr = 0;
            RoomErrorFlag = 0;
        }
        break;
    case 1:
        dcon_tk_w[4]--;
        if (dcon_tk_w[4] == 0) {
            To_TournamentGallery();
            Shot_ptr = 0;
            RoomErrorFlag = 0;
        }
        break;
    case 2:
        dcon_tk_w[4]--;
        if (dcon_tk_w[4] == 0) {
            To_TournamentFailure();
            RoomErrorFlag = 0;
            Shot_ptr = 0;
        }
        break;
    case 3:
        dcon_tk_w[4]--;
        if (dcon_tk_w[4] == 0) {
            FirstEntryNo = 1;
            COM_R_No_2 = 2;
            EntryDispCount = 0;
            EntryPageNo = 0;
            COM_R_No_3 = 0;
            memset((s32)EntryInfo, 0, 0x140);
            RoomErrorFlag = 0;
            Shot_ptr = 0;
        }
        break;
    }
}

extern u16 rest_entry_time;
extern u8 COM_R_No_1;
extern u8 COM_R_No_2;
extern u8 COM_R_No_3;
extern s16 CHAT_LOG_VIEW;
extern s8 Tr_matching_chat;
extern s16 Vs_Cnt_0;

static void To_TournamentFailure(void) {
    COM_R_No_1 = 0x11;
    COM_R_No_2 = 9;
    COM_R_No_3 = 0;
    Tr_matching_chat = 0;
    kbd_exit();
    CHAT_LOG_VIEW = 0;
    rest_entry_time = 0;
    Vs_Cnt_0 = 0;
    tk_disp_dialog(0x6D);
}

void lobby_act_17_09(void);
void lobby_act_17_09(void) {
    u16 sp1E;

    switch ((u8) COM_R_No_3) {
    case 0:
        Scrap_RecvData();
        COM_R_No_3 += 1;
        dcon_tk_w[4] = 0x14C;
        Send_Req_TournamentStatus();
        Send_Req_TrEntryJoin();
        break;
    case 1:
        dcon_tk_w[4] -= 1;
        if (dcon_tk_w[4] < 0) {
            dcon_tk_w[4] = 0;
        }
        if (Check_RecvData(&sp1E) != 0) {
            switch (sp1E) {
            case 0x7006:
                Acc_TournamentStatus();
                Send_Req_TrInfomation();
                break;
            case 0x700C:
                Acc_TrInfomation();
                COM_R_No_3 += 1;
                break;
            default:
                recv_data_lost(&sp1E);
                break;
            }
        }
        break;
    case 2:
        Scrap_RecvData();
        dcon_tk_w[4] -= 1;
        if (dcon_tk_w[4] < 0 || (dcon_tk_w[4] < 0xF0 && (tk_sw_OK_ck() != 0 || tk_sw_CANCEL_ck() != 0))) {
            COM_R_No_3 += 1;
            dcon_tk_w[4] = 0x20;
            tk_erase_dialog(0x6D);
        }
        break;
    case 3:
        Scrap_RecvData();
        dcon_tk_w[4] -= 1;
        if (dcon_tk_w[4] <= 0) {
            To_JunleTopPage(1);
        }
        break;
    }
}

extern u8 Tournament_status;
extern s16 CHAT_LOG_VIEW;
extern s8 Tour_exit_flag;
static void To_TournamentClose();
static void To_TournamentClose(void) {
    COM_R_No_1 = 0x11;
    COM_R_No_2 = 0xA;
    Tour_exit_flag = 1;
    COM_R_No_3 = 0;
    COM_R_No_4 = 0;
    COM_R_No_5 = 0;
    Tournament_status = 0;
    kbd_exit();
    CHAT_LOG_VIEW = 0;
    Vs_Cnt_0 = 0;
    tk_disp_dialog(0x6B);
}

void lobby_act_17_10(void);
void lobby_act_17_10(void) {
    u16 sp1E;

    switch ((u8) COM_R_No_3) {
    case 0:
        Scrap_RecvData();
        COM_R_No_3 += 1;
        dcon_tk_w[4] = 0x14C;
        Send_Req_TournamentStatus();
        Send_Req_TrEntryJoin();
        break;
    case 1:
        dcon_tk_w[4] -= 1;
        if (dcon_tk_w[4] < 0) {
            dcon_tk_w[4] = 0;
        }
        if (Check_RecvData(&sp1E) != 0) {
            switch (sp1E) {
            case 0x7006:
                Acc_TournamentStatus();
                Send_Req_TrInfomation();
                break;
            case 0x700C:
                Acc_TrInfomation();
                COM_R_No_3 += 1;
                break;
            default:
                recv_data_lost(&sp1E);
                break;
            }
        }
        break;
    case 2:
        Scrap_RecvData();
        dcon_tk_w[4] -= 1;
        if (dcon_tk_w[4] < 0 || (dcon_tk_w[4] < 0xF0 && (tk_sw_OK_ck() != 0 || tk_sw_CANCEL_ck() != 0))) {
            COM_R_No_3 += 1;
            dcon_tk_w[4] = 0x20;
            tk_erase_dialog(0x6B);
        }
        break;
    case 3:
        Scrap_RecvData();
        dcon_tk_w[4] -= 1;
        if (dcon_tk_w[4] <= 0) {
            if ((u8) lobby_sound != 0) {
                sdStrVolumeSetN(0);
                bgm_play_flag = 1;
                lobby_sound = 0;
                CpSnd_stream_play(0x1D);
            }
            To_JunleTopPage(1);
        }
        break;
    }
}

INCLUDE_ASM("asm/nonmatchings/lobby", DispTourLobbyString);

extern s8 RoomErrorFlag;
static void Send_Req_LobbyEntry(u16 arg0);
M2C_UNK tk_tournament_lobby();
extern s8 Cursor_ptr;
extern u8 EntryDispCount;
extern u8 EntryInfo[];
extern s8 EntryPageNo;
extern s8 Tr_matching_chat;
void lobby_act_18_00();
void lobby_act_18_00(void) {
    Scrap_RecvData();
    COM_R_No_2 = 2;
    COM_R_No_3 = 0;
    COM_R_No_4 = 0;
    COM_R_No_5 = 0;
    Dcon_Work_Init();
    Send_Req_LobbyEntry(1);
    FirstEntryNo = 1;
    EntryDispCount = 0;
    EntryPageNo = 0;
    memset((s32) (void *)EntryInfo, 0, 0x140);
    Cursor_ptr = 0;
    Shot_ptr = 0;
    Tr_matching_chat = 0;
    RoomErrorFlag = 0;
    CHAT_LOG_VIEW = 0;
    chat_msg_clean();
    tk_tournament_lobby();
}

void lobby_act_18_01(void) {
    COM_R_No_2 = 2;
}

static void Send_Req_TrEntryList(u8 arg0);
extern u8 FirstEntryNo;
void lobby_act_18_02();
void lobby_act_18_02(void) {
    COM_R_No_2 += 1;
    DispTourLobbyString();
    Send_Req_TrEntryList(FirstEntryNo);
}

static void To_TournamentStart();
extern u8 ENTRY_MAX;
void lobby_act_18_03(void);
void lobby_act_18_03(void);
void lobby_act_18_03(void) {
    u16 sp1E;

    DispTourLobbyString();
    if (Check_RecvData(&sp1E) != 0) {
        switch (sp1E) {
        case 0x7008:
            Acc_TrEntryList(0);
            FirstEntryNo += 1;
            EntryDispCount += 1;
            if (FirstEntryNo > ENTRY_MAX || EntryDispCount > 7) {
                COM_R_No_2 += 1;
            } else {
                COM_R_No_2 -= 1;
            }
            break;
        case 0x7013:
            Acc_TrEntryListAuto(0);
            return;
        case 0x7006:
            Acc_TournamentStatus();
            if (Tournament_status == 0) {
                To_TournamentFailure();
            }
            break;
        case 0x7011:
            Acc_TrStartSignal();
            To_TournamentStart();
            break;
        case 0x6702:
            Acc_ChatMessage();
            break;
        default:
            recv_data_lost(&sp1E);
            break;
        }
        return;
    }
}

M2C_UNK Ck_key_tour_chat(void);
M2C_UNK Ck_key_tour_schedule(void);
void lobby_act_18_04(void);
void lobby_act_18_04(void) {
    u16 sp1E;

    DispTourLobbyString();
    if (Check_RecvData(&sp1E) != 0) {
        switch (sp1E) {
        case 0x7013:
            Acc_TrEntryListAuto(0);
            break;
        case 0x7006:
            Acc_TournamentStatus();
            if (Tournament_status == 0) {
                To_TournamentFailure();
            }
            return;
        case 0x7011:
            Acc_TrStartSignal();
            To_TournamentStart();
            return;
        case 0x6702:
            Acc_ChatMessage();
            break;
        default:
            recv_data_lost(&sp1E);
            break;
        }
    }
    if ((u8)Tr_matching_chat == 0) {
        Ck_key_tour_schedule();
    } else {
        chat_msg_disp();
        Ck_key_tour_chat();
    }
}

extern u16 rest_entry_time;
extern s8 lobby_sound;
static void To_TournamentStart(void) {
    COM_R_No_2 = 5;
    COM_R_No_3 = 0;
    COM_R_No_4 = 0;
    COM_R_No_5 = 0;
    kbd_exit();
    CHAT_LOG_VIEW = 0;
    rest_entry_time = 0;
    Tr_matching_chat = 0;
    Cursor_ptr = 0;
    sdStrVolumeSetN(0);
    bgm_play_flag = 1;
    lobby_sound = 1;
    CpSnd_stream_play(0xF);
    dcon_tk_w[0x4] = 0x98;
    tk_disp_dialog(0x62);
}

static void Set_DispEntryPtr();
extern u8 get_entry_block;
extern u8 MyEntryInfo[];
extern u8 DispBlockLevel;
extern u8 DispBlockNumber;
void lobby_act_18_05(void);
static void Send_Req_TournamentBlock(u8 arg0);
static void Acc_TournamentBlock(void);
static void Acc_TrMyEntry();
static void Send_Req_TrMyEntry();
void lobby_act_18_05(void);
void lobby_act_18_05(void) {
    u16 sp1E;

    DispTourLobbyString();
    switch (COM_R_No_3) {
    case 0:
        Scrap_RecvData();
        dcon_tk_w[4] -= 1;
        if (dcon_tk_w[4] <= 0) {
            COM_R_No_3 += 1;
            Send_Req_TrMyEntry();
        }
        break;
    case 1:
        if (Check_RecvData(&sp1E) != 0) {
            switch (sp1E) {
            case 0x7002:
                Acc_TrMyEntry();
                COM_R_No_3 += 1;
                dcon_tk_w[4] = 0xC;
                tk_erase_dialog(0x62);
                break;
            default:
                recv_data_lost(&sp1E);
                break;
            }
        }
        break;
    case 2:
        Scrap_RecvData();
        dcon_tk_w[4] -= 1;
        if (dcon_tk_w[4] <= 0) {
            COM_R_No_3 += 1;
            get_entry_block = 1;
            Send_Req_TournamentBlock(get_entry_block);
            dcon_tk_w[4] = 0x98;
            tk_disp_dialog(0x63);
        }
        break;
    case 3:
        dcon_tk_w[4] -= 1;
        if (dcon_tk_w[4] < 0) {
            dcon_tk_w[4] = 0;
        }
        if (Check_RecvData(&sp1E) != 0) {
            switch (sp1E) {
            case 0x700F:
                Acc_TournamentBlock();
                get_entry_block += 1;
                if (get_entry_block > ENTRY_MAX / 8) {
                    COM_R_No_3 += 1;
                    Tour_start_flag = 1;
                    DispBlockLevel = 1;
                    DispBlockNumber = MyEntryInfo[1];
                    Set_DispEntryPtr();
                    set_tournament();
                } else {
                    Send_Req_TournamentBlock(get_entry_block);
                }
                break;
            default:
                recv_data_lost(&sp1E);
                break;
            }
        }
        break;
    case 4:
        Scrap_RecvData();
        dcon_tk_w[4] -= 1;
        if (dcon_tk_w[4] <= 0) {
            COM_R_No_2 += 1;
            COM_R_No_3 = 0;
            Vs_Cnt_0 = 0x5A;
            tk_erase_dialog(0x63);
        }
        break;
    }
}

static void Send_Req_FightTournament();
void lobby_act_18_06();
void lobby_act_18_06(void) {
    Scrap_RecvData();
    Vs_Cnt_0 -= 1;
    if (Vs_Cnt_0 == 0) {
        COM_R_No_2 += 1;
        Send_Req_FightTournament();
    }
}

void lobby_act_18_07(void);
void lobby_act_18_07(void);
void lobby_act_18_07(void) {
    u16 sp1E;

    if (Check_RecvData(&sp1E) != 0) {
        switch (sp1E) {
        case 0x6901:
            COM_R_No_2 += 1;
            COM_R_No_3 = 0;
            kbd_exit();
            CHAT_LOG_VIEW = 0;
            Vs_Cnt_0 = 0;
            tk_disp_dialog(0x65);
            return;
        case 0x7003:
            switch (Acc_FightAnswerTour()) {
            case 1:
                break;
            case 2:
                break;
            case 4:
                break;
            case 0:
                COM_R_No_2 += 1;
                COM_R_No_3 = 0;
                kbd_exit();
                CHAT_LOG_VIEW = 0;
                Vs_Cnt_0 = 0;
                tk_disp_dialog(0x65);
                break;
            case 3:
                COM_R_No_2 += 2;
                COM_R_No_3 = 0;
                kbd_exit();
                CHAT_LOG_VIEW = 0;
                Vs_Cnt_0 = 0;
                tk_disp_dialog(0x64);
                break;
            }
            break;
        default:
            recv_data_lost(&sp1E);
            break;
        }
    }
}

M2C_UNK Acc_TrBattleInfomation(void);
void lobby_act_18_08(void);
void lobby_act_18_08(void);
void lobby_act_18_08(void) {
    u16 sp1E;

    if (Check_RecvData(&sp1E) != 0) {
        switch (sp1E) {
        case 0x700A:
            Acc_TrBattleInfomation();
            break;
        default:
            recv_data_lost(&sp1E);
            break;
        }
    }
    switch (COM_R_No_3) {
    case 0:
        COM_R_No_3 += 1;
        dcon_tk_w[0x4] = 0x98;
        break;
    case 1:
        dcon_tk_w[0x4] -= 1;
        if (dcon_tk_w[0x4] < 0 || (dcon_tk_w[0x4] < 0x3C && tk_sw_on_ck(0x30) != 0)) {
            COM_R_No_3 += 1;
            dcon_tk_w[0x4] = 0xC;
            tk_erase_dialog(0x65);
        }
        break;
    case 2:
        dcon_tk_w[0x4] -= 1;
        if (dcon_tk_w[0x4] <= 0) {
            To_ReadyBattle();
        }
        break;
    }
}

void lobby_act_18_09(void);
void lobby_act_18_09(void) {
    u16 sp1E;

    if (Check_RecvData(&sp1E) != 0) {
        switch (sp1E) {
        case 0x700A:
            Acc_TrBattleInfomation();
            break;
        default:
            recv_data_lost(&sp1E);
            break;
        }
    }
    if ((Vs_Cnt_0++ >= 0xB4) || ((Vs_Cnt_0 >= 0x3C) && ((tk_sw_OK_ck() != 0) || (tk_sw_CANCEL_ck() != 0)))) {
        Send_Req_FightTournament();
        To_tournament_reentry(1);
        tk_erase_dialog(0x64);
    }
}

static void Send_Req_TrBattleInfomation();
s32 Block2LevelBlock(u8 arg0, u8 arg1);
extern s8 CurrentBlockType;
extern s16 Vs_Cnt_3;
M2C_UNK To_tournament_reentry(s32 arg0) {
    Scrap_RecvData();
    COM_R_No_1 = 0x13;
    FirstEntryNo = 1;
    DispBlockLevel = 1;
    DispBlockNumber = 1;
    Tour_start_flag = 1;
    CurrentBlockType = 8;
    Vs_Cnt_3 = 0x3C;
    COM_R_No_3 = 0;
    COM_R_No_4 = 0;
    COM_R_No_5 = 0;
    EntryDispCount = 0;
    EntryPageNo = 0;
    RoomErrorFlag = 0;
    Cursor_ptr = 0;
    Shot_ptr = 0;
    Tr_matching_chat = 0;
    Tour_exit_flag = 0;
    CHAT_LOG_VIEW = 0;
    chat_msg_clean();
    switch ((u8)arg0) {
    case 0:
        COM_R_No_2 = 0;
        Send_Req_PlazaEntry(2);
        Send_Req_LobbyEntry(1);
        Send_Req_LobbyJoin(1);
        Dcon_Work_Init();
        DispBlockLevel = BlockInfo2[(MyEntryInfo[1] << 8) + (MyEntryInfo[2] << 5) + 0xE3];
        DispBlockNumber = Block2LevelBlock(DispBlockLevel, MyEntryInfo[1]);
        Set_DispEntryPtr();
        set_tournament();
        tk_tournament_lobby();
        dcon_tk_w[4] = 0x14;
        screen_fade_set(-0x01000000, 0x14, 0);
        break;
    case 1:
        COM_R_No_2 = 1;
        Send_Req_TrBattleInfomation();
        Send_Req_LobbyJoin(1);
        DispBlockLevel = 1;
        DispBlockNumber = MyEntryInfo[1];
        Set_DispEntryPtr();
        break;
    case 2:
        COM_R_No_2 = 6;
        break;
    case 3:
        Vs_Cnt_3 = 0xA;
        WIN_CNT = 1;
        COM_R_No_2 = 0;
        Send_BattleResultTournament();
        Send_Req_LobbyJoin(1);
        Dcon_Work_Init();
        DispBlockLevel = BlockInfo2[(MyEntryInfo[1] << 8) + (MyEntryInfo[2] << 5) + 0xE3];
        DispBlockNumber = Block2LevelBlock(DispBlockLevel, MyEntryInfo[1]);
        Set_DispEntryPtr();
        set_tournament();
        bgm_play_flag = 1;
        lobby_sound = 1;
        CpSnd_stream_play(0xF);
        tk_tournament_lobby();
        break;
    }
}

extern char anon_2673[];
extern char anon_2674[];
extern char anon_2675[];
void DispTourLobbyString2(void) {
    char buf[0x30];
    f32 s = 0.8f;

    nfSetScale(s, s);
    nfSetColor(1);
    sprintf(buf, anon_2673, anon_2674, LOBBY_JOIN[0], anon_2675);
    nfDisp(372.0f, 38.0f, 1245.0f, buf);
    nfSetScale(1.0f, 1.0f);
}

extern s16 Vs_Cnt_3;
void lobby_act_19_00();
void lobby_act_19_00(void) {
    u16 sp1E;

    DispTourLobbyString2();
    if (Check_RecvData(&sp1E) != 0) {
        switch (sp1E) {                             /* irregular */
        case 0x6303:
            Acc_LobbyJoin();
            break;
        case 0x700A:
            Acc_TrBattleInfomation();
            break;
        default:
            recv_data_lost(&sp1E);
            break;
        }
    }
    Vs_Cnt_3 -= 1;
    if (Vs_Cnt_3 == 0) {
        COM_R_No_2 += 1;
        Send_Req_FightTournament();
        Send_Req_TrBattleInfomation();
    }
}

static u8 Acc_TrEndSignal();
static void Send_Req_TrEndSignal();
void lobby_act_19_01(void);
void lobby_act_19_01(void);
void lobby_act_19_01(void) {
    u16 sp2E;
    s32 result;

    DispTourLobbyString2();
    if (Check_RecvData(&sp2E) != 0) {
        switch (sp2E) {
        case 0x6303:
            Acc_LobbyJoin();
            break;
        case 0x700A:
            Acc_TrBattleInfomation();
            Send_Req_TrEndSignal();
            break;
        case 0x6901:
            COM_R_No_2 = 4;
            COM_R_No_3 = 0;
            kbd_exit();
            CHAT_LOG_VIEW = 0;
            DispBlockLevel = *(BlockInfo + 3 + ((MyEntryInfo[1] - 1) * 0x100) + ((MyEntryInfo[2] - 1) * 0x20));
            DispBlockNumber = Block2LevelBlock(DispBlockLevel, MyEntryInfo[1]);
            Set_DispEntryPtr();
            Vs_Cnt_0 = 0;
            tk_disp_dialog(0x66);
            return;
        case 0x7003:
            switch (Acc_FightAnswerTour()) {
            case 0:
                COM_R_No_2 = 4;
                COM_R_No_3 = 0;
                kbd_exit();
                CHAT_LOG_VIEW = 0;
                DispBlockLevel = *(BlockInfo + 3 + ((MyEntryInfo[1] - 1) * 0x100) + ((MyEntryInfo[2] - 1) * 0x20));
                DispBlockNumber = Block2LevelBlock(DispBlockLevel, MyEntryInfo[1]);
                Set_DispEntryPtr();
                Vs_Cnt_0 = 0;
                tk_disp_dialog(0x66);
                return;
            case 1:
                Tour_exit_flag = 1;
                break;
            case 2:
                break;
            case 3:
                Send_Req_TrBattleInfomation();
                COM_R_No_2 = 5;
                COM_R_No_3 = 0;
                Tr_matching_chat = 0;
                kbd_exit();
                CHAT_LOG_VIEW = 0;
                DispBlockLevel = *(BlockInfo + 3 + ((MyEntryInfo[1] - 1) * 0x100) + ((MyEntryInfo[2] - 1) * 0x20));
                DispBlockNumber = Block2LevelBlock(DispBlockLevel, MyEntryInfo[1]);
                Set_DispEntryPtr();
                Vs_Cnt_0 = 0;
                tk_disp_dialog(0x64);
                return;
            case 4:
                break;
            }
            break;
        case 0x7005:
            result = Acc_TrEndSignal();
            switch (result) {
            case 0:
                break;
            case 1:
            case 2:
                Send_Req_TrBattleInfomation();
                if ((u8) result == 1) {
                    RoomErrorFlag = 0x1C;
                } else {
                    RoomErrorFlag = 0x6E;
                }
                Tournament_status = 3;
                Tour_exit_flag = 1;
                Tr_matching_chat = 0;
                kbd_exit();
                CHAT_LOG_VIEW = 0;
                COM_R_No_2 += 1;
                COM_R_No_3 = 0;
                COM_R_No_4 = 0;
                COM_R_No_5 = 0;
                Cursor_ptr = 0;
                Vs_Cnt_0 = 0;
                tk_disp_dialog(0x6A);
                return;
            }
            break;
        case 0x6702:
            Acc_ChatMessage();
            break;
        default:
            recv_data_lost(&sp2E);
            break;
        }
    }
    if ((u8) Tr_matching_chat == 0) {
        Ck_key_tour_schedule();
    } else {
        chat_msg_disp();
        Ck_key_tour_chat();
    }
}

u8 GetMaxLevel(void);
extern u8 DispBlockLevel;
extern u8 DispBlockNumber;
void lobby_act_19_02(void);
void lobby_act_19_02(void) {
    u16 sp1E;

    DispTourLobbyString2();
    if (Check_RecvData(&sp1E) != 0) {
        switch (sp1E) {
        case 0x6303:
            Acc_LobbyJoin();
            break;
        case 0x700A:
            Acc_TrBattleInfomation();
            break;
        default:
            recv_data_lost(&sp1E);
            break;
        }
    }
    switch (COM_R_No_3) {
    case 0:
        COM_R_No_3 += 1;
        dcon_tk_w[4] = 0xB4;
        break;
    case 1:
        dcon_tk_w[4]--;
        if (dcon_tk_w[4] == 0) {
            COM_R_No_3 += 1;
            dcon_tk_w[4] = 0xC;
            tk_erase_dialog(0x6A);
        }
        break;
    case 2:
        dcon_tk_w[4]--;
        if (dcon_tk_w[4] == 0) {
            COM_R_No_3 += 1;
            dcon_tk_w[4] = 0x14C;
            tk_disp_dialog((u8) RoomErrorFlag);
            DispBlockLevel = GetMaxLevel();
            DispBlockNumber = 1;
            Set_DispEntryPtr();
        }
        break;
    case 3:
        dcon_tk_w[4]--;
        if (!dcon_tk_w[4] || ((dcon_tk_w[4] < 0xF0) && ((tk_sw_OK_ck() != 0) || (tk_sw_CANCEL_ck() != 0)))) {
            Send_Req_TournamentStatus();
            COM_R_No_3 = 0;
            COM_R_No_2 += 1;
            tk_erase_dialog((u8) RoomErrorFlag);
            RoomErrorFlag = 0;
        }
        break;
    }
}

void lobby_act_19_03();
void lobby_act_19_03(void) {
    u16 sp1E;

    DispTourLobbyString2();
    if (Check_RecvData(&sp1E) != 0) {
        switch (sp1E) {                             /* irregular */
        case 0x6303:
            Acc_LobbyJoin();
            goto block_14;
        case 0x700A:
            Acc_TrBattleInfomation();
            goto block_14;
        case 0x7006:
            Acc_TournamentStatus();
            if (Tournament_status == 0) {
                To_TournamentClose();
                return;
            }
            goto block_14;
        case 0x7012:
            To_TournamentClose();
            return;
        case 0x6702:
            Acc_ChatMessage();
            goto block_14;
        default:
            recv_data_lost(&sp1E);
            goto block_14;
        }
    } else {
block_14:
        if ((u8) Tr_matching_chat == 0) {
            Ck_key_tour_schedule();
            return;
        }
        chat_msg_disp();
        Ck_key_tour_chat();
    }
}

void lobby_act_19_04(void);
void lobby_act_19_04(void);
void lobby_act_19_04(void) {
    u16 sp1E;

    DispTourLobbyString2();
    if (Check_RecvData(&sp1E) != 0) {
        switch (sp1E) {
        case 0x700A:
            Acc_TrBattleInfomation();
            break;
        default:
            recv_data_lost(&sp1E);
            break;
        }
    }
    switch (COM_R_No_3) {
    case 0:
        COM_R_No_3 += 1;
        dcon_tk_w[4] = 0x98;
        break;
    case 1:
        dcon_tk_w[4] -= 1;
        if (dcon_tk_w[4] < 0 || (dcon_tk_w[4] < 0x3C && tk_sw_on_ck(0x30) != 0)) {
            COM_R_No_3 += 1;
            dcon_tk_w[4] = 0xC;
            tk_erase_dialog(0x66);
        }
        break;
    case 2:
        dcon_tk_w[4] -= 1;
        if (dcon_tk_w[4] <= 0) {
            COM_R_No_3 += 1;
            dcon_tk_w[4] = 0x1E;
            Tr_matching_chat = 0;
        }
        break;
    case 3:
        dcon_tk_w[4] -= 1;
        if (dcon_tk_w[4] <= 0) {
            To_ReadyBattle();
        }
        break;
    }
}

void lobby_act_19_05();
void lobby_act_19_05(void) {
    u16 sp1E;
    s16 temp_a0;

    DispTourLobbyString2();
    if (Check_RecvData(&sp1E) != 0) {
        switch (sp1E) {                             /* irregular */
        case 0x6303:
            Acc_LobbyJoin();
            break;
        case 0x700A:
            Acc_TrBattleInfomation();
            break;
        default:
            recv_data_lost(&sp1E);
            break;
        }
    }
    temp_a0 = Vs_Cnt_0;
    Vs_Cnt_0 = temp_a0 + 1;
    if ((temp_a0 >= 0x12C) || ((Vs_Cnt_0 >= 0x3C) && ((tk_sw_OK_ck(temp_a0) != 0) || (tk_sw_CANCEL_ck() != 0)))) {
        Send_Req_FightTournament();
        COM_R_No_2 = 1;
        COM_R_No_3 = 0;
        tk_erase_dialog(0x64);
    }
}

void lobby_act_19_06(void);
void lobby_act_19_06(void) {
    u16 sp1E;

    switch ((u8) COM_R_No_3) {
    case 0:
        Scrap_RecvData();
        COM_R_No_3 += 1;
        Dcon_Work_Init();
        tk_bg_set();
        tk_disp_dialog(0x6C);
        sdStrVolumeSetN(0);
        dcon_tk_w[4] = 0x140;
        bgm_play_flag = 0;
        screen_fade_set(0xFF000000, 0x14, 0);
        Send_Req_TournamentStatus();
        Send_Req_TrEntryJoin();
        break;
    case 1:
        dcon_tk_w[4] -= 1;
        if (dcon_tk_w[4] < 0) {
            dcon_tk_w[4] = 0;
        }
        if (Check_RecvData(&sp1E) != 0) {
            switch (sp1E) {
            case 0x7006:
                Acc_TournamentStatus();
                Send_Req_TrInfomation();
                break;
            case 0x700C:
                Acc_TrInfomation();
                COM_R_No_3 += 1;
                break;
            default:
                recv_data_lost(&sp1E);
                break;
            }
        }
        break;
    case 2:
        Scrap_RecvData();
        dcon_tk_w[4] -= 1;
        if (dcon_tk_w[4] < 0 || (dcon_tk_w[4] < 0xF0 && tk_sw_on_ck(0x30) != 0)) {
            COM_R_No_3 += 1;
            dcon_tk_w[4] = 0x20;
            tk_erase_dialog(0x6C);
        }
        break;
    case 3:
        Scrap_RecvData();
        dcon_tk_w[4] -= 1;
        if (dcon_tk_w[4] <= 0) {
            To_JunleTopPage(1);
            bgm_play_flag = 1;
            lobby_sound = 0;
            CpSnd_stream_play(0x1D);
        }
        break;
    }
}

extern u8 COM_R_No_1;
extern s8 RoomErrorFlag;
static void To_TournamentExit2();
static void To_TournamentExit2(void) {
    COM_R_No_1 = 0x13;
    RoomErrorFlag = COM_R_No_2;
    COM_R_No_2 = 7;
    COM_R_No_3 = 0;
    Send_Req_TournamentStatus();
}

void lobby_act_19_07(void);
void lobby_act_19_07(void) {
    u16 sp2E;
    u8 result;

    DispTourLobbyString2();
    if (Check_RecvData(&sp2E) != 0) {
        switch (sp2E) {
        case 0x6702:
            Acc_ChatMessage();
            break;
        case 0x6303:
            Acc_LobbyJoin();
            break;
        case 0x700A:
            Acc_TrBattleInfomation();
            break;
        case 0x7005:
            switch (result = Acc_TrEndSignal()) {
            case 1:
            case 2:
                if (RoomErrorFlag != 3) {
                    Send_Req_TrBattleInfomation();
                    if (result == 1) {
                        RoomErrorFlag = 0x1C;
                    } else {
                        RoomErrorFlag = 0x6E;
                    }
                    COM_R_No_3 = 5;
                    dcon_tk_w[4] = 0x20;
                    tk_erase_dialog(0x71);
                    return;
                }
                break;
            }
            break;
        case 0x7006:
            Acc_TournamentStatus();
            if (Tournament_status == 0) {
                COM_R_No_3 = 6;
                dcon_tk_w[4] = 0x20;
                tk_erase_dialog(0x71);
                return;
            }
            break;
        case 0x7012:
            COM_R_No_3 = 6;
            dcon_tk_w[4] = 0x20;
            tk_erase_dialog(0x71);
            return;
        default:
            recv_data_lost(&sp2E);
            break;
        }
    }
    switch (COM_R_No_3) {
    case 0:
        COM_R_No_3 += 1;
        Cursor_ptr1 = 1;
        dcon_tk_w[4] = 0x20;
        tk_disp_dialog2(0x71, (u8 *) &Cursor_ptr1);
        break;
    case 1:
        dcon_tk_w[4] -= 1;
        if (dcon_tk_w[4] <= 0) {
            COM_R_No_3 += 1;
        }
        break;
    case 2:
        if (tk_sw_OK_ck() != 0) {
            dialog_signal = 1;
            if (Cursor_ptr1 == 0) {
                COM_R_No_3 += 1;
            } else {
                COM_R_No_3 += 2;
            }
            dcon_tk_w[4] = 0x20;
            tk_erase_dialog(0x71);
            Sound_Heart_SYSTEM(0, 0x92);
        } else if (tk_sw_CANCEL_ck() != 0) {
            if (Cursor_ptr1 == 0) {
                Sound_Heart_SYSTEM(0, 0x93);
            }
            Cursor_ptr1 = 1;
        } else if (tk_sw_on_ck(1) != 0 || (u8) kbd[2] == 0x52) {
            if (Cursor_ptr1 != 0) {
                Sound_Heart_SYSTEM(0, 0x90);
            }
            Cursor_ptr1 = 0;
        } else if (tk_sw_on_ck(2) != 0 || (u8) kbd[2] == 0x51) {
            if (Cursor_ptr1 == 0) {
                Sound_Heart_SYSTEM(0, 0x90);
            }
            Cursor_ptr1 = 1;
        } else if ((u8) kbd[2] == 0x2B) {
            Cursor_ptr1 += 1;
            Cursor_ptr1 &= 1;
            Sound_Heart_SYSTEM(0, 0x90);
        }
        break;
    case 3:
        RoomErrorFlag = 0;
        To_TournamentExit();
        break;
    case 4:
        COM_R_No_1 = 0x13;
        COM_R_No_2 = RoomErrorFlag;
        COM_R_No_3 = 0;
        Shot_ptr = 0;
        RoomErrorFlag = 0;
        break;
    case 5:
        dcon_tk_w[4] -= 1;
        if (dcon_tk_w[4] <= 0) {
            Tournament_status = 3;
            COM_R_No_2 = 2;
            Tr_matching_chat = 0;
            COM_R_No_3 = 0;
            COM_R_No_4 = 0;
            COM_R_No_5 = 0;
            Cursor_ptr = 0;
            Shot_ptr = 0;
            Vs_Cnt_0 = 0;
            tk_disp_dialog(0x6A);
        }
        break;
    case 6:
        dcon_tk_w[4] -= 1;
        if (dcon_tk_w[4] <= 0) {
            Shot_ptr = 0;
            RoomErrorFlag = 0;
            To_TournamentClose();
        }
        break;
    }
}

extern char anon_2904[];
void DispGalleryString(void) {
    f32 y = 37.0f;
    f32 x = 392.0f;

    nfSetScale(1.0f, 1.0f);
    nfSetColor(1);
    nfDisp(x, y, 1245.0f, anon_2904);
    nfSetScale(1.0f, 1.0f);
}

static void To_TournamentGallery(void) {
    COM_R_No_1 = 0x14;
    COM_R_No_2 = 0;
    COM_R_No_3 = 0;
    COM_R_No_4 = 0;
    COM_R_No_5 = 0;
    Cursor_ptr = 0;
    Tr_matching_chat = 0;
    kbd_exit();
    CHAT_LOG_VIEW = 0;
    rest_entry_time = 0;
}

M2C_UNK tk_tournament_gallery();
void lobby_act_20_00();
void lobby_act_20_00(void) {
    Scrap_RecvData();
    COM_R_No_3 = 0;
    COM_R_No_4 = 0;
    COM_R_No_5 = 0;
    COM_R_No_2 += 1;
    Dcon_Work_Init();
    FirstEntryNo = 1;
    EntryDispCount = 0;
    EntryPageNo = 0;
    memset((s32) (void *)EntryInfo, 0, 0x140);
    Cursor_ptr = 3;
    Shot_ptr = 0;
    Tr_matching_chat = 0;
    RoomErrorFlag = 0;
    CHAT_LOG_VIEW = 0;
    chat_msg_clean();
    Tour_exit_flag = 1;
    Send_Req_TrTitle();
    tk_tournament_gallery();
}

void lobby_act_20_01(void);
void lobby_act_20_01(void) {
    u16 sp1E;

    DispGalleryString();
    if (Check_RecvData(&sp1E) != 0) {
        switch (sp1E) {
        case 0x700D:
            Acc_TourTitle();
            COM_R_No_2 += 1;
            dcon_tk_w[0x4] = 0x14C;
            COM_R_No_3 = 0;
            tk_disp_dialog(0x70);
            break;
        default:
            recv_data_lost(&sp1E);
            break;
        }
    }
}

void lobby_act_20_02(void);
void lobby_act_20_02(void);
void lobby_act_20_02(void) {
    u16 sp1E;

    DispGalleryString();
    switch (COM_R_No_3) {
    case 0:
        Scrap_RecvData();
        dcon_tk_w[4] -= 1;
        if (!dcon_tk_w[4] || (dcon_tk_w[4] < 0xF0 && (tk_sw_OK_ck() != 0 || tk_sw_CANCEL_ck() != 0))) {
            COM_R_No_3 += 1;
            dcon_tk_w[4] = 0xC;
            tk_erase_dialog(0x70);
        }
        break;
    case 1:
        Scrap_RecvData();
        dcon_tk_w[4] -= 1;
        if (dcon_tk_w[4] <= 0) {
            COM_R_No_3 += 1;
            get_entry_block = 1;
            Send_Req_TournamentBlock(get_entry_block);
            dcon_tk_w[4] = 0x98;
            tk_disp_dialog(0x63);
        }
        break;
    case 2:
        dcon_tk_w[4] -= 1;
        if (dcon_tk_w[4] < 0) {
            dcon_tk_w[4] = 0;
        }
        if (Check_RecvData(&sp1E) != 0) {
            switch (sp1E) {
            case 0x7006:
                Acc_TournamentStatus();
                if (Tournament_status == 0) {
                    COM_R_No_3 += 1;
                }
                break;
            case 0x700F:
                Acc_TournamentBlock();
                get_entry_block += 1;
                if (get_entry_block > ENTRY_MAX / 8) {
                    COM_R_No_3 += 1;
                    MyEntryInfo[1] = 0;
                    Tour_start_flag = 1;
                    DispBlockNumber = 1;
                    DispBlockLevel = 1;
                    MyEntryInfo[2] = 0;
                    Set_DispEntryPtr();
                    set_tournament();
                } else {
                    Send_Req_TournamentBlock(get_entry_block);
                }
                break;
            default:
                recv_data_lost(&sp1E);
                break;
            }
        }
        break;
    case 3:
        Scrap_RecvData();
        dcon_tk_w[4] -= 1;
        if (dcon_tk_w[4] <= 0) {
            Send_Req_TrBattleInfomation();
            Send_Req_TournamentStatus();
            COM_R_No_2 += 1;
            COM_R_No_3 = 0;
            dcon_tk_w[4] = 0x78;
            tk_erase_dialog(0x63);
        }
        break;
    }
}

M2C_UNK Ck_key_gallery(void);
void lobby_act_20_03(void);
void lobby_act_20_03(void);
void lobby_act_20_03(void) {
    u16 sp2E;
    s32 result;

    DispGalleryString();
    if (Check_RecvData(&sp2E) != 0) {
        switch (sp2E) {
        case 0x7006:
            Acc_TournamentStatus();
            if (Tournament_status == 0) {
                To_TournamentClose();
                return;
            }
            break;
        case 0x700A:
            Acc_TrBattleInfomation();
            Send_Req_TrEndSignal();
            break;
        case 0x7005:
            result = Acc_TrEndSignal();
            switch (result) {
            case 0:
                break;
            case 1:
            case 2:
                Send_Req_TrBattleInfomation();
                if ((u8) result == 1) {
                    RoomErrorFlag = 0x1C;
                } else {
                    RoomErrorFlag = 0x6E;
                }
                Tournament_status = 3;
                Tour_exit_flag = 1;
                Tr_matching_chat = 0;
                kbd_exit();
                CHAT_LOG_VIEW = 0;
                COM_R_No_2 += 1;
                COM_R_No_3 = 0;
                COM_R_No_4 = 0;
                COM_R_No_5 = 0;
                Vs_Cnt_0 = 0;
                tk_disp_dialog(0x6A);
                return;
            }
            break;
        default:
            recv_data_lost(&sp2E);
            break;
        }
    }
    Ck_key_gallery();
}

void lobby_act_20_04(void);
void lobby_act_20_04(void) {
    u16 sp1E;

    DispGalleryString();
    if (Check_RecvData(&sp1E) != 0) {
        switch (sp1E) {
        case 0x700A:
            Acc_TrBattleInfomation();
            break;
        default:
            recv_data_lost(&sp1E);
            break;
        }
    }
    switch (COM_R_No_3) {
    case 0:
        COM_R_No_3 += 1;
        Vs_Cnt_0 = 0xB4;
        break;
    case 1:
        Vs_Cnt_0--;
        if (Vs_Cnt_0 == 0) {
            COM_R_No_3 += 1;
            dcon_tk_w[4] = 0xC;
            tk_erase_dialog(0x6A);
        }
        break;
    case 2:
        dcon_tk_w[4]--;
        if (dcon_tk_w[4] == 0) {
            COM_R_No_3 += 1;
            dcon_tk_w[4] = 0x14C;
            tk_disp_dialog((u8) RoomErrorFlag);
            DispBlockLevel = GetMaxLevel();
            DispBlockNumber = 1;
            Set_DispEntryPtr();
        }
        break;
    case 3:
        dcon_tk_w[4]--;
        if (!dcon_tk_w[4] || ((dcon_tk_w[4] < 0xF0) && ((tk_sw_OK_ck() != 0) || (tk_sw_CANCEL_ck() != 0)))) {
            Send_Req_TournamentStatus();
            COM_R_No_3 = 0;
            COM_R_No_2 += 1;
            tk_erase_dialog((u8) RoomErrorFlag);
            RoomErrorFlag = 0;
        }
        break;
    }
}

void lobby_act_20_05();
void lobby_act_20_05(void) {
    u16 sp1E;

    DispGalleryString();
    if (Check_RecvData(&sp1E) != 0) {
        switch (sp1E) {                             /* irregular */
        case 0x700A:
            Acc_TrBattleInfomation();
            goto block_10;
        case 0x7006:
            Acc_TournamentStatus();
            if (Tournament_status == 0) {
                To_TournamentClose();
                return;
            }
            goto block_10;
        case 0x7012:
            To_TournamentClose();
            return;
        default:
            recv_data_lost(&sp1E);
            goto block_10;
        }
    } else {
block_10:
        Ck_key_gallery();
    }
}

void Tournament_page_sub(void);
extern s8 kbd[8];
M2C_UNK Ck_key_gallery(void) {
    switch (Cursor_ptr) {
    case 0:
    case 1:
    case 2:
        if (tk_sw_OK_ck() != 0) {
            Shot_ptr = 1;
            To_TournamentExit();
            Sound_Heart_SYSTEM(0, 0x92);
        } else if (tk_sw_on_ck(1) != 0 || (u8)kbd[2] == 0x52 || (u8)kbd[2] == 0x2B) {
            Cursor_ptr = 3;
            Sound_Heart_SYSTEM(0, 0x90);
        }
        break;
    case 3:
        if (tk_sw_CANCEL_ck() != 0) {
            Cursor_ptr = 2;
            Sound_Heart_SYSTEM(0, 0x93);
        } else if (tk_sw_on_ck(2) != 0 || (u8)kbd[2] == 0x51 || (u8)kbd[2] == 0x2B) {
            Cursor_ptr = 2;
            Sound_Heart_SYSTEM(0, 0x90);
        } else {
            Tournament_page_sub();
        }
        break;
    }
}

M2C_UNK Ck_key_tour_schedule(void) {
    switch (Cursor_ptr) {
    case 0:
        if ((u8) Tour_exit_flag != 0 && tk_sw_CANCEL_ck() != 0) {
            Cursor_ptr = 2;
            Sound_Heart_SYSTEM(0, 0x93);
        } else if (tk_sw_on_ck(8) != 0 || (u8) kbd[2] == 0x4F || ((u8) kbd[2] == 0x2B && !((u8) kbd[3] & 0x22))) {
            Cursor_ptr = 1;
            Sound_Heart_SYSTEM(0, 0x90);
        } else if (tk_sw_on_ck(1) != 0 || (u8) kbd[2] == 0x52 || ((u8) kbd[2] == 0x2B && ((u8) kbd[3] & 0x22))) {
            Cursor_ptr = 3;
            Sound_Heart_SYSTEM(0, 0x90);
        }
        break;
    case 1:
        if (tk_sw_OK_ck() != 0) {
            COM_R_No_3 = 0;
            Tr_matching_chat = 1;
            Sound_Heart_SYSTEM(0, 0x92);
        } else if ((u8) Tour_exit_flag != 0 && tk_sw_CANCEL_ck() != 0) {
            Cursor_ptr = 2;
            Sound_Heart_SYSTEM(0, 0x93);
        } else if (tk_sw_on_ck(4) != 0 || (u8) kbd[2] == 0x50) {
            Cursor_ptr = 0;
            Sound_Heart_SYSTEM(0, 0x90);
        } else if ((u8) Tour_exit_flag != 0 && (tk_sw_on_ck(8) != 0 || (u8) kbd[2] == 0x4F)) {
            Cursor_ptr = 2;
            Sound_Heart_SYSTEM(0, 0x90);
        } else if (tk_sw_on_ck(1) != 0 || (u8) kbd[2] == 0x52) {
            Cursor_ptr = 3;
            Sound_Heart_SYSTEM(0, 0x90);
        } else if ((u8) kbd[2] == 0x2B) {
            if (!((u8) kbd[3] & 0x22)) {
                if ((u8) Tour_exit_flag == 0) {
                    Cursor_ptr = 3;
                    Sound_Heart_SYSTEM(0, 0x90);
                } else {
                    Cursor_ptr = 2;
                    Sound_Heart_SYSTEM(0, 0x90);
                }
            } else {
                Cursor_ptr = 0;
                Sound_Heart_SYSTEM(0, 0x90);
            }
        }
        break;
    case 2:
        if (tk_sw_OK_ck() != 0) {
            Shot_ptr = 1;
            Sound_Heart_SYSTEM(0, 0x92);
            if (COM_R_No_1 == 0x12) {
                To_TournamentExit();
            } else {
                To_TournamentExit2();
            }
        } else if (tk_sw_on_ck(4) != 0 || (u8) kbd[2] == 0x50 || ((u8) kbd[2] == 0x2B && ((u8) kbd[3] & 0x22))) {
            Cursor_ptr = 1;
            Sound_Heart_SYSTEM(0, 0x90);
        } else if (tk_sw_on_ck(1) != 0 || (u8) kbd[2] == 0x52 || ((u8) kbd[2] == 0x2B && !((u8) kbd[3] & 0x22))) {
            Cursor_ptr = 3;
            Sound_Heart_SYSTEM(0, 0x90);
        }
        break;
    case 3:
        if (COM_R_No_1 == 0x12) {
            if ((u8) Tour_exit_flag != 0 && tk_sw_CANCEL_ck() != 0) {
                Cursor_ptr = 2;
                Sound_Heart_SYSTEM(0, 0x93);
            } else if (tk_sw_on_ck(8) != 0 || (u8) kbd[2] == 0x4F) {
                if (++EntryPageNo > EntryPageMax) {
                    EntryPageNo = EntryPageMax;
                } else {
                    FirstEntryNo = EntryPageNo * 8 + 1;
                    COM_R_No_2 = 2;
                    EntryDispCount = 0;
                    COM_R_No_3 = 0;
                    memset(EntryInfo, 0, 0x140);
                    Sound_Heart_SYSTEM(0, 0x90);
                }
            } else if (tk_sw_on_ck(4) != 0 || (u8) kbd[2] == 0x50) {
                if (--EntryPageNo < 0) {
                    EntryPageNo = 0;
                } else {
                    FirstEntryNo = EntryPageNo * 8 + 1;
                    COM_R_No_2 = 2;
                    EntryDispCount = 0;
                    COM_R_No_3 = 0;
                    memset(EntryInfo, 0, 0x140);
                    Sound_Heart_SYSTEM(0, 0x90);
                }
            } else if (tk_sw_on_ck(2) != 0 || (u8) kbd[2] == 0x51) {
                Cursor_ptr = 0;
                Sound_Heart_SYSTEM(0, 0x90);
            } else if ((u8) kbd[2] == 0x2B) {
                if ((u8) kbd[3] & 0x22) {
                    if ((u8) Tour_exit_flag == 0) {
                        Cursor_ptr = 1;
                    } else {
                        Cursor_ptr = 2;
                    }
                    Sound_Heart_SYSTEM(0, 0x90);
                } else {
                    Cursor_ptr = 0;
                    Sound_Heart_SYSTEM(0, 0x90);
                    return;
                }
            }
        } else {
            if ((u8) Tour_exit_flag != 0 && tk_sw_CANCEL_ck() != 0) {
                Cursor_ptr = 2;
                Sound_Heart_SYSTEM(0, 0x93);
            } else if (tk_sw_on_ck(2) != 0 || (u8) kbd[2] == 0x51) {
                Cursor_ptr = 0;
                Sound_Heart_SYSTEM(0, 0x90);
            } else if ((u8) kbd[2] == 0x2B) {
                if ((u8) kbd[3] & 0x22) {
                    if ((u8) Tour_exit_flag == 0) {
                        Cursor_ptr = 1;
                    } else {
                        Cursor_ptr = 2;
                    }
                    Sound_Heart_SYSTEM(0, 0x90);
                } else {
                    Cursor_ptr = 0;
                    Sound_Heart_SYSTEM(0, 0x90);
                    return;
                }
            } else {
                Tournament_page_sub();
            }
        }
        break;
    }
}

M2C_UNK Ck_key_tour_chat(void) {
    if (COM_R_No_4 == 0) {
        if (tk_sw_on_ck(0x800) != 0 || ((u8) kbd[5] & 8)) {
            CHAT_LOG_VIEW ^= 1;
        } else if (CHAT_LOG_VIEW != 0 && tk_sw_on_ck(0x10) != 0) {
            CHAT_LOG_VIEW = 0;
            return;
        }
        if (CHAT_LOG_VIEW != 0) {
            if (tk_sw_on_ck(0x10) == 0) {
                return;
            }
            CHAT_LOG_VIEW = 0;
        }
        if ((((u8) Tr_matching_chat != 0 && Cursor_ptr == 1) || tk_sw_on_ck(0x200) != 0) && kb_input_ck() != 0) {
            COM_R_No_4 += 1;
            COM_R_No_5 = 0;
            edit_chat_msg();
            return;
        }
        switch (Cursor_ptr) {
        case 0:
            if (tk_sw_OK_ck() != 0) {
                COM_R_No_3 = 0;
                Tr_matching_chat = 0;
                Sound_Heart_SYSTEM(0, 0x92);
            } else if ((u8) Tour_exit_flag != 0 && tk_sw_CANCEL_ck() != 0) {
                Cursor_ptr = 2;
                Sound_Heart_SYSTEM(0, 0x93);
            } else if (tk_sw_on_ck(8) != 0 || (u8) kbd[2] == 0x4F) {
                Cursor_ptr = 1;
                Sound_Heart_SYSTEM(0, 0x90);
            } else if ((u8) kbd[2] == 0x2B) {
                if ((u8) kbd[3] & 0x22) {
                    if ((u8) Tour_exit_flag == 0) {
                        Cursor_ptr = 1;
                    } else {
                        Cursor_ptr = 2;
                    }
                    Sound_Heart_SYSTEM(0, 0x90);
                } else {
                    Cursor_ptr = 1;
                    Sound_Heart_SYSTEM(0, 0x90);
                }
            }
            break;
        case 1:
            if ((u8) Tour_exit_flag != 0 && tk_sw_CANCEL_ck() != 0) {
                Cursor_ptr = 2;
                Sound_Heart_SYSTEM(0, 0x93);
            } else if ((u8) Tour_exit_flag != 0 && (tk_sw_on_ck(8) != 0 || (u8) kbd[2] == 0x4F)) {
                Cursor_ptr = 2;
                Sound_Heart_SYSTEM(0, 0x90);
            } else if (tk_sw_on_ck(4) != 0 || (u8) kbd[2] == 0x50) {
                Cursor_ptr = 0;
                Sound_Heart_SYSTEM(0, 0x90);
            } else if ((u8) kbd[2] == 0x2B) {
                if (!((u8) kbd[3] & 0x22)) {
                    if ((u8) Tour_exit_flag == 0) {
                        Cursor_ptr = 0;
                    } else {
                        Cursor_ptr = 2;
                    }
                } else {
                    Cursor_ptr = 0;
                }
                Sound_Heart_SYSTEM(0, 0x90);
            }
            break;
        case 2:
            if (tk_sw_OK_ck() != 0) {
                Shot_ptr = 1;
                Sound_Heart_SYSTEM(0, 0x92);
                if (COM_R_No_1 == 0x12) {
                    To_TournamentExit();
                } else {
                    To_TournamentExit2();
                }
            } else if (tk_sw_on_ck(4) != 0 || (u8) kbd[2] == 0x50 || ((u8) kbd[2] == 0x2B && ((u8) kbd[3] & 0x22))) {
                Cursor_ptr = 1;
                Sound_Heart_SYSTEM(0, 0x90);
            } else if ((u8) kbd[2] == 0x2B && !((u8) kbd[3] & 0x22)) {
                Cursor_ptr = 0;
                Sound_Heart_SYSTEM(0, 0x90);
            }
            break;
        }
    } else {
        edit_chat_msg();
        return;
    }
}

extern u8 DispBlockLevel;
u8 GetMaxLine(u8 level);
extern u8 BlockInfo[];
extern u8 BlockInfo2[];
extern u8 BlockInfo3[];
extern s8 CurrentBlockType;
extern u8 DispBlockNumber;
extern void *DispEntryPtr;
static void Set_DispEntryPtr(void) {

    if (DispBlockLevel == 0) {
        DispBlockLevel = 1;
    }
    if (DispBlockNumber == 0) {
        DispBlockNumber = 1;
    }
    DispBlockLevel &= 3;
    if (DispBlockLevel == 1) {
        DispEntryPtr = (u8 *)BlockInfo + ((DispBlockNumber - 1) << 8);
    } else if (DispBlockLevel == 2) {
        DispEntryPtr = (u8 *)BlockInfo2 + ((DispBlockNumber - 1) << 8);
    } else {
        DispEntryPtr = (u8 *)BlockInfo3 + ((DispBlockNumber - 1) << 8);
    }
    CurrentBlockType = GetMaxLine(DispBlockLevel);
}

extern s8 kbd[8];
u8 GetMaxBlockNumber(u8 level);
void Tournament_page_sub(void) {
    u8 max_block;

    max_block = GetMaxBlockNumber(DispBlockLevel);
    if ((tk_sw_on_ck(8) != 0) || ((u8)kbd[2] == 0x4F)) {
        if (++DispBlockNumber > max_block) {
            DispBlockLevel += 1;
            if (DispBlockLevel > GetMaxLevel()) {
                DispBlockLevel = GetMaxLevel();
                DispBlockNumber = max_block;
            } else {
                DispBlockNumber = 1;
                Sound_Heart_SYSTEM(0, 0x90);
            }
        } else {
            Sound_Heart_SYSTEM(0, 0x90);
        }
    } else if ((tk_sw_on_ck(4) != 0) || ((u8)kbd[2] == 0x50)) {
        if (--DispBlockNumber <= 0) {
            if (DispBlockLevel >= 2) {
                DispBlockLevel -= 1;
                DispBlockNumber = GetMaxBlockNumber(DispBlockLevel);
                Sound_Heart_SYSTEM(0, 0x90);
            } else {
                DispBlockNumber = 1;
            }
        } else {
            Sound_Heart_SYSTEM(0, 0x90);
        }
    }
    Set_DispEntryPtr();
}

s32 Block2LevelBlock(u8 arg0, u8 arg1) {
    u8 ret;

    if (!arg0 || arg0 == 1) {
        ret = arg1;
    } else if (arg0 == 2) {
        ret = (arg1 - 1) / 8 + 1;
    } else if (arg0 == 3) {
        ret = 1;
    }
    return ret;
}

extern u8 ENTRY_MAX;
u8 GetMaxLevel(void) {
    u8 ret;

    switch (ENTRY_MAX) {
    case 0x8:
        ret = 1;
        break;
    case 0x10:
        ret = 2;
        break;
    case 0x20:
        ret = 2;
        break;
    case 0x40:
        ret = 2;
        break;
    case 0x80:
        ret = 3;
        break;
    default:
        ret = 1;
        break;
    }
    return ret;
}

extern u8 ENTRY_MAX;
extern u8 NumberTbl__3321[][5];
u8 GetMaxBlockNumber(u8 level) {
    u8 no;

    switch (ENTRY_MAX) {
    case 8:
        no = 0;
        break;
    case 0x10:
        no = 1;
        break;
    case 0x20:
        no = 2;
        break;
    case 0x40:
        no = 3;
        break;
    case 0x80:
        no = 4;
        break;
    default:
        no = 0;
        break;
    }
    return NumberTbl__3321[level][no];
}

extern u8 NumberTbl__3333[][5];
u8 GetMaxLine(u8 level) {
    u8 no;

    switch (ENTRY_MAX) {
    case 8:
        no = 0;
        break;
    case 0x10:
        no = 1;
        break;
    case 0x20:
        no = 2;
        break;
    case 0x40:
        no = 3;
        break;
    case 0x80:
        no = 4;
        break;
    default:
        no = 0;
        break;
    }
    return NumberTbl__3333[level][no];
}

void lobby_act_00();
void lobby_act_00(void) {
    lobby_act_00_jmp__3345[COM_R_No_2]();
}

void lobby_act_01();
void lobby_act_01(void) {
    lobby_act_01_jmp__3350[COM_R_No_2]();
}

void lobby_act_02();
void lobby_act_02(void) {
    lobby_act_02_jmp__3355[COM_R_No_2]();
}

void lobby_act_03();
void lobby_act_03(void) {
    lobby_act_03_jmp__3360[COM_R_No_2]();
}

void lobby_act_04();
void lobby_act_04(void) {
    lobby_act_04_jmp__3365[COM_R_No_2]();
}

void lobby_act_05();
void lobby_act_05(void) {
    lobby_act_05_jmp__3370[COM_R_No_2]();
}

void lobby_act_06();
void lobby_act_06(void) {
    lobby_act_06_jmp__3375[COM_R_No_2]();
}

void lobby_act_07();
void lobby_act_07(void) {
    lobby_act_07_jmp__3380[COM_R_No_2]();
}

void lobby_act_08();
void lobby_act_08(void) {
    lobby_act_08_jmp__3385[COM_R_No_2]();
}

void lobby_act_11();
void lobby_act_11(void) {
    lobby_act_11_jmp__3390[COM_R_No_2]();
}

void lobby_act_13();
void lobby_act_13(void) {
    lobby_act_13_jmp__3395[COM_R_No_2]();
}

void lobby_act_14();
void lobby_act_14(void) {
    lobby_act_14_jmp__3400[COM_R_No_2]();
    Scrap_RecvData();
}

void lobby_act_17();
void lobby_act_17(void) {
    lobby_act_17_jmp__3405[COM_R_No_2]();
}

void lobby_act_18();
void lobby_act_18(void) {
    lobby_act_18_jmp__3410[COM_R_No_2]();
}

void lobby_act_19();
void lobby_act_19(void) {
    lobby_act_19_jmp__3415[COM_R_No_2]();
}

void lobby_act_20();
void lobby_act_20(void) {
    lobby_act_20_jmp__3420[COM_R_No_2]();
}

void lobby_act_21();
void lobby_act_21(void) {
    lobby_act_21_jmp__3425[COM_R_No_2]();
}

void lobby_act_22();
void lobby_act_22(void) {
    lobby_act_22_jmp__3430[COM_R_No_2]();
}

void lobby_act_23();
void lobby_act_23(void) {
    lobby_act_23_jmp__3435[COM_R_No_2]();
}

void lobby_act_24();
void lobby_act_24(void) {
    lobby_act_24_jmp__3440[COM_R_No_2]();
}

void lobby_act_25();
void lobby_act_25(void) {
    lobby_act_25_jmp__3445[COM_R_No_2]();
}

void lobby_act_26();
void lobby_act_26(void) {
    lobby_act_26_jmp__3450[COM_R_No_2]();
}

void lobby_act_27();
void lobby_act_27(void) {
    lobby_act_27_jmp__3455[COM_R_No_2]();
}

void lobby_act_28();
void lobby_act_28(void) {
    lobby_act_28_jmp__3460[COM_R_No_2]();
}

void lobby_act_search(void) {
    switch (VS_SEARCH_FLAG) {
    case 1:
        lobby_act_10_jmp__3465[HC_R_No_0]();
        return;
    case 2:
        lobby_act_10x_jmp__3466[HC_R_No_0]();
        break;
    default:
        if (manager_message_flag != 0) {
            lobby_act_10xx_jmp__3467[HC_R_No_0]();
        }
        return;
    }
}

extern s8 rest_entry_ctr;
extern s16 DISCONNECT_FLAG;
extern s8 net_warning;
extern u16 tk_dc_sw[];
extern s32 isp_rest_timer;
extern s16 isp_ping_timer;
extern s16 isp_ping_flag;
extern s8 PUB_R_No_0;
extern u8 publicity_req_timer;
extern s16 Disp_pub_timer;
void send_publicity_data(void);
extern s8 isp_connect_flag;
extern s32 isp_connect_timer;
extern s16 statpara[];
void internet_lobby_act(void);
void internet_lobby_act(void) {
    if (isp_connect_flag != 0) {
        isp_connect_timer += 1;
    }
    rest_entry_ctr -= 1;
    if (rest_entry_ctr <= 0) {
        rest_entry_ctr = 0x3C;
        rest_entry_time -= 1;
        if ((s16)rest_entry_time < 0) {
            rest_entry_time = 0;
        }
    }
    change_cm_disp();
    if (!DISCONNECT_FLAG && Sys->unk_03B[7] == 0) {
        if (COM_R_No_1 != 9 && net_warning == 0) {
            if (tk_dc_sw[0] != 0 || (u8)kbd[0] != 0) {
                isp_rest_timer = 0xD2F0;
            }
            if (--isp_rest_timer < 0) {
                To_ErrorLogOut(1);
            }
        }
        if (net_warning == 0) {
            if (--isp_ping_timer < 0) {
                if (isp_ping_flag == 0) {
                    isp_ping_timer = 0;
                    To_ErrorLogOut(2);
                } else {
                    isp_ping_flag = 0;
                    isp_ping_timer = 0x1C20;
                }
            } else {
                AvepppGetStatus(statpara);
                if (statpara[8] == 5) {
                    To_ErrorLogOut(2);
                }
            }
        }
    } else if (DISCONNECT_FLAG >= 0 && Sys->unk_03B[7] == 0) {
        DISCONNECT_FLAG = -1;
        To_ErrorLogOut(3);
    }
    if (PUB_R_No_0 == 0xA) {
        if (COM_R_No_1 == 0xB || (u32)(COM_R_No_1 - 3) < 2) {
            publicity_req_timer -= 1;
            if (publicity_req_timer == 0) {
                publicity_req_timer = 0x3C;
                Disp_pub_timer -= 1;
                if (Disp_pub_timer < 0) {
                    PUB_R_No_0 = 0;
                    publicity_req_timer = 0x1E;
                    send_publicity_data();
                }
            }
        }
    } else {
        publicity_req_timer -= 1;
        if (publicity_req_timer == 0) {
            publicity_req_timer = 0x1E;
            send_publicity_data();
        }
    }
    lobby_act_jmp__3477[COM_R_No_1]();
}

extern s16 DISCONNECT_FLAG;
extern u8 net_char_change;
extern s8 net_warning;
static void To_ErrorLogOut(s8 arg0) {
    if (net_char_change != 0) {
        nwReload_LobbyChar(0);
    }
    COM_R_No_1 = 9;
    COM_R_No_4 = 3;
    net_warning = arg0;
    COM_R_No_2 = 0;
    COM_R_No_3 = 0;
    DISCONNECT_FLAG = -1;
}

void Set_ErrorDialog(s8 arg0) {
    switch (arg0) {
    case 0:
        break;
    case 1:
        tk_disp_dialog(0x2A);
        break;
    case 2:
        tk_disp_dialog(0x11);
        break;
    case 3:
        nwSetEff_FreeDialog(0, warning_message);
        break;
    }
}

extern u8 tbar_r_no;
extern u8 tbar_yes_no;
extern s16 tbar_timer;
extern s8 dialog_signal;
extern s8 TASK_ACT_FLAG;
void task_bar_sub_return_game(void);
void task_bar_sub_return_game(void) {
    switch (tbar_r_no) {
    case 0:
        tbar_r_no += 1;
        tbar_yes_no = 1;
        tbar_timer = 0x20;
        tk_disp_dialog2(0x21, &tbar_yes_no);
    case 1:
        tbar_timer -= 1;
        if (tbar_timer < 0) {
            tbar_r_no += 1;
        }
        break;
    case 2:
        if (tk_sw_on_ck(0x20) != 0) {
            dialog_signal = 1;
            Sound_Heart_SYSTEM(0, 0x92);
            if (tbar_yes_no == 0) {
                COM_R_No_1 = 9;
                COM_R_No_2 = 0;
                COM_R_No_3 = 0;
                COM_R_No_4 = 3;
                TASK_ACT_FLAG = 0;
                ROOM_EXIT_FLAG = 0;
            } else {
                tbar_r_no += 1;
                tbar_timer = 0x10;
            }
        } else if (tk_sw_on_ck(0x10) != 0) {
            Sound_Heart_SYSTEM(0, 0x93);
            tbar_r_no += 1;
            tbar_timer = 0;
        } else {
            tk_lever_ck(&tbar_yes_no, 1, 2);
        }
        break;
    case 3:
        tbar_timer -= 1;
        if (tbar_timer < 0) {
            TASK_ACT_FLAG = 0;
            ROOM_EXIT_FLAG = 0;
            tk_erase_dialog(0x21);
        }
        break;
    }
}

M2C_UNK tk_taskbar_disp();
s32 Task_bar_ck(void) {
    s32 ret;

    if (COM_R_No_0 != 3) {
        return 0;
    }
    if ((VS_SEARCH_FLAG == 0) && (TASK_ENABLE != 0) && (kbd_act_flag == 0) &&
        (Hear_Come_Enable != 0) && (TASK_ACT_FLAG == 0) && (ROOM_EXIT_FLAG == 0) &&
        (tk_sw_on_ck(0x100) != 0)) {
        tk_taskbar_disp();
    }
    ret = TASK_ACT_FLAG;
    switch (ret) {
    case 0:
    case 1:
        tbar_r_no = 0;
        form_tournament = 0;
        break;
    case 2:
        KEEP_RNO_0 = COM_R_No_0;
        KEEP_RNO_1 = (u8)COM_R_No_1;
        KEEP_RNO_2 = COM_R_No_2;
        KEEP_RNO_3 = (u8)COM_R_No_3;
        switch (ROOM_EXIT_FLAG) {
        case 1:
            COM_R_No_1 = 9;
            COM_R_No_2 = 1;
            TASK_ACT_FLAG = 0;
            COM_R_No_3 = 0;
            COM_R_No_4 = 0;
            ret = 1;
            break;
        case 2:
            COM_R_No_1 = 9;
            COM_R_No_2 = 2;
            TASK_ACT_FLAG = 0;
            COM_R_No_3 = 0;
            COM_R_No_4 = 0;
            ret = 1;
            break;
        case 3:
            task_bar_sub_return_game();
            ret = 1;
            break;
        }
        break;
    }
    return ret;
}

s32 strlen(M2C_UNK *);
s32 strlen(M2C_UNK *);
static void Send_ChatMessage();
s32 check_chat_kinsoku(s32 *);
s32 kb_input_init(s32, s32, u8 *, s32, s32);
extern f32 chat_input_pos;
void edit_chat_msg(void) {
    s32 ret;

    if (COM_R_No_5 == 0) {
        COM_R_No_5 += 1;
        kb_input_init(0, chat_input_pos, (u8 *)CHAT_SEND_MESSAGE, 0x22, 3);
    } else if ((u8)COM_R_No_5 == 1) {
        ret = kb_input_sub();
        if (ret != 0) {
            if ((check_chat_kinsoku(CHAT_SEND_MESSAGE) != 0) && (ret >= 0) && (strlen(CHAT_SEND_MESSAGE) != 0)) {
                Send_ChatMessage();
            }
            COM_R_No_5 += 1;
            memset((s32) CHAT_SEND_MESSAGE, 0, 0x80);
        }
    } else {
        COM_R_No_4 = 0;
        COM_R_No_5 = 0;
    }
}

typedef struct { u32 unk0; u16 unk4; u8 *unk8; u32 unkC; u16 unk10; u8 *unk14; u32 unk18; u32 unk1C; } NETPUB;
extern NETPUB NetPub;
extern s8 Read_pub_loop;
void Acc_PubGraphHeader(void);
void Acc_PubGraphData(void);
void Acc_PubWallData(void);
static void Acc_PubInfomation(void);
static void Acc_PubTextData(void);
static void Acc_PubTime();
static void Acc_PubWallHeader(void);
void read_publicity_data(u16 *arg0);
void read_publicity_data(u16 *arg0) {
    switch (PUB_R_No_0) {
    case 0:
        break;
    case 1:
        if (*arg0 == 0x6830) {
            PUB_R_No_0 += 1;
            Acc_PubInfomation();
        }
        break;
    case 2:
        break;
    case 3:
        if (*arg0 == 0x6832) {
            PUB_R_No_0 += 1;
            Acc_PubTime();
        }
        break;
    case 4:
        break;
    case 5:
        if (*arg0 == 0x6833) {
            Acc_PubGraphHeader();
            if (NetPub.unk4 != 0) {
                Read_pub_loop = NetPub.unk4;
                Read_pub_ctr = 0;
                NetPub.unk18 = 0;
            } else {
                PUB_R_No_0 = 6;
                publicity_req_timer = 0x1E;
            }
        } else if (*arg0 == 0x6834) {
            Acc_PubGraphData();
            Read_pub_ctr += 1;
            if (Read_pub_loop - 1 < Read_pub_ctr) {
                PUB_R_No_0 += 1;
            }
        }
        break;
    case 6:
        break;
    case 7:
        if (*arg0 == 0x6835) {
            Acc_PubWallHeader();
            if (NetPub.unk10 != 0) {
                Read_pub_loop = NetPub.unk10;
                Read_pub_ctr = 0;
                NetPub.unk1C = 0;
            } else {
                PUB_R_No_0 = 8;
                publicity_req_timer = 0x1E;
            }
        } else if (*arg0 == 0x6836) {
            Acc_PubWallData();
            Read_pub_ctr += 1;
            if (Read_pub_loop - 1 < Read_pub_ctr) {
                PUB_R_No_0 += 1;
            }
        }
        break;
    case 8:
        break;
    case 9:
        if (*arg0 == 0x6831) {
            PUB_R_No_0 += 1;
            Acc_PubTextData();
            data_set_1line();
        }
        break;
    case 10:
        break;
    }
}

extern s32 NET_PUB_PTR;
extern M2C_UNK Read_pub_number;
static void Send_Req_PubGraphData();
static void Send_Req_PubInfomation();
static void Send_Req_PubTextData();
static void Send_Req_PubTime();
static void Send_Req_PubWallData();
void send_publicity_data(void) {
    if (COM_R_No_1 == 0 || COM_R_No_1 == 9) {
        return;
    }
    switch (PUB_R_No_0) {
    case 0:
        Send_Req_PubInfomation();
        PUB_R_No_0 += 1;
        Read_pub_loop = 0;
        Read_pub_ctr = 0;
        memset(NET_PUB_PTR, 0, 0x900);
        memset(NET_PUB_PTR + 0x900, 0, 0x300);
        memset(NET_PUB_PTR + 0xC00, 0, 0x300);
        memset(NET_PUB_PTR + 0xF00, 0, 0x100);
        NetPub.unk8 = (u8 *) NET_PUB_PTR;
        NetPub.unk14 = (u8 *) (NET_PUB_PTR + 0x900);
        break;
    case 2:
        PUB_R_No_0 += 1;
        Send_Req_PubTime((s8) Read_pub_number);
        break;
    case 4:
        PUB_R_No_0 += 1;
        Send_Req_PubGraphData((s8) Read_pub_number);
        break;
    case 6:
        PUB_R_No_0 += 1;
        Send_Req_PubWallData((s8) Read_pub_number);
        break;
    case 8:
        PUB_R_No_0 += 1;
        Send_Req_PubTextData((s8) Read_pub_number);
        break;
    case 1:
    case 3:
    case 5:
    case 7:
    case 9:
    case 10:
        break;
    }
    return;
}

static void *GetRecvData8(arg0, arg1) u8 *arg0; u8 *arg1; {
    *arg0 = *arg1;
    return arg1 + 1;
}


s32 GetRecvData16(arg0, arg1) s32 *arg0; u8 *arg1; {
    M2C_FIELD(arg0, u8 *, 1) = (u8) M2C_FIELD(arg1, u8 *, 0);
    M2C_FIELD(arg0, u8 *, 0) = (u8) M2C_FIELD(arg1, u8 *, 1);
    return (s32) (arg1 + 2);
}

s32 GetRecvData32(arg0, arg1) s32 *arg0; u8 *arg1; {
    M2C_FIELD(arg0, u8 *, 3) = (u8) M2C_FIELD(arg1, u8 *, 0);
    M2C_FIELD(arg0, u8 *, 2) = (u8) M2C_FIELD(arg1, u8 *, 1);
    M2C_FIELD(arg0, u8 *, 1) = (u8) M2C_FIELD(arg1, u8 *, 2);
    M2C_FIELD(arg0, u8 *, 0) = (u8) M2C_FIELD(arg1, u8 *, 3);
    return (s32) (arg1 + 4);
}

void *GetRecvDataString(void *arg0, void *arg1) {
    u8 *src = arg1;
    s32 len;

    len = (u16)((u16)(src[0] << 8) | src[1]);
    memcpy(arg0, src + 2, len);
    *(u8 *)((s32)arg0 + len) = 0;
    return src + ((u16)len + 2);
}

void *GetRecvDataOption(void *arg0, void *arg1, u16 arg2);
void *GetRecvDataOption(void *arg0, void *arg1, u16 arg2) {
    s32 len = arg2;
    memcpy(arg0, arg1, len);
    return (u8 *)arg1 + len;
}

s32 GetRecvDataOption2(s32 *arg0, s32 *arg1);
s32 GetRecvDataOption2(s32 *arg0, s32 *arg1) {
    s32 len;
    u8 *p = (u8 *)arg1;

    len = (u16)(((p[0] << 8) & 0xFFFF) | p[1]);
    memcpy(arg0, p + 2, len);
    return (s32)(p + ((u16)len + 2));
}

static s32 Check_RequestResult(void) {
    return recv_header[8];
}

static void GetAnserString(void) {
    GetRecvDataString((void *)anser_string, (void *)recv_work);
}

s32 select_ps2(s32, void *, void *, s32);
void recv_three_data(u16 *cmd);
s32 Check_RecvData(u16 *arg0) {
    if (select_ps2(sock, recv_header, recv_work, 0x300) != 0) {
        recv_three_data(arg0);
        return 1;
    }
    return 0;
}

static void Send_LineCheck();
void Acc_ManagerMessage(void);
void read_publicity_data(u16 *arg0);
void recv_three_data(u16 *cmd) {
    u8 name[8];
    u8 type;

    *cmd = (u8)recv_header[2] << 8;
    *cmd |= (u8)recv_header[3];
    switch (*cmd) {
    case 0x6001:
        isp_ping_flag = 1;
        Send_LineCheck();
        break;
    case 0x6004:
        Acc_VsUserLost();
        break;
    case 0x6003:
        if (DISCONNECT_FLAG >= 0) {
            DISCONNECT_FLAG = 1;
            Acc_ShotDown();
        }
        break;
    case 0x6706:
        Acc_ManagerMessage();
        break;
    case 0x6830:
    case 0x6832:
    case 0x6833:
    case 0x6834:
    case 0x6835:
    case 0x6836:
    case 0x6831:
        read_publicity_data(cmd);
        break;
    case 0x6708:
        memset(name, 0, 8);
        GetRecvData8(&type, recv_work);
        GetRecvDataOption(name, recv_work + 3, 6);
        if (type == 0) {
            if (tk_blacklist_check((u8 *)search_black_list, (M2C_UNK)name) != 0) {
                *cmd = 0;
                Send_Ans_CallSigh(3);
            }
        } else {
            if (tk_blacklist_check((u8 *)message_black_list, (M2C_UNK)name) != 0) {
                *cmd = 0;
                Send_Ans_CallSigh(3);
            }
        }
        break;
    }
}


#include "common.h"
#include "plw.h"
extern u8 call_sign_type;
extern u8 recv_work[];
extern s32 VS_USER_COMMENT[];
extern s32 VS_USER_HANDLE[];
extern s32 VS_USER_ID;

static s32 search_data_get(void) {
    return (s32)GetRecvDataString(VS_USER_COMMENT, GetRecvDataString(VS_USER_HANDLE, GetRecvDataString(&VS_USER_ID, GetRecvData8(&call_sign_type, recv_work))));
}

static void Acc_TrEntryTime(void);
s32 recv_data_lost(u16 *arg0) {
    switch (*arg0) {
    case 0x6708:
        Send_Ans_CallSigh(2);
        break;
    case 0x7006:
        if (((u8) COM_R_No_1 != 0x11) && ((u32) ((u8) COM_R_No_1 - 0x12) > 2U)) {
            Acc_TournamentStatus();
        }
        break;
    case 0x7007:
        Acc_TourEntryJoin();
        break;
    case 0x7010:
        Acc_TrEntryTime();
        break;
    case 0x6303:
        Acc_LobbyJoin();
        break;
    }
}

s32 Scrap_RecvData(void) {
    u16 sp1E;
    s32 var_v0;

    var_v0 = Check_RecvData(&sp1E);
    if (var_v0 != 0) {
        var_v0 = recv_data_lost(&sp1E);
    }
    return var_v0;
}

typedef struct {
    u16 unk_00;
    u16 unk_02;
    u8 unk_04_lo : 4;
    u8 unk_04_hi : 4;
    u8 category;
    u8 command_hi;
    u8 command_lo;
    u8 unk_08[4];
    u8 unk_0C;
    u8 unk_0D;
    u8 unk_0E;
    u8 unk_0F;
    u8 data[0x300];
} SEND_WORK;
M2C_UNK SetSendCommand(M2C_UNK *arg0, M2C_UNK arg1);
M2C_UNK SetSendCommand(M2C_UNK *arg0, M2C_UNK arg1) {
    SEND_WORK *w = (SEND_WORK *)arg0;
    u16 cmd;

    memset((s32)w->data, 0, 0x300);
    cmd = arg1;
    w->command_hi = cmd >> 8;
    w->command_lo = cmd;
    w->unk_00 = 0;
    w->unk_02 = 0;
    w->unk_04_lo = 8;
    w->unk_04_hi = 1;
    w->unk_0D = 0xFF;
    w->unk_0E = 0xFF;
    w->unk_0F = 0xFF;
    w->category = 0;
    w->unk_0C = 0;
}

static void SetSendCategory(void *arg0, s8 arg1);
static void SetSendCategory(void *arg0, s8 arg1) {
    M2C_FIELD(arg0, s8 *, 5) = arg1;
}

#define M2C_MACROS_H
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_LWL(expr) (expr)
#define M2C_FIRST3BYTES(expr) (expr)
#define M2C_UNALIGNED32(expr) (expr)
#define M2C_ERROR(desc) (0)
#define M2C_TRAP_IF(cond) (0)
#define M2C_BREAK() (0)
#define M2C_SYNC() (0)
#define M2C_DCACHE_CLEAN(addr) (0)
#define M2C_DCACHE_INVALIDATE(addr) (0)
#define M2C_DCACHE_CLEAN_INVALIDATE(addr) (0)
#define M2C_DCACHE_BLOCK_SETZERO(addr) (0)
#define M2C_DCACHE_BLOCK_SETZERO_LOCKED(addr) (0)
#define M2C_ICACHE_INVALIDATE(addr) (0)
#define M2C_PREFETCH(addr) (0)
#define M2C_PREFETCH_STORE(addr) (0)
#define GLUE_F64(a, b) (0.0)
#define MULT_HI(a, b) (0)
#define MULTU_HI(a, b) (0)
#define DMULT_HI(a, b) (0)
#define DMULTU_HI(a, b) (0)
#define CLZ(x) (0)
#define REVERSE_BITS(x) (0)
#define ROTATE_RIGHT(x, shift) (0)
#define ARM_RRX(x, carry) (0)
#define BSWAP32(x) (0)
#define BSWAP16(x) (0)
#define BSWAP16X2(x) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#define M2C_MEMCPY_ALIGNED memcpy
#define M2C_MEMCPY_UNALIGNED memcpy
#define M2C_STRUCT_COPY memcpy
#define M2C_LOAD_SR() (0)
#define M2C_LOAD_GBR() (0)
#define M2C_LOAD_VBR() (0)
#define M2C_STORE_SR(a)
#define M2C_STORE_GBR(a)
#define M2C_STORE_VBR(a)
#define M2C_CMP_STR(a, b) (0)
#define M2C_TAS_B(a) (0)
static void SetSendCommandLen();
static void SetSendCommandLen(void *arg0) {
    M2C_FIELD(arg0, s8 *, 8) = (s8) ((s32) M2C_FIELD(arg0, u16 *, 2) >> 8);
    M2C_FIELD(arg0, u8 *, 9) = (u8) M2C_FIELD(arg0, u16 *, 2);
}

static void SetSendData8(u8 *arg0, u8 arg1);
static void SetSendData8(u8 *arg0, u8 arg1) {
    M2C_FIELD(&arg0[M2C_FIELD(arg0, u16 *, 2)], u8 *, 0x10) = (u8) arg1;
    M2C_FIELD(arg0, u16 *, 0) += 1;
    M2C_FIELD(arg0, u16 *, 2) += 1;
}

static void SetSendData16(u8 *arg0, u16 arg1);
static void SetSendData16(u8 *arg0, u16 arg1) {
    s32 temp_a2;
    u8 *temp_a1;

    temp_a2 = arg1 & 0xFFFF;
    temp_a1 = &arg0[M2C_FIELD(arg0, u16 *, 2)];
    M2C_FIELD(temp_a1, s8 *, 0x10) = (s8) (temp_a2 >> 8);
    M2C_FIELD(temp_a1, s8 *, 0x11) = temp_a2;
    M2C_FIELD(arg0, u16 *, 0) += 2;
    M2C_FIELD(arg0, u16 *, 2) += 2;
}

void SetSendData32(u8 *arg0, s32 arg1);
void SetSendData32(u8 *arg0, s32 arg1) {
    u8 *temp_t0;

    temp_t0 = &arg0[M2C_FIELD(arg0, u16 *, 2)];
    M2C_FIELD(temp_t0, s8 *, 0x10) = (s8) ((u32) arg1 >> 0x18);
    M2C_FIELD(temp_t0, s8 *, 0x11) = (s8) ((u32) arg1 >> 0x10);
    M2C_FIELD(temp_t0, s8 *, 0x12) = (s8) ((u32) arg1 >> 8);
    M2C_FIELD(temp_t0, s8 *, 0x13) = (s8) arg1;
    M2C_FIELD(arg0, u16 *, 0) += 4;
    M2C_FIELD(arg0, u16 *, 2) += 4;
}

typedef struct {
    u16 total_len;
    u16 data_len;
    u8 hdr[0xC];
    u8 data[1];
} SEND_BUF;
void SetSendStringData(SEND_BUF *arg0, void *arg1, u16 arg2);
void SetSendStringData(SEND_BUF *arg0, void *arg1, u16 arg2) {
    memcpy(&arg0->data[arg0->data_len], arg1, (u16)arg2);
    arg0->total_len += arg2;
    arg0->data_len += arg2;
}

void SetSendData16(u8 *arg0, u16 arg1);
void SetSendData16(u8 *arg0, u16 arg1);
void SetSendData16(u8 *arg0, u16 arg1);
void SetSendData16(u8 *arg0, u16 arg1);
void SetSendData16(u8 *arg0, u16 arg1);
void SetSendData16(u8 *arg0, u16 arg1);
void SetSendData16(u8 *arg0, u16 arg1);
void SetSendData16(u8 *arg0, u16 arg1);
void SetSendData16(u8 *arg0, u16 arg1);
M2C_UNK SetSendStringData2(u8 *arg0, M2C_UNK *arg1, u16 arg2);
M2C_UNK SetSendStringData2(u8 *arg0, M2C_UNK *arg1, u16 arg2) {
    SetSendData16(arg0, arg2);
    SetSendStringData((SEND_BUF *)arg0, arg1, arg2);
}

s32 sock_write(s32, void *, u16);
s32 Write_Socket(void *arg0);
s32 Write_Socket(void *arg0) {
    sock_write(sock, (u8 *)arg0 + 4, 0xCU);
    return sock_write(sock, (u8 *)arg0 + 0x10, *(u16 *)arg0);
}

extern s32 encode_buff[];
extern s8 encode_code__3819[];
void Encode(s32 *, u8 *, s8);
void Encode(s32 *dst, u8 *src, s8 len);
void Encode(s32 *dst, u8 *src, s8 len) {
    s32 i;
    s32 j;
    s8 c;
    s8 *d;
    s8 *s;

    memset((s32) encode_buff, 0, 0x80);
    d = (s8 *) dst;
    s = (s8 *) src;
    j = 0;
    for (i = 0; i < len; i++) {
        c = encode_code__3819[j++];
        j &= 3;
        d[i] = c ^ s[i];
    }
}

static void SetSendCategory(void *arg0, s8 arg1);
M2C_UNK SetSendCommand(M2C_UNK *arg0, M2C_UNK arg1);
s32 Write_Socket(void *arg0);
extern u8 send_work[];
static void Send_LineCheck(void) {
    SetSendCommand((void *)send_work, 0x6001);
    SetSendCategory((void *)send_work, 2);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

static void Send_LogOut();
static void Send_LogOut(void) {
    SetSendCommand((void *)send_work, 0x6002);
    SetSendCategory((void *)send_work, 0x10);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

static void Acc_ShotDown(void) {
    GetRecvDataString((void *)warning_message, (void *)recv_work);
}

static void Acc_VsUserLost(void) {
    VS_USER_FAIL = 1;
}

static void SetSendCategory(void *arg0, s8 arg1);
M2C_UNK SetSendCommand(M2C_UNK *arg0, M2C_UNK arg1);
s32 Write_Socket(void *arg0);
extern u8 send_work[];
static void Send_Ans_ConnectionId(void) {
    SetSendCommand((void *)send_work, 0x6101);
    SetSendCategory((void *)send_work, 2);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

extern u8 warning_message[];
extern u8 recv_work[];
extern s32 warning_message_tag[];
extern u16 warning_message_timer;
extern u8 warning_status;

static void Acc_WarningMessage(void) {
    GetRecvData16(&warning_message_timer, GetRecvDataString((s32 *) warning_message, GetRecvDataString(warning_message_tag, GetRecvData8(&warning_status, recv_work))));
}

static void Send_Ans_WarningMessage(void) {
    SetSendCommand((void *)send_work, 0x6103);
    SetSendCategory((void *)send_work, 2);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

static void SetSendData8(u8 *arg0, u8 arg1);
extern u8 Net_mode_state;
static void Send_LoginType(void) {
    SetSendCommand((s32 *) send_work, 0x6110);
    SetSendCategory((s32 *) send_work, 2);
    SetSendData8(send_work, Net_mode_state);
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}

s32 GetRecvDataOption2(s32 *arg0, s32 *arg1);
s32 GetRecvDataOption2(s32 *arg0, s32 *arg1);
extern u8 tmp_user_id[];
extern u8 tmp_user_handle[];
extern u8 user_handle_suu;
void Acc_UserHandle(void) {
    s32 i;
    u8 *id;
    u8 *handle;
    void *p;

    p = GetRecvData8(&user_handle_suu, recv_work);
    id = tmp_user_id;
    handle = tmp_user_handle;
    for (i = 0; i < user_handle_suu; i++) {
        p = (void *)GetRecvDataOption2((M2C_UNK *)handle, (M2C_UNK *)GetRecvDataOption2((M2C_UNK *)id, p));
        id += 8;
        handle += 0x12;
    }
}

extern M2C_UNK USER_ID;
extern u8 recv_work[];
static void Acc_UserRegistResult(void) {
    GetRecvDataOption2((M2C_UNK *)&USER_ID, (M2C_UNK *)&recv_work[0]);
}

extern s32 USER_HANDLE[];
extern M2C_UNK USER_ID;
static void Send_UserHandle(void) {
    SetSendCommand((s32 *) send_work, 0x6112);
    SetSendCategory((s32 *) send_work, 1);
    SetSendStringData2(send_work, &USER_ID, 6);
    SetSendStringData2(send_work, USER_HANDLE, strlen(USER_HANDLE) & 0xFFFF);
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}

M2C_UNK SetSendStringData2(u8 *arg0, M2C_UNK *arg1, u16 arg2);
extern M2C_UNK USER_ID;
static void Send_StartLogin(void) {
    SetSendCommand((s32 *) send_work, 0x6113);
    SetSendCategory((s32 *) send_work, 0x10);
    SetSendStringData2(send_work, &USER_ID, strlen(&USER_ID) & 0xFFFF);
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}

static void SetSendData8(u8 *arg0, u8 arg1);
extern u8 platform;
static void Send_PlatformCode(void) {
    SetSendCommand((s32 *) send_work, 0x6114);
    SetSendCategory((s32 *) send_work, 2);
    SetSendData8(send_work, platform);
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}

static void Send_CountryCode(void) {
    SetSendCommand((s32 *) send_work, 0x6115);
    SetSendCategory((s32 *) send_work, 2);
    SetSendData8(send_work, 0);
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}



static void Send_GameCode(u8 arg0) {
    SetSendCommand((s32 *) send_work, 0x6116);
    SetSendCategory((s32 *) send_work, 2);
    SetSendData8(send_work, arg0);
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}

extern s32 anon_49_003DF910[];
static void Send_GameVersion(void) {
    SetSendCommand((s32 *) send_work, 0x6117);
    SetSendCategory((s32 *) send_work, 2);
    SetSendStringData2(send_work, anon_49_003DF910, 4);
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}

void SetSendData32(u8 *arg0, s32 arg1);
M2C_UNK SetSendStringData2(u8 *arg0, M2C_UNK *arg1, u16 arg2);
M2C_UNK SetSendStringData2(u8 *arg0, M2C_UNK *arg1, u16 arg2);
extern s8 *CS_net_rule;
static void Send_BattleResult(void) {
    u8 rule;
    u8 sub;

    switch (CS_net_rule[0x12]) {
    case 0:
        rule = 0;
        sub = 0;
        break;
    case 1:
        rule = 1;
        sub = 0;
        break;
    }
    SetSendCommand((s32 *) send_work, 0x6120);
    SetSendCategory((s32 *) send_work, 2);
    SetSendStringData2(send_work, BATTLE_CODE, 0xE);
    SetSendData8(send_work, (u8) Play_Junle);
    SetSendData8(send_work, (u8) BATTLE_CNT);
    SetSendData8(send_work, (u8) WIN_CNT);
    SetSendData8(send_work, (u8) LOSE_CNT);
    SetSendData8(send_work, (u8) DRAW_CNT);
    SetSendData8(send_work, (u8) NET_FLAG);
    SetSendData32(send_work, BATTLE_SCORE);
    SetSendData8(send_work, rule);
    SetSendData8(send_work, sub);
    SetSendData8(send_work, 0);
    SetSendData8(send_work, 0);
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
    NET_FLAG = 0;
}

extern u8 send_work[];
extern s16 download_split;
extern s32 download_data_length;
extern s32 download_checksum;

static void Send_ReplayHeader(void) {
    SetSendCommand((s32 *) send_work, 0x6121);
    SetSendCategory((s32 *) send_work, 2);
    SetSendData16(send_work, (u16) download_split);
    SetSendData32(send_work, download_data_length);
    SetSendData32(send_work, download_checksum);
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}

extern u16 read_download_num;
extern u8 *download_ptr;
void Send_ReplayData(u16 arg0) {
    SetSendCommand((s32 *) send_work, 0x6122);
    SetSendCategory((s32 *) send_work, 0x10);
    SetSendData16(send_work, read_download_num);
    SetSendStringData2(send_work, (M2C_UNK *)download_ptr, arg0);
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
    download_ptr += arg0 & 0xFFFF;
}

static void Send_ReplayFooter(void) {
    SetSendCommand((void *)send_work, 0x6123);
    SetSendCategory((void *)send_work, 0x10);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

extern u16 read_download_num;
static void Send_ReplayPing(void) {
    SetSendCommand((s32 *) send_work, 0x6124);
    SetSendCategory((s32 *) send_work, 1);
    SetSendData16(send_work, read_download_num);
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}

static void Send_EncodeStart(void) {
    SetSendCommand((void *)send_work, 0x613A);
    SetSendCategory((void *)send_work, 0x10);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

extern s32 encode_buff[];
void Encode(s32 *dst, u8 *src, s8 len);
void Send_UserTelephone(void) {
    Encode(encode_buff, user_prof.v_u8, strlen((s32 *) user_prof.v_u8));
    SetSendCommand((s32 *) send_work, 0x6131);
    SetSendCategory((s32 *) send_work, 2);
    SetSendStringData2(send_work, encode_buff, (u16) strlen(encode_buff));
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}

void Send_UserName(void) {
    Encode(encode_buff, user_prof.v_u8 + 0x180, strlen((s32 *) (user_prof.v_u8 + 0x180)));
    SetSendCommand((s32 *) send_work, 0x6132);
    SetSendCategory((s32 *) send_work, 2);
    SetSendStringData2(send_work, encode_buff, (u16) strlen(encode_buff));
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}

void Send_UserAddress(void) {
    u8 buf[0x80];

    memset(buf, 0, 0x80);
    memset(buf, 0x20, 7);
    strncpy(buf, user_prof.v_u8 + 0x200, strlen((s32 *) (user_prof.v_u8 + 0x200)));
    strncpy(buf + 7, user_prof.v_u8 + 0x20A, strlen((s32 *) (user_prof.v_u8 + 0x20A)));
    Encode(encode_buff, buf, strlen((s32 *) buf));
    SetSendCommand((s32 *) send_work, 0x6133);
    SetSendCategory((s32 *) send_work, 2);
    SetSendStringData2(send_work, encode_buff, (u16) strlen(encode_buff));
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}

void Send_UserCallNumber(void) {
    Encode(encode_buff, user_prof.v_u8 + 0x80, strlen((s32 *) (user_prof.v_u8 + 0x80)));
    SetSendCommand((s32 *) send_work, 0x6134);
    SetSendCategory((s32 *) send_work, 2);
    SetSendStringData2(send_work, encode_buff, (u16) strlen(encode_buff));
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}


static void Send_UserAge(void) {
    SetSendCommand((s32 *) send_work, 0x6135);
    SetSendCategory((s32 *) send_work, 2);
    SetSendData8(send_work, user_prof.v_u8[650]);
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}

void Send_UserMailAddress(void) {
    Encode(encode_buff, user_prof.v_u8 + 0x100, strlen((s32 *) (user_prof.v_u8 + 0x100)));
    SetSendCommand((s32 *) send_work, 0x6136);
    SetSendCategory((s32 *) send_work, 2);
    SetSendStringData2(send_work, encode_buff, (u16) strlen(encode_buff));
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}

static void Send_UserDirectMail(void) {
    SetSendCommand((s32 *) send_work, 0x6137);
    SetSendCategory((s32 *) send_work, 2);
    if (user_prof.v_s8[0x28b] == 0) {
        SetSendData8(send_work, 1U);
    } else {
        SetSendData8(send_work, 0U);
    }
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}

void Send_UserWork(void) {
    Encode(encode_buff, user_prof.v_u8 + 0x1C0, strlen((s32 *) (user_prof.v_u8 + 0x1C0)));
    SetSendCommand((s32 *) send_work, 0x6138);
    SetSendCategory((s32 *) send_work, 2);
    SetSendStringData2(send_work, encode_buff, (u16) strlen(encode_buff));
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}

static void Send_EndUserRegist(void) {
    SetSendCommand((void *)send_work, 0x6139);
    SetSendCategory((void *)send_work, 2);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

M2C_UNK GetRecvData32();
extern M2C_UNK USER_MONEY;
static void Acc_KDDICharges(void) {
    GetRecvData32(&USER_MONEY, recv_work);
}

extern u8 recv_work[];
extern u8 USER_RANK;
extern s32 USER_RANKING;
extern s32 USER_RANKING_TOTAL;
extern s8 top_rank_now;
extern u8 user_rank2;
extern s32 user_ranking2;
extern s32 user_ranking_total2;

static void Acc_RankRanking(void) {
    GetRecvData32(&user_ranking_total2, GetRecvData32(&user_ranking2, GetRecvData8(&user_rank2, recv_work)));
    if ((u8)top_rank_now == 0) {
        USER_RANK = user_rank2;
        USER_RANKING = user_ranking2;
        USER_RANKING_TOTAL = user_ranking_total2;
    }
}

M2C_UNK GetRecvData16();
extern u16 USER_BATTLE;
extern s32 USER_BATTLE_POINT1;
extern s32 USER_BATTLE_POINT2;
extern u16 USER_DRAW;
extern u16 USER_INVALID;extern u16 user_battle2;
extern s32 user_battle_point21;
extern s32 user_battle_point22;
extern u16 user_draw2;
extern u16 user_invalid2;
extern u16 user_lose2;
extern u16 user_win2;
void Acc_WinLose(void) {
    GetRecvData32(&user_battle_point22, (u8 *)GetRecvData32(&user_battle_point21, (u8 *)GetRecvData16((s32 *)&user_invalid2, (u8 *)GetRecvData16((s32 *)&user_draw2, (u8 *)GetRecvData16((s32 *)&user_lose2, (u8 *)GetRecvData16((s32 *)&user_win2, (u8 *)GetRecvData16((s32 *)&user_battle2, recv_work)))))));
    if ((u8)top_rank_now == 0) {
        USER_BATTLE = user_battle2;
        USER_WIN = user_win2;
        USER_LOSE = user_lose2;
        USER_DRAW = user_draw2;
        USER_INVALID = user_invalid2;
        USER_BATTLE_POINT1 = user_battle_point21;
        USER_BATTLE_POINT2 = user_battle_point22;
    }
}

static void Send_StartLobby(void) {
    SetSendCommand((void *)send_work, 0x6141);
    SetSendCategory((void *)send_work, 0x10);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

static void Send_Req_KDDICharges(void) {
    SetSendCommand((void *)send_work, 0x6142);
    SetSendCategory((void *)send_work, 1);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

extern s32 USER_GAME_PARAM[];
static void Send_GameParamater(void) {
    SetSendCommand((s32 *) send_work, 0x6143);
    SetSendCategory((s32 *) send_work, 1);
    SetSendStringData2(send_work, USER_GAME_PARAM, 0x280);
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}



static void Send_Req_RankRanking(u8 arg0) {
    SetSendCommand((s32 *) send_work, 0x6144);
    SetSendCategory((s32 *) send_work, 1);
    SetSendData8(send_work, arg0);
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}



static void Send_Req_WinLose(u8 arg0) {
    SetSendCommand((s32 *) send_work, 0x6145);
    SetSendCategory((s32 *) send_work, 1);
    SetSendData8(send_work, arg0);
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}

M2C_UNK get_optional_status(u16 *, u16 *, u16 *);
extern u16 device1;
extern u16 device2;
extern u16 device3;
static void Send_DeviceData(void) {
    get_optional_status(&device1, &device2, &device3);
    SetSendCommand((s32 *) send_work, 0x6148);
    SetSendCategory((s32 *) send_work, 1);
    SetSendData16(send_work, device1);
    SetSendData16(send_work, device2);
    SetSendData16(send_work, device3);
    SetSendData16(send_work, 0U);
    SetSendData16(send_work, 0U);
    SetSendData16(send_work, 0U);
    SetSendData16(send_work, 0U);
    SetSendData16(send_work, 0U);
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}

static s32 Unit2ClientUnit(u8 arg0, u16 arg1) {
#pragma divbyzerocheck on
    u16 r;
    if (arg1 > arg0) {
        r = (arg1 - 1) % arg0;
    } else {
        r = arg1 - 1;
    }
    return r;
}
#pragma divbyzerocheck off

extern u8 PLAZA_JOIN[];
static void Acc_PlazaJoin(void) {
    u16 sp1E;

    GetRecvData16((u8 *)PLAZA_JOIN + ((sp1E - 1) * 2), GetRecvData16((s32 *) &sp1E, recv_work));
}

static void Acc_PlazaRemove(void) {
    GetRecvDataString((void *)anser_string, (void *)recv_work);
}

static s8 Acc_SiteMovement(void) {
    GetRecvDataString((s32 *) anser_string, (s32 *) recv_work);
    return recv_header[0x8];
}



static void Send_Req_PlazaJoin(u16 arg0) {
    SetSendCommand((s32 *) send_work, 0x6205);
    SetSendCategory((s32 *) send_work, 1);
    SetSendData16(send_work, arg0);
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}



static void Send_Req_PlazaEntry(u16 arg0) {
    SetSendCommand((s32 *) send_work, 0x6207);
    SetSendCategory((s32 *) send_work, 1);
    SetSendData16(send_work, arg0);
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}

static void Send_Req_GoToTop(void) {
    SetSendCommand((void *)send_work, 0x6208);
    SetSendCategory((void *)send_work, 1);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

extern SITE_INFO Site_info;
static s32 Send_Req_SiteMovement(void) {
    SetSendCommand((s32 *) send_work, 0x6209);
    SetSendCategory((s32 *) send_work, 1);
    SetSendData16(send_work, Site_info.unk0);
    SetSendData16(send_work, Site_info.unk2);
    SetSendData16(send_work, Site_info.unk4);
    SetSendCommandLen(send_work);
    return Write_Socket((s32 *) send_work);
}

extern u16 LOBBY_JOIN[];
static void Acc_LobbyJoin(void) {
    u16 sp1E;

    GetRecvData16((u8 *)LOBBY_JOIN + ((sp1E - 1) * 2), GetRecvData16((s32 *) &sp1E, recv_work));
}



static void Send_Req_LobbyJoin(u16 arg0) {
    SetSendCommand((s32 *) send_work, 0x6303);
    SetSendCategory((s32 *) send_work, 1);
    SetSendData16(send_work, arg0);
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}



static void Send_Req_LobbyEntry(u16 arg0) {
    SetSendCommand((s32 *) send_work, 0x6305);
    SetSendCategory((s32 *) send_work, 1);
    SetSendData16(send_work, arg0);
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}

static void Send_Req_PlazaExit(void) {
    SetSendCommand((void *)send_work, 0x6306);
    SetSendCategory((void *)send_work, 1);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

extern s16 ROOM_SUU;
static void Acc_RoomMax(void) {
    GetRecvData16(&ROOM_SUU, recv_work);
}

void *GetRecvDataString(void *arg0, void *arg1);
void Acc_RoomTitle(void) {
    u16 no;
    u16 i;

    GetRecvData16((s32 *) &no, recv_work);
    i = Unit2ClientUnit(0xA, no);
    if (no == *(u16 *)(RoomInfo + i * 0x48)) {
        *(RoomInfo + 6 + i * 0x48) |= 4;
        GetRecvDataString(RoomInfo + i * 0x48 + 8, recv_work + 2);
    }
}

void Acc_RoomJoin(void) {
    u16 no;
    u16 i;

    GetRecvData16((s32 *) &no, recv_work);
    i = Unit2ClientUnit(0xA, no);
    if (no == *(u16 *)(RoomInfo + i * 0x48)) {
        *(RoomInfo + 6 + i * 0x48) |= 1;
        GetRecvData16((s32 *)(RoomInfo + i * 0x48 + 2), recv_work + 2);
    }
}

void Acc_RoomStatus(void) {
    u16 no;
    u16 i;

    GetRecvData16((s32 *) &no, recv_work);
    i = Unit2ClientUnit(0xA, no);
    if (no == *(u16 *)(RoomInfo + i * 0x48)) {
        *(RoomInfo + 6 + i * 0x48) |= 2;
        GetRecvData8(RoomInfo + i * 0x48 + 4, recv_work + 2);
    }
}

static void Acc_LobbyRemove(void) {
    GetRecvDataString((void *)anser_string, (void *)recv_work);
}

static void Send_Req_RoomMax();
static void Send_Req_RoomMax(void) {
    SetSendCommand((void *)send_work, 0x6401);
    SetSendCategory((void *)send_work, 1);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}



static void Send_Req_RoomTitle(u16 arg0) {
    SetSendCommand((s32 *) send_work, 0x6402);
    SetSendCategory((s32 *) send_work, 1);
    SetSendData16(send_work, arg0);
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}



static void Send_Req_RoomJoin(u16 arg0) {
    SetSendCommand((s32 *) send_work, 0x6403);
    SetSendCategory((s32 *) send_work, 1);
    SetSendData16(send_work, arg0);
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}



static void Send_Req_RoomStatus(u16 arg0) {
    SetSendCommand((s32 *) send_work, 0x6404);
    SetSendCategory((s32 *) send_work, 1);
    SetSendData16(send_work, arg0);
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}

void Send_Req_RoomEntry(u16 arg0) {
    SetSendCommand((s32 *) send_work, 0x6406);
    SetSendCategory((s32 *) send_work, 1);
    SetSendData16(send_work, arg0);
    SetSendData16(send_work, 0);
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}

static void Send_Req_LobbyExit(void) {
    SetSendCommand((void *)send_work, 0x6408);
    SetSendCategory((void *)send_work, 1);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

static void Acc_RoomRemove(void) {
    GetRecvDataString((void *)anser_string, (void *)recv_work);
}

extern u16 wait_join;
static void Acc_WaitJoin(void) {
    GetRecvData16((M2C_UNK *)(&wait_join),(u8 *)(recv_work));
}

static void Send_Req_RoomExit(void) {
    SetSendCommand((void *)send_work, 0x6501);
    SetSendCategory((void *)send_work, 1);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}



static void Send_Req_MatchingEntry(void) {
    SetSendCommand((s32 *) send_work, 0x6504);
    SetSendCategory((s32 *) send_work, 1);
    SetSendData8(send_work, 1);
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}

static void Send_Req_MatchingEntryCancel(void) {
    SetSendCommand((s32 *) send_work, 0x6504);
    SetSendCategory((s32 *) send_work, 1);
    SetSendData8(send_work, 0);
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}

static void Send_Req_WaitJoin(void) {
    SetSendCommand((void *)send_work, 0x6506);
    SetSendCategory((void *)send_work, 1);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

extern u8 CHAT_USER_ID[8];
extern u8 CHAT_HANDLE[];
extern u8 CHAT_MESSAGE[];
extern u8 CHAT_TYPE;
extern u8 CHAT_ID_COLOR;
extern u8 CHAT_HANDLE_COLOR;
extern u8 CHAT_MASSAGE_COLOR;
M2C_UNK chat_msg_add(u8 *, u8 *, u8 *, u8, u8, u8, u8);
M2C_UNK Acc_ChatMessage(void) {
    void *p;

    p = (void *)GetRecvDataString(CHAT_USER_ID, recv_work);
    p = (void *)GetRecvDataString(CHAT_HANDLE, p);
    p = (void *)GetRecvDataString(CHAT_MESSAGE, p);
    p = GetRecvData8(&CHAT_TYPE, p);
    p = GetRecvData8(&CHAT_ID_COLOR, p);
    p = GetRecvData8(&CHAT_HANDLE_COLOR, p);
    GetRecvData8(&CHAT_MASSAGE_COLOR, p);
    return chat_msg_add(CHAT_USER_ID, CHAT_HANDLE, CHAT_MESSAGE, CHAT_TYPE, CHAT_ID_COLOR, CHAT_HANDLE_COLOR, CHAT_MASSAGE_COLOR);
}

s32 Acc_UserSite(void) {
    u8 sp2F;
    SITE_INFO *s = &Site_info;
    void *p;

    if (recv_header[8] != 0) {
        GetRecvDataString(anser_string, recv_work);
    } else {
        p = (void *)GetRecvData16(&Site_info.unk0, recv_work);
        p = (void *)GetRecvData16(&Site_info.unk2, p);
        p = (void *)GetRecvData16(&Site_info.unk4, p);
        p = GetRecvData8(&Site_info.unk6, p);
        p = GetRecvData8(&sp2F, p);
        GetRecvDataString(Site_info.unk7, p);
        return s->unk6;
    }
    return recv_header[8];
}

extern u8 manager_handle[];
extern s32 manager_message[];
void Acc_ManagerMessage(void) {
    manager_message_flag = 1;
    GetRecvDataString(manager_message, GetRecvDataString((void *)manager_handle, recv_work));
}

static M2C_UNK search_data_get();
extern s32 VS_SEARCH_FLAG;
extern u8 call_sign_type;
static void Acc_CallSign(void) {
    search_data_get();
    VS_SEARCH_FLAG = call_sign_type + 1;
    fight_appear();
}

static s32 Acc_Ans_CallRequest(void) {
    GetRecvDataString((s32 *) anser_string, (s32 *) recv_work);
    return recv_header[0x8];
}

extern s32 CHAT_SEND_MESSAGE[];
static void Send_ChatMessage(void) {
    SetSendCommand((s32 *) send_work, 0x6701);
    SetSendCategory((s32 *) send_work, 0x10);
    SetSendStringData2(send_work, CHAT_SEND_MESSAGE, strlen(CHAT_SEND_MESSAGE) & 0xFFFF);
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}

extern M2C_UNK SEARCH_ID;
static void Send_Req_UserSite();
static void Send_Req_UserSite(void) {
    SetSendCommand((s32 *) send_work, 0x6703);
    SetSendCategory((s32 *) send_work, 1);
    SetSendStringData2(send_work, &SEARCH_ID, strlen(&SEARCH_ID) & 0xFFFF);
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}







extern s32 manager_message[];
void Send_Ans_ManagerMessage(u8 arg0) {
    SetSendCommand((s32 *) send_work, 0x6706);
    SetSendCategory((s32 *) send_work, 2);
    SetSendData8(send_work, arg0);
    SetSendStringData2(send_work, &USER_ID, (u16) strlen(&USER_ID));
    SetSendStringData2(send_work, manager_message, (u16) strlen(manager_message));
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}

extern s32 USER_COMMENT[];
void Send_CallRequest(u8 arg0) {
    memcpy(&VS_USER_ID, &SEARCH_ID, 6);
    SetSendCommand((s32 *) send_work, 0x6707);
    SetSendCategory((s32 *) send_work, 1);
    SetSendData8(send_work, arg0);
    SetSendStringData2(send_work, &VS_USER_ID, (u16) strlen(&VS_USER_ID));
    SetSendStringData2(send_work, USER_COMMENT, (u16) strlen(USER_COMMENT));
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}

static void Send_Ans_CallSigh(s32 arg0) {
    SetSendCommand((s32 *) send_work, 0x6708);
    SetSendCategory((s32 *) send_work, 2);
    SetSendData8(send_work, arg0 & 0xFF);
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}

extern s8 USER_PL_ID;
extern u8 recv_work[];

static void Acc_PlayerSide(void) {
    GetRecvData8((u8 *)&USER_PL_ID, recv_work);
}

extern u16 VS_USER_DRAW;
extern u16 VS_USER_INVALID;
extern u16 VS_USER_LOSE;
extern u16 VS_USER_RANK;
extern u16 VS_USER_WIN;
M2C_UNK Acc_VsPlayerInfomation(void) {
    return GetRecvData16((s32 *)&VS_USER_INVALID, (u8 *)GetRecvData16((s32 *)&VS_USER_DRAW, (u8 *)GetRecvData16((s32 *)&VS_USER_LOSE, (u8 *)GetRecvData16((s32 *)&VS_USER_WIN, (u8 *)GetRecvData16((s32 *)&VS_USER_RANK, (u8 *)GetRecvDataOption2((M2C_UNK *)VS_GAME_PARAM, (M2C_UNK *)GetRecvDataString(VS_USER_HANDLE, GetRecvDataString(&VS_USER_ID, recv_work))))))));
}

extern u8 BATTLE_DATA[];
static void Acc_RuleData();
static void Acc_RuleData(void) {
    GetRecvDataOption2((void *)BATTLE_DATA, (void *)recv_work);
}

static void Acc_BattleCode(void) {
    GetRecvDataString((void *)BATTLE_CODE, (void *)recv_work);
}

static void Acc_MatchingTelNumber(void) {
    GetRecvDataString((void *)YouTelNo, (void *)recv_work);
}


static void Send_Req_PlayerSide(u8 arg0) {
    SetSendCommand((s32 *) send_work, 0x6902);
    SetSendCategory((s32 *) send_work, 1);
    SetSendData8(send_work, arg0);
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}

static void Send_Req_VsPlayerInfomation();
static void Send_Req_VsPlayerInfomation(void) {
    SetSendCommand((void *)send_work, 0x6903);
    SetSendCategory((void *)send_work, 1);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

static void Send_Req_RuleData();
static void Send_Req_RuleData(void) {
    SetSendCommand((void *)send_work, 0x6904);
    SetSendCategory((void *)send_work, 1);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

static void Send_Req_BattleCode();
static void Send_Req_BattleCode(void) {
    SetSendCommand((void *)send_work, 0x6905);
    SetSendCategory((void *)send_work, 1);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

static void Send_Req_MatchingTelNumber();
static void Send_Req_MatchingTelNumber(void) {
    SetSendCommand((void *)send_work, 0x6906);
    SetSendCategory((void *)send_work, 1);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

extern u8 news_suu;
extern char news_tag_buffer[][0x40];
void Acc_NewsTag(void) {
    void *p;
    s32 i;

    p = GetRecvData8(&news_suu, recv_work);
    for (i = 0; i < news_suu; i++) {
        p = (void *)GetRecvDataString(news_tag_buffer[i], p);
    }
}

extern u8 read_news_num;
#include "common.h"
#include "plw.h"
extern u8 recv_work[];
extern u8 news_text_buffer[];

static void Acc_NewsText(void) {
    GetRecvDataString((s32 *)((u8 *)news_text_buffer + ((u8)read_news_num * 0x300)), (s32 *) recv_work);
}

static void Send_Req_NewsTag(void) {
    SetSendCommand((void *)send_work, 0x6801);
    SetSendCategory((void *)send_work, 1);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}


static void Send_Req_NewsText(u8 arg0) {
    SetSendCommand((s32 *) send_work, 0x6802);
    SetSendCategory((s32 *) send_work, 1);
    SetSendData8(send_work, arg0);
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}

extern u8 download_file_name[];
extern u8 download_tag_buffer[];
extern u8 download_suu;
void Acc_DownLoadTag(void) {
    s32 i;
    u8 *name;
    u8 *tag;
    void *p;

    p = GetRecvData8(&download_suu, recv_work);
    name = download_file_name;
    tag = download_tag_buffer;
    for (i = 0; i < download_suu; i++) {
        p = (void *)GetRecvDataString(tag, GetRecvDataString(name, p));
        name += 0x80;
        tag += 0x300;
    }
}

extern s16 download_split;
#include "common.h"
#include "plw.h"
extern u8 recv_work[];
extern s32 download_checksum;
extern s32 download_data_length;

static void Acc_DownLoadHeader(void) {
    GetRecvData32(&download_checksum, GetRecvData32(&download_data_length, GetRecvData16(&download_split, recv_work)));
}

void Acc_DownLoadData(void) {
    u16 sp1C;
    u16 sp1E;

    GetRecvDataOption(download_ptr, (void *)GetRecvData16((s32 *)&sp1C, (u8 *)GetRecvData16((s32 *)&sp1E, recv_work)), sp1C);
    download_ptr += sp1C;
}

extern u16 data_ping_number;
extern s32 data_ping_str[];
void Acc_DownLoadPing(void) {
    GetRecvData16(&data_ping_number, GetRecvDataString(data_ping_str, recv_work));
}

static void Send_Req_DownLoadTag(void) {
    SetSendCommand((void *)send_work, 0x6841);
    SetSendCategory((void *)send_work, 1);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

extern u8 download_file_name[];
static void Send_Req_DownLoadData(s32 arg0) {
    s32 *temp_s0;

    SetSendCommand((s32 *) send_work, 0x6842);
    SetSendCategory((s32 *) send_work, 1);
    temp_s0 = (void *) ((u8 *)download_file_name + ((arg0 & 0xFF) << 7));
    SetSendStringData2(send_work, temp_s0, strlen(temp_s0) & 0xFFFF);
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}

extern u16 data_ping_number;
extern s32 data_ping_str[];
static void Send_DownLoadPing(void) {
    SetSendCommand((s32 *) send_work, 0x6845);
    SetSendCategory((s32 *) send_work, 2);
    SetSendStringData2(send_work, data_ping_str, strlen(data_ping_str) & 0xFFFF);
    SetSendData16(send_work, data_ping_number);
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}

extern s32 game_version_now;
static void Acc_PatchInfomation(void) {
    GetRecvDataString(&game_version_now, recv_work);
}

extern s16 download_split;
#include "common.h"
#include "plw.h"
extern u8 recv_work[];
extern s32 download_checksum;
extern s32 download_data_length;

static void Acc_PatchHeader(void) {
    GetRecvData32(&download_checksum, GetRecvData32(&download_data_length, GetRecvData16(&download_split, recv_work)));
}

void Acc_PatchData(void) {
    u16 sp1C;
    u16 sp1E;

    GetRecvDataOption(download_ptr, (void *)GetRecvData16((s32 *)&sp1C, (u8 *)GetRecvData16((s32 *)&sp1E, recv_work)), sp1C);
    download_ptr += sp1C;
}

extern u8 data_ping_platform;
extern u16 data_ping_number;
extern u8 data_ping_gamecode;
extern u8 recv_work[];

static void Acc_PatchPing(void) {
    GetRecvData16(&data_ping_number, GetRecvData8(&data_ping_gamecode, GetRecvData8(&data_ping_platform, recv_work)));
}

/* crule (sdata, gp_rel): byte at +0 sent by Send_Req_PatchData, word at +4 passed as data pointer by Send_Req_RegurationHeader; layout UNVERIFIED */

extern s32 game_version_now;
static void Send_Req_PatchData(void) {
    SetSendCommand((s32 *) send_work, 0x6861);
    SetSendCategory((s32 *) send_work, 1);
    SetSendData8(send_work, platform);
    SetSendData8(send_work, crule.b0);
    SetSendStringData2(send_work, &game_version_now, 4);
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}

extern u8 data_ping_gamecode;
extern u16 data_ping_number;
extern u8 data_ping_platform;
static void Send_PatchPing(void) {
    SetSendCommand((s32 *) send_work, 0x6865);
    SetSendCategory((s32 *) send_work, 2);
    SetSendData8(send_work, data_ping_platform);
    SetSendData8(send_work, data_ping_gamecode);
    SetSendData16(send_work, data_ping_number);
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}

extern u8 top_rank_suu;
extern char top_rank_tag_buffer[][0x40];
void Acc_TopRankingTag(void) {
    void *p;
    s32 i;

    p = GetRecvData8(&top_rank_suu, recv_work);
    for (i = 0; i < top_rank_suu; i++) {
        p = (void *)GetRecvDataString(top_rank_tag_buffer[i], p);
    }
}

extern M2C_UNK top_ranker_suu;
static void Acc_TopRankingSuu(void) {
    GetRecvData16(&top_ranker_suu, recv_work);
}

void Acc_TopRanking(void) {
    u16 sp1E;
    void *p;

    p = (void *)GetRecvData16(&sp1E, recv_work);
    GetRecvDataString(top_ranker_buffer + Unit2ClientUnit(5, read_top_ranker_num) * 0x300, p);
}

static void Send_Req_TopRankingTag(void) {
    SetSendCommand((void *)send_work, 0x6851);
    SetSendCategory((void *)send_work, 1);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}



void Send_Req_TopRankingSuu(u8 arg0) {
    SetSendCommand((s32 *) send_work, 0x6852);
    SetSendCategory((s32 *) send_work, 1);
    SetSendData8(send_work, arg0);
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}

void Send_Req_TopRanking(u8 arg0, u16 arg1, u16 arg2) {
    SetSendCommand((s32 *)send_work, 0x6853);
    SetSendCategory((s32 *)send_work, 1);
    SetSendData8(send_work, arg0);
    SetSendData16(send_work, arg1);
    SetSendData16(send_work, arg2);
    SetSendCommandLen(send_work);
    Write_Socket((s32 *)send_work);
}

extern u8 invitation_page_suu;
extern u8 invitation_tag_buffer[];
void Acc_InvitationTag(void) {
    GetRecvData8(&invitation_page_suu, GetRecvDataString(invitation_tag_buffer + 0x40, GetRecvDataString((void *)invitation_tag_buffer, recv_work)));
}

void Acc_InvitationText(void) {
    s32 i;
    u8 *b;
    void *p;

    p = GetRecvData8(&invitation_button_suu, GetRecvDataString(invitation_text_buffer, recv_work));
    if (invitation_button_suu != 0) {
        if ((u8)invitation_button_suu >= 5) {
            invitation_button_suu = 5;
        }
        b = (u8 *)&invitation_button;
        for (i = 0; i < invitation_button_suu; i++) {
            p = GetRecvData8(b, p);
            b++;
        }
    }
}

static void Acc_Ans_InvitationAgree(void) {
    GetRecvDataString((void *)anser_string, (void *)recv_work);
}


#include "common.h"
#include "plw.h"
extern u8 recv_work[];
extern u8 free_request_num;
extern u8 invitation_button_string[];
extern u8 invitation_certify_string[];

static void Acc_InvitationButton(void) {
    GetRecvDataString((u8 *)invitation_certify_string + ((free_request_num - 1) * 0x300), GetRecvDataString((u8 *)invitation_button_string + ((free_request_num - 1) << 7), (s32 *) recv_work));
}

static void Send_Req_InvitationTag(void) {
    SetSendCommand((void *)send_work, 0x6810);
    SetSendCategory((void *)send_work, 1);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}


static void Send_Req_InvitationText(u8 arg0) {
    SetSendCommand((s32 *) send_work, 0x6811);
    SetSendCategory((s32 *) send_work, 1);
    SetSendData8(send_work, arg0);
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}


static s32 Send_Req_InvitationAgree(u8 arg0) {
    SetSendCommand((s32 *) send_work, 0x6812);
    SetSendCategory((s32 *) send_work, 1);
    SetSendData8(send_work, arg0);
    SetSendCommandLen(send_work);
    return Write_Socket((s32 *) send_work);
}


static void Send_Req_InvitationButton(u8 arg0) {
    SetSendCommand((s32 *) send_work, 0x6813);
    SetSendCategory((s32 *) send_work, 1);
    SetSendData8(send_work, arg0);
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}

extern M2C_UNK reguration_version_agree;
extern M2C_UNK reguration_version_now;
void Acc_RegurationHeader(void) {
    GetRecvDataString(&reguration_version_agree, GetRecvDataString(&reguration_version_now, recv_work));
}


#include "common.h"
#include "plw.h"
extern u8 reguration_text_buffer[];
extern u8 reguration_tag_buffer[];
extern u8 recv_work[];
static void Acc_RegurationText(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 & 0xFF;
    GetRecvDataString(reguration_text_buffer + (temp_s0 * 0x300), GetRecvDataString(reguration_tag_buffer + (temp_s0 << 7), (s32 *) recv_work));
}

static void Acc_RegurationFooter(void) {

}

static void Acc_Ans_RegurationAgree(void) {
    GetRecvDataString((void *)anser_string, (void *)recv_work);
}

static void Send_Req_RegurationHeader(void) {
    SetSendCommand((s32 *) send_work, 0x6820);
    SetSendCategory((s32 *) send_work, 1);
    SetSendStringData2(send_work, crule.p4, 4);
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}

extern M2C_UNK reguration_version_now;
static void Send_RegurationAgree(void) {
    SetSendCommand((s32 *) send_work, 0x6823);
    SetSendCategory((s32 *) send_work, 1);
    SetSendStringData2(send_work, &reguration_version_now, 4);
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}

extern u8 recv_work[];
extern M2C_UNK Read_pub_number;

static void Acc_PubInfomation(void) {
    GetRecvData8(&Read_pub_number, recv_work);
}

#include "common.h"
#include "plw.h"
typedef long long s64;
typedef unsigned long long u64;
/*
 * This header contains macros emitted by m2c in "valid syntax" mode,
 * which can be enabled by passing `--valid-syntax` on the command line.
 *
 * In this mode, unhandled types and expressions are emitted as macros so
 * that the output is compilable without human intervention.
 */

#ifndef M2C_MACROS_H
#define M2C_MACROS_H

/* Unknown types */
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;

/* Unknown field access, like `*(type_ptr) &expr->unk_offset` */
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

/* Bitwise (reinterpret) cast */
#define M2C_BITWISE(type, expr) ((type)(expr))

/* Unaligned reads */
#define M2C_LWL(expr) (expr)
#define M2C_FIRST3BYTES(expr) (expr)
#define M2C_UNALIGNED32(expr) (expr)

/* Unhandled instructions */
#define M2C_ERROR(desc) (0)
#define M2C_TRAP_IF(cond) (0)
#define M2C_BREAK() (0)
#define M2C_SYNC() (0)
#define M2C_DCACHE_CLEAN(addr) (0)
#define M2C_DCACHE_INVALIDATE(addr) (0)
#define M2C_DCACHE_CLEAN_INVALIDATE(addr) (0)
#define M2C_DCACHE_BLOCK_SETZERO(addr) (0)
#define M2C_DCACHE_BLOCK_SETZERO_LOCKED(addr) (0)
#define M2C_ICACHE_INVALIDATE(addr) (0)
#define M2C_PREFETCH(addr) (0)
#define M2C_PREFETCH_STORE(addr) (0)

#define GLUE_F64(a, b) (0.0)
#define MULT_HI(a, b) (0)
#define MULTU_HI(a, b) (0)
#define DMULT_HI(a, b) (0)
#define DMULTU_HI(a, b) (0)
#define CLZ(x) (0)
#define REVERSE_BITS(x) (0)
#define ROTATE_RIGHT(x, shift) (0)
#define ARM_RRX(x, carry) (0)
#define BSWAP32(x) (0)
#define BSWAP16(x) (0)
#define BSWAP16X2(x) (0)

/* Carry/overflow bits from partially-implemented instructions */
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)

/* Memcpy patterns */
#define M2C_MEMCPY_ALIGNED memcpy
#define M2C_MEMCPY_UNALIGNED memcpy
#define M2C_STRUCT_COPY memcpy

/* Sh2 control register loads/stores */
#define M2C_LOAD_SR() (0)
#define M2C_LOAD_GBR() (0)
#define M2C_LOAD_VBR() (0)
#define M2C_STORE_SR(a)
#define M2C_STORE_GBR(a)
#define M2C_STORE_VBR(a)

#define M2C_CMP_STR(a, b) (0)
#define M2C_TAS_B(a) (0)

#endif

extern s32 NET_PUB_PTR;
extern u8 recv_work[];

static void Acc_PubTextData(void) {
    GetRecvDataString((void *)(NET_PUB_PTR + 0xC00), (void *)recv_work);
}

M2C_UNK GetRecvData16();
extern s16 Disp_pub_timer;
static void Acc_PubTime();
static void Acc_PubTime(void) {
    GetRecvData16((M2C_UNK *)(&Disp_pub_timer),(u8 *)(recv_work));
}


extern NETPUB NetPub;
void Acc_PubGraphHeader(void);
void Acc_PubGraphHeader(void) {
    GetRecvData32(&NetPub.unk0, GetRecvData16(&NetPub.unk4, recv_work));
}

void Acc_PubGraphData(void);
void Acc_PubGraphData(void) {
    u16 sp1C;
    u16 sp1E;
    void *p;

    p = (void *)GetRecvData16(&sp1E, GetRecvData16(&sp1C, recv_work));
    NetPub.unk18 += sp1E;
    if (NetPub.unk18 <= 0x900) {
        GetRecvDataOption(NetPub.unk8, p, sp1E);
        NetPub.unk8 += sp1E;
    }
}


#include "common.h"
#include "plw.h"
extern u8 recv_work[];
extern NETPUB NetPub;

static void Acc_PubWallHeader(void) {
    GetRecvData32((s32 *)(&NetPub.unkC),(u8 *)(GetRecvData16((M2C_UNK *)(&NetPub.unk10),(u8 *)(recv_work))));
}

void Acc_PubWallData(void);
void Acc_PubWallData(void) {
    u16 sp1C;
    u16 sp1E;
    void *p;

    p = (void *)GetRecvData16(&sp1E, GetRecvData16(&sp1C, recv_work));
    NetPub.unk1C += sp1E;
    if (NetPub.unk1C <= 0x300) {
        GetRecvDataOption(NetPub.unk14, p, sp1E);
        NetPub.unk14 += sp1E;
    }
}

static void Send_Req_PubInfomation();
static void Send_Req_PubInfomation(void) {
    SetSendCommand((void *)send_work, 0x6830);
    SetSendCategory((void *)send_work, 1);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

static void Send_Req_PubTextData();
static void Send_Req_PubTextData(s32 arg0) {
    SetSendCommand((s32 *) send_work, 0x6831);
    SetSendCategory((s32 *) send_work, 1);
    SetSendData8(send_work, arg0 & 0xFF);
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}

static void Send_Req_PubTime();
static void Send_Req_PubTime(s32 arg0) {
    SetSendCommand((s32 *) send_work, 0x6832);
    SetSendCategory((s32 *) send_work, 1);
    SetSendData8(send_work, arg0 & 0xFF);
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}

static void Send_Req_PubGraphData();
static void Send_Req_PubGraphData(s32 arg0) {
    SetSendCommand((s32 *) send_work, 0x6833);
    SetSendCategory((s32 *) send_work, 1);
    SetSendData8(send_work, arg0 & 0xFF);
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}

static void Send_Req_PubWallData();
static void Send_Req_PubWallData(s32 arg0) {
    SetSendCommand((s32 *) send_work, 0x6835);
    SetSendCategory((s32 *) send_work, 1);
    SetSendData8(send_work, arg0 & 0xFF);
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}

static void Send_Req_TourEntry();
static void Send_Req_TourEntry(void) {
    SetSendCommand((void *)send_work, 0x7001);
    SetSendCategory((void *)send_work, 1);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

static void Send_Req_TrMyEntry();
static void Send_Req_TrMyEntry(void) {
    SetSendCommand((void *)send_work, 0x7002);
    SetSendCategory((void *)send_work, 1);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

static void Send_Req_FightTournament();
static void Send_Req_FightTournament(void) {
    SetSendCommand((void *)send_work, 0x7003);
    SetSendCategory((void *)send_work, 1);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

static void Send_Req_TrEndSignal();
static void Send_Req_TrEndSignal(void) {
    SetSendCommand((void *)send_work, 0x7005);
    SetSendCategory((void *)send_work, 1);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

extern u16 TOURNAMENT_NUMBER;
void Send_BattleResultTournament(void) {
    u8 res;

    if ((u16)WIN_CNT != 0) {
        res = 1;
    } else {
        res = 0;
    }
    SetSendCommand((void *)send_work, 0x7014);
    SetSendCategory((void *)send_work, 0x10);
    SetSendData8(send_work, res);
    SetSendData16(send_work, TOURNAMENT_NUMBER);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

static s32 Send_Req_TournamentStatus(void) {
    SetSendCommand((void *)send_work, 0x7006);
    SetSendCategory((void *)send_work, 1);
    SetSendCommandLen((void *)send_work);
    return Write_Socket((void *)send_work);
}

static void Send_Req_TrEntryJoin();
static void Send_Req_TrEntryJoin(void) {
    SetSendCommand((void *)send_work, 0x7007);
    SetSendCategory((void *)send_work, 1);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}



static void Send_Req_TrEntryList(u8 arg0) {
    SetSendCommand((s32 *) send_work, 0x7008);
    SetSendCategory((s32 *) send_work, 1);
    SetSendData8(send_work, arg0);
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}

static void Send_Req_TrBattleInfomation();
static void Send_Req_TrBattleInfomation(void) {
    SetSendCommand((void *)send_work, 0x700A);
    SetSendCategory((void *)send_work, 1);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}



static void Send_Req_TrInfomation(void) {
    SetSendCommand((s32 *) send_work, 0x700C);
    SetSendCategory((s32 *) send_work, 1);
    SetSendData8(send_work, 1);
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}

static void Send_Req_TrTitle();
static void Send_Req_TrTitle(void) {
    SetSendCommand((void *)send_work, 0x700D);
    SetSendCategory((void *)send_work, 1);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

static void Send_Req_TrGameRule();
static void Send_Req_TrGameRule(void) {
    SetSendCommand((void *)send_work, 0x700E);
    SetSendCategory((void *)send_work, 1);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}



static void Send_Req_TournamentBlock(u8 arg0) {
    SetSendCommand((s32 *) send_work, 0x700F);
    SetSendCategory((s32 *) send_work, 1);
    SetSendData8(send_work, arg0);
    SetSendCommandLen(send_work);
    Write_Socket((s32 *) send_work);
}

static void Send_Req_TrEntryTime();
static void Send_Req_TrEntryTime(void) {
    SetSendCommand((void *)send_work, 0x7010);
    SetSendCategory((void *)send_work, 1);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

static s32 Acc_TourEntry();
static s32 Acc_TourEntry(void) {
    u8 sp1F;

    GetRecvData8(&sp1F, recv_work);
    return sp1F;
}

extern u8 Tour_reentry_flag;
u8 Acc_TrEntryAgain(void);
u8 Acc_TrEntryAgain(void) {
    u8 *src = recv_work;
    memcpy(&Tour_reentry_flag, src, 1);
    return Tour_reentry_flag;
}

extern u8 MyEntryInfo[];
static void Acc_TrMyEntry();
static void Acc_TrMyEntry(void) {
    GetRecvData8(MyEntryInfo + 5, GetRecvData8(MyEntryInfo + 4, GetRecvData8(MyEntryInfo + 3, GetRecvData8(MyEntryInfo + 2, GetRecvData8(MyEntryInfo + 1, recv_work)))));
}

static s32 Acc_FightAnswerTour();
static s32 Acc_FightAnswerTour(void) {
    u8 sp1F;

    memcpy((s32 *) &sp1F, (s32 *) recv_work, 1);
    return sp1F;
}

extern u8 WinnersInfo[];
static u8 Acc_TrEndSignal();
static u8 Acc_TrEndSignal(void) {
    u8 sp1F;

    GetRecvData8(WinnersInfo + 0x22, GetRecvData8(WinnersInfo + 0x21, GetRecvData8(WinnersInfo + 2, GetRecvData8(WinnersInfo + 1, GetRecvData8(&sp1F, recv_work)))));
    return sp1F;
}

extern u8 Tournament_status;
static void Acc_TournamentStatus();
static void Acc_TournamentStatus(void) {
    Tournament_status = *recv_work;
}

extern u8 ENTRY_MAX;
extern u8 ENTRY_SUU;
extern s8 EntryPageMax;
void Acc_TourEntryJoin(void) {
    s32 suu;

    ENTRY_MAX = recv_work[0];
    suu = recv_work[1];
    if ((suu == 0) || (ENTRY_SUU < (u8)suu)) {
        ENTRY_SUU = suu;
    }
    EntryPageMax = (ENTRY_MAX - 1) / 8;
}


#include "common.h"
#include "plw.h"
extern u8 recv_work[];
extern u8 FirstEntryNo;
extern u8 EntryDispCount;
extern u8 EntryInfo[];
static void Acc_TrEntryList(s32 arg0) {
    u8 sp1F;
    s32 *temp_a1;
    s32 temp_a0;

    temp_a1 = (void *) (GetRecvData8(&sp1F, recv_work));
    if (FirstEntryNo == sp1F) {
        temp_a0 = (u8) EntryDispCount << 5;
        *(EntryInfo + 2 + temp_a0) = sp1F;
        GetRecvDataString(EntryInfo + ((u8) EntryDispCount << 5) + 0xE, GetRecvDataString(EntryInfo + temp_a0 + 6, temp_a1));
    }
}

typedef struct {
    u8 unk0;
    u8 block_no;
    u8 entry_no;
    u8 level;
    u8 win;
    u8 lose;
    char str1[8];
    char str2[18];
} TourBattleEntry;
typedef TourBattleEntry TourBattleBlock[8];
M2C_UNK Acc_TrBattleInfomation(void) {
    TourBattleEntry *entry;
    TourBattleEntry *dst;
    TourBattleEntry *dst2;
    TourBattleEntry *dst3;
    s32 i;
    s32 j;
    s32 blk;
    s32 k;
    s8 c;
    u8 max;
    u8 win;
    u8 lose;
    u8 level;

    memset((s32) (void *)BlockInfo2, 0, 0x200);
    memset((s32) (void *)BlockInfo3, 0, 0x100);
    GetRecvDataOption(TOURNAMENT_RESULT, recv_work + 2, 0x80);
    max = ENTRY_MAX;
    if (max <= 8) {
        max = 8;
    }
    k = 0;
    for (i = 0; i < max / 8; i++) {
        for (j = 0; j < 8; j++) {
            c = (s8)TOURNAMENT_RESULT[k];
            win = c & 0xF;
            lose = (c >> 7) & 1;
            entry = &((TourBattleBlock *)BlockInfo)[i][j];
            k++;
            if (win < 3) {
                level = 1;
            } else if (win < 6) {
                level = 2;
            } else {
                level = 3;
            }
            entry->win = win;
            entry->lose = lose;
            entry->level = level;
            if (level == 2) {
                blk = (entry->block_no - 1) / 8;
                dst = (TourBattleEntry *)(((entry->block_no - 1) & 7) * 0x20 + (BlockInfo2 + (blk << 8)));
                *dst = *entry;
                dst->win = win - 3;
            } else if (level == 3) {
                blk = (entry->block_no - 1) / 8;
                dst2 = (TourBattleEntry *)(((entry->block_no - 1) & 7) * 0x20 + (BlockInfo2 + (blk << 8)));
                *dst2 = *entry;
                dst2->win = win - 3;
                dst3 = &((TourBattleEntry *)BlockInfo3)[blk];
                *dst3 = *entry;
                dst3->win = win - 6;
            }
        }
    }
}

extern u8 TOURNAMENT_INFOMATION[];
void Acc_TrInfomation(void);
void Acc_TrInfomation(void) {
    u8 sp1F;

    GetRecvDataString((void *)TOURNAMENT_INFOMATION, GetRecvData8(&sp1F, recv_work));
}

static void Acc_TourTitle(void) {
    GetRecvDataString((void *)TOURNAMENT_TITLE, (void *)recv_work);
}

static void Acc_TrGameRule(void) {
    GetRecvDataString((void *)TOURNAMENT_GAME_RULE, (void *)recv_work);
}

typedef struct {
    u8 unk0;
    u8 block_no;
    u8 entry_no;
    u8 unk3[3];
    char str1[8];
    char str2[18];
} TourBlockEntry;
static void Acc_TournamentBlock(void);
static void Acc_TournamentBlock(void) {
    u8 block_no;
    void *ptr;
    s32 i;
    TourBlockEntry *entry;

    ptr = GetRecvData8(&block_no, recv_work);
    for (i = 0; i < 8; i++) {
        entry = (TourBlockEntry *)((i * 0x20) + (BlockInfo + ((block_no - 1) << 8)));
        entry->block_no = block_no;
        entry->entry_no = i + 1;
        ptr = (void *)GetRecvDataString(entry->str1, ptr);
        ptr = (void *)GetRecvDataString(entry->str2, ptr);
    }
}

extern s8 rest_entry_ctr;
extern u16 rest_entry_time;
static void Acc_TrEntryTime();
static void Acc_TrEntryTime(void) {
    u16 sp1E;

    GetRecvData16((s32 *) &sp1E, recv_work);
    if (sp1E != 0) {
        rest_entry_time = sp1E;
        rest_entry_ctr = 0x3C;
    }
}

extern u16 TOURNAMENT_NUMBER;
static void Acc_TrStartSignal();
static void Acc_TrStartSignal(void) {
    GetRecvData16(&TOURNAMENT_NUMBER, recv_work);
}

void Acc_TrEntryListAuto(s32 arg0) {
    u8 no;
    void *ptr;

    ptr = GetRecvData8(&no, recv_work);
    if ((no > EntryPageNo * 8) && (no < EntryPageNo * 8 + 9)) {
        EntryInfo[2 + (((no - 1) & 7) << 5)] = no;
        ptr = (void *) GetRecvDataString(EntryInfo + (((no - 1) & 7) << 5) + 6, ptr);
        GetRecvDataString(EntryInfo + (((no - 1) & 7) << 5) + 0xE, ptr);
    }
}

extern char anon_4770[];
extern s8 html_end_flag;
extern s8 *html_string_ptr;
extern volatile u8 tag_buffer[];
void Split_TagCode(void);
void Split_TagCode(void);
void Split_TagCode(void) {
    s8 *p;
    u16 n;
    u8 c;
    s32 is_zen;

    p = (s8 *) tag_buffer;
    memset((s32) (void *)tag_buffer, 0, 0x1E);
    n = 0;
    while (1) {
        if ((*p = *html_string_ptr) == '>') {
            break;
        }
        p++;
        html_string_ptr++;
        n++;
        if (n < 0x19) {
            c = *html_string_ptr;
            is_zen = (c >= 0x80 && c < 0xA0) || (c >= 0xE0 && c < 0x100);
            if (is_zen == 0) {
                continue;
            }
        }
        memset((s32) (void *)tag_buffer, 0, 0x1E);
        strcpy((void *)tag_buffer, anon_4770);
        html_end_flag = 2;
        return;
    }
    html_string_ptr++;
}

typedef struct {
    s8 *str;
    s32 flags;
    u8 color;
    u8 size;
    u8 lf;
    u8 len;
} HTML_DISP;
extern HTML_DISP *dp;
extern char *check_tag_table__4776[10];
extern u8 html_tag_flag;
s32 strstr(void *, void *);
void Analysis_TagCode(void);
void Analysis_TagCode(void);
void Analysis_TagCode(void) {
    s8 work[8];
    s32 i;
    s8 c;

    for (i = 0; i < 10; i++) {
        if (strstr((void *)tag_buffer, check_tag_table__4776[i]) != 0) {
            break;
        }
    }
    switch (i) {
    case 1:
        dp->flags |= 1;
        break;
    case 4:
        dp->flags |= 8;
        break;
    case 5:
        dp->flags |= 0x10;
        break;
    case 6:
        dp->flags |= 0x20;
        break;
    case 7:
        dp->flags |= 0x40;
        break;
    case 8:
        dp->flags |= 0x80;
        break;
    case 2:
        dp->flags |= 2;
        dp->size = (s8)tag_buffer[5] - '0';
        if (dp->size > 10) {
            dp->size = 5;
        }
        break;
    case 3:
        memset(work, 0, 8);
        dp->flags |= 4;
        c = (s8)tag_buffer[6];
        if (c >= '0' && c <= '9') {
            dp->color = c - '0';
        } else if (c >= 'a' && c <= 'f') {
            dp->color = c - ('a' - 10);
        } else {
            dp->color = c - ('A' - 10);
        }
        if (dp->color > 0xF) {
            dp->color = 7;
        }
        break;
    case 9:
        dp->flags |= 0x100;
        dp->lf = (s8)tag_buffer[3] - '0';
        if (dp->lf > 9) {
            dp->lf = 9;
        }
        break;
    case 0:
        break;
    }
    html_tag_flag = i;
}

void Split_TagCode(void);
void Analysis_TagCode(void);

extern s8 *html_string_ptr;
void check_halfcode(void);
void check_halfcode(void) {
    s32 is_zen;
    u8 c;

    if (*html_string_ptr != '\\' && *html_string_ptr == '<') {
        while (1) {
            c = *html_string_ptr;
            is_zen = (c >= 0x80 && c < 0xA0) || (c >= 0xE0 && c < 0x100);
            if (is_zen == 0 && c == '<') {
                html_string_ptr++;
                Split_TagCode();
                Analysis_TagCode();
                if ((dp->flags & 0x188) != 0) {
                    return;
                }
            } else {
                break;
            }
        }
    }
}

extern HTML_DISP *dp;
extern HTML_DISP *dp_before;
extern HTML_DISP display_buffer[50];
extern u8 html_tag_flag;
extern u16 html_line_len;
void Analysis_StringData(void);
void Analysis_StringData(void) {
    u8 n;
    u8 c;
    s32 is_zen;

    memset(display_buffer, 0, 0x258);
    dp_before = dp = display_buffer;
    html_line_len = 0;
    html_tag_flag = 0;
    n = 0;
    while (1) {
        if (n > 0x1E) {
            html_end_flag = 1;
            return;
        }
        c = *html_string_ptr;
        is_zen = (c >= 0x80 && c < 0xA0) || (c >= 0xE0 && c < 0x100);
        if (is_zen == 0) {
            if (*html_string_ptr == 0) {
                html_end_flag = 1;
                return;
            }
            html_tag_flag = 0;
            check_halfcode();
            if (html_tag_flag == 0) {
                html_line_len++;
                if (*html_string_ptr == '\\') {
                    html_string_ptr++;
                    dp->flags = 1;
                    dp->str = html_string_ptr;
                    dp->len = 1;
                    dp_before = dp;
                    dp++;
                    n++;
                } else {
                    html_string_ptr++;
                    dp_before->len++;
                }
            } else if (html_tag_flag == 4 || (u32)(html_tag_flag - 8) < 2) {
                if ((u8) html_end_flag != 2 && html_tag_flag == 8) {
                    html_end_flag = 1;
                }
                return;
            } else {
                if (*html_string_ptr == '\\') {
                    html_string_ptr++;
                    dp->len = 1;
                    html_line_len++;
                } else {
                    dp->len = 0;
                }
                dp->str = html_string_ptr;
                dp_before = dp;
                dp++;
                n++;
            }
        } else {
            html_string_ptr += 2;
            dp_before->len += 2;
            html_line_len += 2;
        }
    }
}

extern s32 html_size;
extern f32 html_x;
extern f32 html_y;
extern f32 html_z;
extern f32 html_default_x;
extern s8 html_layout;
extern u8 color_tbl__4906[16];
extern f32 font_size_tbl__4907[11];
extern u8 disp_buffer[0x300];
extern f32 x_pos;
extern u32 tag_flag;
void Display_StringData(void);
void Display_StringData(void);
void Display_StringData(void) {
    s32 i;
    s32 j;
    f32 w;

    if ((u8) html_end_flag == 2) {
        return;
    }
    dp = display_buffer;
    for (i = 0; i < 30; i++, dp++) {
        if (dp->len == 0 && dp->flags == 0) {
            break;
        }
        tag_flag = dp->flags;
        for (j = 0; j < 16; j++) {
            if (tag_flag & 1) {
                tag_flag >>= 1;
                switch (j + 1) {
                case 1:
                    switch ((u8) html_layout) {
                    case 5:
                        x_pos = 0x12 - html_line_len / 2;
                        html_x = html_default_x + 24.0f * x_pos * (font_size_tbl__4907[html_size] / 2.0f);
                        break;
                    case 6:
                        html_x = html_default_x;
                        break;
                    case 7:
                        x_pos = 0x24 - html_line_len;
                        html_x = html_default_x + 24.0f * x_pos * (font_size_tbl__4907[html_size] / 2.0f);
                        break;
                    }
                    break;
                case 4:
                    html_x = html_default_x;
                    html_y += 24.0f * font_size_tbl__4907[html_size];
                    break;
                case 5:
                    html_layout = 5;
                    x_pos = 0x12 - html_line_len / 2;
                    html_x = html_default_x + 24.0f * x_pos * (font_size_tbl__4907[html_size] / 2.0f);
                    break;
                case 6:
                    html_layout = 6;
                    html_x = html_default_x;
                    break;
                case 7:
                    html_layout = 7;
                    x_pos = 0x24 - html_line_len;
                    html_x = html_default_x + 24.0f * x_pos * (font_size_tbl__4907[html_size] / 2.0f);
                    break;
                case 8:
                    return;
                case 2:
                    html_size = dp->size;
                    break;
                case 3:
                    nfSetColor(color_tbl__4906[dp->color]);
                    break;
                case 9:
                    html_x = html_default_x;
                    html_y += (u32) dp->lf * (24.0f * font_size_tbl__4907[html_size]);
                    break;
                case 0:
                    break;
                }
            } else {
                tag_flag >>= 1;
                if (tag_flag == 0) {
                    break;
                }
            }
        }
        if (dp->len != 0 && dp->str != 0) {
            memset(disp_buffer, 0, 0x300);
            memcpy(disp_buffer, (u8 *) dp->str, dp->len);
            disp_buffer[dp->len] = 0;
            nfSetScale(font_size_tbl__4907[html_size], font_size_tbl__4907[html_size]);
            nfDisp(html_x, html_y, html_z, (char *) disp_buffer);
            w = 24.0f * (font_size_tbl__4907[html_size] / 2.0f);
            html_x += (u32) dp->len * w;
        }
    }
}

extern s32 html_size;
extern f32 html_x;
extern f32 html_y;
extern f32 html_z;
extern f32 html_default_x;
extern f32 html_default_y;
extern s8 html_layout;
extern s32 html_color;
extern s32 loop_ctr;
void nwDispStr_Html(f32 x, f32 y, f32 z, s8 *str);
void nwDispStr_Html(f32 x, f32 y, f32 z, s8 *str);
void nwDispStr_Html(f32 x, f32 y, f32 z, s8 *str) {
    u8 c;
    s32 is_zen;

    c = *str;
    is_zen = (c >= 0x80 && c < 0xA0) || (c >= 0xE0 && c < 0x100);
    if (is_zen == 0) {
        html_string_ptr = str;
        html_default_x = html_x = x;
        html_default_y = html_y = y;
        html_z = z;
        html_size = 5;
        html_color = 0;
        html_layout = 6;
        html_end_flag = 0;
        nfSetColor(0);
        nfSetScale(1.0f, 1.0f);
        for (loop_ctr = 0; loop_ctr < 0xD; loop_ctr++) {
            Analysis_StringData();
            Display_StringData();
            if ((u8) html_end_flag != 0) {
                break;
            }
        }
        nfSetScale(1.0f, 1.0f);
    }
}

void nwChange_Html2CmString(s32 no);
void nwChange_Html2CmString(s32 no) {
    s32 i;
    u8 *out;
    HTML_DISP *d;
    s32 j;
    u8 c;
    s32 is_zen;

    html_color = 8;
    html_size = 5;
    html_string_ptr = (s8 *)(NET_PUB_PTR + 0xC00);
    html_end_flag = 0;
    Analysis_StringData();
    if ((u8) html_end_flag == 2) {
        return;
    }
    d = display_buffer;
    out = (u8 *)(NET_PUB_PTR + no * 0x300 + 0x1000);
    for (i = 0; i < 50; i++, d++) {
        for (j = 0; j < 16; j++) {
            if (((u32) d->flags >> j) & 1) {
                switch (j + 1) {
                case 1:
                    break;
                case 8:
                    return;
                case 3:
                    html_color = d->color + 1;
                    break;
                }
            }
        }
        if (d->len != 0 && d->str != 0) {
            while (d->len != 0) {
                out[0] = html_color;
                c = (u8)*d->str;
                is_zen = (c >= 0x80 && c < 0xA0) || (c >= 0xE0 && c < 0x100);
                if (!is_zen) {
                    out[1] = *d->str++;
                    out += 2;
                    d->len -= 1;
                } else {
                    out[1] = *d->str++;
                    out[2] = *d->str++;
                    out += 3;
                    d->len -= 2;
                }
            }
        }
    }
}

M2C_UNK net_rule_set(u8 *);
extern u8 VS_GAME_PARAM[];
void CS_Network_init();
void CS_Network_init(void) {
    get_net_vsconf((void *)VS_GAME_PARAM);
    net_rule_set(BATTLE_DATA);
}

M2C_UNK nwInit_UserProfile();
extern s8 DialType;
extern u8 Friend_data[];
extern M2C_UNK GAISENTelNo;
extern s32 VersionNo;
extern s8 outline_flag;
extern u8 reguration_read_num;
extern u8 reguration_tag_buffer[];
extern u8 reguration_text_buffer[];
void nwInit_WorkReset();
void nwInit_WorkReset(void) {
    nwInit_UserProfile();
    reguration_read_num = 0;
    memset((s32) (void *)reguration_tag_buffer, 0, 0x500);
    memset((s32) (void *)reguration_text_buffer, 0, 0x1E00);
    memset((s32) &GAISENTelNo, 0, 5);
    DialType = 0;
    outline_flag = 0;
    memset((s32) (void *)Friend_data, 0, 0x640);
    memset((s32) &game_version_now, 0, 8);
    strcpy(&game_version_now, VersionNo);
}

extern s8 kbd[8];
extern s8 net_cut_r_no;
void nwInit_WorkSoftReset();
void nwInit_WorkSoftReset(void) {
    net_cut_r_no = 0;
    kbd[2] = 0;
}

extern u8 net_char_change;
M2C_UNK data_init_1line();
M2C_UNK net_char_load(M2C_UNK);
extern s16 Disp_pub_timer;
extern s8 PUB_R_No_0;
extern u8 publicity_req_timer;

void nwReload_LobbyChar(s32 arg0) {
    net_char_change = 0;
    Dcon_Work_Init();
    net_char_load(1);
    data_init_1line();
    if (arg0 != 0) {
        PUB_R_No_0 = 0xA;
        Disp_pub_timer = 0x3C;
        publicity_req_timer = 0x3C;
    }
}
