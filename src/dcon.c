#include "common.h"
#include "plw.h"
void dcon_dummy();

void dcon_dummy(void) {

}

extern s8 dcon_tk_w[];
extern s32 ReplayWork[];
extern s8 Play_Junle;
extern s8 bgm_play_flag;
extern s32 download_data_length;
extern s32 *download_ptr;
extern s16 download_split;
extern s16 read_download_num;
void dcon_task_init();
void dcon_task_init(void) {
    memset((s32) dcon_tk_w, 0, 0x1A);
    tk_blacklist_init();
    bgm_play_flag = 1;
    download_ptr = ReplayWork;
    download_data_length = 0x3980;
    download_split = 0x1C;
    Play_Junle = 0;
    read_download_num = 0x180;
}

INCLUDE_ASM("asm/nonmatchings/dcon", dcon_task);

extern s8 dcon_tk_w[];
void dcon_exit();
void dcon_exit(void) {
    dcon_tk_w[0] = 2;
}

void dcon_exit2();
void dcon_exit2(void) {
    dcon_tk_w[0] = 3;
}

void dcon_exit3();
void dcon_exit3(void) {
    dcon_tk_w[0] = 4;
}

INCLUDE_ASM("asm/nonmatchings/dcon", dcon_init);

INCLUDE_ASM("asm/nonmatchings/dcon", network_modem_realize);

INCLUDE_ASM("asm/nonmatchings/dcon", network_select_menu);

INCLUDE_ASM("asm/nonmatchings/dcon", new_connect);

INCLUDE_ASM("asm/nonmatchings/dcon", change_connect);

INCLUDE_ASM("asm/nonmatchings/dcon", continue_connect);

INCLUDE_ASM("asm/nonmatchings/dcon", rules_and_regulation);

INCLUDE_ASM("asm/nonmatchings/dcon", mess_setting);

INCLUDE_ASM("asm/nonmatchings/dcon", network_data_load);

INCLUDE_ASM("asm/nonmatchings/dcon", network_rules_and_regulation);

INCLUDE_ASM("asm/nonmatchings/dcon", network_connect);

INCLUDE_ASM("asm/nonmatchings/dcon", Set_DirectModemError);

INCLUDE_ASM("asm/nonmatchings/dcon", Set_PPPModemError);

INCLUDE_ASM("asm/nonmatchings/dcon", tk_sw_set);

INCLUDE_ASM("asm/nonmatchings/dcon", net_char_load);
