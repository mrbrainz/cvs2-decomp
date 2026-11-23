#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/go", go_kiyaku);

static void tk_eff_mv_0030FEA0(PLW *wk);
static void tk_eff_mv_0030FEA0(PLW *wk) {
    s8 temp_v1;
    PLW *temp_s0;

    temp_s0 = wk->link;
    switch (M2C_FIELD(wk, s8 *, 0x8C)) {
    case 2:
        if ((u8) temp_s0->unk_008[5] == 0) {
            M2C_FIELD(wk, s32 *, 0x30) = 0xC3000000;
        } else {
            M2C_FIELD(wk, s32 *, 0x30) = 0x43000000;
        }
        temp_v1 = wk->unk_004;
        switch (temp_v1) {
        case 0:
            wk->unk_004 = temp_v1 + 1;
            wk->unk_002 = 1;
            M2C_FIELD(wk, s32 *, 0x34) = 0xC3300000;
            M2C_FIELD(wk, s32 *, 0x38) = 0x3D4CCCCD;
            break;
        case 1:
            switch (wk->unk_005) {
            case 0:
                tk_bright_sub(wk);
                if ((u8) temp_s0->unk_008[3] != 0) {
                    wk->unk_005 += 1;
                    netInit_Cursor(wk);
                }
                break;
            case 1:
                tk_kettei_sub(wk);
                if ((u8) temp_s0->unk_008[3] == 0) {
                    wk->unk_005 = 0;
                    netInit_Cursor(wk);
                }
                break;
            }
            break;
        }
        break;
    }
}
