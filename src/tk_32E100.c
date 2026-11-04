#include "common.h"
#include "plw.h"
#include "m2c.h"

extern u8 LOBBY_JOIN[];
extern u8 anon_66_003E00D0[];
extern u8 anon_67_003E00D8[];
extern s8 dialog_flag;
void nfDisp(f32, f32, f32, void *);
void tk_dialog_mv02_0032E100(void *arg0);
void tk_dialog_mv02_0032E100(void *arg0) {
    PLW *wk = arg0;
    s16 temp_v1;
    s8 temp_a0;

    temp_a0 = wk->unk_004;
    switch (temp_a0) {                              /* irregular */
    case 0:
        wk->unk_004 = (s8) (temp_a0 + 1);
        M2C_FIELD(arg0, s8 *, 2) = 0;
        M2C_FIELD(arg0, s32 *, 0x38) = 0x40E00000;
        M2C_FIELD(arg0, s16 *, 0x1C) = 0x20;
        /* fallthrough */
    case 1:
        temp_v1 = M2C_FIELD(arg0, s16 *, 0x1C) - 1;
        M2C_FIELD(arg0, s16 *, 0x1C) = temp_v1;
        if ((s16) temp_v1 == 0) {
            wk->unk_004 = (s8) (wk->unk_004 + 1);
            M2C_FIELD(arg0, s8 *, 2) = 1;
        case 2:
            if (M2C_FIELD(arg0, s8 *, 0x8C) == 0) {
                if ((s32) *(u16 *)(LOBBY_JOIN + (M2C_FIELD(arg0, s8 *, 0x20) * 2)) < 2) {
                    nfSetColor(3);
                    nfDisp(284.0f, 276.0f, 2.0f, (void *)anon_66_003E00D0);
                } else {
                    nfSetColor(0x18);
                    nfDisp(284.0f, 276.0f, 2.0f, (void *)anon_67_003E00D8);
                }
            }
            if (dialog_flag == 0xC) {
                tk_eff_release(arg0);
            }
        }
        return;
    }
}

INCLUDE_ASM("asm/nonmatchings/tk_32E100", tk_dialog_mv03_0032E240);

INCLUDE_ASM("asm/nonmatchings/tk_32E100", tk_machiai_set);

INCLUDE_ASM("asm/nonmatchings/tk_32E100", nwSetEff_AutoFight);
