#include "common.h"
#include "plw.h"
#include "m2c.h"
void tk_eff_mv_00343330();

INCLUDE_ASM("asm/nonmatchings/tk_342AC0", nwSetMenu_ModemSetting);

void tk_eff_mv_00343330(void) {

}

void tk_eff_change(PLW *, s16);
static void tk_eff_mv1_00343340(PLW *arg0);
static void tk_eff_mv1_00343340(PLW *arg0) {
    u8 *temp_a3;

    temp_a3 = (u8 *)arg0->link;
    switch (arg0->unk_004) {
    case 0:
        arg0->unk_004 += 1;
        arg0->unk_002 = 1;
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
static void tk_eff_cursor(PLW *wk);
static void tk_eff_cursor(PLW *wk) {
    u8 *c;
    s8 st;

    st = wk->unk_004;
    c = (u8 *)wk->link;
    switch (st) {
    case 0:
        wk->unk_004 = st + 1;
        if (wk->unk_020 == 0) {
            wk->unk_002 = 1;
        } else {
            wk->unk_002 = 0;
            wk->timer = c[0xD];
        }
        /* fallthrough */
    case 1:
        if (wk->unk_020 == 0) {
            wk->unk_030 = main_cursor_pos_tbl__175[c[7]][0];
            wk->unk_034 = main_cursor_pos_tbl__175[c[7]][1];
        } else {
            if (c[0xD] != 0) {
                wk->unk_002 = 1;
            } else {
                wk->unk_002 = 0;
            }
            if (wk->timer != c[0xD]) {
                wk->timer = c[0xD];
                tk_eff_change(wk, c[7] + 0x1C);
            }
            wk->unk_030 = sub_cursor_pos_tbl__176[c[8] + c[7] * 2];
            wk->unk_034 = (&sub_cursor_pos_tbl__176[4])[c[7]];
        }
        if ((c[0xC] != 0 && wk->unk_020 == 0) || (c[0xE] != 0 && wk->unk_020 != 0)) {
            wk->unk_004 += 1;
        } else {
            tk_bright_sub(wk);
        }
        break;
    case 2:
        if ((c[0xC] == 0 && wk->unk_020 == 0) || (c[0xE] == 0 && wk->unk_020 != 0)) {
            wk->unk_004 = 1;
        } else {
            tk_kettei_sub(wk);
        }
        break;
    }
}
