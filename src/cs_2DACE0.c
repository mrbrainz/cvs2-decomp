#include "common.h"
#include "plw.h"
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK memcpy(M2C_UNK *, M2C_UNK *, M2C_UNK);
extern u8 CS_Train_Work[];
extern u8 train_def_tbl[];
void dummy_set_def();
void CS_PauseMove002();

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_Music_Pause);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseCheck);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseCheckSub);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_ShutSetSub);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseSetSub);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseExitSub);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseInit);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseMove);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", draw_win);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", draw_mado);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseDraw);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseDrawSaver);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseMove00);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseMove000);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseMove001);

void CS_PauseMove002(void) {

}

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", pause_menu_type);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", draw_cursor);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseDraw00);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseMove01);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseMove010);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseMove011);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseMove012);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseMove02);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseMove020);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseMove021);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseMove022);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseDraw02);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseMove03);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", key_cfg_ld);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", key_cfg_st);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", key_cfg_def);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseMove030);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", get_pad_type);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseMove031_sub);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseMove031);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseMove032);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseDraw03);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseDraw03_sub);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseMove04);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseMove040);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseMove041);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseMove042);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", command_draw);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseDraw04);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseMove05);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseMove050);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseMove051);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseMove052);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseMove06);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseMove060);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseMove061);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseMove062);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseMove07);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", tr_item_ck);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", tr_item_ck2);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseMove070);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseMove071);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseMove072);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseDraw07);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseMove08);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseMove080);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseMove081);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseMove082);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseDraw08);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseMove09);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseMove090);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseMove091);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseMove092);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseDraw09);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseMove10);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseMove100);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseMove101);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseMove102);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseMove11);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseMove110);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseMove111);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseMove112);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_PauseMove12);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", CS_TrainInit);

void dummy_set_def(void) {
    memcpy((void *)CS_Train_Work, (void *)train_def_tbl, 8);
}

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", player_set_def);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", train_opt_def);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", pause_se);

INCLUDE_ASM("asm/nonmatchings/cs_2DACE0", pause_pr);
