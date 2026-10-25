#include "common.h"
#include "plw.h"
#include "m2c.h"

s64 Ave_PppFinish();
extern s32 AveSifRPCResult;
s64 PppFinish();
s64 PppFinish(void) {
    s64 var_v0;

    var_v0 = (s64) (Ave_PppFinish() << 0x30) >> 0x30;
    if (AveSifRPCResult == -2) {
        var_v0 = -2;
    }
    return var_v0;
}

s64 Ave_PppDisp();
extern s32 AveSifRPCResult;
s64 PppCleanup();
s64 PppCleanup(void) {
    s64 var_v0;

    var_v0 = (s64) (Ave_PppDisp() << 0x30) >> 0x30;
    if (AveSifRPCResult == -2) {
        var_v0 = -2;
    }
    return var_v0;
}

INCLUDE_ASM("asm/nonmatchings/tk_340100", nwSetChar_RulesAndRegulation);

INCLUDE_ASM("asm/nonmatchings/tk_340100", entry_init_00340310);

INCLUDE_ASM("asm/nonmatchings/tk_340100", entry_move_00340410);

INCLUDE_ASM("asm/nonmatchings/tk_340100", entry_exit_00340C30);

void To_Regulation_Exit();
void To_Regulation_Exit(void *arg0, s32 arg1) {

    switch (arg1 & 0xFF) {
    case 0:
        M2C_FIELD(arg0, s8 *, 2) = 3;
        break;
    case 1:
        M2C_FIELD(arg0, s8 *, 2) = 4;
        break;
    }
}

M2C_UNK entry_exit_00340C30();
M2C_UNK entry_init_00340310();
M2C_UNK entry_move_00340410();
s32 nwSetMenu_RulesAndRegulation();
s32 nwSetMenu_RulesAndRegulation(s32 *arg0) {
    u8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, u8 *, 2);
    switch (temp_v1) {                              /* irregular */
    case 0:
        entry_init_00340310();
block_13:
        break;
    case 1:
        entry_move_00340410();
        goto block_13;
    case 2:
        entry_exit_00340C30();
        goto block_13;
    case 3:
        return 0;
    case 4:
        return 1;
    }
    return -1;
}

INCLUDE_ASM("asm/nonmatchings/tk_340100", tk_eff_mv_00340DD0);

INCLUDE_ASM("asm/nonmatchings/tk_340100", tk_eff_waku);

INCLUDE_ASM("asm/nonmatchings/tk_340100", tk_eff0_mv_003410A0);

INCLUDE_ASM("asm/nonmatchings/tk_340100", tk_eff1_mv);

void tk_eff2_mv();
void tk_eff2_mv(void *arg0) {
    u8 temp_a1;

    temp_a1 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), u8 *, 0xD);
    switch (temp_a1) {                              /* irregular */
    case 0:
        M2C_FIELD(arg0, s8 *, 2) = 1;
        return;
    case 1:
        M2C_FIELD(arg0, s8 *, 2) = 0;
        return;
    }
}

INCLUDE_ASM("asm/nonmatchings/tk_340100", tk_eff_cursor1_mv_003412B0);

INCLUDE_ASM("asm/nonmatchings/tk_340100", tk_eff3_mv);
