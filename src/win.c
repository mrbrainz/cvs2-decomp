#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/win", CpuHereCheck);

INCLUDE_ASM("asm/nonmatchings/win", BossBattleCheck);

INCLUDE_ASM("asm/nonmatchings/win", BossBattleSet);

extern void (*win_demo_jmp__241[])();
void WinDemo();
void WinDemo(PLW *wk) {
    win_demo_jmp__241[Sys->unk_000[4]]();
}

INCLUDE_ASM("asm/nonmatchings/win", win_demo00);

INCLUDE_ASM("asm/nonmatchings/win", win_demo01);

INCLUDE_ASM("asm/nonmatchings/win", win_demo02);

INCLUDE_ASM("asm/nonmatchings/win", win_demo03);

INCLUDE_ASM("asm/nonmatchings/win", win_demo04);

M2C_UNK CpuHereMain();
M2C_UNK GameTransSet(M2C_UNK *);
M2C_UNK Work_move(M2C_UNK);
extern u8 draw_dm00[];
void win_demo05();
void win_demo05(PLW *wk) {
    Work_move(5);
    GameTransSet((void *)draw_dm00);
    CpuHereMain();
}

s32 Dm20_set();
void win_demo06();
void win_demo06(PLW *wk) {
    if (Dm20_set() != 0) {
        Sys->unk_000[4] = 4;
    }
}

INCLUDE_ASM("asm/nonmatchings/win", set_mess_adrs);

INCLUDE_ASM("asm/nonmatchings/win", get_mess_adrs);

INCLUDE_ASM("asm/nonmatchings/win", win_message);

INCLUDE_ASM("asm/nonmatchings/win", VersusResult);

INCLUDE_ASM("asm/nonmatchings/win", ReplayResult);

INCLUDE_ASM("asm/nonmatchings/win", dc15_model_set);

INCLUDE_ASM("asm/nonmatchings/win", dc15_model_set2);

INCLUDE_ASM("asm/nonmatchings/win", dc15_mv);
