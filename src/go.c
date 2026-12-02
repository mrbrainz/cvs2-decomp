#include "common.h"
#include "plw.h"
#include "m2c.h"

static void tk_eff_mv_0030FEA0(PLW *wk);
s32 go_kiyaku(u8 *w);
s32 go_kiyaku(u8 *w) {
    extern s32 tk_sw_on_ck();
    extern void *tk_eff_set(s32, s16, void *);
    extern s32 tk_lever_ck();
    extern void tk_bg_set();
    extern void tk_eff_dummy();
    extern void Sound_Heart_SYSTEM();
    extern void tk_disp_dialog2();
    extern void tk_erase_dialog();
    extern void screen_fade_set();
    extern s8 dialog_signal;
    PLW *e;

    switch (w[0]) {
    case 0:
        if (w[1] == 0) {
            w[1]++;
            tk_bg_set();
            tk_eff_set(0, 0xC, tk_eff_dummy);
            e = tk_eff_set(0, 0x1C, tk_eff_dummy);
            e->pos3d_x_bits = 0xC1740000;
            e->pos3d_y_bits = 0x41D80000;
            e->pos3d_z_bits = 0x3DCCCCCD;
            e = tk_eff_set(0, 0x1D, tk_eff_dummy);
            e->pos3d_z_bits = 0x3DCCCCCD;
            w[4] = 0x3C;
            screen_fade_set(-1, 0x3C, 0);
        }
        if (--*(s8 *)(w + 4) != 0) {
            break;
        }
        w[0]++;
        w[1] = 0;
        w[0xD] = 1;
        e = tk_eff_set(0, 0x1A, tk_eff_mv_0030FEA0);
        e->pl_slot = 2;
        e->link = (PLW *)w;
        break;
    case 1:
        switch (w[1]) {
        case 0:
            if (tk_sw_on_ck(0x20)) {
                w[1]++;
                w[0xB] = 1;
                *(s16 *)(w + 8) = 0x10;
                Sound_Heart_SYSTEM(0, 0x92);
                break;
            }
            if (tk_sw_on_ck(0x10)) {
                if (w[0xD] == 0) {
                    Sound_Heart_SYSTEM(0, 0x93);
                }
                w[0xD] = 1;
                break;
            }
            tk_lever_ck(w + 0xD, 1, 3);
            break;
        case 1:
            *(s16 *)(w + 8) -= 1;
            if (*(s16 *)(w + 8) < 0) {
                if (w[0xD] != 0) {
                    w[0] = 3;
                } else {
                    w[0]++;
                }
                w[1] = 0;
                w[0xB] = 0;
            }
            break;
        }
        break;
    case 2:
        switch (w[1]) {
        case 0:
            w[1]++;
            w[0xA] = 1;
            *(s16 *)(w + 8) = 0x20;
            tk_disp_dialog2(0x1B, w + 0xA);
            break;
        case 1:
            *(s16 *)(w + 8) -= 1;
            if (*(s16 *)(w + 8) < 0) {
                w[1]++;
            }
            break;
        case 2:
            tk_lever_ck(w + 0xA, 1, 2);
            if (tk_sw_on_ck(0x20)) {
                dialog_signal = 1;
                w[1]++;
                *(s16 *)(w + 8) = 0x10;
                Sound_Heart_SYSTEM(0, 0x92);
                break;
            }
            if (tk_sw_on_ck(0x10)) {
                w[0] = 1;
                w[1] = 0;
                tk_erase_dialog(0x1B);
                Sound_Heart_SYSTEM(0, 0x93);
            }
            break;
        case 3:
            *(s16 *)(w + 8) -= 1;
            if (*(s16 *)(w + 8) < 0) {
                w[1]++;
                *(s16 *)(w + 8) = 0xC;
                tk_erase_dialog(0x1B);
            }
        case 4:
            *(s16 *)(w + 8) -= 1;
            if (*(s16 *)(w + 8) >= 0) {
                break;
            }
            if (w[0xA] == 0) {
                w[0]++;
                w[1] = 0;
                w[2] = 0;
                break;
            }
            w[0] = 1;
            w[1] = 0;
            break;
        }
        break;
    case 3:
        switch (w[1]) {
        case 0:
            w[1]++;
            if (w[0xD] == 0) {
                screen_fade_set(0xFF000000, 0x28, 1);
            } else {
                screen_fade_set(-1, 0x28, 1);
            }
            w[4] = 0x28;
        case 1:
            if (--*(s8 *)(w + 4) == 0) {
                w[1]++;
            }
            break;
        case 2:
            return w[0xD] + 1;
        }
        break;
    }
    return 0;
}

static void tk_eff_mv_0030FEA0(PLW *wk) {
    s8 temp_v1;
    PLW *temp_s0;

    temp_s0 = wk->link;
    switch (wk->pl_slot) {
    case 2:
        if ((u8) temp_s0->unk_008[5] == 0) {
            wk->pos3d_x_bits = 0xC3000000;
        } else {
            wk->pos3d_x_bits = 0x43000000;
        }
        temp_v1 = wk->routine_0;
        switch (temp_v1) {
        case 0:
            wk->routine_0 = temp_v1 + 1;
            wk->disp_on = 1;
            wk->pos3d_y_bits = 0xC3300000;
            wk->pos3d_z_bits = 0x3D4CCCCD;
            break;
        case 1:
            switch (wk->routine_1) {
            case 0:
                tk_bright_sub(wk);
                if ((u8) temp_s0->unk_008[3] != 0) {
                    wk->routine_1 += 1;
                    netInit_Cursor(wk);
                }
                break;
            case 1:
                tk_kettei_sub(wk);
                if ((u8) temp_s0->unk_008[3] == 0) {
                    wk->routine_1 = 0;
                    netInit_Cursor(wk);
                }
                break;
            }
            break;
        }
        break;
    }
}
