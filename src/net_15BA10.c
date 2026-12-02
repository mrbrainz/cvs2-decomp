#include "common.h"
#include "plw.h"
extern void (*net_menu_jmp__200[])();
static void net_menu_mv();
#include "m2c.h"

void draw_net_mode();
extern u8 net_draw_skip;
extern u8 net_move_skip;
extern void (*network_mode_jmp__52[])();
void NetworkModeMain();
void NetworkModeMain(void) {
    net_draw_skip = 0;
    net_move_skip = 0;
    network_mode_jmp__52[Sys->unk_000[3]]();
    if (net_move_skip == 0) {
        Work_move(5);
        Work_move(3);
    }
    if (net_draw_skip == 0) {
        GameTransSet((s32 *) draw_net_mode);
    }
}

static void menu_model_set(void);
M2C_UNK net_char_load(M2C_UNK);
extern s8 tmp_buff[8];
void network_mode00();
void network_mode00(void) {
    Sys->unk_000[3] += 1;
    Sys->unk_000[4] = 0;
    Sys->unk_000[5] = 0;
    M2C_FIELD(Sys, s16 *, 8) = 0;
    M2C_FIELD(Sys, s16 *, 0xA) = 0;
    Sys->unk_000[7] = 0;
    tmp_buff[0] = 0;
    tmp_buff[1] = 0;
    tmp_buff[2] = 0;
    tmp_buff[3] = 0;
    Work_init_all();
    net_char_load(5);
    menu_model_set();
    sel_item00_set();
}

static s32 menu_sw_get(void);
static void message_disp(void);
s32 joy_cancel_ck_each(s8 arg0);
s32 joy_ok_ck_each(s32 arg0);
M2C_UNK CpSnd_cm_sd_Req(M2C_UNK, M2C_UNK);
void network_mode01(void);
void network_mode01(void) {
    u16 sw;

    switch (Sys->unk_000[4]) {
    case 0:
        Sys->unk_000[4] += 1;
        screen_fade_set(-1, 0x10, 0);
        break;
    case 1:
        if (screen_fade_ck() == 0) {
            Sys->unk_000[4] += 1;
        }
        break;
    case 2:
        Sys->unk_000[4] += 1;
        break;
    case 3:
        if (joy_cancel_ck_each((Sys->unk_000[0x2D] - 1) & 1) != 0 && Sys->unk_000[7] != 2) {
            Sys->unk_000[7] = 2;
            CpSnd_cm_sd_Req(0x93, 8);
            break;
        }
        if (M2C_FIELD(Sys, s16 *, 0xA) == 0) {
            sw = menu_sw_get();
            if (sw & 3) {
                M2C_FIELD(Sys, s16 *, 0xA) = 0xA;
                CpSnd_cm_sd_Req(0x90, 8);
                if (sw & 1) {
                    Sys->unk_000[7] -= 1;
                    if (Sys->unk_000[7] < 0) {
                        Sys->unk_000[7] = 2;
                    }
                }
                if (sw & 2) {
                    Sys->unk_000[7] += 1;
                    if (Sys->unk_000[7] > 2) {
                        Sys->unk_000[7] = 0;
                    }
                }
            } else if (joy_ok_ck_each((s8)((Sys->unk_000[0x2D] - 1) & 1)) != 0) {
                Sys->unk_000[4] += 1;
                CpSnd_cm_sd_Req(0x92, 8);
            }
        } else {
            M2C_FIELD(Sys, s16 *, 0xA) -= 1;
        }
        message_disp();
        break;
    case 4:
        Sys->unk_000[4] += 1;
        if (Sys->unk_000[7] != 2) {
            screen_fade_set(-1, 0x10, 1);
        }
        break;
    case 5:
        if (screen_fade_ck() == 0) {
            Sys->unk_000[3] += 1;
            Sys->unk_000[4] = 0;
            Sys->unk_000[5] = 0;
        }
        break;
    }
}

