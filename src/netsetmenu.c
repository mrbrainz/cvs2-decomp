#include "common.h"
#include "plw.h"
#include "m2c.h"

static void tk_eff_mv_00310430(PLW *wk);
void tk_eff_dummy();
void *tk_eff_set(s32, s16, void *);
s32 tk_lever_ck(u8 *, s32, s32);
void screen_fade_set(s32, s32, s32);
extern s8 dialog_signal;
void tk_disp_dialog2();
s32 netSetMenu_NetworkMode(u8 *w);
s32 netSetMenu_NetworkMode(u8 *w) {
    PLW *e;

    switch (w[0]) {
    case 0:
        if (w[1] == 0) {
            w[1]++;
            w[0xA] = 0;
            w[0xB] = 0;
            tk_bg_set();
            tk_eff_set(0, 0x13, tk_eff_dummy);
            e = tk_eff_set(0, 0x25, tk_eff_dummy);
            e->pos3d_x_bits = 0;
            e->pos3d_y_bits = 0xBFC00000;
            e->pos3d_z_bits = 0x3DCCCCCD;
            e = tk_eff_set(0, 0x1A, tk_eff_mv_00310430);
            e->link = (PLW *)w;
            w[4] = 0x3C;
            screen_fade_set(-1, 0x3C, 0);
        }
        if (--*(s8 *)&w[4] == 0) {
            w[0]++;
            w[1] = 0;
        }
        break;
    case 1:
        switch (w[1]) {
        case 0:
            tk_lever_ck(w + 0xA, 5, 2);
            if (tk_sw_on_ck(0x20) != 0) {
                w[1]++;
                w[0xB] = 1;
                *(s16 *)(w + 8) = 0x10;
                Sound_Heart_SYSTEM(0, 0x92);
            } else if (tk_sw_on_ck(0x10) != 0 && w[0xA] != 5) {
                Sound_Heart_SYSTEM(0, 0x93);
                w[0xA] = 5;
            }
            break;
        case 1:
            *(s16 *)(w + 8) -= 1;
            if (*(s16 *)(w + 8) < 0) {
                switch (w[0xA]) {
                case 0:
                case 1:
                case 3:
                    w[0]++;
                    w[1] = 0;
                    break;
                case 2:
                case 4:
                case 5:
                    w[0] = 3;
                    w[1] = 0;
                    break;
                }
            }
            break;
        }
        break;
    case 2:
        switch (w[1]) {
        case 0:
            w[1]++;
            w[0xB] = 0;
            w[0xC] = 1;
            *(s16 *)(w + 8) = 0x20;
            tk_disp_dialog2(0x27, w + 0xC);
            break;
        case 1:
            *(s16 *)(w + 8) -= 1;
            if (*(s16 *)(w + 8) < 0) {
                w[1]++;
            }
            break;
        case 2:
            tk_lever_ck(w + 0xC, 1, 2);
            if (tk_sw_on_ck(0x20) != 0) {
                dialog_signal = 1;
                Sound_Heart_SYSTEM(0, 0x92);
                if (w[0xC] == 0) {
                    w[1] = 5;
                    *(s16 *)(w + 8) = 0x10;
                } else {
                    w[1] = 3;
                    *(s16 *)(w + 8) = 0x10;
                }
            } else if (tk_sw_on_ck(0x10) != 0) {
                w[1] = 3;
                *(s16 *)(w + 8) = 0;
                Sound_Heart_SYSTEM(0, 0x93);
            }
            break;
        case 3:
            *(s16 *)(w + 8) -= 1;
            if (*(s16 *)(w + 8) < 0) {
                w[1]++;
                *(s16 *)(w + 8) = 0x20;
                tk_erase_dialog(0x27);
            }
            break;
        case 4:
            *(s16 *)(w + 8) -= 1;
            if (*(s16 *)(w + 8) < 0) {
                w[0] = 1;
                w[1] = 0;
            }
            break;
        case 5:
            *(s16 *)(w + 8) -= 1;
            if (*(s16 *)(w + 8) < 0) {
                w[1]++;
                *(s16 *)(w + 8) = 0x20;
                tk_erase_dialog(0x27);
            }
            break;
        case 6:
            *(s16 *)(w + 8) -= 1;
            if (*(s16 *)(w + 8) < 0) {
                w[0]++;
                w[1] = 0;
            }
            break;
        }
        break;
    case 3:
        switch (w[1]) {
        case 0:
            w[1]++;
            screen_fade_set(-1, 0x28, 1);
            w[4] = 0x28;
            /* fallthrough */
        case 1:
            if (--*(s8 *)&w[4] == 0) {
                return w[0xA];
            }
            break;
        }
        break;
    }
    return -1;
}

extern f32 netmenu_pos_tbl[];
static void tk_eff_mv_00310430(PLW *wk) {
    s8 temp_a1;
    PLW *temp_s0;

    temp_a1 = wk->routine_0;
    temp_s0 = wk->link;
    switch (temp_a1) {
    case 0:
        wk->routine_0 = temp_a1 + 1;
        wk->disp_on = 1;
        wk->pos3d_x_bits = 0;
        wk->pos3d_z_bits = 0x3D4CCCCD;
        wk->scale_x_bits = 0x3F99999A;
        wk->scale_z_bits = 0x3F800000;
        wk->scale_y_bits = 0x3F800000;
        wk->disp_flags |= 0x10;
        netInit_Cursor(wk);
        /* fallthrough */
    case 1:
        wk->pos3d_y = netmenu_pos_tbl[(u8) temp_s0->unk_008[2]];
        tk_bright_sub(wk);
        if ((u8) temp_s0->unk_008[3] != 0) {
            wk->routine_0 += 1;
            netInit_Cursor(wk);
        }
        break;
    case 2:
        if ((u8) temp_s0->unk_008[3] != 0) {
            tk_kettei_sub(wk);
        } else {
            wk->routine_0 = 0;
        }
        break;
    }
}
