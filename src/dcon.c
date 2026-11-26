#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef union { s8 a[0x1000]; struct { s8 p1_u8[0x1]; u8 f1_u8; }; struct { s8 p2_s8[0x2]; s8 f2_s8; }; struct { s8 p3_s8[0x3]; s8 f3_s8; }; struct { s8 p4_s8[0x4]; s8 f4_s8; }; struct { s8 p4_u8[0x4]; u8 f4_u8; }; struct { s8 p5_s8[0x5]; s8 f5_s8; }; struct { s8 p5_u8[0x5]; u8 f5_u8; }; struct { s8 p8_s16[0x8]; s16 f8_s16; }; } dcon_tk_w_W;
void dcon_dummy();

void dcon_dummy(void) {

}

extern dcon_tk_w_W dcon_tk_w;
extern s32 ReplayWork[];
extern s8 Play_Junle;
extern s8 bgm_play_flag;
extern s32 download_data_length;
extern s32 *download_ptr;
extern s16 download_split;
extern s16 read_download_num;
void dcon_task_init();
void dcon_task_init(void) {
    memset((s32) dcon_tk_w.a, 0, 0x1A);
    tk_blacklist_init();
    bgm_play_flag = 1;
    download_ptr = ReplayWork;
    download_data_length = 0x3980;
    download_split = 0x1C;
    Play_Junle = 0;
    read_download_num = 0x180;
}

void net_char_load();
void tk_sw_set(void);
extern s8 kbd_act_flag;
extern s8 dialog_act;
M2C_UNK kbdExecServer();
s32 usbkbdm_init_0036ABF0();
extern void (*net_jmp_tbl__61[])();
extern s8 vms_check_flag;
s32 dcon_task(void);
s32 dcon_task(void) {
    tk_sw_set();
    switch (dcon_tk_w.a[0] & 0xFF) {   /* irregular */
    case 0:
        vms_check_flag = 0;
        kbd_act_flag = 0;
        dialog_act = 0;
        if (usbkbdm_init_0036ABF0() == 0) {
            dcon_tk_w.a[0] = (dcon_tk_w.a[0] & 0xFF) + 1;
        }
block_17:
        break;
    case 1:
        kbdExecServer();
        net_jmp_tbl__61[dcon_tk_w.f1_u8]();
        goto block_17;
    case 2:
        *(s32 *)&dcon_tk_w.a[0] = 0;
        *(s32 *)&dcon_tk_w.a[4] = 0;
        if (bgm_play_flag == 0) {
            CpSnd_stream_play(0x1D);
            sdStrVolumeSetN(0);
            CpSnd_BGM_fade_in(0x1E, 0);
            bgm_play_flag = 1;
        }
        Dcon_Work_Init();
        nfExit();
        return 2;
    case 3:
        *(s32 *)&dcon_tk_w.a[0] = 0x201;
        *(s32 *)&dcon_tk_w.a[4] = 0;
        kbd_act_flag = 0;
        Dcon_Work_Init();
        net_char_load(0);
        if (bgm_play_flag == 0) {
            CpSnd_stream_play(0x1D);
            sdStrVolumeSetN(0);
            CpSnd_BGM_fade_in(0x1E, 0);
            bgm_play_flag = 1;
        }
        goto block_17;
    case 4:
        *(s32 *)&dcon_tk_w.a[0] = 0;
        *(s32 *)&dcon_tk_w.a[4] = 0;
        Dcon_Work_Init();
        bg_set(1);
        nfExit();
        if (bgm_play_flag == 0) {
            CpSnd_stream_play(0x1D);
            sdStrVolumeSetN(0);
            CpSnd_BGM_fade_in(0x1E, 0);
            bgm_play_flag = 1;
        }
        return 1;
    }
    return 0;
}

extern dcon_tk_w_W dcon_tk_w;
void dcon_exit();
void dcon_exit(void) {
    dcon_tk_w.a[0] = 2;
}

void dcon_exit2();
void dcon_exit2(void) {
    dcon_tk_w.a[0] = 3;
}

