#include "common.h"
#include "plw.h"
#include "m2c.h"
extern s8 Shot_ptr;
void lobby_act_01_00();
void GetAnserString();
extern u8 TOURNAMENT_GAME_RULE[];
void Acc_TrGameRule();
extern u8 TOURNAMENT_TITLE[];
void Acc_TourTitle();
extern u8 warning_message[];
void Acc_ShotDown();
void Acc_RoomRemove();
void Acc_PlazaRemove();
extern u8 YouTelNo[];
void Acc_MatchingTelNumber();
void Acc_LobbyRemove();
extern u8 BATTLE_CODE[];
void Acc_BattleCode();
void Acc_Ans_RegurationAgree();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK GetRecvDataString(M2C_UNK *, M2C_UNK *);
extern u8 anser_string[];
extern u8 recv_work[];
void Acc_Ans_InvitationAgree();
extern s8 recv_header[];
s8 Check_RequestResult();
extern s8 COM_R_No_Disconnect;
extern s8 COM_R_No_Logout;
void tk_logout_init();
s32 Send_Req_InvitationAgree();
extern s8 COM_R_No_3;
void nwReq_InvitationRequest();
void lobby_act_18_01();
s32 chat_msg_clean();
extern u8 COM_R_No_2;
void lobby_act_11_00();
void *GetRecvData8();
extern s8 VS_USER_FAIL;
void Acc_VsUserLost();
void Acc_RegurationFooter();

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_00_00);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_00_01);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_00_02);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_00_03);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_00_04);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_00_05);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_00_06);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_00_07);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_00_08);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_00_09);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_00_10);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_21_00);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_21_01);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_21_02);

M2C_UNK lobby_act_21_00();
extern s8 lobby_cursor[8];
void lobby_act_21_03();
void lobby_act_21_03(void) {
    lobby_cursor[2] = 0;
    lobby_cursor[1] = 0;
    lobby_cursor[0] = 0;
    lobby_act_21_00();
}

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_22_00);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_22_01);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_23_00);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_23_01);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_23_02);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_24_00);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_24_01);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_24_02);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_25_00);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_25_01);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_25_02);

INCLUDE_ASM("asm/nonmatchings/lobby", nwReq_TopRankingSuu);

INCLUDE_ASM("asm/nonmatchings/lobby", nwReq_TopRankingData);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_25_03);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_26_00);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_26_01);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_26_02);

INCLUDE_ASM("asm/nonmatchings/lobby", nwReq_DownLoadData);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_26_03);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_27_00);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_27_01);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_27_02);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_28_00);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_28_01);

INCLUDE_ASM("asm/nonmatchings/lobby", nwReq_InvitationText);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_28_02);

void nwReq_InvitationRequest(void) {
    COM_R_No_2 = 3;
    COM_R_No_3 = 0;
    Send_Req_InvitationAgree();
}

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_28_03);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_13_00);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_13_01);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_13_02);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_13_03);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_13_04);

M2C_UNK lobby_act_13_00();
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

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_01_01);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_01_02);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_01_03);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_01_04);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_01_05);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_01_06);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_02_00);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_02_01);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_02_02);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_02_03);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_02_04);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_02_05);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_02_06);

void lobby_act_11_00(void) {
    COM_R_No_2 += 1;
    chat_msg_clean();
}

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_11_01);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_11_02);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_11_03);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_11_04);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_11_05);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_11_06);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_03_00);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_03_01);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_03_02);

INCLUDE_ASM("asm/nonmatchings/lobby", Hall_search_request);

INCLUDE_ASM("asm/nonmatchings/lobby", Koso_message_request);

INCLUDE_ASM("asm/nonmatchings/lobby", Request_UserSite);

INCLUDE_ASM("asm/nonmatchings/lobby", Reqest_SiteMovement);

INCLUDE_ASM("asm/nonmatchings/lobby", Move_PreferenceRoom);

INCLUDE_ASM("asm/nonmatchings/lobby", Return_BattleApplyMode);

INCLUDE_ASM("asm/nonmatchings/lobby", Hall_search_return);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_04_00);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_04_01);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_04_02);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_04_03);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_04_04);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_04_05);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_05_00);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_05_01);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_05_02);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_05_03);

INCLUDE_ASM("asm/nonmatchings/lobby", To_ReadyBattle);

extern void (*lobby_act_16_jmp__1525[])();
void lobby_act_16();
void lobby_act_16(void) {
    lobby_act_16_jmp__1525[COM_R_No_2]();
}

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_16_00);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_16_01);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_16_02);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_16_03);

INCLUDE_ASM("asm/nonmatchings/lobby", Check_CallSign);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_10_00);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_10_01);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_10_02);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_10_03);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_10x_00);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_10x_01);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_10x_02);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_10x_03);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_10x_04);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_10x_05);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_10x_06);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_10xx_00);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_10xx_01);

