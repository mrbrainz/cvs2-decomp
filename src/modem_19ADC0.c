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

typedef struct {
    u16 psw;
    u16 csw;
    u8 pad_type;
    u8 load_flag;
    u16 no;
} SW_QUEUE;
typedef struct {
    s16 now;
    s16 old;
    s16 on;
    s16 off;
    s16 unk_08[4];
    s16 unk_10;
    s16 unk_12;
} NET_SW;
extern SW_QUEUE switch_queue[][0x40];
extern NET_SW NetPsw[];
extern u8 COM_R_No_1;
extern u8 COM_R_No_2;
extern u8 COM_R_No_3;
extern u8 COM_R_No_4;
extern s8 COM_RET;
extern s8 SYN_RET;
extern s16 COM_Disable_Timer;
extern s16 COM_ShutDown_Timer;
extern u8 VSYNC_CALLBACK_EN;
extern u8 com_rd_ctr;
extern u8 read_wait;
extern u8 com_read_init;
extern u16 sw_queue_rp;
extern u16 sw_queue_wp[2];
extern u16 com_rd_work[];
extern u16 com_wr_work[];
extern u8 com_load_flag[2];
extern u16 *editcol_rx_ptr;
extern u16 *editcol_tx_ptr;
extern u8 editcol_tx_left;
s32 modem_connect_init(void);
s32 modem_connect_init(void) {
    s32 i;
    s32 j;

    COM_R_No_0 = 0;
    COM_R_No_1 = 0;
    COM_R_No_2 = 0;
    COM_R_No_3 = 0;
    COM_R_No_4 = 0;
    COM_R_No_7 = 0;
    COM_R_No_5 = 0;
    COM_RET = 0;
    SYN_RET = 0;
    COM_Disable_Timer = 0;
    COM_ShutDown_Timer = 0;
    VSYNC_CALLBACK_EN = 0;
    sw_queue_wp[0] = 1;
    com_read_init = 1;
    sw_queue_rp = 1;
    sw_queue_wp[1] = 1;
    com_rd_ctr = 0;
    read_wait = 0;
    COMconnect = 0;
    COMdmconnect = 0;
    for (i = 0; i < 8; i++) {
        com_rd_work[i] = 0;
        com_wr_work[i] = 0;
    }
    for (i = 0; i < 2; i++) {
        NetPsw[i].off = 0;
        NetPsw[i].on = 0;
        NetPsw[i].now = 0;
        NetPsw[i].old = 0;
        NetPsw[i].unk_12 = 0;
        NetPsw[i].unk_10 = 0;
        com_load_flag[i] = 0;
        for (j = 0; j < 0x40; j++) {
            switch_queue[i][j].psw = 0xFFFF;
            switch_queue[i][j].csw = 0xFFFF;
        }
    }
    editcol_rx_ptr = 0;
    editcol_tx_ptr = 0;
    editcol_tx_left = 0;
    return 0;
}

extern u8 COM_R_No_0;
void dummy_00(void);
void dummy_00(void) {
    COM_R_No_0 = 1;
}

s32 modem_finish(void);
extern s8 SEL_PLAYER;
extern s8 at_retry_ctr;
extern u8 modem_device_no;
extern s8 outline_flag;
extern s8 GAISENTelNo[8];
extern char *script_ptr[];
extern char *at_command;
extern u8 comopen_wait;
extern s8 inputbuffer[];
extern s8 inputsubbuffer[];
extern s8 inputbuffer_ctr;
extern s8 inputsubbuffer_ctr;
void modem_connect_00(void);
void modem_connect_00(void) {
    if (tsgModemFound != 0) {
        if (modem_finish() != 0) {
            return;
        }
        COM_R_No_7 = 0;
    }
    modem_initialize();
    if (tsgModemFound == 0) {
        COM_R_No_0 = 0x15;
        COM_RET = -1;
        return;
    }
    at_retry_ctr = 5;
    ComATScriptSet(modem_device_no);
    if (SEL_PLAYER == 1) {
        if (outline_flag != 0 && GAISENTelNo[0] != 0) {
            at_command = script_ptr[1];
        } else {
            at_command = script_ptr[0];
        }
    } else {
        at_command = script_ptr[2];
    }
    COM_R_No_0 += 1;
    comopen_wait = 200;
    inputbuffer_ctr = 0;
    inputbuffer[0] = 0;
    inputsubbuffer_ctr = 0;
    inputsubbuffer[0] = 0;
    COM_R_No_1 = 0;
    COM_RET = 0;
}