M2C_UNK demo_exit_sub();
static s32 netfile_load_move();
s32 modem_setting(void);
void network_mode02(void);
void network_mode02(void) {
    switch (Sys->unk_000[7]) {
    case 0:
        switch (Sys->unk_000[4]) {
        case 0:
            Sys->unk_000[4] += 1;
            Sys->unk_000[6] = 0;
            dcon_task_init();
            break;
        case 1:
            if (netfile_load_move() != 0) {
                Sys->unk_000[4] += 1;
            }
            break;
        case 2:
            switch (dcon_task()) {
            case 0:
                break;
            case 1:
                demo_exit_sub();
                break;
            case 2:
                Sys->unk_000[3] = 0;
                Sys->unk_000[4] = 0;
                Sys->unk_000[5] = 0;
                break;
            }
            break;
        }
        break;
    case 1:
        switch (modem_setting()) {
        case 0:
            break;
        case 1:
            Sys->unk_000[7] = 0;
            Sys->unk_000[4] = 2;
            dcon_task_init();
            break;
        case 2:
            Sys->unk_000[3] = 1;
            Sys->unk_000[4] = 0;
            break;
        }
        break;
    case 3:
        Sys->unk_000[3] = 4;
        Sys->unk_000[4] = 0;
        break;
    case 2:
        Sys->unk_000[3] += 1;
        screen_fade_set(-1, 0x10, 1);
        break;
    }
}

void network_mode03();
void network_mode03(void) {
    if (screen_fade_ck() == 0) {
        demo_exit_sub();
    }
}

extern u8 Net_mode_state;
extern s8 COM_RET;
void GTrPrint(s16 x, s16 y, s32 col, char *fmt, ...);
void GameEntrance(s32);
void match_IO_sync();
void modem_IO_sync_init();
void modem_connect();
void modem_connect_init();
s32 modem_module_initialize();
extern s8 SYN_RET;
extern char anon_156_003CB990[];
extern s8 shutdown_flag;
void network_mode04(void);
void network_mode04(void) {
    switch (Sys->unk_000[4]) {
    case 0:
        if (modem_module_initialize() != 0) {
            Sys->unk_000[4] += 1;
            modem_connect_init();
            shutdown_flag = 0;
            Net_mode_state = 0;
        }
        break;
    case 1:
        modem_connect();
        if (COM_RET == 3) {
            Sys->unk_000[4] += 1;
            modem_IO_sync_init();
        } else if (COM_RET < 0) {
            GTrPrint(0x8C, 0x118, 1, anon_156_003CB990, COM_RET);
        }
        break;
    case 2:
        match_IO_sync();
        if (SYN_RET == 5) {
            Sys->unk_000[3] = 1;
            Sys->unk_000[4] = 0;
            M2C_FIELD(Sys, s32 *, 0x1C) = 0;
            M2C_FIELD(Sys, s32 *, 0x18) = 0;
            Sys->unk_03B[4] = 1;
            Sys->unk_033[3] = 1;
            Sys->unk_03B[3] = 0;
            Sys->unk_000[0x2D] = 3;
            GameEntrance(3);
        }
        break;
    }
}

extern u8 network_work[];
s32 nwSetMenu_ModemSetting(u8 *);
s32 modem_setting(void) {
    s32 var_v0;
    s16 temp_v1;
    s8 *temp_a0;
    s8 temp_v0;

    temp_a0 = &Sys->unk_000[5];
    temp_v0 = Sys->unk_000[5];
    var_v0 = 0;
    switch (temp_v0) {
    case 0:
        Sys->unk_000[5] += 1;
        Sys->unk_000[6] = 0;
    default:
        break;
    case 1:
        var_v0 = 0;
        if (netfile_load_move(temp_a0) != 0) {
            Sys->unk_000[5] += 1;
            Work_init_all();
            Dcon_Work_Init();
            net_char_load(5);
        }
        break;
    case 2:
        Sys->unk_000[5] += 1;
        Work_init_all(temp_a0);
        Dcon_Work_Init();
        memset((s32) network_work, 0, 0x34);
        nwSetMenu_ModemSetting(network_work);
        break;
    case 3:
        temp_v1 = nwSetMenu_ModemSetting(network_work);
        switch (temp_v1) {
        case 0:
            Sys->unk_000[5] = 4;
            break;
        case -1:
            break;
        case -2:
            Sys->unk_000[5] = 5;
            break;
        }
        break;
    case 4:
        Work_init_all(temp_a0);
        Sys->unk_000[5] = 0;
        menu_model_set();
        sel_item00_set();
        var_v0 = 1;
        break;
    case 5:
        Work_init_all(temp_a0);
        Sys->unk_000[5] = 0;
        menu_model_set();
        sel_item00_set();
        var_v0 = 2;
        break;
    }
    return var_v0;
}