extern u8 message_black_list[];
extern u8 search_black_list[];
void tk_blacklist_init();
void tk_blacklist_init(void) {
    memset((s32) (void *)message_black_list, 0, 0x3C0);
    memset((s32) (void *)search_black_list, 0, 0x3C0);
}

INCLUDE_ASM("asm/nonmatchings/lobby", tk_blacklist_check);

s32 tk_blacklist_add();
s32 tk_blacklist_add(u8 *arg0, s32 arg1) {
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

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_08_00);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_08_01);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_08_02);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_09_00);

void tk_logout_init(void) {
    COM_R_No_Logout = 0;
    COM_R_No_Disconnect = 0;
}

INCLUDE_ASM("asm/nonmatchings/lobby", tk_logout);

INCLUDE_ASM("asm/nonmatchings/lobby", To_TopPage);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_09_01);

INCLUDE_ASM("asm/nonmatchings/lobby", To_JunleTopPage);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_09_02);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_09);

INCLUDE_ASM("asm/nonmatchings/lobby", To_VsUserLost);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_14_00);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_14_01);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_14_02);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_14_03);

INCLUDE_ASM("asm/nonmatchings/lobby", To_DirectConnect);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_15);

INCLUDE_ASM("asm/nonmatchings/lobby", DispTourEntranceString);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_17_00);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_17_01);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_17_02);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_17_03);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_17_04);

INCLUDE_ASM("asm/nonmatchings/lobby", To_TournamentExit);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_17_05);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_17_06);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_17_07);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_17_08);

INCLUDE_ASM("asm/nonmatchings/lobby", To_TournamentFailure);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_17_09);

INCLUDE_ASM("asm/nonmatchings/lobby", To_TournamentClose);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_17_10);

INCLUDE_ASM("asm/nonmatchings/lobby", DispTourLobbyString);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_18_00);

void lobby_act_18_01(void) {
    COM_R_No_2 = 2;
}

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_18_02);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_18_03);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_18_04);

INCLUDE_ASM("asm/nonmatchings/lobby", To_TournamentStart);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_18_05);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_18_06);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_18_07);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_18_08);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_18_09);

INCLUDE_ASM("asm/nonmatchings/lobby", To_tournament_reentry);

INCLUDE_ASM("asm/nonmatchings/lobby", DispTourLobbyString2);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_19_00);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_19_01);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_19_02);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_19_03);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_19_04);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_19_05);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_19_06);

s32 Send_Req_TournamentStatus();
extern s8 COM_R_No_1;
extern u8 RoomErrorFlag;
void To_TournamentExit2();
void To_TournamentExit2(void) {
    COM_R_No_1 = 0x13;
    RoomErrorFlag = COM_R_No_2;
    COM_R_No_2 = 7;
    COM_R_No_3 = 0;
    Send_Req_TournamentStatus();
}

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_19_07);

INCLUDE_ASM("asm/nonmatchings/lobby", DispGalleryString);

INCLUDE_ASM("asm/nonmatchings/lobby", To_TournamentGallery);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_20_00);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_20_01);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_20_02);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_20_03);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_20_04);

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_20_05);

INCLUDE_ASM("asm/nonmatchings/lobby", Ck_key_gallery);

INCLUDE_ASM("asm/nonmatchings/lobby", Ck_key_tour_schedule);

INCLUDE_ASM("asm/nonmatchings/lobby", Ck_key_tour_chat);

INCLUDE_ASM("asm/nonmatchings/lobby", Set_DispEntryPtr);

INCLUDE_ASM("asm/nonmatchings/lobby", Tournament_page_sub);

INCLUDE_ASM("asm/nonmatchings/lobby", Block2LevelBlock);

INCLUDE_ASM("asm/nonmatchings/lobby", GetMaxLevel);

INCLUDE_ASM("asm/nonmatchings/lobby", GetMaxBlockNumber);

INCLUDE_ASM("asm/nonmatchings/lobby", GetMaxLine);

extern void (*lobby_act_00_jmp__3345[])();
void lobby_act_00();
void lobby_act_00(void) {
    lobby_act_00_jmp__3345[COM_R_No_2]();
}

extern void (*lobby_act_01_jmp__3350[])();
void lobby_act_01();
void lobby_act_01(void) {
    lobby_act_01_jmp__3350[COM_R_No_2]();
}

extern void (*lobby_act_02_jmp__3355[])();
void lobby_act_02();
void lobby_act_02(void) {
    lobby_act_02_jmp__3355[COM_R_No_2]();
}

extern void (*lobby_act_03_jmp__3360[])();
void lobby_act_03();
void lobby_act_03(void) {
    lobby_act_03_jmp__3360[COM_R_No_2]();
}

extern void (*lobby_act_04_jmp__3365[])();
void lobby_act_04();
void lobby_act_04(void) {
    lobby_act_04_jmp__3365[COM_R_No_2]();
}

