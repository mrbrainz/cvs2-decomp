#include "common.h"
#include "plw.h"
extern s32 sys_tr_print_num;
extern s32 sys_trans_num;
void SysTransReset();
extern s32 game_tr_print_num;
extern s32 game_trans_num;
void GameTransReset();

void GameTransReset(void) {
    game_trans_num = 0;
    game_tr_print_num = 0;
}

INCLUDE_ASM("asm/nonmatchings/gametransreset", GameTransSet);

INCLUDE_ASM("asm/nonmatchings/gametransreset", GTrPrint);

INCLUDE_ASM("asm/nonmatchings/gametransreset", GameTrans);

void SysTransReset(void) {
    sys_trans_num = 0;
    sys_tr_print_num = 0;
}

INCLUDE_ASM("asm/nonmatchings/gametransreset", SysTransSet);

INCLUDE_ASM("asm/nonmatchings/gametransreset", SysTrans);
