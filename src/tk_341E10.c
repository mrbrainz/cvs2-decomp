#include "common.h"
#include "plw.h"
#include "m2c.h"

M2C_UNK net_time_disp();
M2C_UNK tk_bg_set();
void *tk_eff_set(M2C_UNK, M2C_UNK, M2C_UNK *);
extern u8 tk_eff_mv3_00342560[];
extern u8 tk_eff_mv_003423B0[];
void nwSetChar_Invitation();
void nwSetChar_Invitation(s32 arg0) {
    void *temp_v0;

    tk_bg_set();
    M2C_FIELD(tk_eff_set(1, 0x9C, (void *)tk_eff_mv_003423B0), s32 *, 0x14) = arg0;
    temp_v0 = tk_eff_set(1, 0x38, (void *)tk_eff_mv3_00342560);
    M2C_FIELD(temp_v0, s8 *, 0x20) = 0;
    M2C_FIELD(temp_v0, s32 *, 0x14) = arg0;
    net_time_disp();
}

INCLUDE_ASM("asm/nonmatchings/tk_341E10", nwSetMenu_Invitation);

INCLUDE_ASM("asm/nonmatchings/tk_341E10", tk_eff_mv_003423B0);

INCLUDE_ASM("asm/nonmatchings/tk_341E10", tk_eff_mv3_00342560);
