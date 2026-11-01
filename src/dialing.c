#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 dialing_proc(void);
void internet_connect_00();
s32 AT_disp(s32);
void avetcp_terminate();
s32 AT_init(s32);
void avetcp_initialize();

INCLUDE_ASM("asm/nonmatchings/dialing", data_init_1line);

INCLUDE_ASM("asm/nonmatchings/dialing", data_set_1line);

INCLUDE_ASM("asm/nonmatchings/dialing", change_cm_disp);

M2C_UNK Work_move(M2C_UNK);
M2C_UNK draw_net_mode();
s32 vSyncCallbackProc();
s32 vSyncCallbackProc(void) {
    Work_move(5);
    Work_move(3);
    draw_net_mode();
    return 0;
}

void avetcp_initialize(void) {
    AT_init(0);
}

void avetcp_terminate(void) {
    AT_disp(0);
}

INCLUDE_ASM("asm/nonmatchings/dialing", dialing_00);

INCLUDE_ASM("asm/nonmatchings/dialing", dialing_10_00);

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

INCLUDE_ASM("asm/nonmatchings/dialing", dialing_10_02);

extern u8 COM_R_No_2;
extern void (*dial10_jmp_tbl__90[])();
void dialing_10();
void dialing_10(void) {
    dial10_jmp_tbl__90[COM_R_No_2]();
}

INCLUDE_ASM("asm/nonmatchings/dialing", dialing_20);

INCLUDE_ASM("asm/nonmatchings/dialing", dialing_30);

INCLUDE_ASM("asm/nonmatchings/dialing", dialing_40);

INCLUDE_ASM("asm/nonmatchings/dialing", dialing_50);

extern s16 dcon_tk_w[];
extern s8 COM_R_No_1;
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

s32 disconnect(u8);
extern s8 COM_R_No_Disconnect;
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
        if (disconnect(COM_R_No_2) != 0) {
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

extern s32 (*dial_jmp_tbl__186[])(void);

s32 dialing_proc(void) {
    return dial_jmp_tbl__186[(u8)COM_R_No_1]();
}

INCLUDE_ASM("asm/nonmatchings/dialing", disconnect);

INCLUDE_ASM("asm/nonmatchings/dialing", tcp_init);

void internet_connect_00(void) {
    dialing_proc();
}

INCLUDE_ASM("asm/nonmatchings/dialing", internet_connect_10);

INCLUDE_ASM("asm/nonmatchings/dialing", internet_to_modem);

extern s8 COM_R_No_1;
extern s8 COM_R_No_3;
extern s8 COM_R_No_Disconnect;
extern s16 Vs_Cnt_0;
extern u8 COM_R_No_0;
M2C_UNK sock_close(s32);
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
        if (disconnect(temp_a0) != 0) {
            sdStreamStopN();
            COM_R_No_0 = 0x10;
            COM_RET = PPP_ErrorStatus;
        }
        break;
    }
}