extern void (*lobby_act_05_jmp__3370[])();
void lobby_act_05();
void lobby_act_05(void) {
    lobby_act_05_jmp__3370[COM_R_No_2]();
}

extern void (*lobby_act_06_jmp__3375[])();
void lobby_act_06();
void lobby_act_06(void) {
    lobby_act_06_jmp__3375[COM_R_No_2]();
}

extern void (*lobby_act_07_jmp__3380[])();
void lobby_act_07();
void lobby_act_07(void) {
    lobby_act_07_jmp__3380[COM_R_No_2]();
}

extern void (*lobby_act_08_jmp__3385[])();
void lobby_act_08();
void lobby_act_08(void) {
    lobby_act_08_jmp__3385[COM_R_No_2]();
}

extern void (*lobby_act_11_jmp__3390[])();
void lobby_act_11();
void lobby_act_11(void) {
    lobby_act_11_jmp__3390[COM_R_No_2]();
}

extern void (*lobby_act_13_jmp__3395[])();
void lobby_act_13();
void lobby_act_13(void) {
    lobby_act_13_jmp__3395[COM_R_No_2]();
}

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_14);

extern void (*lobby_act_17_jmp__3405[])();
void lobby_act_17();
void lobby_act_17(void) {
    lobby_act_17_jmp__3405[COM_R_No_2]();
}

extern void (*lobby_act_18_jmp__3410[])();
void lobby_act_18();
void lobby_act_18(void) {
    lobby_act_18_jmp__3410[COM_R_No_2]();
}

extern void (*lobby_act_19_jmp__3415[])();
void lobby_act_19();
void lobby_act_19(void) {
    lobby_act_19_jmp__3415[COM_R_No_2]();
}

extern void (*lobby_act_20_jmp__3420[])();
void lobby_act_20();
void lobby_act_20(void) {
    lobby_act_20_jmp__3420[COM_R_No_2]();
}

extern void (*lobby_act_21_jmp__3425[])();
void lobby_act_21();
void lobby_act_21(void) {
    lobby_act_21_jmp__3425[COM_R_No_2]();
}

extern void (*lobby_act_22_jmp__3430[2])();
void lobby_act_22();
void lobby_act_22(void) {
    lobby_act_22_jmp__3430[COM_R_No_2]();
}

extern void (*lobby_act_23_jmp__3435[])();
void lobby_act_23();
void lobby_act_23(void) {
    lobby_act_23_jmp__3435[COM_R_No_2]();
}

extern void (*lobby_act_24_jmp__3440[])();
void lobby_act_24();
void lobby_act_24(void) {
    lobby_act_24_jmp__3440[COM_R_No_2]();
}

extern void (*lobby_act_25_jmp__3445[])();
void lobby_act_25();
void lobby_act_25(void) {
    lobby_act_25_jmp__3445[COM_R_No_2]();
}

extern void (*lobby_act_26_jmp__3450[])();
void lobby_act_26();
void lobby_act_26(void) {
    lobby_act_26_jmp__3450[COM_R_No_2]();
}

extern void (*lobby_act_27_jmp__3455[])();
void lobby_act_27();
void lobby_act_27(void) {
    lobby_act_27_jmp__3455[COM_R_No_2]();
}

extern void (*lobby_act_28_jmp__3460[])();
void lobby_act_28();
void lobby_act_28(void) {
    lobby_act_28_jmp__3460[COM_R_No_2]();
}

INCLUDE_ASM("asm/nonmatchings/lobby", lobby_act_search);

INCLUDE_ASM("asm/nonmatchings/lobby", internet_lobby_act);

INCLUDE_ASM("asm/nonmatchings/lobby", To_ErrorLogOut);

INCLUDE_ASM("asm/nonmatchings/lobby", Set_ErrorDialog);

INCLUDE_ASM("asm/nonmatchings/lobby", task_bar_sub_return_game);

INCLUDE_ASM("asm/nonmatchings/lobby", Task_bar_ck);

INCLUDE_ASM("asm/nonmatchings/lobby", edit_chat_msg);

INCLUDE_ASM("asm/nonmatchings/lobby", read_publicity_data);

INCLUDE_ASM("asm/nonmatchings/lobby", send_publicity_data);

void *GetRecvData8(u8 *arg0, u8 *arg1) {
    *arg0 = *arg1;
    return arg1 + 1;
}

INCLUDE_ASM("asm/nonmatchings/lobby", GetRecvData16);

s32 GetRecvData32(s32 *arg0, u8 *arg1) {
    M2C_FIELD(arg0, u8 *, 3) = (u8) M2C_FIELD(arg1, u8 *, 0);
    M2C_FIELD(arg0, u8 *, 2) = (u8) M2C_FIELD(arg1, u8 *, 1);
    M2C_FIELD(arg0, u8 *, 1) = (u8) M2C_FIELD(arg1, u8 *, 2);
    M2C_FIELD(arg0, u8 *, 0) = (u8) M2C_FIELD(arg1, u8 *, 3);
    return (s32) (arg1 + 4);
}

