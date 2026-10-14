#include "common.h"
#include "plw.h"
s32 gouki_mp_on();
void hibiki_mp_on0();
extern s32 CS_net_vsconf;
void get_net_vsconf();

INCLUDE_ASM("asm/nonmatchings/net_1A1A30", CS_ConfigSet);

INCLUDE_ASM("asm/nonmatchings/net_1A1A30", CS_GameConfigSet);

INCLUDE_ASM("asm/nonmatchings/net_1A1A30", CS_SecretOpen);

INCLUDE_ASM("asm/nonmatchings/net_1A1A30", send_col_setbuffer);

INCLUDE_ASM("asm/nonmatchings/net_1A1A30", copy_col_setbuffer);

INCLUDE_ASM("asm/nonmatchings/net_1A1A30", trading_data_set);

INCLUDE_ASM("asm/nonmatchings/net_1A1A30", download_data_set);

INCLUDE_ASM("asm/nonmatchings/net_1A1A30", set_net_vsconf);

void get_net_vsconf(s32 arg0) {
    CS_net_vsconf = arg0;
}

INCLUDE_ASM("asm/nonmatchings/net_1A1A30", net_rule_default);

INCLUDE_ASM("asm/nonmatchings/net_1A1A30", net_rule_set);

INCLUDE_ASM("asm/nonmatchings/net_1A1A30", net_patch_start);

INCLUDE_ASM("asm/nonmatchings/net_1A1A30", net_patch_init);

INCLUDE_ASM("asm/nonmatchings/net_1A1A30", net_patch_overlay_tbl);

INCLUDE_ASM("asm/nonmatchings/net_1A1A30", motion_float_liner);

INCLUDE_ASM("asm/nonmatchings/net_1A1A30", cpsprsyc);

INCLUDE_ASM("asm/nonmatchings/net_1A1A30", cpsprpltset);

INCLUDE_ASM("asm/nonmatchings/net_1A1A30", netcpsprpltset);

INCLUDE_ASM("asm/nonmatchings/net_1A1A30", char_move);

INCLUDE_ASM("asm/nonmatchings/net_1A1A30", shell_char_move);

INCLUDE_ASM("asm/nonmatchings/net_1A1A30", ef_char_move);

INCLUDE_ASM("asm/nonmatchings/net_1A1A30", hs_char_move);

INCLUDE_ASM("asm/nonmatchings/net_1A1A30", hs_char_move2);

INCLUDE_ASM("asm/nonmatchings/net_1A1A30", pl_char_move);

INCLUDE_ASM("asm/nonmatchings/net_1A1A30", pl_char_set);

INCLUDE_ASM("asm/nonmatchings/net_1A1A30", shell_char_set);

INCLUDE_ASM("asm/nonmatchings/net_1A1A30", ef_char_set);

INCLUDE_ASM("asm/nonmatchings/net_1A1A30", catch_char_set);

INCLUDE_ASM("asm/nonmatchings/net_1A1A30", char_set3);

INCLUDE_ASM("asm/nonmatchings/net_1A1A30", gouki_mp_on);

INCLUDE_ASM("asm/nonmatchings/net_1A1A30", gouki_mp_off);

void hibiki_mp_on0(void) {
    gouki_mp_on();
}

INCLUDE_ASM("asm/nonmatchings/net_1A1A30", hibiki_mp_on1);

INCLUDE_ASM("asm/nonmatchings/net_1A1A30", hibiki_mp_off);

INCLUDE_ASM("asm/nonmatchings/net_1A1A30", akebono_pull);

INCLUDE_ASM("asm/nonmatchings/net_1A1A30", akebono_move);
