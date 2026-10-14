#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/tk_340100", PppFinish);

INCLUDE_ASM("asm/nonmatchings/tk_340100", PppCleanup);

INCLUDE_ASM("asm/nonmatchings/tk_340100", nwSetChar_RulesAndRegulation);

INCLUDE_ASM("asm/nonmatchings/tk_340100", entry_init_00340310);

INCLUDE_ASM("asm/nonmatchings/tk_340100", entry_move_00340410);

INCLUDE_ASM("asm/nonmatchings/tk_340100", entry_exit_00340C30);

INCLUDE_ASM("asm/nonmatchings/tk_340100", To_Regulation_Exit);

INCLUDE_ASM("asm/nonmatchings/tk_340100", nwSetMenu_RulesAndRegulation);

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