extern s16 Psw[];
static s32 menu_sw_get(void) {
    s32 var_v0 = 0;
    s8 temp_a1 = Sys->unk_000[0x2D];

    if (temp_a1 & 1) {
        var_v0 |= (u16)(Psw[8] | Psw[2]);
        var_v0 &= 0xFFFF;
    }
    if (temp_a1 & 2) {
        var_v0 |= (u16)(Psw[18] | Psw[12]);
        var_v0 &= 0xFFFF;
    }
    return var_v0;
}

static void net_menu_mv(void *arg0) {
    net_menu_jmp__200[M2C_FIELD(arg0, s8 *, 0x23)]();
}

extern u8 model_work[];
extern M2C_UNK mdl_tbl__206;
extern u8 pos_tbl__205[];
void net_menu_mv00(void *arg0);
void net_menu_mv00(void *arg0) {
    s8 temp_v1;
    void *temp_a2;

    temp_v1 = M2C_FIELD(arg0, s8 *, 4);
    if (temp_v1 == 0) {
        ((struct { char pad[4]; s8 step; } *)arg0)->step = temp_v1 + 1;
        M2C_FIELD(arg0, s8 *, 2) = 1;
        M2C_FIELD(arg0, s32 *, 0x28) = (s32) (M2C_FIELD(arg0, s32 *, 0x28) | 1);
        temp_a2 = (u8 *)pos_tbl__205 + (M2C_FIELD(arg0, s8 *, 0x20) * 0xC);
        { struct vec3 { f32 x, y, z; }; *(struct vec3 *)((char *)arg0 + 0x30) = *(struct vec3 *)((char *)temp_a2 + 0); }
        M2C_FIELD(arg0, s16 *, 0x88) = ((s8 *)&mdl_tbl__206)[M2C_FIELD(arg0, s8 *, 0x20)];
        M2C_FIELD(arg0, u8 **, 0x2C) = (u8 *) (model_work + 0x40);
    }
}

static void mdl_blink_init();
static void mdl_blink_init(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x1E) = 0x1E;
    M2C_FIELD(arg0, s32 *, 0x6C) = 0;
    M2C_FIELD(arg0, s32 *, 0x68) = 0;
    M2C_FIELD(arg0, s32 *, 0x64) = 0;
    M2C_FIELD(arg0, s32 *, 0x50) = 0x3F800000;
    M2C_FIELD(arg0, s32 *, 0x4C) = 0x3F800000;
    M2C_FIELD(arg0, s32 *, 0x48) = 0x3F800000;
    M2C_FIELD(arg0, f32 *, 0x54) = (f32) (0.15f / (f32) M2C_FIELD(arg0, s16 *, 0x1E));
    M2C_FIELD(arg0, f32 *, 0x5C) = (f32) (1.0f / (f32) M2C_FIELD(arg0, s16 *, 0x1E));
}

