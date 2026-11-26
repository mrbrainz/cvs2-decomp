#include "common.h"
#include "plw.h"
#include "m2c.h"
static s32 dialing_proc(void);
void internet_connect_00();
s32 AT_disp(s32);
static void avetcp_terminate();
s32 AT_init(s32);
static void avetcp_initialize();

typedef struct {
    s16 w;
    s16 h;
    s32 c;
    s32 d;
    s32 e;
} DI1Tex;
extern s32 RAM_FREE_WORK_START;
extern u8 FONT_MOVE_END;
M2C_UNK AR_load_texture_once_memory(s32, s16 *);
M2C_UNK netcpsprpltset(s32, s32, M2C_UNK);
extern s32 NET_PUB_PTR;
extern u8 PUB_CURRENT_NO;
extern u8 PUB_DATA_OK;
void data_init_1line(void);
void data_init_1line(void) {
    DI1Tex t;
    s32 var_s0;
    s32 var_s1;

    NET_PUB_PTR = (s32)((u8 *)RAM_FREE_WORK_START + 0x5F0000);
    memset(NET_PUB_PTR, 0, 0x1808);
    t.h = 0x20;
    t.w = 0x20;
    t.c = 0x12;
    PUB_CURRENT_NO = 0;
    PUB_DATA_OK = 0;
    FONT_MOVE_END = 0;
    t.d = NET_PUB_PTR + 0x920;
    var_s0 = 0;
    var_s1 = 0;
    do {
        t.e = var_s1;
        netcpsprpltset(NET_PUB_PTR + 0x900, var_s0, 1);
        AR_load_texture_once_memory(var_s0 + 0x10, &t.w);
        var_s1 += 0x10000;
        var_s0 += 1;
    } while (var_s0 < 0xA);
}

extern s32 (*dial_jmp_tbl__186[])(void);
s32 CommonTextureReloadA(s32, s32, s32);
void nwChange_Html2CmString(s32);
void data_set_1line(void);
void data_set_1line(void) {
    s32 n;
    s32 n5;
    s32 i;
    s32 tex;
    s32 off;
    s32 n8;
    s32 n4;

    if (PUB_DATA_OK == 0) {
        n = PUB_CURRENT_NO;
        PUB_DATA_OK |= (u8)(1 << n);
    } else {
        n = PUB_CURRENT_NO ^ 1;
        PUB_DATA_OK |= (u8)(1 << n);
    }
    n5 = n * 5;
    tex = n5 + 0x10;
    off = 0x80;
    i = 0;
    do {
        CommonTextureReloadA(tex, NET_PUB_PTR + off, 0);
        i++;
        tex++;
        off += 0x200;
    } while (i < 4);
    netcpsprpltset(NET_PUB_PTR, n5, 4);
    CommonTextureReloadA(n5 + 0x14, NET_PUB_PTR + 0x920, 0);
    netcpsprpltset(NET_PUB_PTR + 0x900, n5 + 4, 1);
    nwChange_Html2CmString(n);
    n8 = n << 8;
    memset(NET_PUB_PTR + n8 + 0x1600, 0, 0x100);
    memcpy(NET_PUB_PTR + n8 + 0x1600, NET_PUB_PTR + 0xF00, 0x100);
    n4 = n * 4;
    ((u8 *)(n4 + NET_PUB_PTR))[0x1800] = 1;
    ((u8 *)(n4 + NET_PUB_PTR))[0x1801] = 1;
    ((u8 *)(n4 + NET_PUB_PTR))[0x1802] = 1;
    {
        u8 *p = (u8 *)(n8 + NET_PUB_PTR) + 0x1602;
        if (*p == 0) {
            *p = 0xB4;
        }
    }
    {
        u8 *b = (u8 *)(n8 + NET_PUB_PTR);
        u8 *p = b + 0x1603;
        if (*p == 0) {
            if (b[0x1601] == 0) {
                *p = 1;
            } else {
                *p = 0x78;
            }
        }
    }
}