void dcon_exit3();
void dcon_exit3(void) {
    dcon_tk_w.a[0] = 4;
}

extern u8 COM_R_No_0;
extern s8 COM_R_No_1;
extern u8 COM_R_No_2;
extern s8 COM_R_No_3;
void dcon_init(void);
void dcon_init(void) {
    if (LoadBusyCheck() == 0) {
        Dcon_Work_Init();
        net_char_load(0);
        COM_R_No_0 = 0;
        COM_R_No_1 = 0;
        COM_R_No_2 = 0;
        COM_R_No_3 = 0;
        dcon_tk_w.f1_u8 += 1;
        dcon_tk_w.f2_s8 = 0;
        dcon_tk_w.f3_s8 = 0;
        dcon_tk_w.f4_s8 = 0;
        dcon_tk_w.f5_s8 = 0;
    }
}

extern u8 network_work[];
extern s8 reset_NG_flag;
void network_modem_realize(void);
void network_modem_realize(void) {
    u8 st;
    s16 r;

    reset_NG_flag = 1;
    st = dcon_tk_w.f2_s8;
    switch (st) {
    case 0:
        dcon_tk_w.f2_s8 = st + 1;
        dcon_tk_w.f3_s8 = 0;
        dcon_tk_w.f4_s8 = 0;
        Dcon_Work_Init();
        memset((s32) network_work, 0, 0x34);
        break;
    case 1:
        r = nwSetMenu_ModemRealize((s32 *) network_work);
        switch (r) {
        case 0:
            break;
        case 1:
            dcon_tk_w.f1_u8 += 1;
            dcon_tk_w.f2_s8 = 0;
            dcon_tk_w.f3_s8 = 0;
            break;
        case 2:
        case 3:
            dcon_exit();
            break;
        case 4:
            dcon_tk_w.f1_u8 += 1;
            dcon_tk_w.f2_s8 = 0;
            dcon_tk_w.f3_s8 = 0;
            break;
        }
        break;
    }
}

extern void (*net_jmp_tbl__112[])();
extern s8 NET_FLAG;
extern u8 dcon_free_w[];
extern u8 Net_mode_state;
extern u8 USER_COMMENT[];
extern u8 SEARCH_ID[8];
void network_select_menu(void);
void network_select_menu(void) {
    u8 st;
    u8 r;

    st = dcon_tk_w.f2_s8;
    switch (st) {
    case 0:
        dcon_tk_w.f2_s8 = st + 1;
        dcon_tk_w.f3_s8 = 0;
        dcon_tk_w.f4_s8 = 0;
        NET_FLAG = 0;
        Dcon_Work_Init();
        memset((s32) dcon_free_w, 0, 0x20);
        memset((s32) SEARCH_ID, 0, 8);
        memset((s32) USER_COMMENT, 0, 0x80);
        break;
    case 1:
        r = netSetMenu_NetworkMode(dcon_free_w);
        switch (r) {
        case 0:
            Net_mode_state = 1;
            dcon_tk_w.f2_s8 = (dcon_tk_w.a[2] & 0xFF) + 1;
            dcon_tk_w.f3_s8 = r;
            break;
        case 1:
            Net_mode_state = 0;
            dcon_tk_w.f2_s8 = (dcon_tk_w.a[2] & 0xFF) + 1;
            dcon_tk_w.f3_s8 = r;
            break;
        case 3:
            Net_mode_state = 2;
            dcon_tk_w.f2_s8 = (dcon_tk_w.a[2] & 0xFF) + 1;
            dcon_tk_w.f3_s8 = r;
            break;
        case 2:
        case 4:
            dcon_tk_w.f2_s8 = (dcon_tk_w.a[2] & 0xFF) + 1;
            dcon_tk_w.f3_s8 = r;
            break;
        case 5:
            dcon_exit();
            break;
        }
        break;
    case 2:
        net_jmp_tbl__112[dcon_tk_w.a[3] & 0xFF]();
        break;
    }
}

