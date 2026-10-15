#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/check_310540", entry_init);

INCLUDE_ASM("asm/nonmatchings/check_310540", entry_move);

INCLUDE_ASM("asm/nonmatchings/check_310540", entry_exit);

INCLUDE_ASM("asm/nonmatchings/check_310540", netEnter_UserInfomarion);

INCLUDE_ASM("asm/nonmatchings/check_310540", CpPow);

INCLUDE_ASM("asm/nonmatchings/check_310540", str2money);

INCLUDE_ASM("asm/nonmatchings/check_310540", disp_buff_copy);

INCLUDE_ASM("asm/nonmatchings/check_310540", check_kinsoku);

INCLUDE_ASM("asm/nonmatchings/check_310540", check_chat_kinsoku);

INCLUDE_ASM("asm/nonmatchings/check_310540", check_kinsi);

INCLUDE_ASM("asm/nonmatchings/check_310540", tk_eff0_mv);

INCLUDE_ASM("asm/nonmatchings/check_310540", tk_eff_cursor1_mv);

INCLUDE_ASM("asm/nonmatchings/check_310540", tk_effd_mv);

INCLUDE_ASM("asm/nonmatchings/check_310540", tk_eff_cursor5_mv);

INCLUDE_ASM("asm/nonmatchings/check_310540", entry_disp_dataN);

INCLUDE_ASM("asm/nonmatchings/check_310540", Check_InputLever);

INCLUDE_ASM("asm/nonmatchings/check_310540", Check_NecessaryInput);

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