static void mdl_blink_sub(void *arg0);
static void mdl_blink_sub(void *arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    s16 temp_v1;

    temp_v1 = M2C_FIELD(arg0, s16 *, 0x1E) - 1;
    M2C_FIELD(arg0, s16 *, 0x1E) = temp_v1;
    if ((s16) temp_v1 < 0) {
        ((struct { s8 p[0x1e]; s16 v; } *)arg0)->v = 0x1E;
        M2C_FIELD(arg0, f32 *, 0x54) = (f32) -M2C_FIELD(arg0, f32 *, 0x54);
        M2C_FIELD(arg0, f32 *, 0x5C) = (f32) -M2C_FIELD(arg0, f32 *, 0x5C);
        return;
    }
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x48) + M2C_FIELD(arg0, f32 *, 0x54);
    M2C_FIELD(arg0, f32 *, 0x4C) = M2C_FIELD(arg0, f32 *, 0x48) = temp_f0;
    M2C_FIELD(arg0, f32 *, 0x64) += M2C_FIELD(arg0, f32 *, 0x5C);
    temp_f0_2 = M2C_FIELD(arg0, f32 *, 0x64);
    M2C_FIELD(arg0, f32 *, 0x6C) = temp_f0_2;
    M2C_FIELD(arg0, f32 *, 0x68) = temp_f0_2;
}

extern u8 mdl_no__226[4];
extern f32 pos_tbl__227[][3];
void net_menu_mv01(PLW *wk);
void net_menu_mv01(PLW *wk) {
    s8 st;
    s16 t;
    s32 v;

    st = wk->routine_0;
    switch (st) {
    case 0:
        wk->routine_0 = st + 1;
        wk->disp_on = 1;
        wk->model_id = mdl_no__226[wk->unk_020];
        wk->model = model_work + 0x40;
        wk->disp_flags |= 0x411;
        { struct vec3 { f32 x, y, z; }; *(struct vec3 *)&wk->pos3d_x = *(struct vec3 *)pos_tbl__227[wk->unk_020]; }
        wk->scale_z = 1.0f;
        wk->scale_x = 1.0f;
        wk->scale_y = 0.0f;
        wk->timer = 0x14;
        wk->unk_058 = 1.0f / (f32)wk->timer;
        wk->color_b = 1.0f;
        wk->color_g = 1.0f;
        wk->color_r = 1.0f;
        break;
    case 1:
        wk->scale_y += wk->unk_058;
        t = wk->timer - 1;
        wk->timer = t;
        if (t <= 0) {
            wk->scale_y = 1.0f;
            wk->routine_0 += 1;
            wk->disp_flags &= ~0x10;
            v = wk->unk_020;
        if (v == 0 || (s8)v == 2) {
                mdl_blink_init(wk);
            }
        }
        break;
    case 2:
        v = wk->unk_020;
        if (v == 0 || (s8)v == 2) {
            mdl_blink_sub(wk);
        }
        break;
    }
}

typedef struct {
    u8 pad0[2];
    s8 unk_02;
    u8 pad3[1];
    s8 unk_04;
    s8 unk_05;
    u8 pad6[0x16];
    s16 unk_1C;
    u8 pad1E[2];
    s8 unk_20;
    u8 pad21[7];
    s32 unk_28;
    void *unk_2C;
    s32 unk_30;
    f32 unk_34;
    s32 unk_38;
    u8 pad3C[0x18];
    f32 unk_54;
    u8 pad58[8];
    f32 unk_60;
    s32 unk_64;
    s32 unk_68;
    s32 unk_6C;
    u8 pad70[0x18];
    s16 unk_88;
} NetMenuObj02;
extern f32 ita_pos__248[];
void net_menu_mv02(NetMenuObj02 *arg0);
void net_menu_mv02(NetMenuObj02 *arg0) {
    s16 temp_v1_3;

    switch (arg0->unk_04) {
    case 0:
        arg0->unk_04 += 1;
        arg0->unk_02 = 1;
        arg0->unk_88 = 0x10;
        arg0->unk_2C = model_work + 0x40;
        arg0->unk_28 |= 0x421;
        arg0->unk_30 = 0;
        arg0->unk_38 = 0xC1700000;
        arg0->unk_34 = ita_pos__248[arg0->unk_20];
        arg0->unk_64 = 0x3F800000;
        arg0->unk_68 = 0x3E400000;
        arg0->unk_6C = 0;
        break;
    case 1:
        if (arg0->unk_20 == Sys->unk_000[7]) {
            if (arg0->unk_05 == 0) {
                arg0->unk_05 += 1;
                arg0->unk_64 = 0x3F800000;
                arg0->unk_60 = 1.0f;
                arg0->unk_1C = 0x1E;
                arg0->unk_54 = -1.0f / (f32) arg0->unk_1C;
            }
            arg0->unk_60 += arg0->unk_54;
            temp_v1_3 = arg0->unk_1C - 1;
            arg0->unk_1C = temp_v1_3;
            if (temp_v1_3 <= 0) {
                arg0->unk_1C = 0x1E;
                arg0->unk_54 = -arg0->unk_54;
            }
        } else {
            arg0->unk_05 = 0;
            arg0->unk_64 = 0x3F000000;
            arg0->unk_60 = 1.0f;
        }
        break;
    }
}