s32 netEnter_UserInfomarion(u8 *);
extern u8 network_work[];
void new_connect(void);
void new_connect(void) {
    s16 ret;

    switch (dcon_tk_w.f4_u8) {
    case 0:
        dcon_tk_w.f4_u8 += 1;
        Dcon_Work_Init();
        memset(network_work, 0, 0x34);
        network_work[6] = 0;
        /* fallthrough */
    case 1:
        ret = netEnter_UserInfomarion(network_work);
        switch (ret) {
        case 0:
            dcon_tk_w.f2_s8 = 2;
            dcon_tk_w.f3_s8 = 1;
            dcon_tk_w.f4_u8 = 0;
            dcon_tk_w.f5_s8 = 0;
            break;
        case 1:
            dcon_tk_w.f2_s8 = 0;
            dcon_tk_w.f4_u8 = 0;
            break;
        }
        break;
    }
}

extern u8 network_work[];
void change_connect(void);
void change_connect(void) {
    s16 ret;

    switch (dcon_tk_w.f4_u8) {
    case 0:
        dcon_tk_w.f4_u8 += 1;
        Dcon_Work_Init();
        memset(network_work, 0, 0x34);
        network_work[6] = 1;
        /* fallthrough */
    case 1:
        ret = netEnter_UserInfomarion(network_work);
        switch (ret) {
        case 0:
            dcon_tk_w.f2_s8 = 2;
            dcon_tk_w.f3_s8 = 1;
            dcon_tk_w.f4_u8 = 0;
            dcon_tk_w.f5_s8 = 0;
            break;
        case 1:
            dcon_tk_w.f2_s8 = 0;
            dcon_tk_w.f4_u8 = 0;
            break;
        }
        break;
    }
}

extern u8 dcon_free_w[];
void continue_connect(void) {
    switch (dcon_tk_w.f4_u8) {
    case 0:
        dcon_tk_w.f4_u8 += 1;
        Dcon_Work_Init();
        memset((s32)(void *)dcon_free_w, 0, 0x20);
    case 1:
        dcon_tk_w.f1_u8 += 1;
        dcon_tk_w.f2_s8 = 0;
        dcon_tk_w.f3_s8 = 0;
        dcon_tk_w.f4_u8 = 0;
        dcon_tk_w.f5_s8 = 0;
        break;
    }
}

s32 nwSetMenu_RulesAndRegulation(s32 *);
void rules_and_regulation(void);
void rules_and_regulation(void) {
    u8 st;
    s16 r;

    st = dcon_tk_w.f4_u8;
    switch (st) {
    case 0:
        dcon_tk_w.f4_u8 = st + 1;
        Dcon_Work_Init();
        memset((s32) network_work, 0, 0x34);
        /* fallthrough */
    case 1:
        r = nwSetMenu_RulesAndRegulation((s32 *) network_work);
        switch (r) {
        case 0:
            Dcon_Work_Init();
            dcon_tk_w.f2_s8 = 0;
            dcon_tk_w.f4_u8 = 0;
            net_char_load(0);
            break;
        case -1:
            break;
        }
        break;
    }
}

