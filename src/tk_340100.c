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

typedef struct { s16 f0; s8 f2; u8 f3; } EntryExitWk;
extern u8 COM_R_No_0;
static void entry_exit_00340C30();
static void entry_exit_00340C30();
static void entry_exit_00340C30(arg0)
EntryExitWk *arg0;
{
    s16 temp_v1_2;
    u8 temp_v1;

    temp_v1 = arg0->f3;
    switch (temp_v1) {
    case 0:
        if (COM_R_No_0 != 3) {
            arg0->f3 = 1U;
            arg0->f0 = 0x28;
            screen_fade_set(-1, 0x28, 1);
            return;
        }
        arg0->f3 = 2U;
        return;
    case 1:
        temp_v1_2 = arg0->f0 - 1;
        arg0->f0 = temp_v1_2;
        if ((s16) temp_v1_2 == 0) {
            arg0->f3 = 2U;
            Dcon_Work_Init();
        case 2:
            arg0->f2 = 3;
        }
        return;
    }
}

static void To_Regulation_Exit();
static void To_Regulation_Exit(void *arg0, s32 arg1) {

    switch (arg1 & 0xFF) {
    case 0:
        M2C_FIELD(arg0, s8 *, 2) = 3;
        break;
    case 1:
        M2C_FIELD(arg0, s8 *, 2) = 4;
        break;
    }
}

static void entry_exit_00340C30();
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

static void tk_eff2_mv();
static void tk_eff2_mv(void *arg0) {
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

static void tk_eff3_mv(void *arg0);
static void tk_eff3_mv(void *arg0) {
    u8 temp_v1;
    void *temp_a2;

    temp_a2 = M2C_FIELD(arg0, void **, 0x14);
    temp_v1 = M2C_FIELD(temp_a2, u8 *, 0xD);
    switch (temp_v1) {                              /* irregular */
    case 0:
        if (M2C_FIELD(temp_a2, u8 *, 6) == 0) {
            M2C_FIELD(arg0, s8 *, 2) = 1;
        } else {
            M2C_FIELD(arg0, s8 *, 2) = 0;
        }
        M2C_FIELD(arg0, s32 *, 0x30) = 0x432A0000;
        M2C_FIELD(arg0, s32 *, 0x34) = 0xC30B0000;
        M2C_FIELD(arg0, s32 *, 0x38) = 0x3E19999A;
block_8:;
        break;
    case 1:
        M2C_FIELD(arg0, s8 *, 2) = 1;
        M2C_FIELD(arg0, s32 *, 0x30) = 0x43340000;
        M2C_FIELD(arg0, s32 *, 0x34) = 0xC33D0000;
        M2C_FIELD(arg0, s32 *, 0x38) = 0x3E19999A;
        goto block_8;
    }
}
