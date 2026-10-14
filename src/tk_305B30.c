#include "common.h"
#include "plw.h"
s8 win_player_ck();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK Push_work();
void tk_eff_release();
void tk_eff_dummy();

void tk_eff_dummy(void) {

}

INCLUDE_ASM("asm/nonmatchings/tk_305B30", nwSet_ModelDefaultPos);

INCLUDE_ASM("asm/nonmatchings/tk_305B30", tk_eff_set);

INCLUDE_ASM("asm/nonmatchings/tk_305B30", tk_eff_set2);

INCLUDE_ASM("asm/nonmatchings/tk_305B30", tk_eff_change);

INCLUDE_ASM("asm/nonmatchings/tk_305B30", tk_eff_change2);

void tk_eff_release(void) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/tk_305B30", tk_rank_set);

s8 win_player_ck(void) {
    return Sys->unk_03B[0xD6];
}

INCLUDE_ASM("asm/nonmatchings/tk_305B30", netInit_Cursor);

INCLUDE_ASM("asm/nonmatchings/tk_305B30", tk_bright_sub);

INCLUDE_ASM("asm/nonmatchings/tk_305B30", tk_kettei_sub);

INCLUDE_ASM("asm/nonmatchings/tk_305B30", tk_lever_ck);

INCLUDE_ASM("asm/nonmatchings/tk_305B30", tk_ns_lever_ck);

INCLUDE_ASM("asm/nonmatchings/tk_305B30", tk_lever_ck3);

INCLUDE_ASM("asm/nonmatchings/tk_305B30", tk_lever_ck_tou);

INCLUDE_ASM("asm/nonmatchings/tk_305B30", tk_lever_ck4);