void draw_dm23();
extern u8 net_draw_skip;
extern u8 NtsDISP_USER_MESS[];
extern u8 NtsDISP_USER_MESS_G[];
extern u8 keep_mess[];
void mess_setting(void);
void mess_setting(void) {
    u8 st;
    s32 var_s0;
    u8 *var_s1;
    u8 *var_s2;
    u8 *var_s3;
    s16 r;

    st = dcon_tk_w.f4_u8;
    switch (st) {
    case 0:
        dcon_tk_w.f4_u8 = st + 1;
        Dcon_Work_Init(st);
        memset((s32) network_work, 0, 0x34);
        memset((s32) keep_mess, 0, 0x6C);
        var_s1 = NtsDISP_USER_MESS_G;
        var_s2 = NtsDISP_USER_MESS;
        var_s3 = keep_mess;
        var_s0 = 0;
        do {
            memcpy(var_s2, var_s1, 0x10);
            memcpy(var_s3, var_s1, 0x10);
            var_s0 += 1;
            var_s1 += 0x12;
            var_s2 += 0x12;
            var_s3 += 0x12;
        } while (var_s0 < 6);
        /* fallthrough */
    case 1:
        r = nwSetMenu_BalloonMessage((s32 *) network_work);
        switch (r) {
        case 1:
            dcon_tk_w.f4_u8 += 1;
            break;
        case -2:
            dcon_tk_w.f2_s8 = 0;
            dcon_tk_w.f4_u8 = 0;
            break;
        }
        break;
    case 2:
        dcon_tk_w.f4_u8 = st + 1;
        memory_card_move_init(st);
        break;
    case 3:
        if (memory_card_move(1) != 0) {
            Dcon_Work_Init();
            dcon_tk_w.f2_s8 = 0;
            dcon_tk_w.f4_u8 = 0;
            net_char_load(0);
            break;
        }
        net_draw_skip = 1;
        GameTransSet((s32 *) draw_dm23);
        break;
    }
}

void network_data_load(void);
void network_data_load(void) {
    dcon_tk_w.f1_u8 += 1;
    dcon_tk_w.f2_s8 = 0;
    dcon_tk_w.f3_s8 = 0;
    dcon_tk_w.f4_s8 = 0;
}

s32 go_kiyaku(void *);
void network_rules_and_regulation(void);
void network_rules_and_regulation(void) {
    u8 temp_a0;
    s16 ret;

    temp_a0 = dcon_tk_w.a[2];
    switch (temp_a0) {
    case 0:
        dcon_tk_w.a[2] = temp_a0 + 1;
        Dcon_Work_Init();
        memset((s32)(void *)dcon_free_w, 0, 0x20);
        /* fallthrough */
    case 1:
        ret = go_kiyaku(dcon_free_w);
        switch (ret) {
        case 1:
            dcon_tk_w.f1_u8 += 1;
            dcon_tk_w.f2_s8 = 0;
            dcon_tk_w.f3_s8 = 0;
            dcon_tk_w.f4_s8 = 0;
            dcon_tk_w.f5_s8 = 0;
            break;
        case 2:
            dcon_tk_w.f1_u8 = 2;
            dcon_tk_w.f2_s8 = 0;
            dcon_tk_w.f3_s8 = 0;
            dcon_tk_w.f4_s8 = 0;
            dcon_tk_w.f5_s8 = 0;
            break;
        }
        break;
    }
}