extern u8 COM_R_No_1;
extern u8 COM_R_No_6;
extern s8 COM_RET;
extern s8 SEL_PLAYER;
extern s16 timeout_ctr;
extern u8 modem_device_no;
extern s8 outline_flag;
extern s8 GAISENTelNo[8];
extern char *script_ptr[];
extern char *at_command;
extern u8 comopen_wait;
void modem_connect_00R(void);
void modem_connect_00R(void) {
    switch (COM_R_No_6) {
    case 0:
        if (tsgModemFound != 0) {
            if (modem_finish() == 0) {
                COM_R_No_6 += 1;
                COM_R_No_7 = 0;
                timeout_ctr = 180;
            }
        } else {
            COM_R_No_6 += 1;
            COM_R_No_7 = 0;
            timeout_ctr = 20;
        }
        break;
    case 1:
        if (--timeout_ctr <= 0) {
            COM_R_No_6 += 1;
        }
        break;
    case 2:
        modem_initialize();
        if (tsgModemFound == 0) {
            COM_R_No_0 = 0x15;
            COM_RET = -1;
            return;
        }
        ComATScriptSet(modem_device_no);
        if (SEL_PLAYER == 1) {
            if (outline_flag != 0 && GAISENTelNo[0] != 0) {
                at_command = script_ptr[1];
            } else {
                at_command = script_ptr[0];
            }
        } else {
            at_command = script_ptr[2];
        }
        COM_R_No_0 = 9;
        COM_R_No_1 = 0;
        COM_RET = 0;
        comopen_wait = 200;
        break;
    }
}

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
static void atcom_reopen_check(void);
static void atcom_reopen_check(void) {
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

s32 ComWrite(s32, char *, s32);
s32 get_modem_one(void);
extern s8 DialType;
extern u8 CCType;
extern s8 YouTelNo[];
extern s8 echoback_buffer[];
extern char anon_276_003CC3D8[];
extern char anon_277_003CC3E0[];
extern char anon_278_003CC3E8[];
extern char anon_279_003CC3F0[];
extern char anon_280_003CC3F8[];
extern char anon_281_003CC400[];
extern char anon_282_003CC408[];
void modem_connect_20(void);
void modem_connect_20(void);
void modem_connect_20(void) {
    char buf[0x40];
    s32 len;
    char *p;
    s32 n;
    s32 i;

    if (COM_R_No_1 == 0) {
        if (strncmp(at_command, anon_276_003CC3D8, 2) == 0) {
            at_command += 2;
            i = 0;
            while (*at_command != '\n') {
                buf[i] = *at_command;
                at_command++;
                i++;
            }
            at_command++;
            buf[i] = 0;
            strcpy(echoback_buffer, buf);
            strcat(buf, anon_277_003CC3E0);
            len = strlen(buf);
            p = buf;
            n = 0;
            while (n != len) {
                n = ComWrite(modemhandle, p, len);
                if ((u32)(n + 2) < 2U) {
                    atcom_reopen_check();
                    return;
                }
                len -= n;
                p += n;
            }
            COM_R_No_1 = 1;
            timeout_ctr = 300;
        } else if (strncmp(at_command, anon_278_003CC3E8, 2) == 0) {
            if (SEL_PLAYER == 1) {
                if (DialType != 0) {
                    strcpy(buf, anon_279_003CC3F0);
                } else {
                    strcpy(buf, anon_280_003CC3F8);
                }
                if (outline_flag != 0 && GAISENTelNo[0] != 0 && CCType == 0) {
                    strcat(buf, GAISENTelNo);
                    strcat(buf, anon_281_003CC400);
                }
                strcat(buf, (char *)YouTelNo);
                strcat(buf, anon_277_003CC3E0);
                len = strlen(buf);
                p = buf;
                n = 0;
                while (n != len) {
                    n = ComWrite(modemhandle, p, len);
                    if ((u32)(n + 2) < 2U) {
                        atcom_reopen_check();
                        return;
                    }
                    len -= n;
                    p += n;
                }
            }
            COM_R_No_0 += 1;
            timeout_ctr = 3600;
            COM_R_No_1 = 0;
            inputbuffer_ctr = 0;
        } else {
            COM_R_No_1 = 1;
            timeout_ctr = 300;
        }
    } else {
        if (--timeout_ctr <= 0) {
            atcom_reopen_check();
            return;
        }
        if (get_modem_one() == 1) {
            inputbuffer_ctr = 0;
            if (strncmp(inputbuffer, anon_282_003CC408, 2) == 0) {
                COM_R_No_1 = 0;
            } else if (strncmp(inputbuffer, echoback_buffer, strlen(inputbuffer)) != 0) {
                atcom_reopen_check();
                return;
            }
        }
    }
}

extern u8 receive_bytes;
extern char anon_318_003CC410[];
extern char anon_319_003CC420[];
extern char anon_320_003CC428[];
extern char anon_321_003CC430[];
extern char anon_322_003CC440[];
extern char anon_323_003CC448[];
extern char anon_324_003CC458[];
extern char anon_325_003CC460[];
void modem_connect_30(void);
void modem_connect_30(void);
void modem_connect_30(void) {
    char buf[0x10];

    if (--timeout_ctr < 0) {
        COM_R_No_0 = 0x15;
        strcpy(inputbuffer, anon_318_003CC410);
        if (SEL_PLAYER == 2) {
            COM_RET = -0x10;
        } else {
            COM_RET = -2;
        }
        return;
    }
    if (get_modem_one() == 1) {
        inputbuffer_ctr = 0;
        if (strncmp(inputbuffer, anon_319_003CC420, 7) == 0) {
            COM_RET = 1;
            COM_R_No_0 += 1;
            timeout_ctr = 0x3C;
            return;
        }
        if (strncmp(inputbuffer, anon_318_003CC410, 10) == 0) {
            COM_RET = -2;
            COM_R_No_0 = 0x15;
            return;
        }
        if (strncmp(inputbuffer, anon_320_003CC428, 4) == 0) {
            COM_RET = -3;
            COM_R_No_0 = 0x15;
            return;
        }
        if (strncmp(inputbuffer, anon_321_003CC430, 11) == 0) {
            COM_RET = -0x14;
            COM_R_No_0 = 0x15;
            return;
        }
        if (strncmp(inputbuffer, anon_322_003CC440, 7) == 0) {
            COM_RET = -4;
            COM_R_No_0 = 0x15;
            return;
        }
        if (strncmp(inputbuffer, anon_323_003CC448, 11) == 0) {
            COM_RET = -5;
            COM_R_No_0 = 0x15;
            return;
        }
        if (strncmp(inputbuffer, anon_324_003CC458, 4) == 0) {
            strcpy(buf, anon_325_003CC460);
            if ((u32)(ComWrite(modemhandle, buf, strlen(buf)) + 2) < 2U) {
                COM_RET = -0xA;
                COM_R_No_0 = 0x15;
                return;
            }
            COM_RET = 2;
            timeout_ctr = 0x1770;
            receive_bytes = 1;
        }
    }
}

s32 ComCarrierCheck(s32);
extern s8 SEL_PLAYER;
extern char anon_356_003CC468[];
extern u8 com_ping_ctr;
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

extern char anon_380_003CC470[];
extern char anon_381_003CC478[];
extern char anon_382_003CC480[];
void modem_connect_50(void);
void modem_connect_50(void) {
    char buf[0x10];

    com_ping_timer[com_ping_ctr]++;
    if (ComCarrierCheck(modemhandle) == 0 || com_ping_timer[com_ping_ctr] > 240) {
        COM_R_No_0 = 0x15;
        COM_RET = -6;
        return;
    }
    if (get_modem_one() == 1) {
        inputbuffer_ctr = 0;
        if (strncmp(inputbuffer, anon_380_003CC470, 4) != 0) {
            return;
        }
        if (++com_ping_ctr < 8) {
            strcpy(buf, anon_381_003CC478);
            if ((u32)(ComWrite(modemhandle, buf, strlen(buf)) + 2) < 2U) {
                COM_RET = -0x12;
                COM_R_No_0 = 0x15;
                return;
            }
        } else {
            com_ping_timer[0] = com_ping_timer[1] = com_ping_timer[2] = (com_ping_timer[3] + com_ping_timer[4] + com_ping_timer[5] + com_ping_timer[6] + com_ping_timer[7] + 5) / 10;
            strcpy(buf, anon_382_003CC480);
            if ((u32)(ComWrite(modemhandle, buf, strlen(buf)) + 2) < 2U) {
                COM_RET = -0x12;
                COM_R_No_0 = 0x15;
                return;
            }
            COM_R_No_0 += 2;
        }
        COM_RET = 0;
        return;
    }
    COM_RET = 0;
}

extern char anon_409_003CC488[];
extern char anon_410_003CC490[];
extern char anon_411_003CC498[];
void modem_connect_60(void);
void modem_connect_60(void);
void modem_connect_60(void) {
    char buf[0x10];
    s8 i;

    if (timeout_ctr != 0) {
        timeout_ctr -= 1;
    }
    if (ComCarrierCheck(modemhandle) == 0 || timeout_ctr == 0) {
        COM_R_No_0 = 0x15;
        COM_RET = -6;
        return;
    }
    if (get_modem_one() == 1) {
        inputbuffer_ctr = 0;
        if (strncmp(inputbuffer, anon_409_003CC488, 4) == 0) {
            strcpy(buf, anon_410_003CC490);
            if ((u32)(ComWrite(modemhandle, buf, strlen(buf)) + 2) < 2U) {
                COM_RET = -0x12;
                COM_R_No_0 = 0x15;
                return;
            }
            com_ping_timer[com_ping_ctr] = timeout_ctr;
            com_ping_ctr += 1;
            COM_RET = 0;
        } else if (strncmp(inputbuffer, anon_411_003CC498, 5) == 0) {
            COM_R_No_0 = 0x10;
            COM_RET = 3;
            for (i = 7; i > 0; i--) {
                com_ping_timer[i] = com_ping_timer[i - 1] - com_ping_timer[i];
            }
            com_ping_timer[0] = com_ping_timer[1] = com_ping_timer[2] = (com_ping_timer[3] + com_ping_timer[4] + com_ping_timer[5] + com_ping_timer[6] + com_ping_timer[7] + 5) / 10;
        }
    } else {
        COM_RET = 0;
    }
}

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

extern s8 USER_PL_ID;
extern s8 VS_PL_ID;
extern u8 CCType;
extern s8 BATTLE_CODE[];
void modem_IO_sync_init(void);
void modem_IO_sync_init(void) {
    s8 i;
    s8 n;

    if (USER_PL_ID == 0) {
        VS_PL_ID = 1;
    } else {
        VS_PL_ID = 0;
    }
    RndInit();
    Sys->unk_03B[0x1B] = -1;
    Sys->unk_03B[0x1C] = -1;
    if (CCType == 0) {
        n = BATTLE_CODE[0xD] - '0';
        n += BATTLE_CODE[0xC] - '0';
        n += (BATTLE_CODE[8] - '0') * 2;
        for (i = 0; i < n; i++) {
            Rnd();
        }
    }
}

extern char anon_282_003CC408[];
extern char anon_411_003CC498[];
extern char anon_497_003CC4C0[];
extern char anon_498_003CC4C8[];
extern char anon_499_003CC4D0[];
s32 match_IO_sync(void);
s32 match_IO_sync(void);
s32 match_IO_sync(void) {
    char buf[0x10];

    if (SYN_RET < 5) {
        COM_ShutDown_Timer += 1;
    }
    if (COM_ShutDown_Timer > 1200) {
        COM_RET = 0;
        SYN_RET = 0;
        return -1;
    }
    switch (SYN_RET) {
    case 0:
        if (SEL_PLAYER == 1) {
            strcpy(buf, anon_497_003CC4C0);
            if ((u32)(ComWrite(modemhandle, buf, strlen(buf)) + 2) < 2U) {
                COM_RET = -6;
                SYN_RET = -1;
                COM_R_No_0 = 0x15;
                return -1;
            }
            SYN_RET = 2;
        } else {
            SYN_RET = 1;
        }
        inputbuffer_ctr = 0;
        break;
    case 1:
    case 3:
        if (get_modem_one() == 1) {
            inputbuffer_ctr = 0;
            if (strncmp(inputbuffer, anon_498_003CC4C8, 5) == 0) {
                strcpy(buf, anon_499_003CC4D0);
                if ((u32)(ComWrite(modemhandle, buf, strlen(buf)) + 2) < 2U) {
                    COM_RET = -6;
                    SYN_RET = -1;
                    COM_R_No_0 = 0x15;
                    return -1;
                }
                COM_ShutDown_Timer = 0;
                SYN_RET = 3;
            } else if (strncmp(inputbuffer, anon_411_003CC498, 5) == 0) {
                COM_ShutDown_Timer = 0;
                SYN_RET = 5;
            }
        }
        break;
    case 2:
        if (get_modem_one() == 1) {
            inputbuffer_ctr = 0;
            if (strncmp(inputbuffer, anon_282_003CC408, 2) == 0) {
                strcpy(buf, anon_382_003CC480);
                if ((u32)(ComWrite(modemhandle, buf, strlen(buf)) + 2) < 2U) {
                    COM_RET = -6;
                    SYN_RET = -1;
                    COM_R_No_0 = 0x15;
                    return -1;
                }
                COM_ShutDown_Timer = 0;
                SYN_RET = 4;
            }
        }
        break;
    case 4:
        if (--com_ping_timer[1] <= 0) {
            COM_ShutDown_Timer = 0;
            SYN_RET = 5;
        }
        break;
    }
    return SYN_RET;
}

INCLUDE_ASM("asm/nonmatchings/modem_19ADC0", match_IO_read_out);

s32 ComRead(s32, s8 *, s32);
extern u8 shutdown_flag;
extern u8 receive_bytes;
extern u8 *buffer_ptr;
extern u8 received_buffer[];
s32 match_IO_read_in(void);
s32 match_IO_read_in(void);
s32 match_IO_read_in(void) {
    s32 n;
    u16 *dst;
    u16 *p;
    s32 wp;
    s32 i;
    u16 *src;
    SW_QUEUE *q;

    receive_bytes = 0;
    n = ComRead(modemhandle, (s8 *)received_buffer, 0x100);
    receive_bytes = n;
    buffer_ptr = received_buffer;
    if ((u32)(n + 2) < 2U) {
        shutdown_flag = 1;
        return 0;
    }
    do {
        while (com_rd_ctr < 0x14U) {
            if (n == 0) {
                break;
            }
            memcpy((u8 *)com_rd_work + com_rd_ctr, buffer_ptr, 1);
            buffer_ptr += 1;
            com_rd_ctr += 1;
            n -= 1;
        }
        if (com_rd_ctr == 0x14) {
            wp = sw_queue_wp[VS_PL_ID];
            dst = (u16 *)&switch_queue[VS_PL_ID][wp];
            src = com_rd_work;
            for (i = 0; i < sizeof(SW_QUEUE); i += 2) {
                *dst++ = *src;
                src += 2;
            }
            q = &switch_queue[VS_PL_ID][wp];
            if (q->pad_type & 0x10) {
                if ((p = editcol_rx_ptr) != 0) {
                    *p++ = com_rd_work[8];
                    editcol_rx_ptr = p;
                }
                q->pad_type &= ~0x10;
            }
            if (q->no != wp) {
                shutdown_flag = 1;
                return 0;
            }
            sw_queue_wp[VS_PL_ID] = (wp + 1) & 0x3F;
            COM_ShutDown_Timer = 0;
            com_rd_ctr = 0;
            if (com_read_init != 0) {
                com_read_init -= 1;
            }
        } else if (sw_queue_rp == sw_queue_wp[VS_PL_ID]) {
            if (com_read_init == 0) {
                read_wait = 1;
            }
            if (++COM_ShutDown_Timer > ((com_load_flag[VS_PL_ID] & 1) ? 0x834 : 0x384)) {
                shutdown_flag = 1;
            }
            return 0;
        }
    } while (n != 0);
    return 1;
}

extern u16 Psw[];
extern u16 Csw[];
extern u8 shutdown_flag;
extern s8 USER_PL_ID;
extern s8 VS_PL_ID;
extern u8 com_read_init;
extern u8 my_pad_type;
extern u8 read_wait;
extern u16 sw_queue_rp;
extern u16 sw_queue_wp[2];
u8 GetPerData(void);
s32 match_IO_read_in(void);
void match_IO_read_out(u16, u16);
s32 match_IO_read(void);
s32 match_IO_read(void) {
    if (ComCarrierCheck(modemhandle) == 0 || tsgModemFound == 0) {
        shutdown_flag = 1;
        return -1;
    }
    my_pad_type = GetPerData();
    match_IO_read_out(Psw[0], Csw[0]);
    read_wait = 0;
    match_IO_read_in();
    if (shutdown_flag != 0) {
        return -1;
    }
    if (sw_queue_rp != sw_queue_wp[USER_PL_ID]) {
        if (sw_queue_rp != sw_queue_wp[VS_PL_ID] && com_read_init == 0) {
            return 1;
        }
    }
    return 0;
}

extern SW_QUEUE switch_queue[][0x40];
extern NET_SW NetPsw[];
extern NET_SW NetCsw[];
extern PLW player_work[];
extern u8 com_pad_type[2];
extern u8 com_load_flag[2];
void match_IO_get(void);
void match_IO_get(void) {
    s32 i;
    SW_QUEUE *q;
    u16 psw;
    u16 csw;

    for (i = 0; i < 2; i++) {
        q = &switch_queue[i][sw_queue_rp];
        psw = q->psw;
        csw = q->csw;
        NetPsw[i].old = *(u16 *)&NetPsw[i].now;
        NetPsw[i].now = psw;
        NetPsw[i].on = ~NetPsw[i].old & NetPsw[i].now;
        NetPsw[i].off = NetPsw[i].old & ~NetPsw[i].now;
        NetCsw[i].old = *(u16 *)&NetCsw[i].now;
        NetCsw[i].now = csw;
        NetCsw[i].on = ~NetCsw[i].old & NetCsw[i].now;
        NetCsw[i].off = NetCsw[i].old & ~NetCsw[i].now;
        com_pad_type[i] = q->pad_type;
        CS_key_repeat(&NetPsw[i]);
        if (i == VS_PL_ID) {
            com_load_flag[i] = q->load_flag;
        }
    }
    sw_queue_rp++;
    sw_queue_rp &= 0x3F;
    player_work[0].psw_src = (u16 *)&NetPsw[0];
    player_work[1].psw_src = (u16 *)&NetPsw[1];
    player_work[0].lever_src = (u16 *)&NetCsw[0];
    player_work[1].lever_src = (u16 *)&NetCsw[1];
}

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

void Add_BattleCount(void);
s32 ReBattle_Rule_Check(void);
s32 ReBattle_Rule_Check(void) {
    s8 rule;

    if (CS_net_rule[0x11] != 0) {
        return 0;
    }
    rule = CS_net_rule[0x10];
    if (rule == 0 || rule > 10) {
        return 0;
    }
    if ((s8)(BATTLE_CNT + 1) >= rule) {
        return 0;
    }
    Add_BattleCount();
    return 1;
}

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

s32 rebattle_button_ck(u16 sw, u8 type);
s32 rebattle_button_ck(u16 sw, u8 type) {
    s32 ret;

    ret = 0;
    switch (type) {
    case 2:
        if (sw & 0x10) {
            ret |= 1;
        }
        if (sw & 0x40) {
            ret |= 1;
        }
        if (sw & 0x20) {
            ret |= 2;
        }
        break;
    case 1:
        if (sw & 0x10) {
            ret |= 1;
        }
        if (sw & 0x20) {
            ret |= 2;
        }
        break;
    case 3:
        if (sw & 0x20) {
            ret |= 1;
        }
        if (sw & 0x10) {
            ret |= 2;
        }
        break;
    }
    return ret;
}

extern NET_SW NetPsw[];
extern u8 com_pad_type[2];
extern s16 Vs_Cnt_0;
void rebattle_select_sub(void);
void rebattle_select_sub(void) {
    s32 i;
    u16 sw;
    s32 ret;

    for (i = 0; i < 2; i++) {
        if (net_push_on[i] == 0) {
            sw = NetPsw[i].on;
            ret = rebattle_button_ck(sw, com_pad_type[i]);
            if (ret & 1) {
                net_push_on[i] = net_cursor[i] + 1;
                Vs_Cnt_0 = 0x1E;
                Sound_Heart_SYSTEM(USER_PL_ID * 2, 0x92);
            } else if (ret & 2) {
                net_cursor[i] = 1;
            }
            if (BATTLE_CNT >= MAX_REBATTLE || Play_Junle != 0) {
                net_cursor[i] = 1;
            } else if (sw & 8) {
                if (net_cursor[i] <= 0) {
                    net_cursor[i] += 1;
                    Sound_Heart_SYSTEM(USER_PL_ID * 2, 0x90);
                }
            } else if (sw & 4) {
                if (net_cursor[i] > 0) {
                    net_cursor[i] -= 1;
                    Sound_Heart_SYSTEM(USER_PL_ID * 2, 0x90);
                }
            }
        }
    }
}

extern u8 rebattle_flag;
void rebattle_check01(void);
void rebattle_check01(void);
void rebattle_check01(void) {
    if (screen_fade_ck() != 0) {
        return;
    }
    switch (match_IO_read()) {
    case 1:
        match_IO_get();
        if (Vs_Cnt_1 == 0) {
            rebattle_select_sub();
        } else {
            Vs_Cnt_1 -= 1;
            break;
        }
        if (rebattle_timer != 0 && --rebattle_timer == 0) {
            net_cursor[1] = 1;
            net_cursor[0] = 1;
            net_push_on[1] = 2;
            net_push_on[0] = 2;
            Vs_Cnt_0 = 0x1E;
        }
        if (net_push_on[0] == 1 && net_push_on[1] == 1) {
            rebattle_timer = 0;
            com_load_set(1);
            if (--Vs_Cnt_0 == 0) {
                rebattle_flag = 1;
                com_ping_timer[0] = com_ping_timer[1] = com_ping_timer[2] = (com_ping_timer[3] + com_ping_timer[4] + com_ping_timer[5] + com_ping_timer[6] + com_ping_timer[7] + 5) / 10;
            } else if (Vs_Cnt_0 == 0x10) {
                screen_fade_set(0, 0, 6);
            }
        } else if (net_push_on[0] == 2 || net_push_on[1] == 2) {
            rebattle_timer = 0;
            if (--Vs_Cnt_0 == 0) {
                COM_R_No_5 += 1;
                net_cursor[1] = 1;
                net_cursor[0] = 1;
                net_push_on[1] = 2;
                net_push_on[0] = 2;
            }
        }
        break;
    case -1:
        if (--shut_cnt0 == 0) {
            shutdown_flag = 0;
            COM_R_No_5 += 1;
        }
        net_cursor[1] = 1;
        net_cursor[0] = 1;
        net_push_on[1] = 2;
        net_push_on[0] = 2;
        break;
    case 0:
        break;
    }
}

void rebattle_check02(void);
void rebattle_check02(void) {
    if (modem_finish() == 0) {
        COM_R_No_6 = 0;
        NET_FLAG = 2;
        COM_R_No_5 += 1;
    }
}

void tk_disp_dialog2(s32, void *);
typedef struct {
    char id[8];
    char name[0x14];
    s32 count;
} FRIEND_DATA;
extern FRIEND_DATA Friend_data[50];
extern FRIEND_DATA tmp_friend_data[50];
extern u8 CS_net_Tomodachi[];
extern char VS_USER_ID[8];
extern char VS_USER_HANDLE[];
extern s16 Vs_Cnt_3;
extern s8 Cursor_ptr;
extern s8 dialog_signal;
extern u8 memory_card_use_flag;
extern s8 memory_card_port;
extern s8 memory_card_socket;
extern char anon_856[];
void nfSetColor(s32);
void nfDisp(char *, f32, f32, f32);
s32 netfile_save_sub(s32, s32);
void bookmark(void);
void bookmark(void);
void bookmark(void) {
    char zen[8];
    char num[8];
    s16 t;
    u16 i;
    u16 found;
    s32 ret;

    switch (COM_R_No_6) {
    case 0:
        COM_R_No_6 += 1;
        Cursor_ptr = 0;
        Dcon_Work_Init();
        tk_bg_set();
        Vs_Cnt_0 = 0x14;
        screen_fade_set(0xFF000000, 0x14, 0);
        break;
    case 1:
        if (--Vs_Cnt_0 != 0) {
            break;
        }
        COM_R_No_6 += 1;
        Vs_Cnt_3 = 1200;
        Vs_Cnt_1 = 0;
        found = 0;
        for (i = 0; i < 50; i++) {
            if (strcmp(Friend_data[i].id, VS_USER_ID) == 0) {
                found = 1;
                break;
            }
        }
        if (!found) {
            Vs_Cnt_0 = 0x22;
            tk_disp_dialog2(0x20, &Cursor_ptr);
        } else {
            COM_R_No_6 = 5;
            Vs_Cnt_0 = 1;
            Vs_Cnt_1 = 1;
        }
        break;
    case 2:
        if (--Vs_Cnt_0 == 0) {
            COM_R_No_6 += 1;
        }
        break;
    case 3:
        t = Vs_Cnt_3;
        if (t < 0) {
            t = 0;
        }
        nfSetColor(4);
        sprintf(num, anon_856, (u16)(t / 60));
        han2zen(num, zen);
        nfDisp(zen, 296.0f, 368.0f, 2.0f);
        if (tk_sw_on_ck(0x20) != 0) {
            if (Cursor_ptr == 0) {
                Vs_Cnt_1 = 1;
            } else {
                Vs_Cnt_1 = 2;
            }
            dialog_signal = 1;
            COM_R_No_6 += 1;
            Vs_Cnt_0 = 0x10;
            Sound_Heart_SYSTEM(USER_PL_ID * 2, 0x92);
        } else if (tk_sw_on_ck(0x10) != 0 || --Vs_Cnt_3 == 0) {
            Vs_Cnt_1 = 2;
            Vs_Cnt_0 = 2;
            COM_R_No_6 += 1;
            Sound_Heart_SYSTEM(USER_PL_ID * 2, 0x93);
        } else {
            tk_lever_ck(&Cursor_ptr, 1, 2);
        }
        break;
    case 4:
        if (--Vs_Cnt_0 != 0) {
            break;
        }
        COM_R_No_6 += 1;
        Vs_Cnt_0 = 0xE;
        tk_erase_dialog(0x20);
    case 5:
        if (--Vs_Cnt_0 != 0) {
            break;
        }
        memcpy(tmp_friend_data, Friend_data, sizeof(FRIEND_DATA) * 50);
        if (Vs_Cnt_1 == 1) {
            found = 0;
            for (i = 0; i < 50; i++) {
                if (*(u8 *)Friend_data[i].id == 0) {
                    found = 1;
                    strcpy(Friend_data[i].id, VS_USER_ID);
                    strcpy(Friend_data[i].name, VS_USER_HANDLE);
                    Friend_data[i].count = 1;
                    break;
                }
                if (strncmp(Friend_data[i].id, VS_USER_ID, 6) == 0) {
                    found = 2;
                    strcpy(Friend_data[i].name, VS_USER_HANDLE);
                    if (Friend_data[i].count != -1) {
                        Friend_data[i].count += 1;
                    }
                    break;
                }
            }
            if (found) {
                if (memory_card_use_flag != 0) {
                    COM_R_No_6 = 6;
                    netfile_save_sub_init();
                    memcpy(CS_net_Tomodachi, Friend_data, sizeof(FRIEND_DATA) * 50);
                } else if (found == 1) {
                    COM_R_No_6 = 7;
                    Vs_Cnt_0 = 0x22;
                    tk_disp_dialog(0x15);
                    Vs_Cnt_3 = 0x15;
                } else {
                    COM_R_No_6 = 0xA;
                }
            } else {
                COM_R_No_6 = 7;
                Vs_Cnt_0 = 0x22;
                Vs_Cnt_1 = 3;
                tk_disp_dialog(0x16);
                Vs_Cnt_3 = 0x16;
            }
        } else {
            COM_R_No_6 = 7;
            Vs_Cnt_0 = 0x22;
            tk_disp_dialog(0x42);
            Vs_Cnt_3 = 0x42;
        }
        break;
    case 6:
        ret = netfile_save_sub(memory_card_socket, memory_card_port);
        if (ret != 0) {
            COM_R_No_6 = 0xA;
        }
        if (ret < 0) {
            memcpy(Friend_data, tmp_friend_data, sizeof(FRIEND_DATA) * 50);
            memcpy(CS_net_Tomodachi, tmp_friend_data, sizeof(FRIEND_DATA) * 50);
        }
        break;
    case 7:
        if (--Vs_Cnt_0 == 0) {
            COM_R_No_6 += 1;
            Vs_Cnt_0 = 0xB4;
        }
        break;
    case 8:
        if (--Vs_Cnt_0 <= 0x78) {
            if (Vs_Cnt_0 == 0) {
                COM_R_No_6 = 9;
                tk_erase_dialog((u8)Vs_Cnt_3);
                Vs_Cnt_0 = 0xE;
            }
            if (tk_sw_on_ck(0x30) != 0) {
                COM_R_No_6 = 9;
                tk_erase_dialog((u8)Vs_Cnt_3);
                Vs_Cnt_0 = 0xE;
            }
        }
        break;
    case 9:
        if (--Vs_Cnt_0 == 0) {
            COM_R_No_6 = 0xA;
        }
        break;
    case 10:
        break;
    }
}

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

extern s8 Cursor_ptr;
extern s8 dialog_signal;
s32 tk_replay_save(void);
s32 tk_replay_save(void);
s32 tk_replay_save(void) {
    switch (COM_R_No_6) {
    case 0:
        COM_R_No_6 += 1;
        Dcon_Work_Init();
        tk_bg_set();
        Vs_Cnt_0 = 0x14;
        screen_fade_set(0xFF000000, 0x14, 0);
        break;
    case 1:
        if (--Vs_Cnt_0 != 0) {
            break;
        }
        COM_R_No_6 += 1;
    case 2:
        COM_R_No_6 += 1;
        Vs_Cnt_0 = 0x22;
        Cursor_ptr = 0;
        Vs_Cnt_1 = 0;
        tk_disp_dialog2(0x54, &Cursor_ptr);
    case 3:
        if (--Vs_Cnt_0 == 0) {
            COM_R_No_6 += 1;
        }
        break;
    case 4:
        if (tk_sw_on_ck(0x20) != 0) {
            COM_R_No_6 += 1;
            Sound_Heart_SYSTEM(USER_PL_ID * 2, 0x92);
            dialog_signal = 1;
            Vs_Cnt_1 = Cursor_ptr;
            Vs_Cnt_0 = 0x10;
        } else if (tk_sw_on_ck(0x10) != 0) {
            Sound_Heart_SYSTEM(USER_PL_ID * 2, 0x93);
            Vs_Cnt_0 = 0;
            COM_R_No_6 += 1;
            Vs_Cnt_1 = 1;
        } else {
            tk_lever_ck(&Cursor_ptr, 1, 2);
        }
        break;
    case 5:
        Vs_Cnt_0 -= 1;
        if (Vs_Cnt_0 < 0) {
            COM_R_No_6 += 1;
            Vs_Cnt_0 = 0xE;
            tk_erase_dialog(0x54);
        }
        break;
    case 6:
        if (--Vs_Cnt_0 == 0) {
            if (Vs_Cnt_1 == 0) {
                COM_R_No_6 = 7;
                Vs_Cnt_0 = 0x14;
                screen_fade_set(-1, 0x14, 1);
            } else {
                screen_fade_set(0xFF000000, 0x14, 1);
                Vs_Cnt_0 = 0x14;
                COM_R_No_6 = 0xA;
            }
        }
        break;
    case 7:
        if (--Vs_Cnt_0 != 0) {
            break;
        }
        COM_R_No_6 += 1;
        Sys->unk_000[5] = 0;
    case 8:
        rebattle_flag = 3;
        if (replay_save_move() != 0) {
            COM_R_No_6 += 1;
        }
        break;
    case 9:
        return 1;
    case 10:
        if (--Vs_Cnt_0 == 0) {
            return 1;
        }
        break;
    }
    return 0;
}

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

extern s8 inputbuffer[];
extern s8 inputsubbuffer[];
extern s8 inputsubbuffer_ctr;
s32 get_modem_one(void) {
    s32 n;
    s32 i;
    s32 found;
    s32 len;
    s32 j;

    n = 0x40 - inputsubbuffer_ctr;
    if (n == 0) {
        return -1;
    }
    n = ComRead(modemhandle, &inputsubbuffer[inputsubbuffer_ctr], n);
    if ((u32)(n + 2) < 2U) {
        COM_RET = -0x12;
        COM_R_No_0 = 0x15;
        return 0;
    }
    inputsubbuffer_ctr += n;
    for (i = 0, found = 0; i < inputsubbuffer_ctr; i++) {
        if (inputsubbuffer[i] == '\n' || inputsubbuffer[i] == '\r') {
            found = 1;
            len = i;
            break;
        }
    }
    if (found != 0) {
        for (i = 0; i < len; i++) {
            inputbuffer[i] = inputsubbuffer[i];
            inputbuffer_ctr++;
        }
        inputbuffer[i] = 0;
        do {
            len++;
        } while (inputsubbuffer[len] == '\n' || inputsubbuffer[len] == '\r');
        for (j = 0; j < inputsubbuffer_ctr; j++) {
            inputsubbuffer[j] = inputsubbuffer[len + j];
        }
        inputsubbuffer_ctr -= len;
        return inputbuffer_ctr != 0;
    }
    return 0;
}