void change_cm_disp(void);
void change_cm_disp(void) {
    if (FONT_MOVE_END != 0) {
        if ((u8)FONT_MOVE_END == 0xFF) {
            FONT_MOVE_END = 0;
            return;
        }
        if (PUB_DATA_OK & (1 << (PUB_CURRENT_NO ^ 1))) {
            PUB_DATA_OK ^= (u8)(1 << PUB_CURRENT_NO);
            PUB_CURRENT_NO ^= 1;
            FONT_MOVE_END = 0xFF;
            disp_1line_set(1);
            return;
        }
        FONT_MOVE_END = 0;
    }
}


M2C_UNK Work_move(M2C_UNK);
M2C_UNK draw_net_mode();
s32 vSyncCallbackProc();
s32 vSyncCallbackProc(void) {
    Work_move(5);
    Work_move(3);
    draw_net_mode();
    return 0;
}

static void avetcp_initialize(void) {
    AT_init(0);
}

static void avetcp_terminate(void) {
    AT_disp(0);
}

typedef struct { u8 *unk_00; u8 *unk_04; u8 *unk_08; s32 unk_0C; s32 unk_10; u8 *unk_14; u8 *unk_18; u8 *unk_1C; u8 unk_20[8]; s64 unk_28; s64 unk_30; } AVE_OPEN_PARAM; extern AVE_OPEN_PARAM aOpenParam[1]; void dialing_10();
extern s8 COM_R_No_3;
extern u8 COM_R_No_2;
extern u8 COM_R_No_1;
void dialing_00(void);
void dialing_00(void) {
    vsInitVSyncProc(vSyncCallbackProc);
    COM_R_No_3 = 0;
    COM_R_No_2 = 0;
    COM_R_No_1 += 1;
    dialing_10();
}

extern s8 DialType;
extern s8 outline_flag;M2C_UNK PppGetATScript(u8, s32 *);
extern u8 aConnectionParam[];
extern u8 aSerialParam[];
extern u8 aTelephoneParam[];
extern u8 login_password[];
extern u8 login_user[];
extern u8 modem_device_no;
extern char outline_buff[8];
extern u8 telephone_no[];
extern char GAISENTelNo[5];
void dialing_10_00(void);
void dialing_10_00(void) {
    s32 at[2];

    aOpenParam[0].unk_00 = aSerialParam;
    aOpenParam[0].unk_04 = aTelephoneParam;
    aOpenParam[0].unk_08 = aConnectionParam;
    PppGetATScript(modem_device_no, at);
    aOpenParam[0].unk_0C = at[0];
    aOpenParam[0].unk_10 = at[1];
    aOpenParam[0].unk_28 = 0;
    aOpenParam[0].unk_30 = 0;
    *(s16 *)(aOpenParam[0].unk_00 + 0) = 7;
    *(s16 *)(aOpenParam[0].unk_00 + 2) = 0;
    *(s16 *)(aOpenParam[0].unk_00 + 4) = 2;
    *(s16 *)(aOpenParam[0].unk_00 + 8) = 0;
    *(s16 *)(aOpenParam[0].unk_00 + 6) = 0;
    *(s64 *)(aOpenParam[0].unk_00 + 0x10) = 0;
    *(s64 *)(aOpenParam[0].unk_00 + 0x18) = 0;
    *(s16 *)(aOpenParam[0].unk_04 + 0) = DialType;
    *(s16 *)(aOpenParam[0].unk_04 + 2) = outline_flag;
    *(s16 *)(aOpenParam[0].unk_04 + 4) = 0x78;
    *(s16 *)(aOpenParam[0].unk_04 + 6) = 0;
    *(s16 *)(aOpenParam[0].unk_04 + 8) = 0x1E;
    *(char **)(aOpenParam[0].unk_04 + 0xC) = outline_buff;
    *(s64 *)(aOpenParam[0].unk_04 + 0x10) = 0;
    *(s64 *)(aOpenParam[0].unk_04 + 0x18) = 0;
    *(s16 *)(aOpenParam[0].unk_08 + 0x12) = 0x5DC;
    *(s64 *)(aOpenParam[0].unk_08 + 0x18) = 0x12345678;
    *(s16 *)(aOpenParam[0].unk_08 + 0x20) = 0;
    *(s16 *)(aOpenParam[0].unk_08 + 0x22) = 0;
    *(s16 *)(aOpenParam[0].unk_08 + 0x24) = 0;
    *(s16 *)(aOpenParam[0].unk_08 + 0x10) = 4;
    *(s64 *)(aOpenParam[0].unk_08 + 0x28) = 0;
    *(s64 *)(aOpenParam[0].unk_08 + 0x30) = 0;
    aOpenParam[0].unk_18 = login_user;
    aOpenParam[0].unk_1C = login_password;
    aOpenParam[0].unk_14 = telephone_no;
    memset(outline_buff, 0, 8);
    if (outline_flag != 0) {
        strcpy(outline_buff, GAISENTelNo);
        outline_buff[strlen(outline_buff)] = 0x2C;
    }
    COM_R_No_2 += 1;
}