typedef struct {
    s8 pad0[2];
    s8 unk_02;
    s8 pad3;
    s8 unk_04;
    s8 pad5[0x17];
    s16 unk_1C;
    s8 pad1E[2];
    s8 unk_20;
    s8 pad21[7];
    s32 unk_28;
    u8 *unk_2C;
    s32 unk_30;
    s32 unk_34;
    s8 pad38[0x2C];
    s32 unk_64;
    s32 unk_68;
    s32 unk_6C;
    s8 pad70[0x18];
    s16 unk_88;
} NetMenu03Wk;
extern u8 mdl_no__267[5];
void net_menu_mv03(void *arg0);
void net_menu_mv03(void *arg0) {
    NetMenu03Wk *wk = arg0;
    s32 var_v1;
    s8 temp_v1;

    temp_v1 = wk->unk_04;
    if (temp_v1 == 0) {
        wk->unk_04 = (s8) (temp_v1 + 1);
        wk->unk_02 = 1;
        wk->unk_88 = (s16) mdl_no__267[wk->unk_20];
        wk->unk_2C = (u8 *) (model_work + 0x40);
        wk->unk_28 = (s32) (wk->unk_28 | 0x401);
        if (wk->unk_20 == 2) {
            wk->unk_34 = 0x42C40000;
        }
    }
    var_v1 = 0x3F000000;
    if (wk->unk_20 == Sys->unk_000[7]) {
        var_v1 = 0x3F800000;
        wk->unk_6C = 0x3F800000;
        wk->unk_68 = 0x3F800000;
        wk->unk_64 = var_v1;
    } else {
        wk->unk_6C = 0x3F000000;
        wk->unk_68 = 0x3F000000;
        wk->unk_64 = var_v1;
    }
}

extern u8 pos_tbl00__279[];
void net_menu_mv04(PLW *arg0);
void net_menu_mv04(PLW *arg0) {
    s8 *link = (s8 *)arg0->link;
    void *temp_v1;
    s32 idx;

    if (arg0->routine_0 == 0) {
        arg0->disp_on = 0;
        arg0->routine_0 += 1;
        arg0->disp_flags |= 1;
        arg0->model_id = arg0->unk_020 + 0x1C;
        arg0->model = model_work + 0x40;
    }
    if ((tmp_buff[0] == arg0->unk_020) && (tmp_buff[1] != 0)) {
        arg0->disp_on = 1;
        idx = arg0->unk_020 * 2;
        idx = idx + *link;
        temp_v1 = pos_tbl00__279 + (idx * 0xC);
        { struct vec3 { f32 x, y, z; }; *(struct vec3 *)&arg0->pos3d_x = *(struct vec3 *)temp_v1; }
    }
}

typedef struct {
    s8 pad0[2];
    s8 unk_02;
    s8 pad3;
    s8 unk_04;
    s8 pad5[0xF];
    s8 *unk_14;
    s8 pad18[4];
    s16 unk_1C;
    s8 pad1E[2];
    s8 unk_20;
    s8 pad21[0xB];
    u8 *unk_2C;
    s8 pad30[0x58];
    s16 unk_88;
} NetMenu05Wk;
void net_menu_mv05(void *arg0);
void net_menu_mv05(void *arg0) {
    NetMenu05Wk *wk = arg0;
    s8 *temp_a3;
    s8 temp_a2;

    temp_a3 = wk->unk_14;
    if (wk->unk_04 == 0) {
        wk->unk_02 = 1;
        wk->unk_04 = (s8) (wk->unk_04 + 1);
        wk->unk_1C = (s16) *temp_a3;
        wk->unk_88 = (s16) (((wk->unk_20 << 1) + 0x1E) + *temp_a3);
        wk->unk_2C = (u8 *) (model_work + 0x40);
    }
    temp_a2 = *temp_a3;
    if (wk->unk_1C != temp_a2) {
        wk->unk_88 = (s16) (((wk->unk_20 << 1) + 0x1E) + temp_a2);
        wk->unk_2C = (u8 *) (model_work + 0x40);
    }
}

