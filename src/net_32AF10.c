#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/net_32AF10", net_vs_room_set);

INCLUDE_ASM("asm/nonmatchings/net_32AF10", nwSetEff_ChatExplain);

INCLUDE_ASM("asm/nonmatchings/net_32AF10", tk_eff_mv_0032B0B0);

INCLUDE_ASM("asm/nonmatchings/net_32AF10", net_vs_room01_mv);

INCLUDE_ASM("asm/nonmatchings/net_32AF10", net_vs_room02_mv);

INCLUDE_ASM("asm/nonmatchings/net_32AF10", net_vs_room03_mv);

INCLUDE_ASM("asm/nonmatchings/net_32AF10", net_vs_room04_mv);

extern u8 Tournament_status;
void net_vs_room05_mv();
void net_vs_room05_mv(void *arg0) {
    if (Tournament_status != 1) {
        M2C_FIELD(arg0, s8 *, 2) = 0;
        M2C_FIELD(arg0, s8 *, 4) = 0;
        return;
    }
    M2C_FIELD(arg0, s8 *, 2) = 1;
}