extern u8 COM_R_No_2;
extern s16 Vs_Cnt_0;
extern s16 Vs_Cnt_1;
extern s16 Vs_Cnt_2;
void dialing_10_01(void);
void dialing_10_01(void) {
    Vs_Cnt_1 = 3;
    COM_R_No_2++;
    Vs_Cnt_2 = 2;
    Dcon_Work_Init();
    tk_bg_set();
    Vs_Cnt_0 = 0x20;
    tk_disp_dialog(0x18);
    screen_fade_set(-0x01000000, 0x14, 0);
    sdStreamStopN();
}

M2C_UNK AvepppInitialize();
s16 AvepppOpen(void *);
M2C_UNK AvepppSetDns(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern s32 AveOpenHandle;
extern s8 COMconnect;
extern s32 Connect_cansel_ctr;
extern AVE_OPEN_PARAM aOpenParam[1];
extern s8 reset_NG_flag;
void dialing_10_02(void);
void dialing_10_02(void) {
    Vs_Cnt_0 -= 1;
    if (Vs_Cnt_0 <= 0) {
        COM_R_No_1++;
        Vs_Cnt_0 = 0x64;
        reset_NG_flag = 1;
        COMconnect = 1;
        COM_R_No_2 = 0;
        COM_R_No_3 = 0;
        Connect_cansel_ctr = 0;
        avetcp_initialize();
        AvepppInitialize();
        AvepppSetDns(0, 0, 0, 0, 0, 0);
        AveOpenHandle = AvepppOpen(aOpenParam);
    }
}

extern u8 COM_R_No_2;
extern void (*dial10_jmp_tbl__90[])();
void dialing_10(void) {
    dial10_jmp_tbl__90[COM_R_No_2]();
}

M2C_UNK AvepppGetStatus(M2C_UNK *);
extern s32 Connect_cansel_ctr;
extern s8 reset_NG_flag;
extern struct { u8 pad[0x10]; s16 f10; u8 pad12[0x10]; s16 f22; } statpara_00554840;
extern s8 PPP_ErrorStatus;
extern u8 COM_R_No_0;
void dialing_20(void);
void dialing_20(void) {
    s16 temp_v1;

    reset_NG_flag = 1;
    if (tk_sw_new_ck(0x8000) != 0) {
        Connect_cansel_ctr += 1;
    } else {
        Connect_cansel_ctr = 0;
    }
    if (Connect_cansel_ctr > 0x3C) {
        Vs_Cnt_0 = 0;
    }
    temp_v1 = Vs_Cnt_0 - 1;
    Vs_Cnt_0 = temp_v1;
    if ((s16) temp_v1 < 0) {
        COM_R_No_1++;
        return;
    }
    AvepppGetStatus((void *)&statpara_00554840);
}

extern u8 Net_mode_state;
void dialing_30(void);
void dialing_30(void) {
    reset_NG_flag = 1;
    PPP_ErrorStatus = -8;
    if (statpara_00554840.f10 == 4) {
        COM_R_No_1++;
        return;
    }
    if (tk_sw_new_ck(0x8000) != 0) {
        Connect_cansel_ctr += 1;
    } else {
        Connect_cansel_ctr = 0;
    }
    if (Connect_cansel_ctr > 0x3C) {
        COM_R_No_0 = 5;
        COM_R_No_1 = 0;
        sdStreamStopN();
        PPP_ErrorStatus = -0x13;
        return;
    }
    if (statpara_00554840.f10 == 8 || statpara_00554840.f10 == 5) {
        switch (statpara_00554840.f22) {
        case 2:
            PPP_ErrorStatus = -0xC;
            break;
        case 3:
            if (Net_mode_state != 3) {
                Vs_Cnt_2 = 0;
                PPP_ErrorStatus = -0xE;
                break;
            }
            Vs_Cnt_2 -= 1;
            if (Vs_Cnt_2 == 0) {
                Vs_Cnt_2 = 0;
                PPP_ErrorStatus = -0xE;
                break;
            }
            COM_R_No_2 = 0;
            Connect_cansel_ctr = 0;
            COM_R_No_1 = 7;
            return;
        case 6:
            PPP_ErrorStatus = -0xD;
            break;
        case 1:
            Vs_Cnt_1 -= 1;
            if (Vs_Cnt_1 != 0) {
                COM_R_No_2 = 0;
                Connect_cansel_ctr = 0;
                COM_R_No_1 = 7;
                return;
            }
            Vs_Cnt_1 = 0;
        case 0:
        case 4:
        case 5:
        case 7:
        case 8:
        default:
            PPP_ErrorStatus = -8;
            break;
        }
        COM_R_No_0 = 5;
        COM_R_No_1 = 0;
        sdStreamStopN();
        return;
    }
    COM_R_No_1 = 2;
    Vs_Cnt_0 = 100;
}

void ADNS_Initialize(char *, u64, u64);
void AvepppGetDns(u64 *, u64 *, u64 *, u64 *, u64 *, u64 *);
extern char DnsName[];
extern u64 PPP_DnsServer1;
extern u64 PPP_DnsServer2;
extern char anon_152_003DF8D8[];
extern u64 myip;
extern u64 hisip;
extern u64 mydns1;
extern u64 mydns2;
extern u64 hisdns1;
extern u64 hisdns2;
void dialing_40(void);
void dialing_40(void) {
    u64 a;
    u64 b;

    reset_NG_flag = 1;
    strcpy(DnsName, anon_152_003DF8D8);
    AvepppGetDns(&myip, &hisip, &mydns1, &mydns2, &hisdns1, &hisdns2);
    a = mydns1;
    a = ((a & 0xFF000000) >> 24) | (((a & 0xFF0000) >> 8) | (((a & 0xFF) << 24) | ((a & 0xFF00) << 8)));
    b = mydns2;
    b = ((b & 0xFF000000) >> 24) | (((b & 0xFF0000) >> 8) | (((b & 0xFF) << 24) | ((b & 0xFF00) << 8)));
    PPP_DnsServer1 = a;
    PPP_DnsServer2 = b;
    ADNS_Initialize(DnsName, a, b);
    COM_R_No_1++;
}

extern s16 dcon_tk_w[];
void dialing_50(void);
void dialing_50(void) {
    s16 temp_v1;

    temp_v1 = dcon_tk_w[0x4] - 1;
    dcon_tk_w[0x4] = temp_v1;
    if ((s16) temp_v1 <= 0) {
        sdStreamStopN();
        COM_R_No_1++;
    }
}

extern s16 dcon_tk_w[];
extern u8 COM_R_No_1;
extern s8 COM_R_No_3;
extern u8 COM_R_No_0;
void dialing_60();
void dialing_60(void) {
    s16 temp_v1;

    temp_v1 = dcon_tk_w[0x4] - 1;
    dcon_tk_w[0x4] = temp_v1;
    if ((s16) temp_v1 <= 0) {
        COM_R_No_1 = 0;
        COM_R_No_2 = 0;
        COM_R_No_3 = 0;
        COM_R_No_0 += 1;
    }
}

s32 disconnect(void);
extern u8 COM_R_No_Disconnect;
extern s16 Vs_Cnt_0;
extern s8 PPP_ErrorStatus;
extern s32 Connect_cansel_ctr;
void dialing_70(void);
void dialing_70(void) {
    switch (COM_R_No_2) {
    case 0:
        COM_R_No_2 += 1;
        COM_R_No_Disconnect = 0;
        break;
    case 1:
        if (disconnect() != 0) {
            u32 temp = COM_R_No_2;
            Vs_Cnt_0 = 0x12C;
            temp += 1;
            COM_R_No_2 = temp;
block_15:;
        }
        break;
    case 2:
        if (tk_sw_new_ck(0x8000) != 0) {
            Connect_cansel_ctr += 1;
        } else {
            Connect_cansel_ctr = 0;
        }
        if (Connect_cansel_ctr > 0x3C) {
            COM_R_No_0 = 5;
            COM_R_No_1 = 0;
            Vs_Cnt_0 = 0;
            sdStreamStopN();
            PPP_ErrorStatus = -0x13;
            break;
        }
        Vs_Cnt_0 -= 1;
        if (Vs_Cnt_0 < 0) {
            COM_R_No_1 = 1;
            COM_R_No_2 = 2;
            Vs_Cnt_0 = 0;
            goto block_15;
        }
        break;
    }
}


static s32 dialing_proc(void) {
    return dial_jmp_tbl__186[(u8)COM_R_No_1]();
}

M2C_UNK AvepppClose(s16);
M2C_UNK AvepppTerminate();
extern s32 AveOpenHandle;
extern s8 COMconnect;
extern s8 reset_NG_flag;

s32 disconnect(void) {
    s16 temp_v0;
    s32 var_s0;

    reset_NG_flag = 1;
    var_s0 = 0;
    switch (COM_R_No_Disconnect) {
    case 0:
        COM_R_No_Disconnect += 1;
        Vs_Cnt_0 = 0x64;
        AvepppClose(AveOpenHandle);
        break;
    case 1:
        temp_v0 = Vs_Cnt_0 - 1;
        Vs_Cnt_0 = temp_v0;
        if ((s16) temp_v0 < 0) {
            COM_R_No_Disconnect += 1;
        }
        break;
    case 2:
        AvepppGetStatus((void *)&statpara_00554840);
        if ((statpara_00554840.f10 == 0) || (statpara_00554840.f10 == 8)) {
            COM_R_No_Disconnect += 1;
        } else {
            COM_R_No_Disconnect = 1;
            Vs_Cnt_0 = 0x64;
        }
        break;
    case 3:
        ADNS_Finalize(1);
        AvepppTerminate();
        avetcp_terminate();
        vsFinishVSyncProc();
        var_s0 = 1;
        COMconnect = 0;
        COM_R_No_Disconnect = 0;
        break;
    }
    return var_s0;
}

extern s32 sock;
s16 gethostbyname_ps2_0(u8 *);
s32 gethostbyname_ps2_1(s16);
s32 connect_ps2(s32, s32, s32);
extern s16 TicketID;
extern u8 anon_223_003DF8E0[];
s32 tcp_init(s32 arg0);
s32 tcp_init(s32 arg0) {
    s32 r;

    switch (COM_R_No_2) {
    case 0:
        TicketID = -1;
        TicketID = gethostbyname_ps2_0(anon_223_003DF8E0);
        if (TicketID == -1) {
            return -1;
        }
        COM_R_No_2 += 1;
        return -2;
    case 1:
        r = gethostbyname_ps2_1(TicketID);
        switch (r) {
        case -1:
            return -1;
        case 0:
            return -2;
        default:
            r = connect_ps2(r, (arg0 != 0) ? 0x9426 : 0xE425, 0);
            sock = r;
            if (r < 0) {
                return -1;
            }
            return 0;
        }
    default:
        return -1;
    }
}

void internet_connect_00(void) {
    dialing_proc();
}

s32 tcp_init(s32 arg0);
extern s16 DISCONNECT_FLAG;
extern s16 isp_ping_flag;
extern s16 isp_ping_timer;
extern s32 isp_rest_timer;
void internet_connect_10(void);
void internet_connect_10(void) {
    s32 temp_v0;

    temp_v0 = tcp_init(1);
    switch (temp_v0) {
    case -1:
        COM_R_No_0 = 5;
        PPP_ErrorStatus = -0x11;
        break;
    case -2:
        break;
    case 0:
        COM_R_No_0 += 1;
        isp_rest_timer = 0xD2F0;
        isp_ping_timer = 0x1C20;
        COM_R_No_1 = 0;
        COM_R_No_2 = 0;
        DISCONNECT_FLAG = 0;
        isp_ping_flag = 1;
        break;
    }
}

M2C_UNK sock_close(s32);
extern s32 sock;
extern s8 USER_PL_ID;
extern u8 SEL_PLAYER;
extern void CS_Music_Pause(u32);
extern void tk_disp_dialog_matching(void);
void internet_to_modem(void);
void internet_to_modem(void)
{
    reset_NG_flag = 1;

    switch (COM_R_No_1) {
    case 0:
        COM_R_No_1++;
        sdStreamStopN();
        break;
    case 1:
        COM_R_No_1++;
        Vs_Cnt_0 = 0x3C;
        COM_R_No_3 = 0;
        COM_R_No_Disconnect = 0;
        sock_close(sock);
        break;
    case 2:
        if (--Vs_Cnt_0 < 0) {
            COM_R_No_1++;
        }
        break;
    case 3:
        if (disconnect()) {
            CS_Music_Pause(0);
            COM_R_No_2 = 0;
            COM_R_No_3 = 0;
            COM_R_No_1++;
        }
        break;
    case 4:
        COM_R_No_1++;
        dcon_tk_w[4] = 0x20;
        reset_NG_flag = 0;
        tk_disp_dialog_matching();
        break;
    case 5:
        reset_NG_flag = 0;
        if (--dcon_tk_w[4] <= 0) {
            COM_R_No_1++;
            sdStreamStopN();
        }
        break;
    case 6:
        COM_R_No_3 = 0;
        COM_R_No_2 = 0;
        COM_R_No_1 = 0;
        COM_R_No_0 = 8;
        if (USER_PL_ID != 0) {
            SEL_PLAYER = 2;
        } else {
            SEL_PLAYER = 1;
        }
        break;
    }
}

extern u8 COM_R_No_1;
extern s8 COM_R_No_3;
extern u8 COM_R_No_Disconnect;
extern s16 Vs_Cnt_0;
extern u8 COM_R_No_0;
extern s8 COM_RET;
extern s8 PPP_ErrorStatus;
extern s32 sock;
void internet_disconnect();
void internet_disconnect(void) {
    s16 temp_v1;
    u8 temp_a0;

    temp_a0 = (u8) COM_R_No_1;
    switch (temp_a0) {                              /* irregular */
    case 0:
        COM_R_No_1 = temp_a0 + 1;
        sdStreamStopN(temp_a0);
        break;
    case 1:
        COM_R_No_1 = temp_a0 + 1;
        sock_close(sock);
        COM_R_No_3 = 0;
        COM_R_No_Disconnect = 0;
        Vs_Cnt_0 = 0x3C;
        break;
    case 2:
        temp_v1 = Vs_Cnt_0 - 1;
        Vs_Cnt_0 = temp_v1;
        if ((s16) temp_v1 < 0) {
            COM_R_No_1 = temp_a0 + 1;
            break;
        }
        break;
    case 3:
        if (disconnect() != 0) {
            sdStreamStopN();
            COM_R_No_0 = 0x10;
            COM_RET = PPP_ErrorStatus;
        }
        break;
    }
}