static void menu_model_set(void) {
    s32 i;
    u8 *w;

    w = (u8 *) Pull_work(0, 3, 0);
    if (w == 0) {
        return;
    }
    *(void **)(w + 0x10) = net_menu_mv;
    w[0x23] = 0;
    w[0x20] = 0;

    i = 0;
    do {
        w = (u8 *) Pull_work(0, 3, 0);
        if (w == 0) {
            return;
        }
        *(void **)(w + 0x10) = net_menu_mv;
        w[0x23] = 1;
        w[0x20] = i;
        i++;
    } while (i < 4);

    i = 0;
    do {
        w = (u8 *) Pull_work(0, 3, 0);
        if (w == 0) {
            return;
        }
        *(void **)(w + 0x10) = net_menu_mv;
        w[0x23] = 2;
        w[0x20] = i;
        i++;
    } while (i < 3);

    i = 0;
    do {
        w = (u8 *) Pull_work(0, 3, 0);
        if (w == 0) {
            return;
        }
        *(void **)(w + 0x10) = net_menu_mv;
        w[0x23] = 3;
        w[0x20] = i;
        i++;
    } while (i < 3);
}

void nfSetScale(f32, f32);
void nfDisp(f32, f32, f32, char *);
extern u32 *menu_mes_tbl_00382540[];
static void message_disp(void) {
    char sp20[80];
    u32 *s0;
    u32 w;

    nfSetColor(0);
    nfSetScale(0.8f, 0.8f);
    s0 = menu_mes_tbl_00382540[Sys->unk_000[7]];
    strcpy(sp20, (char *)s0[0]);
    w = 0x140 - (((u32)strlen(sp20) >> 1) * 10);
    nfDisp((f32)w, 372.0f, 11.91f, sp20);
    strcpy(sp20, (char *)s0[1]);
    w = 0x140 - (((u32)strlen(sp20) >> 1) * 10);
    nfDisp((f32)w, 400.0f, 11.91f, sp20);
}

