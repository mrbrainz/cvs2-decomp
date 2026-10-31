#include "common.h"
#include "plw.h"
#include "m2c.h"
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

extern u8 game_trans_func[];
void GameTransSet(s32 arg0);
void GameTransSet(s32 arg0) {
    if (game_trans_num != 0x10) {
        *(s32 *)(game_trans_func + (game_trans_num * 4)) = arg0;
        game_trans_num += 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/gametransreset", GTrPrint);

INCLUDE_ASM("asm/nonmatchings/gametransreset", GameTrans);

void SysTransReset(void) {
    sys_trans_num = 0;
    sys_tr_print_num = 0;
}

extern u8 sys_trans_func[];
void SysTransSet(s32 arg0);
void SysTransSet(s32 arg0) {
    if (sys_trans_num != 0x10) {
        *(s32 *)(sys_trans_func + (sys_trans_num * 4)) = arg0;
        sys_trans_num += 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/gametransreset", SysTrans);