INCLUDE_ASM("asm/nonmatchings/lobby", GetRecvDataString);

INCLUDE_ASM("asm/nonmatchings/lobby", GetRecvDataOption);

INCLUDE_ASM("asm/nonmatchings/lobby", GetRecvDataOption2);

s8 Check_RequestResult(void) {
    return recv_header[8];
}

void GetAnserString(void) {
    GetRecvDataString((void *)anser_string, (void *)recv_work);
}

INCLUDE_ASM("asm/nonmatchings/lobby", Check_RecvData);

INCLUDE_ASM("asm/nonmatchings/lobby", recv_three_data);

INCLUDE_ASM("asm/nonmatchings/lobby", search_data_get);

INCLUDE_ASM("asm/nonmatchings/lobby", recv_data_lost);

INCLUDE_ASM("asm/nonmatchings/lobby", Scrap_RecvData);

INCLUDE_ASM("asm/nonmatchings/lobby", SetSendCommand);

INCLUDE_ASM("asm/nonmatchings/lobby", SetSendCategory);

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
void SetSendCommandLen();
void SetSendCommandLen(void *arg0) {
    M2C_FIELD(arg0, s8 *, 8) = (s8) ((s32) M2C_FIELD(arg0, u16 *, 2) >> 8);
    M2C_FIELD(arg0, u8 *, 9) = (u8) M2C_FIELD(arg0, u16 *, 2);
}

INCLUDE_ASM("asm/nonmatchings/lobby", SetSendData8);

INCLUDE_ASM("asm/nonmatchings/lobby", SetSendData16);

INCLUDE_ASM("asm/nonmatchings/lobby", SetSendData32);

INCLUDE_ASM("asm/nonmatchings/lobby", SetSendStringData);

INCLUDE_ASM("asm/nonmatchings/lobby", SetSendStringData2);

INCLUDE_ASM("asm/nonmatchings/lobby", Write_Socket);

INCLUDE_ASM("asm/nonmatchings/lobby", Encode);

