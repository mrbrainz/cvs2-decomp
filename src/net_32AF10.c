#include "common.h"
#include "plw.h"
#include "m2c.h"

void net_vs_room05_mv();
void tk_eff_dummy();
void net_vs_room01_mv();
void net_vs_room02_mv();
void net_vs_room03_mv();
void tk_eff_mv_0032B0B0();
extern s8 boad_set_ok;
void net_vs_room_set(void);
void net_vs_room_set(void) {
    tk_bg_set();
    tk_eff_set(1, 0x11, (s32 *) tk_eff_mv_0032B0B0);
    tk_eff_set(1, 0xA1, (s32 *) tk_eff_dummy);
    tk_eff_set(1, 0x1A, (s32 *) net_vs_room01_mv);
    tk_eff_set(1, 0x36, (s32 *) net_vs_room02_mv);
    tk_eff_set(1, 0xA9, (s32 *) net_vs_room02_mv);
    tk_eff_set(1, 0xB8, (s32 *) net_vs_room03_mv);
    M2C_FIELD(tk_eff_set(1, 0x8E, (s32 *) net_vs_room05_mv), s8 *, 2) = 0;
    nwSetEff_ChatExplain(0);
    nwSetEff_AutoSelectMark(0);
    net_time_disp();
    disp_1line_set(0);
    boad_set_ok = 0;
}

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
