#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/tk_329BE0", nwSetMenu_LobbyTop);

INCLUDE_ASM("asm/nonmatchings/tk_329BE0", tk_eff_invitaion);

INCLUDE_ASM("asm/nonmatchings/tk_329BE0", tk_dcon_junle_sel);

INCLUDE_ASM("asm/nonmatchings/tk_329BE0", tk_dcon_in_junle);

INCLUDE_ASM("asm/nonmatchings/tk_329BE0", tk_eff_mv_00329FF0);

INCLUDE_ASM("asm/nonmatchings/tk_329BE0", tk_eff_mv1);

INCLUDE_ASM("asm/nonmatchings/tk_329BE0", tk_eff_mv2);

INCLUDE_ASM("asm/nonmatchings/tk_329BE0", tk_eff_mv3_0032A210);

INCLUDE_ASM("asm/nonmatchings/tk_329BE0", tk_eff_mv7);

void *tk_eff_set(M2C_UNK, M2C_UNK, M2C_UNK *);
extern u8 tk_eff_mv7[];
void nwSetEff_AutoSelectMark(s8 arg0);
void nwSetEff_AutoSelectMark(s8 arg0) {
    void *temp_v0;

    temp_v0 = tk_eff_set(1, 0xB1, (void *)tk_eff_mv7);
    M2C_FIELD(temp_v0, s8 *, 0x8C) = arg0;
    M2C_FIELD(temp_v0, s8 *, 2) = 0;
}

void *tk_eff_set(M2C_UNK, M2C_UNK, M2C_UNK *);
extern u8 COM_R_No_0;
extern s32 net_time_flag;
extern u8 net_time_move[];
void net_time_disp();
void net_time_disp(void) {
    void *temp_v0;

    if (COM_R_No_0 == 3) {
        temp_v0 = tk_eff_set(1, 0x2B, (void *)net_time_move);
        M2C_FIELD(temp_v0, s8 *, 4) = 0;
        M2C_FIELD(temp_v0, s8 *, 5) = 0;
        M2C_FIELD(temp_v0, s8 *, 2) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x28) = (s32) (M2C_FIELD(temp_v0, s32 *, 0x28) | 0x20);
        net_time_flag = 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/tk_329BE0", net_time_str);

INCLUDE_ASM("asm/nonmatchings/tk_329BE0", net_time_move);