M2C_UNK SetSendCategory(M2C_UNK *, M2C_UNK);
M2C_UNK SetSendCommand(M2C_UNK *, M2C_UNK);
M2C_UNK Write_Socket(M2C_UNK *);
extern u8 send_work[];
void Send_LineCheck();
void Send_LineCheck(void) {
    SetSendCommand((void *)send_work, 0x6001);
    SetSendCategory((void *)send_work, 2);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

void Send_LogOut();
void Send_LogOut(void) {
    SetSendCommand((void *)send_work, 0x6002);
    SetSendCategory((void *)send_work, 0x10);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

void Acc_ShotDown(void) {
    GetRecvDataString((void *)warning_message, (void *)recv_work);
}

void Acc_VsUserLost(void) {
    VS_USER_FAIL = 1;
}

M2C_UNK SetSendCategory(M2C_UNK *, M2C_UNK);
M2C_UNK SetSendCommand(M2C_UNK *, M2C_UNK);
M2C_UNK Write_Socket(M2C_UNK *);
extern u8 send_work[];
void Send_Ans_ConnectionId();
void Send_Ans_ConnectionId(void) {
    SetSendCommand((void *)send_work, 0x6101);
    SetSendCategory((void *)send_work, 2);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

INCLUDE_ASM("asm/nonmatchings/lobby", Acc_WarningMessage);

void Send_Ans_WarningMessage();
void Send_Ans_WarningMessage(void) {
    SetSendCommand((void *)send_work, 0x6103);
    SetSendCategory((void *)send_work, 2);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

INCLUDE_ASM("asm/nonmatchings/lobby", Send_LoginType);

INCLUDE_ASM("asm/nonmatchings/lobby", Acc_UserHandle);

INCLUDE_ASM("asm/nonmatchings/lobby", Acc_UserRegistResult);

INCLUDE_ASM("asm/nonmatchings/lobby", Send_UserHandle);

INCLUDE_ASM("asm/nonmatchings/lobby", Send_StartLogin);

INCLUDE_ASM("asm/nonmatchings/lobby", Send_PlatformCode);

INCLUDE_ASM("asm/nonmatchings/lobby", Send_CountryCode);

INCLUDE_ASM("asm/nonmatchings/lobby", Send_GameCode);

INCLUDE_ASM("asm/nonmatchings/lobby", Send_GameVersion);

INCLUDE_ASM("asm/nonmatchings/lobby", Send_BattleResult);

INCLUDE_ASM("asm/nonmatchings/lobby", Send_ReplayHeader);

INCLUDE_ASM("asm/nonmatchings/lobby", Send_ReplayData);

void Send_ReplayFooter();
void Send_ReplayFooter(void) {
    SetSendCommand((void *)send_work, 0x6123);
    SetSendCategory((void *)send_work, 0x10);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

INCLUDE_ASM("asm/nonmatchings/lobby", Send_ReplayPing);

void Send_EncodeStart();
void Send_EncodeStart(void) {
    SetSendCommand((void *)send_work, 0x613A);
    SetSendCategory((void *)send_work, 0x10);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

INCLUDE_ASM("asm/nonmatchings/lobby", Send_UserTelephone);

INCLUDE_ASM("asm/nonmatchings/lobby", Send_UserName);

INCLUDE_ASM("asm/nonmatchings/lobby", Send_UserAddress);

INCLUDE_ASM("asm/nonmatchings/lobby", Send_UserCallNumber);

INCLUDE_ASM("asm/nonmatchings/lobby", Send_UserAge);

INCLUDE_ASM("asm/nonmatchings/lobby", Send_UserMailAddress);

INCLUDE_ASM("asm/nonmatchings/lobby", Send_UserDirectMail);

INCLUDE_ASM("asm/nonmatchings/lobby", Send_UserWork);

void Send_EndUserRegist();
void Send_EndUserRegist(void) {
    SetSendCommand((void *)send_work, 0x6139);
    SetSendCategory((void *)send_work, 2);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

M2C_UNK GetRecvData32(M2C_UNK *, u8 *);
extern M2C_UNK USER_MONEY;
void Acc_KDDICharges();
void Acc_KDDICharges(void) {
    GetRecvData32(&USER_MONEY, recv_work);
}

INCLUDE_ASM("asm/nonmatchings/lobby", Acc_RankRanking);

INCLUDE_ASM("asm/nonmatchings/lobby", Acc_WinLose);

void Send_StartLobby();
void Send_StartLobby(void) {
    SetSendCommand((void *)send_work, 0x6141);
    SetSendCategory((void *)send_work, 0x10);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

void Send_Req_KDDICharges();
void Send_Req_KDDICharges(void) {
    SetSendCommand((void *)send_work, 0x6142);
    SetSendCategory((void *)send_work, 1);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

INCLUDE_ASM("asm/nonmatchings/lobby", Send_GameParamater);

INCLUDE_ASM("asm/nonmatchings/lobby", Send_Req_RankRanking);

INCLUDE_ASM("asm/nonmatchings/lobby", Send_Req_WinLose);

INCLUDE_ASM("asm/nonmatchings/lobby", Send_DeviceData);

INCLUDE_ASM("asm/nonmatchings/lobby", Unit2ClientUnit);

INCLUDE_ASM("asm/nonmatchings/lobby", Acc_PlazaJoin);

void Acc_PlazaRemove(void) {
    GetRecvDataString((void *)anser_string, (void *)recv_work);
}

INCLUDE_ASM("asm/nonmatchings/lobby", Acc_SiteMovement);

INCLUDE_ASM("asm/nonmatchings/lobby", Send_Req_PlazaJoin);

INCLUDE_ASM("asm/nonmatchings/lobby", Send_Req_PlazaEntry);

void Send_Req_GoToTop();
void Send_Req_GoToTop(void) {
    SetSendCommand((void *)send_work, 0x6208);
    SetSendCategory((void *)send_work, 1);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

INCLUDE_ASM("asm/nonmatchings/lobby", Send_Req_SiteMovement);

INCLUDE_ASM("asm/nonmatchings/lobby", Acc_LobbyJoin);

INCLUDE_ASM("asm/nonmatchings/lobby", Send_Req_LobbyJoin);

INCLUDE_ASM("asm/nonmatchings/lobby", Send_Req_LobbyEntry);

void Send_Req_PlazaExit();
void Send_Req_PlazaExit(void) {
    SetSendCommand((void *)send_work, 0x6306);
    SetSendCategory((void *)send_work, 1);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

M2C_UNK GetRecvData16(M2C_UNK *, u8 *);
extern M2C_UNK ROOM_SUU;
void Acc_RoomMax();
void Acc_RoomMax(void) {
    GetRecvData16(&ROOM_SUU, recv_work);
}

INCLUDE_ASM("asm/nonmatchings/lobby", Acc_RoomTitle);

INCLUDE_ASM("asm/nonmatchings/lobby", Acc_RoomJoin);

INCLUDE_ASM("asm/nonmatchings/lobby", Acc_RoomStatus);

void Acc_LobbyRemove(void) {
    GetRecvDataString((void *)anser_string, (void *)recv_work);
}

void Send_Req_RoomMax();
void Send_Req_RoomMax(void) {
    SetSendCommand((void *)send_work, 0x6401);
    SetSendCategory((void *)send_work, 1);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

INCLUDE_ASM("asm/nonmatchings/lobby", Send_Req_RoomTitle);

INCLUDE_ASM("asm/nonmatchings/lobby", Send_Req_RoomJoin);

INCLUDE_ASM("asm/nonmatchings/lobby", Send_Req_RoomStatus);

INCLUDE_ASM("asm/nonmatchings/lobby", Send_Req_RoomEntry);

void Send_Req_LobbyExit();
void Send_Req_LobbyExit(void) {
    SetSendCommand((void *)send_work, 0x6408);
    SetSendCategory((void *)send_work, 1);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

void Acc_RoomRemove(void) {
    GetRecvDataString((void *)anser_string, (void *)recv_work);
}

extern M2C_UNK wait_join;
void Acc_WaitJoin();
void Acc_WaitJoin(void) {
    GetRecvData16(&wait_join, recv_work);
}

void Send_Req_RoomExit();
void Send_Req_RoomExit(void) {
    SetSendCommand((void *)send_work, 0x6501);
    SetSendCategory((void *)send_work, 1);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

INCLUDE_ASM("asm/nonmatchings/lobby", Send_Req_MatchingEntry);

INCLUDE_ASM("asm/nonmatchings/lobby", Send_Req_MatchingEntryCancel);

void Send_Req_WaitJoin();
void Send_Req_WaitJoin(void) {
    SetSendCommand((void *)send_work, 0x6506);
    SetSendCategory((void *)send_work, 1);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

INCLUDE_ASM("asm/nonmatchings/lobby", Acc_ChatMessage);

INCLUDE_ASM("asm/nonmatchings/lobby", Acc_UserSite);

INCLUDE_ASM("asm/nonmatchings/lobby", Acc_ManagerMessage);

M2C_UNK fight_appear();
M2C_UNK search_data_get();
extern s32 VS_SEARCH_FLAG;
extern u8 call_sign_type;
void Acc_CallSign();
void Acc_CallSign(void) {
    search_data_get();
    VS_SEARCH_FLAG = call_sign_type + 1;
    fight_appear();
}

INCLUDE_ASM("asm/nonmatchings/lobby", Acc_Ans_CallRequest);

INCLUDE_ASM("asm/nonmatchings/lobby", Send_ChatMessage);

INCLUDE_ASM("asm/nonmatchings/lobby", Send_Req_UserSite);

INCLUDE_ASM("asm/nonmatchings/lobby", Send_Ans_ManagerMessage);

INCLUDE_ASM("asm/nonmatchings/lobby", Send_CallRequest);

INCLUDE_ASM("asm/nonmatchings/lobby", Send_Ans_CallSigh);

INCLUDE_ASM("asm/nonmatchings/lobby", Acc_PlayerSide);

INCLUDE_ASM("asm/nonmatchings/lobby", Acc_VsPlayerInfomation);

M2C_UNK GetRecvDataOption2(M2C_UNK *, M2C_UNK *);
extern u8 BATTLE_DATA[];
void Acc_RuleData();
void Acc_RuleData(void) {
    GetRecvDataOption2((void *)BATTLE_DATA, (void *)recv_work);
}

void Acc_BattleCode(void) {
    GetRecvDataString((void *)BATTLE_CODE, (void *)recv_work);
}

void Acc_MatchingTelNumber(void) {
    GetRecvDataString((void *)YouTelNo, (void *)recv_work);
}

INCLUDE_ASM("asm/nonmatchings/lobby", Send_Req_PlayerSide);

void Send_Req_VsPlayerInfomation();
void Send_Req_VsPlayerInfomation(void) {
    SetSendCommand((void *)send_work, 0x6903);
    SetSendCategory((void *)send_work, 1);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

void Send_Req_RuleData();
void Send_Req_RuleData(void) {
    SetSendCommand((void *)send_work, 0x6904);
    SetSendCategory((void *)send_work, 1);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

void Send_Req_BattleCode();
void Send_Req_BattleCode(void) {
    SetSendCommand((void *)send_work, 0x6905);
    SetSendCategory((void *)send_work, 1);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

void Send_Req_MatchingTelNumber();
void Send_Req_MatchingTelNumber(void) {
    SetSendCommand((void *)send_work, 0x6906);
    SetSendCategory((void *)send_work, 1);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

INCLUDE_ASM("asm/nonmatchings/lobby", Acc_NewsTag);

INCLUDE_ASM("asm/nonmatchings/lobby", Acc_NewsText);

void Send_Req_NewsTag();
void Send_Req_NewsTag(void) {
    SetSendCommand((void *)send_work, 0x6801);
    SetSendCategory((void *)send_work, 1);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

INCLUDE_ASM("asm/nonmatchings/lobby", Send_Req_NewsText);

INCLUDE_ASM("asm/nonmatchings/lobby", Acc_DownLoadTag);

INCLUDE_ASM("asm/nonmatchings/lobby", Acc_DownLoadHeader);

INCLUDE_ASM("asm/nonmatchings/lobby", Acc_DownLoadData);

INCLUDE_ASM("asm/nonmatchings/lobby", Acc_DownLoadPing);

void Send_Req_DownLoadTag();
void Send_Req_DownLoadTag(void) {
    SetSendCommand((void *)send_work, 0x6841);
    SetSendCategory((void *)send_work, 1);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

INCLUDE_ASM("asm/nonmatchings/lobby", Send_Req_DownLoadData);

INCLUDE_ASM("asm/nonmatchings/lobby", Send_DownLoadPing);

INCLUDE_ASM("asm/nonmatchings/lobby", Acc_PatchInfomation);

INCLUDE_ASM("asm/nonmatchings/lobby", Acc_PatchHeader);

INCLUDE_ASM("asm/nonmatchings/lobby", Acc_PatchData);

INCLUDE_ASM("asm/nonmatchings/lobby", Acc_PatchPing);

INCLUDE_ASM("asm/nonmatchings/lobby", Send_Req_PatchData);

INCLUDE_ASM("asm/nonmatchings/lobby", Send_PatchPing);

INCLUDE_ASM("asm/nonmatchings/lobby", Acc_TopRankingTag);

extern M2C_UNK top_ranker_suu;
void Acc_TopRankingSuu();
void Acc_TopRankingSuu(void) {
    GetRecvData16(&top_ranker_suu, recv_work);
}

INCLUDE_ASM("asm/nonmatchings/lobby", Acc_TopRanking);

void Send_Req_TopRankingTag();
void Send_Req_TopRankingTag(void) {
    SetSendCommand((void *)send_work, 0x6851);
    SetSendCategory((void *)send_work, 1);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

INCLUDE_ASM("asm/nonmatchings/lobby", Send_Req_TopRankingSuu);

INCLUDE_ASM("asm/nonmatchings/lobby", Send_Req_TopRanking);

INCLUDE_ASM("asm/nonmatchings/lobby", Acc_InvitationTag);

INCLUDE_ASM("asm/nonmatchings/lobby", Acc_InvitationText);

void Acc_Ans_InvitationAgree(void) {
    GetRecvDataString((void *)anser_string, (void *)recv_work);
}

INCLUDE_ASM("asm/nonmatchings/lobby", Acc_InvitationButton);

void Send_Req_InvitationTag();
void Send_Req_InvitationTag(void) {
    SetSendCommand((void *)send_work, 0x6810);
    SetSendCategory((void *)send_work, 1);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

INCLUDE_ASM("asm/nonmatchings/lobby", Send_Req_InvitationText);

INCLUDE_ASM("asm/nonmatchings/lobby", Send_Req_InvitationAgree);

INCLUDE_ASM("asm/nonmatchings/lobby", Send_Req_InvitationButton);

INCLUDE_ASM("asm/nonmatchings/lobby", Acc_RegurationHeader);

INCLUDE_ASM("asm/nonmatchings/lobby", Acc_RegurationText);

void Acc_RegurationFooter(void) {

}

void Acc_Ans_RegurationAgree(void) {
    GetRecvDataString((void *)anser_string, (void *)recv_work);
}

INCLUDE_ASM("asm/nonmatchings/lobby", Send_Req_RegurationHeader);

INCLUDE_ASM("asm/nonmatchings/lobby", Send_RegurationAgree);

INCLUDE_ASM("asm/nonmatchings/lobby", Acc_PubInfomation);

INCLUDE_ASM("asm/nonmatchings/lobby", Acc_PubTextData);

M2C_UNK GetRecvData16(M2C_UNK *, u8 *);
extern M2C_UNK Disp_pub_timer;
void Acc_PubTime();
void Acc_PubTime(void) {
    GetRecvData16(&Disp_pub_timer, recv_work);
}

INCLUDE_ASM("asm/nonmatchings/lobby", Acc_PubGraphHeader);

INCLUDE_ASM("asm/nonmatchings/lobby", Acc_PubGraphData);

INCLUDE_ASM("asm/nonmatchings/lobby", Acc_PubWallHeader);

INCLUDE_ASM("asm/nonmatchings/lobby", Acc_PubWallData);

void Send_Req_PubInfomation();
void Send_Req_PubInfomation(void) {
    SetSendCommand((void *)send_work, 0x6830);
    SetSendCategory((void *)send_work, 1);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

INCLUDE_ASM("asm/nonmatchings/lobby", Send_Req_PubTextData);

INCLUDE_ASM("asm/nonmatchings/lobby", Send_Req_PubTime);

INCLUDE_ASM("asm/nonmatchings/lobby", Send_Req_PubGraphData);

INCLUDE_ASM("asm/nonmatchings/lobby", Send_Req_PubWallData);

void Send_Req_TourEntry();
void Send_Req_TourEntry(void) {
    SetSendCommand((void *)send_work, 0x7001);
    SetSendCategory((void *)send_work, 1);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

void Send_Req_TrMyEntry();
void Send_Req_TrMyEntry(void) {
    SetSendCommand((void *)send_work, 0x7002);
    SetSendCategory((void *)send_work, 1);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

void Send_Req_FightTournament();
void Send_Req_FightTournament(void) {
    SetSendCommand((void *)send_work, 0x7003);
    SetSendCategory((void *)send_work, 1);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

void Send_Req_TrEndSignal();
void Send_Req_TrEndSignal(void) {
    SetSendCommand((void *)send_work, 0x7005);
    SetSendCategory((void *)send_work, 1);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

INCLUDE_ASM("asm/nonmatchings/lobby", Send_BattleResultTournament);

s32 Send_Req_TournamentStatus(void) {
    SetSendCommand((void *)send_work, 0x7006);
    SetSendCategory((void *)send_work, 1);
    SetSendCommandLen((void *)send_work);
    return Write_Socket((void *)send_work);
}

void Send_Req_TrEntryJoin();
void Send_Req_TrEntryJoin(void) {
    SetSendCommand((void *)send_work, 0x7007);
    SetSendCategory((void *)send_work, 1);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

INCLUDE_ASM("asm/nonmatchings/lobby", Send_Req_TrEntryList);

void Send_Req_TrBattleInfomation();
void Send_Req_TrBattleInfomation(void) {
    SetSendCommand((void *)send_work, 0x700A);
    SetSendCategory((void *)send_work, 1);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

INCLUDE_ASM("asm/nonmatchings/lobby", Send_Req_TrInfomation);

void Send_Req_TrTitle();
void Send_Req_TrTitle(void) {
    SetSendCommand((void *)send_work, 0x700D);
    SetSendCategory((void *)send_work, 1);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

void Send_Req_TrGameRule();
void Send_Req_TrGameRule(void) {
    SetSendCommand((void *)send_work, 0x700E);
    SetSendCategory((void *)send_work, 1);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

INCLUDE_ASM("asm/nonmatchings/lobby", Send_Req_TournamentBlock);

void Send_Req_TrEntryTime();
void Send_Req_TrEntryTime(void) {
    SetSendCommand((void *)send_work, 0x7010);
    SetSendCategory((void *)send_work, 1);
    SetSendCommandLen((void *)send_work);
    Write_Socket((void *)send_work);
}

INCLUDE_ASM("asm/nonmatchings/lobby", Acc_TourEntry);

INCLUDE_ASM("asm/nonmatchings/lobby", Acc_TrEntryAgain);

INCLUDE_ASM("asm/nonmatchings/lobby", Acc_TrMyEntry);

INCLUDE_ASM("asm/nonmatchings/lobby", Acc_FightAnswerTour);

INCLUDE_ASM("asm/nonmatchings/lobby", Acc_TrEndSignal);

extern u8 Tournament_status;
void Acc_TournamentStatus();
void Acc_TournamentStatus(void) {
    Tournament_status = *recv_work;
}

INCLUDE_ASM("asm/nonmatchings/lobby", Acc_TourEntryJoin);

INCLUDE_ASM("asm/nonmatchings/lobby", Acc_TrEntryList);

INCLUDE_ASM("asm/nonmatchings/lobby", Acc_TrBattleInfomation);

INCLUDE_ASM("asm/nonmatchings/lobby", Acc_TrInfomation);

void Acc_TourTitle(void) {
    GetRecvDataString((void *)TOURNAMENT_TITLE, (void *)recv_work);
}

void Acc_TrGameRule(void) {
    GetRecvDataString((void *)TOURNAMENT_GAME_RULE, (void *)recv_work);
}

INCLUDE_ASM("asm/nonmatchings/lobby", Acc_TournamentBlock);

INCLUDE_ASM("asm/nonmatchings/lobby", Acc_TrEntryTime);

extern M2C_UNK TOURNAMENT_NUMBER;
void Acc_TrStartSignal();
void Acc_TrStartSignal(void) {
    GetRecvData16(&TOURNAMENT_NUMBER, recv_work);
}

INCLUDE_ASM("asm/nonmatchings/lobby", Acc_TrEntryListAuto);

INCLUDE_ASM("asm/nonmatchings/lobby", Split_TagCode);

INCLUDE_ASM("asm/nonmatchings/lobby", Analysis_TagCode);

INCLUDE_ASM("asm/nonmatchings/lobby", check_halfcode);

INCLUDE_ASM("asm/nonmatchings/lobby", Analysis_StringData);

INCLUDE_ASM("asm/nonmatchings/lobby", Display_StringData);

INCLUDE_ASM("asm/nonmatchings/lobby", nwDispStr_Html);

INCLUDE_ASM("asm/nonmatchings/lobby", nwChange_Html2CmString);

INCLUDE_ASM("asm/nonmatchings/lobby", CS_Network_init);

INCLUDE_ASM("asm/nonmatchings/lobby", nwInit_WorkReset);

extern s8 kbd[8];
extern s8 net_cut_r_no;
void nwInit_WorkSoftReset();
void nwInit_WorkSoftReset(void) {
    net_cut_r_no = 0;
    kbd[2] = 0;
}

INCLUDE_ASM("asm/nonmatchings/lobby", nwReload_LobbyChar);