extern u8 shutdown_flag;
extern s16 Vs_Cnt_0;
extern s16 Vs_Cnt_1;
extern s8 SYN_RET;
extern s8 dialog_signal;
s32 modem_connect();
s32 match_IO_sync();
s32 modem_finish();
void tk_disp_dialog2(u8 arg0, s32 arg1);
void Set_DirectModemError(s32 arg0);
static void Set_PPPModemError(s8 arg0);
void network_connect(void) {
    u8 st;

    switch (dcon_tk_w.f4_u8) {
    case 0:
        switch (dcon_tk_w.f5_u8) {
        case 0:
            Dcon_Work_Init();
            dcon_tk_w.f5_u8 += 1;
            net_char_load(1);
            modem_connect_init();
            shutdown_flag = 0;
            memset((s32)(void *)dcon_free_w, 0, 0x20);
            CpSnd_BGM_fade_out(0x1E, 0);
            dcon_tk_w.f8_s16 = 0x20;
            break;
        case 1:
            if (--dcon_tk_w.f8_s16 <= 0) {
                bgm_play_flag = 0;
                dcon_tk_w.f4_u8 += 1;
                dcon_tk_w.f5_u8 = 0;
            }
            break;
        }
        break;
    case 1:
        switch ((s8)modem_connect()) {
        case 3:
            dcon_tk_w.f4_u8 += 1;
            modem_IO_sync_init();
            break;
        case -1:
            Set_DirectModemError(0x25);
            break;
        case -2:
            Set_DirectModemError(8);
            break;
        case -20:
        case -3:
            Set_DirectModemError(8);
            break;
        case -4:
            Set_DirectModemError(0xA);
            break;
        case -5:
            Set_DirectModemError(0x25);
            break;
        case -6:
            Set_DirectModemError(8);
            break;
        case -18:
        case -7:
            Set_DirectModemError(7);
            break;
        case -8:
            Set_PPPModemError(0x4B);
            break;
        case -9:
            if (modem_finish() == 0) {
                dcon_exit2();
            }
            break;
        case -10:
            Set_DirectModemError(0x44);
            break;
        case -16:
            Set_DirectModemError(0x4F);
            break;
        case -11:
            dcon_exit3();
            break;
        case -12:
            dcon_tk_w.f8_s16 = 0;
            dcon_tk_w.f4_u8 = 0xE;
            dcon_tk_w.f5_u8 = 0;
            break;
        case -13:
            Set_PPPModemError(0x29);
            break;
        case -14:
            Set_PPPModemError(8);
            break;
        case -17:
            Set_PPPModemError(0x50);
            break;
        case -19:
            Set_PPPModemError(0x36);
            break;
        }
        break;
    case 2:
        if ((s8)match_IO_sync() < 0) {
            Set_DirectModemError(0x2B);
        }
        if (SYN_RET == 5) {
            Sys->unk_000[3] = 1;
            Sys->unk_000[4] = 0;
            *(s32 *)&Sys->unk_000[0x1C] = 0;
            *(s32 *)&Sys->unk_000[0x18] = 0;
            Sys->unk_03B[4] = 1;
            Sys->unk_033[3] = 1;
            Sys->unk_03B[3] = 0;
            Sys->unk_000[0x2D] = 3;
            GameEntrance(3);
            Work_init_all();
            Palette_Init();
            Texture_Init();
        }
        break;
    case 3:
        switch (dcon_tk_w.f5_u8) {
        case 0:
            if (modem_finish() == 0) {
                dcon_tk_w.f5_u8 += 1;
                dcon_tk_w.f8_s16 = 0x384;
                screen_init();
            }
            break;
        case 1:
            if (--dcon_tk_w.f8_s16 < 0x21D) {
                if (--dcon_tk_w.f8_s16 < 0 || tk_sw_on_ck(0x20) != 0) {
                    dcon_tk_w.f5_u8 += 1;
                    dcon_tk_w.f8_s16 = 0x14;
                    screen_fade_set(-0x01000000, 0x14, 1);
                }
            }
            break;
        case 2:
            if (--dcon_tk_w.f8_s16 <= 0) {
                shutdown_flag = 0;
                ret_lobby_init(0);
            }
            break;
        }
        break;
    case 4:
        switch (dcon_tk_w.f5_u8) {
        case 0:
            screen_fade_set(-0x01000000, 1, 0);
            dcon_tk_w.f5_u8 += 1;
            Dcon_Work_Init();
            tk_bg_set();
            dcon_tk_w.f8_s16 = 0;
            tk_disp_dialog((u8)dcon_tk_w.a[0x18]);
            break;
        case 1:
            dcon_tk_w.f8_s16 += 1;
            if (dcon_tk_w.f8_s16 >= 0x1E0) {
                dcon_tk_w.f5_u8 += 1;
                dcon_tk_w.f8_s16 = 0x14;
                screen_fade_set(-1, 0x14, 1);
                break;
            }
            if ((dcon_tk_w.f8_s16 >= 0x3C && tk_sw_on_ck(0x10) != 0) || tk_sw_on_ck(0x20) != 0) {
                dcon_tk_w.f5_u8 += 1;
                dcon_tk_w.f8_s16 = 0x14;
                screen_fade_set(-1, 0x14, 1);
            }
            break;
        case 2:
            if (--dcon_tk_w.f8_s16 <= 0) {
                dcon_exit2();
            }
            break;
        }
        break;
    case 14:
        st = dcon_tk_w.f5_u8;
        switch (st) {
        case 0:
            dcon_tk_w.f5_u8 = st + 1;
            Dcon_Work_Init();
            tk_bg_set();
            Vs_Cnt_0 = 0;
            Vs_Cnt_1 = 0;
            tk_disp_dialog2(0x4E, (s32)&Vs_Cnt_1);
            screen_fade_set(-0x01000000, 1, 0);
            /* fallthrough */
        case 1:
            if (++Vs_Cnt_0 < 0x20) {
                break;
            }
            dcon_tk_w.f5_u8 += 1;
            /* fallthrough */
        case 2:
            tk_lever_ck(&Vs_Cnt_1, 1, 2);
            if (tk_sw_on_ck(0x20) != 0) {
                dialog_signal = 1;
                Sound_Heart_SYSTEM(0, 0x92);
                Vs_Cnt_0 = 0x10;
                dcon_tk_w.f5_u8 += 1;
            }
            break;
        case 3:
            if (--Vs_Cnt_0 <= 0) {
                dcon_tk_w.f5_u8 = st + 1;
                dcon_tk_w.f8_s16 = 0x14;
                if (Vs_Cnt_1 == 0) {
                    screen_fade_set(-0x01000000, 0x14, 1);
                } else {
                    screen_fade_set(-1, 0x14, 1);
                }
            }
            break;
        case 4:
            if (--dcon_tk_w.f8_s16 <= 0) {
                if (Vs_Cnt_1 == 0) {
                    ret_lobby_init(0);
                } else {
                    dcon_exit2();
                }
            }
            break;
        }
        break;
    }
}