extern s32 draw_dm23[];
extern s16 dcon_tk_w[];
extern s32 vms_routine;
extern s16 Vs_Cnt_0;
extern s8 mc_w[8];
extern u8 Friend_data[];
extern s8 DialType;
extern s8 outline_flag;
extern u8 CS_net_Tomodachi[];
extern u8 CS_outside_flag;
extern u8 CS_outside_number[];
extern u8 CS_tone_pulse;
extern s8 dialog_signal;
extern s32 dl_msg_no;
extern s8 memory_card_port;
extern s8 memory_card_socket;
extern s8 memory_card_use_flag;
extern char GAISENTelNo[5];
static s32 netfile_load_move() {
    s32 r;

    tk_sw_set();
    switch (Sys->unk_000[6]) {
    case 0x0:
        Sys->unk_000[6] += 1;
        memory_card_use_flag = 0;
        memory_card_socket = 0;
        memory_card_port = 0;
        Dcon_Work_Init();
        tk_bg_set();
        dcon_tk_w[4] = 0x3C;
        screen_fade_set(-1, 0x3C, 0);
        break;
    case 0x1:
        if (--dcon_tk_w[4] < 0) {
            Sys->unk_000[6] += 1;
        }
        break;
    case 0x2:
        Sys->unk_000[6] += 1;
        dl_msg_no = 0x7C;
        dcon_tk_w[4] = 0x3C;
        tk_disp_dialog(0x7C);
        break;
    case 0x3:
        if (--dcon_tk_w[4] < 0) {
            Sys->unk_000[6] += 1;
            vms_routine = 0;
        }
        break;
    case 0x4:
        r = Vms_check_unit();
        if (r >= 0) {
            if (r != 0) {
                Sys->unk_000[6] += 1;
                vms_routine = 0;
            } else {
                Sys->unk_000[6] = 6;
                Vs_Cnt_0 = 0xA;
            }
        }
        break;
    case 0x5:
        r = bupCheckNetfile();
        if (r >= 0) {
            Sys->unk_000[6] += 1;
            if (r != 0) {
                Vs_Cnt_0 = 0x14;
            } else {
                Vs_Cnt_0 = 0x1E;
            }
        }
        break;
    case 0x6:
        Sys->unk_000[6] += 1;
        dcon_tk_w[4] = 0xC;
        tk_erase_dialog((u8)dl_msg_no);
        break;
    case 0x7:
        if (--dcon_tk_w[4] < 0) {
            Sys->unk_000[6] = Vs_Cnt_0;
        }
        break;
    case 0xA:
        Sys->unk_000[6] += 1;
        dcon_tk_w[4] = 0x20;
        dl_msg_no = 0x7A;
        Vs_Cnt_0 = 0;
        tk_disp_dialog2(0x7A, &Vs_Cnt_0);
        break;
    case 0xB:
        if (--dcon_tk_w[4] < 0) {
            Sys->unk_000[6] += 1;
        }
        break;
    case 0xC:
        tk_lever_ck(&Vs_Cnt_0, 1, 2);
        if (tk_sw_on_ck(0x20) != 0) {
            dialog_signal = 1;
            Sys->unk_000[6] += 1;
            dcon_tk_w[4] = 0x10;
            Sound_Heart_SYSTEM(0, 0x92);
        } else if (tk_sw_on_ck(0x10) != 0) {
            Sound_Heart_SYSTEM(0, 0x93);
            Sys->unk_000[6] += 1;
            dcon_tk_w[4] = 1;
            Vs_Cnt_0 = 1;
        }
        break;
    case 0xD:
        if (--dcon_tk_w[4] < 0) {
            Sys->unk_000[6] += 1;
            dcon_tk_w[4] = 0xC;
            tk_erase_dialog((u8)dl_msg_no);
        }
        break;
    case 0xE:
        if (--dcon_tk_w[4] < 0) {
            if (Vs_Cnt_0 == 0) {
                Sys->unk_000[6] = 0x5A;
            } else {
                Sys->unk_000[6] = 2;
                Vs_Cnt_0 = 1;
            }
        }
        break;
    case 0x14:
        Sys->unk_000[6] += 1;
        dcon_tk_w[4] = 0x20;
        dl_msg_no = 0x37;
        Vs_Cnt_0 = 0;
        tk_disp_dialog2(0x37, &Vs_Cnt_0);
        break;
    case 0x15:
        if (--dcon_tk_w[4] < 0) {
            Sys->unk_000[6] += 1;
        }
        break;
    case 0x16:
        tk_lever_ck(&Vs_Cnt_0, 1, 2);
        if (tk_sw_on_ck(0x20) != 0) {
            dialog_signal = 1;
            Sys->unk_000[6] += 1;
            dcon_tk_w[4] = 0x10;
            Sound_Heart_SYSTEM(0, 0x92);
        } else if (tk_sw_on_ck(0x10) != 0) {
            Sound_Heart_SYSTEM(0, 0x93);
            Vs_Cnt_0 = 1;
            Sys->unk_000[6] += 2;
            dcon_tk_w[4] = 0xC;
            tk_erase_dialog((u8)dl_msg_no);
        }
        break;
    case 0x17:
        if (--dcon_tk_w[4] < 0) {
            Sys->unk_000[6] += 1;
            if (Vs_Cnt_0 == 0) {
                dcon_tk_w[4] = 0x3C;
                screen_fade_set(-1, dcon_tk_w[4], 1);
            } else {
                dcon_tk_w[4] = 0xC;
            }
            tk_erase_dialog((u8)dl_msg_no);
        }
        break;
    case 0x18:
        if (--dcon_tk_w[4] < 0) {
            if (Vs_Cnt_0 == 0) {
                Sys->unk_000[6] += 1;
                Dcon_Work_Init();
                memory_card_move_init();
            } else {
                Sys->unk_000[6] = 0x5A;
            }
        }
        break;
    case 0x19:
        if (memory_card_move(0x40) != 0) {
            if (mc_w[3] >= 0) {
                memory_card_use_flag = 1;
                memory_card_socket = mc_w[0];
                memory_card_port = mc_w[1];
                memcpy(Friend_data, CS_net_Tomodachi, 0x640);
                memcpy(GAISENTelNo, CS_outside_number, 5);
                DialType = CS_tone_pulse;
                outline_flag = CS_outside_flag;
                Sys->unk_000[6] += 1;
                Work_init_all();
                return 1;
            }
            Sys->unk_000[6] = 0;
            net_draw_skip = 0;
            Dcon_Work_Init();
            net_char_load(5);
        } else {
            net_draw_skip = 1;
            GameTransSet(draw_dm23);
        }
        break;
    case 0x1E:
        Sys->unk_000[6] += 1;
        Vs_Cnt_0 = 1;
        dcon_tk_w[4] = 0x20;
        dl_msg_no = 0x7B;
        tk_disp_dialog2(0x7B, &Vs_Cnt_0);
        break;
    case 0x1F:
        if (--dcon_tk_w[4] < 0) {
            Sys->unk_000[6] += 1;
        }
        break;
    case 0x20:
        tk_lever_ck(&Vs_Cnt_0, 1, 2);
        if (tk_sw_on_ck(0x20) != 0) {
            dialog_signal = 1;
            Sys->unk_000[6] += 1;
            dcon_tk_w[4] = 0x10;
            Sound_Heart_SYSTEM(0, 0x92);
        } else if (tk_sw_on_ck(0x10) != 0) {
            Sound_Heart_SYSTEM(0, 0x93);
            Vs_Cnt_0 = 1;
            Sys->unk_000[6] += 2;
            tk_erase_dialog((u8)dl_msg_no);
            dcon_tk_w[4] = 0xC;
        }
        break;
    case 0x21:
        if (--dcon_tk_w[4] < 0) {
            Sys->unk_000[6] += 1;
            if (Vs_Cnt_0 == 0) {
                dcon_tk_w[4] = 0x3C;
                screen_fade_set(-1, dcon_tk_w[4], 1);
            } else {
                dcon_tk_w[4] = 0xC;
            }
            tk_erase_dialog((u8)dl_msg_no);
        }
        break;
    case 0x22:
        if (--dcon_tk_w[4] < 0) {
            if (Vs_Cnt_0 == 0) {
                Sys->unk_000[6] += 1;
                Dcon_Work_Init();
                memory_card_move_init();
            } else {
                Sys->unk_000[6] = 0x5A;
            }
        }
        break;
    case 0x23:
        if (memory_card_move(0x41) != 0) {
            if (mc_w[3] >= 0) {
                memory_card_use_flag = 1;
                memory_card_socket = mc_w[0];
                memory_card_port = mc_w[1];
                memcpy(Friend_data, CS_net_Tomodachi, 0x640);
                memcpy(GAISENTelNo, CS_outside_number, 5);
                DialType = CS_tone_pulse;
                outline_flag = CS_outside_flag;
                Sys->unk_000[6] += 1;
                Work_init_all();
                return 1;
            }
            Sys->unk_000[6] = 0;
            net_draw_skip = 0;
            net_char_load(5);
        } else {
            net_draw_skip = 1;
            GameTransSet(draw_dm23);
        }
        break;
    case 0x5A:
        Sys->unk_000[6] += 1;
        dcon_tk_w[4] = 0x3C;
        screen_fade_set(-1, dcon_tk_w[4], 1);
        break;
    case 0x5B:
        if (--dcon_tk_w[4] < 0) {
            Sys->unk_000[6] += 1;
            return 1;
        }
        break;
    }
    return 0;
}
