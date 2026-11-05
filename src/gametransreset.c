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

M2C_UNK FontPut(f32, void *);
extern u8 game_tr_print_buff[];
void GameTrans(void);
void GameTrans(void) {
    M2C_UNK (**var_s0)();
    u8 *var_s0_2;
    s32 var_s1;
    s32 var_s1_2;

    var_s1 = game_trans_num;
    var_s0 = (void *)game_trans_func;
    if (var_s1 != 0) {
        do {
            (*var_s0)();
            var_s1 -= 1;
            var_s0 += 1;
        } while (var_s1 != 0);
    }
    FontPutSysStart();
    var_s1_2 = game_tr_print_num;
    var_s0_2 = (void *)game_tr_print_buff;
    if (var_s1_2 != 0) {
        do {
            FontPut(0.9f, var_s0_2);
            var_s1_2 -= 1;
            var_s0_2 += 0x40;
        } while (var_s1_2 != 0);
    }
    FontPutSysExit();
}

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

extern u8 sys_tr_print_buff[];
void SysTrans(void);
void SysTrans(void) {
    M2C_UNK (**var_s0)();
    u8 *var_s0_2;
    s32 var_s1;
    s32 var_s1_2;

    var_s1 = sys_trans_num;
    var_s0 = (void *)sys_trans_func;
    if (var_s1 != 0) {
        do {
            (*var_s0)();
            var_s1 -= 1;
            var_s0 += 1;
        } while (var_s1 != 0);
    }
    FontPutSysStart();
    var_s1_2 = sys_tr_print_num;
    var_s0_2 = (void *)sys_tr_print_buff;
    if (var_s1_2 != 0) {
        do {
            FontPut(0.9f, (M2C_UNK *)var_s0_2);
            var_s1_2 -= 1;
            var_s0_2 += 0x40;
        } while (var_s1_2 != 0);
    }
    FontPutSysExit();
}