extern u8 COM_R_No_0;
extern s8 NET_FLAG;
void Set_DirectModemError(s32 arg0);
void Set_DirectModemError(s32 arg0) {
    if (COM_R_No_0 == 0x15) {
        NET_FLAG = 3;
    }
    dcon_tk_w.f4_s8 = 3;
    dcon_tk_w.f5_s8 = 0;
    dcon_tk_w.f8_s16 = 0x258;
    Dcon_Work_Init();
    tk_bg_set();
    tk_disp_dialog(arg0 & 0xFF);
    screen_fade_set(-0x01000000, 1, 0);
}

static void Set_PPPModemError(s8 arg0);
static void Set_PPPModemError(s8 arg0) {
    dcon_tk_w.a[4] = 4;
    dcon_tk_w.a[5] = 0;
    dcon_tk_w.a[24] = arg0;
}

extern u16 tk_dc_sw[];
extern u16 Psw[];
void tk_sw_set(void) {
    u16 p0 = Psw[0];
    u16 p1 = Psw[1];
    u16 p10 = Psw[10];
    u16 p11 = Psw[11];
    tk_dc_sw[0] = p0;
    tk_dc_sw[1] = p1;
    tk_dc_sw[2] = (u16) (~(s16) tk_dc_sw[1] & (s16) tk_dc_sw[0]);
    tk_dc_sw[4] = p10;
    tk_dc_sw[5] = p11;
    tk_dc_sw[6] = (u16) (~(s16) tk_dc_sw[5] & (s16) tk_dc_sw[4]);
}

M2C_UNK load_feplib();
void net_char_load(s32 arg0) {
    u32 temp_v1;

    temp_v1 = arg0 & 0xFF;
    switch (temp_v1) {
    case 0:
        Palette_Init();
        Texture_Init();
        load(0x38);
        load(0x3D);
        load(7);
        nfInit(2);
        load_feplib();
        return;
    case 1:
        Palette_Init();
        Texture_Init();
        load(0x39);
        load(0x3D);
        load(7);
        nfInit(2);
        load_feplib();
        return;
    case 2:
    case 3:
        Palette_Init();
        Texture_Init();
        load(0x3A);
        load(7);
        nfInit(2);
        return;
    case 4:
        Palette_Init();
        Texture_Init();
        load(0x3E);
        load(7);
        nfInit(2);
        return;
    case 5:
        Palette_Init();
        Texture_Init();
        load(0x3B);
        load(7);
        nfInit(2);
        load_feplib();
        /* fallthrough */
    default:
        return;
    }
}
