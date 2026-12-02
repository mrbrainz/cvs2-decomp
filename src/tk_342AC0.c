#include "common.h"
#include "plw.h"
#include "m2c.h"
void tk_eff_mv_00343330();

static void tk_eff_mv1_00343340(PLW *arg0);
static void tk_eff_cursor(PLW *wk);
extern s8 DialType;
extern s8 outline_flag;
extern s8 kbd_act_flag;
extern u8 tmp_outside_number[5];
extern u8 GAISENTelNo[5];
extern u8 CS_outside_number[];
extern u8 CS_tone_pulse;
extern s8 CS_outside_flag;
extern s8 memory_card_port;
extern s8 memory_card_socket;
extern u8 memory_card_use_flag;
extern u8 **menu_mes_tbl_003BB028[];
extern f32 out_pos[2];
extern void *tk_eff_set(s32, s16, void *);
s32 usbkbdm_init_0036ABF0();
s32 kbdExecServer();
void tk_sw_set(void);
s32 tk_lever_ck(u8 *arg0, u8 arg1, s32 arg2);
void kb_input_init(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
s32 kb_input_sub(void);
s32 netfile_save_sub(s32, s32);
void nfSetColor(s32);
void nfSetScale(f32, f32);
void nfDisp(u8 *, f32, f32, f32);
s32 nwSetMenu_ModemSetting(u8 *w);
s32 nwSetMenu_ModemSetting(u8 *w);
s32 nwSetMenu_ModemSetting(u8 *w) {
    u8 buf[0x50];
    u8 **mes;
    u8 *e;
    u8 st;
    s32 r;

    switch (w[2]) {
    case 0:
        if (usbkbdm_init_0036ABF0() == 0) {
            Dcon_Work_Init();
            w[2] += 1;
        } else {
            return -1;
        }
        memset((s32)tmp_outside_number, 0, 5);
        memcpy(tmp_outside_number, GAISENTelNo, 5);
        w[9] = DialType;
        w[0xA] = (outline_flag + 1) & 1;
        *(s16 *)w = 0x14;
        screen_fade_set(-1, 0x14, 0);
        tk_bg_set();
        tk_eff_set(3, 0x16, tk_eff_mv_00343330);
        e = tk_eff_set(5, 0x17, tk_eff_mv_00343330);
        *(f32 *)(e + 0x38) = 0.1f;
        e = tk_eff_set(3, 0x1A, tk_eff_cursor);
        *(u8 **)(e + 0x14) = w;
        e[0x20] = 0;
        e = tk_eff_set(3, 0x1C, tk_eff_cursor);
        *(u8 **)(e + 0x14) = w;
        e[0x20] = 1;
        *(f32 *)(e + 0x38) = 0.5f;
        e = tk_eff_set(3, w[9] + 0x1E, tk_eff_mv1_00343340);
        *(u8 **)(e + 0x14) = w;
        e[0x20] = 0;
        *(s16 *)(e + 0x1C) = w[9];
        *(f32 *)(e + 0x38) = 0.2f;
        e = tk_eff_set(3, w[0xA] + 0x20, tk_eff_mv1_00343340);
        *(u8 **)(e + 0x14) = w;
        e[0x20] = 1;
        *(s16 *)(e + 0x1C) = w[0xA];
        *(f32 *)(e + 0x38) = 0.2f;
        break;
    case 1:
        tk_sw_set();
        kbdExecServer();
        switch (w[3]) {
        case 0:
            if (--*(s16 *)w != 0) {
                break;
            }
            w[3] += 1;
            w[5] = 0;
            w[4] = 0;
            /* fallthrough */
        case 1:
            switch (w[4]) {
            case 0:
                tk_lever_ck(w + 7, 2, 2);
                if (tk_sw_on_ck(0x20) != 0) {
                    Sound_Heart_SYSTEM(0, 0x92);
                    w[4] += 1;
                    *(s16 *)w = 0x10;
                    w[0xC] = 1;
                } else if (tk_sw_on_ck(0x10) != 0) {
                    Sound_Heart_SYSTEM(0, 0x93);
                    w[2] = 3;
                    w[3] = 0;
                    w[4] = 0;
                }
                break;
            case 1:
                *(s16 *)w = *(s16 *)w - 1;
                if (*(s16 *)w < 0) {
                    w[4] += 1;
                    w[0xC] = 0;
                }
                break;
            case 2:
                switch (w[7]) {
                case 0:
                    w[0xD] = 1;
                    w[8] = w[9];
                    w[3] = 2;
                    w[4] = 0;
                    break;
                case 1:
                    w[0xD] = 1;
                    w[8] = w[0xA];
                    w[3] = 2;
                    w[4] = 0;
                    break;
                case 2:
                    w[2] = 2;
                    w[3] = 0;
                    w[4] = 0;
                    break;
                }
                break;
            }
            break;
        case 2:
            switch (w[4]) {
            case 0:
                tk_lever_ck(w + 8, 1, 3);
                if (tk_sw_on_ck(0x20) != 0) {
                    Sound_Heart_SYSTEM(0, 0x92);
                    w[4] += 1;
                    *(s16 *)w = 0x10;
                    w[0xE] = 1;
                } else if (tk_sw_on_ck(0x10) != 0) {
                    Sound_Heart_SYSTEM(0, 0x93);
                    w[0xD] = 0;
                    w[2] = 1;
                    w[3] = 1;
                    w[4] = 0;
                }
                break;
            case 1:
                *(s16 *)w = *(s16 *)w - 1;
                if (*(s16 *)w < 0) {
                    w[4] += 1;
                    w[0xE] = 0;
                }
                break;
            case 2:
                if (w[7] == 0) {
                    w[9] = w[8];
                } else {
                    w[0xA] = w[8];
                }
                if (w[7] == 1 && w[8] == 0) {
                    w[4] += 1;
                    kb_input_init(0, 0, (s32)tmp_outside_number, 4, 7);
                    kb_input_sub();
                } else {
                    w[0xD] = 0;
                    w[2] = 1;
                    w[3] = 1;
                    w[4] = 0;
                }
                break;
            case 3:
                r = kb_input_sub();
                if (r == 1) {
                    w[0xD] = 0;
                    w[3] = 1;
                    w[4] = 1;
                    w[4] = 0;
                } else if (r == -1) {
                    w[0xD] = 0;
                    w[3] = 1;
                    w[4] = 1;
                    w[4] = 0;
                }
                break;
            }
            break;
        }
        break;
    case 2:
        st = w[3];
        switch (st) {
        case 0:
            if (memory_card_use_flag == 0) {
                w[3] = 2;
                memcpy(GAISENTelNo, tmp_outside_number, 5);
                DialType = w[9];
                outline_flag = ((s8)w[0xA] + 1) & 1;
            } else {
                w[3] = st + 1;
                netfile_save_sub_init();
                memcpy(CS_outside_number, tmp_outside_number, 5);
                CS_tone_pulse = w[9];
                CS_outside_flag = ((s8)w[0xA] + 1) & 1;
            }
            break;
        case 1:
            r = netfile_save_sub(memory_card_socket, memory_card_port);
            if (r != 0) {
                w[3] += 1;
                if (r >= 0) {
                    memcpy(GAISENTelNo, tmp_outside_number, 5);
                    DialType = w[9];
                    outline_flag = ((s8)w[0xA] + 1) & 1;
                }
            }
            break;
        case 2:
            w[3] = st + 1;
            *(s16 *)w = 0x14;
            screen_fade_set(-1, 0x14, 1);
            break;
        case 3:
            if (--*(s16 *)w != 0) {
                break;
            }
            w[3] += 1;
            Dcon_Work_Init();
            /* fallthrough */
        case 4:
            return 0;
        }
        break;
    case 3:
        switch (w[3]) {
        case 0:
            w[3] = 1;
            *(s16 *)w = 0x14;
            screen_fade_set(-1, 0x14, 1);
            break;
        case 1:
            if (--*(s16 *)w != 0) {
                break;
            }
            w[3] = 2;
            Dcon_Work_Init();
            /* fallthrough */
        case 2:
            return -2;
        }
        break;
    }
    nfSetColor(1);
    nfSetScale(1.0f, 1.0f);
    nfDisp(tmp_outside_number, out_pos[0], out_pos[1], 1245.0f);
    if (kbd_act_flag == 0) {
        nfSetColor(0);
        nfSetScale(0.8f, 0.8f);
        mes = menu_mes_tbl_003BB028[w[7]];
        strcpy(buf, mes[0]);
        nfDisp(buf, (f32)(0x140U - ((u32)strlen(buf) >> 1) * 10), 402.0f, 1245.0f);
        strcpy(buf, mes[1]);
        nfDisp(buf, (f32)(0x140U - ((u32)strlen(buf) >> 1) * 10), 430.0f, 1245.0f);
    }
    return -1;
}

void tk_eff_mv_00343330(void) {

}

void tk_eff_change(PLW *, s16);
static void tk_eff_mv1_00343340(PLW *arg0) {
    u8 *temp_a3;

    temp_a3 = (u8 *)arg0->link;
    switch (arg0->routine_0) {
    case 0:
        arg0->routine_0 += 1;
        arg0->disp_on = 1;
        /* fallthrough */
    case 1:
        if (arg0->unk_020 == 0) {
            if (arg0->timer != temp_a3[9]) {
                arg0->timer = temp_a3[9];
                tk_eff_change(arg0, temp_a3[9] + 0x1E);
            }
        } else {
            if (arg0->timer != temp_a3[0xA]) {
                arg0->timer = temp_a3[0xA];
                tk_eff_change(arg0, temp_a3[0xA] + 0x20);
            }
        }
        break;
    case 2:
        break;
    }
}

extern f32 main_cursor_pos_tbl__175[][2];
extern f32 sub_cursor_pos_tbl__176[];
static void tk_eff_cursor(PLW *wk) {
    u8 *c;
    s8 st;

    st = wk->routine_0;
    c = (u8 *)wk->link;
    switch (st) {
    case 0:
        wk->routine_0 = st + 1;
        if (wk->unk_020 == 0) {
            wk->disp_on = 1;
        } else {
            wk->disp_on = 0;
            wk->timer = c[0xD];
        }
        /* fallthrough */
    case 1:
        if (wk->unk_020 == 0) {
            wk->pos3d_x = main_cursor_pos_tbl__175[c[7]][0];
            wk->pos3d_y = main_cursor_pos_tbl__175[c[7]][1];
        } else {
            if (c[0xD] != 0) {
                wk->disp_on = 1;
            } else {
                wk->disp_on = 0;
            }
            if (wk->timer != c[0xD]) {
                wk->timer = c[0xD];
                tk_eff_change(wk, c[7] + 0x1C);
            }
            wk->pos3d_x = sub_cursor_pos_tbl__176[c[8] + c[7] * 2];
            wk->pos3d_y = (&sub_cursor_pos_tbl__176[4])[c[7]];
        }
        if ((c[0xC] != 0 && wk->unk_020 == 0) || (c[0xE] != 0 && wk->unk_020 != 0)) {
            wk->routine_0 += 1;
        } else {
            tk_bright_sub(wk);
        }
        break;
    case 2:
        if ((c[0xC] == 0 && wk->unk_020 == 0) || (c[0xE] == 0 && wk->unk_020 != 0)) {
            wk->routine_0 = 1;
        } else {
            tk_kettei_sub(wk);
        }
        break;
    }
}
