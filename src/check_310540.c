#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/check_310540", entry_init);

INCLUDE_ASM("asm/nonmatchings/check_310540", entry_move);

void entry_exit();
void entry_exit(PLW *wk) {
    s16 temp_v1_2;
    u8 temp_v1;

    temp_v1 = wk->unk_003;
    switch (temp_v1) {                              /* irregular */
    case 0:
        wk->unk_003 = temp_v1 + 1;
        M2C_FIELD(wk, s16 *, 0) = 0x28;
        screen_fade_set(-1, 0x28, 1);
        /* fallthrough */
    case 1:
        temp_v1_2 = M2C_FIELD(wk, s16 *, 0) - 1;
        M2C_FIELD(wk, s16 *, 0) = temp_v1_2;
        if ((s16) temp_v1_2 == 0) {
            (*(u8 *)&wk->unk_002) += 1;
        }
        break;
    }
}

s32 netEnter_UserInfomarion(PLW *arg0);
s32 netEnter_UserInfomarion(PLW *arg0) {
    u8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, u8 *, 2);
    switch (temp_v1) {
    case 0:
        entry_init();
block_9:
        break;
    case 1:
        entry_move();
        goto block_9;
    case 2:
        entry_exit(arg0);
        goto block_9;
    case 3:
        return M2C_FIELD(arg0, u8 *, 5);
    }
    return -1;
}

s32 CpPow(s32 arg0, s32 arg1);
s32 CpPow(s32 arg0, s32 arg1) {
    s32 i;
    s32 r;

    if (arg1 == 0) {
        return 1;
    }
    if (arg1 < 0) {
        return 0;
    }
    r = arg0;
    for (i = 0; i < arg1 - 1; i++) {
        r *= arg0;
    }
    return r;
}

INCLUDE_ASM("asm/nonmatchings/check_310540", str2money);

INCLUDE_ASM("asm/nonmatchings/check_310540", disp_buff_copy);

M2C_UNK check_kinsi(s32);
void check_kinsoku(u16 *arg0, s32 arg1);
void check_kinsoku(u16 *arg0, s32 arg1) {
    if (*arg0 == 0x4081) {
        memset((s32) arg0, 0, arg1);
        return;
    }
    check_kinsi((s32) arg0);
}

INCLUDE_ASM("asm/nonmatchings/check_310540", check_chat_kinsoku);

INCLUDE_ASM("asm/nonmatchings/check_310540", check_kinsi);

INCLUDE_ASM("asm/nonmatchings/check_310540", tk_eff0_mv);

INCLUDE_ASM("asm/nonmatchings/check_310540", tk_eff_cursor1_mv);

void tk_effd_mv();
void tk_effd_mv(PLW *wk) {
    s8 temp_a1;
    u8 temp_a1_2;
    void *temp_a2;

    temp_a1 = wk->unk_004;
    temp_a2 = M2C_FIELD(wk, void **, 0x14);
    switch (temp_a1) {                              /* irregular */
    case 0:
        wk->unk_004 = temp_a1 + 1;
        /* fallthrough */
    case 1:
        temp_a1_2 = M2C_FIELD(temp_a2, u8 *, 0xD);
        if (temp_a1_2 == 2) {
            tk_eff_release(wk);
        }
        break;
    }
}

INCLUDE_ASM("asm/nonmatchings/check_310540", tk_eff_cursor5_mv);

INCLUDE_ASM("asm/nonmatchings/check_310540", entry_disp_dataN);

INCLUDE_ASM("asm/nonmatchings/check_310540", Check_InputLever);

extern u8 user_prof[];
s32 Check_NecessaryInput(void);
s32 Check_NecessaryInput(void) {
    if ((s8)user_prof[0] != 0) {
        if (((s8)user_prof[0x180] != 0) &&
            ((s8)user_prof[0x200] != 0) &&
            ((s8)user_prof[0x20A] != 0) &&
            ((s8)user_prof[0x28A] != 0)) {
            return 1;
        }
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/check_310540", mail_check);

extern u8 user_prof[];
M2C_UNK Sound_Heart_SYSTEM(M2C_UNK, M2C_UNK);
s32 mail_check(u8 *);
void Check_AttoMark();
void Check_AttoMark(void) {
    if (mail_check(user_prof + 0x100) != 0) {
        memset((s32) (user_prof + 0x100), 0, 0x80);
        Sound_Heart_SYSTEM(0, 0x93);
    }
}

INCLUDE_ASM("asm/nonmatchings/check_310540", nwInit_UserProfile);
