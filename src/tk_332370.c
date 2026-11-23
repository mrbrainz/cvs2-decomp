#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/tk_332370", nwSetMenu_DbRanking);

INCLUDE_ASM("asm/nonmatchings/tk_332370", tk_eff_mv_003327E0);

extern f32 eff0c_cursol_y[];
extern f32 eff0c_index_y[];
static void tk_eff_mv3_00332FE0(PLW *wk);
static void tk_eff_mv3_00332FE0(PLW *wk) {
    void *s0 = M2C_FIELD(wk, void **, 0x14);

    if (wk->unk_020 == 0) {
        if (M2C_FIELD(s0, u8 *, 0xD) == 0) {
            wk->unk_002 = 1;
            M2C_FIELD(wk, f32 *, 0x48) = eff0c_index_y[0];
            M2C_FIELD(wk, f32 *, 0x4C) = eff0c_index_y[1];
            M2C_FIELD(wk, f32 *, 0x30) = eff0c_index_y[2];
            M2C_FIELD(wk, f32 *, 0x34) = eff0c_index_y[3] - (f32)(u32)M2C_FIELD(s0, u8 *, 8) * eff0c_index_y[4];
        } else {
            wk->unk_002 = 0;
        }
    } else if (M2C_FIELD(s0, u8 *, 0xD) == 1) {
        wk->unk_002 = 1;
        M2C_FIELD(wk, s32 *, 0x48) = 0x3F800000;
        M2C_FIELD(wk, f32 *, 0x30) = eff0c_cursol_y[M2C_FIELD(s0, u8 *, 9)];
        M2C_FIELD(wk, f32 *, 0x34) = eff0c_cursol_y[4];
        M2C_FIELD(wk, f32 *, 0x4C) = eff0c_cursol_y[5];
    } else {
        wk->unk_002 = 0;
    }
    switch (wk->unk_005) {
    case 0:
        wk->unk_005 += 1;
        wk->disp_flags |= 0x10;
        netInit_Cursor(wk);
        /* fallthrough */
    case 1:
        if (M2C_FIELD(s0, u8 *, 0xC) != 0) {
            wk->unk_005 += 1;
            netInit_Cursor(wk);
        } else {
            tk_bright_sub(wk);
        }
        break;
    case 2:
        if (M2C_FIELD(s0, u8 *, 0xC) == 0) {
            wk->unk_005 = 0;
        } else {
            tk_kettei_sub(wk);
        }
        break;
    }
}
