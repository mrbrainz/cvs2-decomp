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

INCLUDE_ASM("asm/nonmatchings/tk_342AC0", tk_eff_cursor);
