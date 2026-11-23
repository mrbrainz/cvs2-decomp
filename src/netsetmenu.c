#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/netsetmenu", netSetMenu_NetworkMode);

extern f32 netmenu_pos_tbl[];
static void tk_eff_mv_00310430(PLW *wk);
static void tk_eff_mv_00310430(PLW *wk) {
    s8 temp_a1;
    PLW *temp_s0;

    temp_a1 = wk->unk_004;
    temp_s0 = wk->link;
    switch (temp_a1) {
    case 0:
        wk->unk_004 = temp_a1 + 1;
        wk->unk_002 = 1;
        M2C_FIELD(wk, s32 *, 0x30) = 0;
        M2C_FIELD(wk, s32 *, 0x38) = 0x3D4CCCCD;
        M2C_FIELD(wk, s32 *, 0x48) = 0x3F99999A;
        M2C_FIELD(wk, s32 *, 0x50) = 0x3F800000;
        M2C_FIELD(wk, s32 *, 0x4C) = 0x3F800000;
        wk->disp_flags |= 0x10;
        netInit_Cursor(wk);
        /* fallthrough */
    case 1:
        M2C_FIELD(wk, f32 *, 0x34) = netmenu_pos_tbl[(u8) temp_s0->unk_008[2]];
        tk_bright_sub(wk);
        if ((u8) temp_s0->unk_008[3] != 0) {
            wk->unk_004 += 1;
            netInit_Cursor(wk);
        }
        break;
    case 2:
        if ((u8) temp_s0->unk_008[3] != 0) {
            tk_kettei_sub(wk);
        } else {
            wk->unk_004 = 0;
        }
        break;
    }
}
