#include "common.h"
#include "plw.h"
extern void (*net_menu_jmp__200[])();
void net_menu_mv();
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/net_15BA10", NetworkModeMain);

INCLUDE_ASM("asm/nonmatchings/net_15BA10", network_mode00);

INCLUDE_ASM("asm/nonmatchings/net_15BA10", network_mode01);

INCLUDE_ASM("asm/nonmatchings/net_15BA10", network_mode02);

M2C_UNK demo_exit_sub();
void network_mode03();
void network_mode03(void) {
    if (screen_fade_ck() == 0) {
        demo_exit_sub();
    }
}

INCLUDE_ASM("asm/nonmatchings/net_15BA10", network_mode04);

INCLUDE_ASM("asm/nonmatchings/net_15BA10", modem_setting);

INCLUDE_ASM("asm/nonmatchings/net_15BA10", menu_sw_get);

void net_menu_mv(void *arg0) {
    net_menu_jmp__200[M2C_FIELD(arg0, s8 *, 0x23)]();
}

INCLUDE_ASM("asm/nonmatchings/net_15BA10", net_menu_mv00);

INCLUDE_ASM("asm/nonmatchings/net_15BA10", mdl_blink_init);

INCLUDE_ASM("asm/nonmatchings/net_15BA10", mdl_blink_sub);

INCLUDE_ASM("asm/nonmatchings/net_15BA10", net_menu_mv01);

INCLUDE_ASM("asm/nonmatchings/net_15BA10", net_menu_mv02);

INCLUDE_ASM("asm/nonmatchings/net_15BA10", net_menu_mv03);

INCLUDE_ASM("asm/nonmatchings/net_15BA10", net_menu_mv04);

INCLUDE_ASM("asm/nonmatchings/net_15BA10", net_menu_mv05);

INCLUDE_ASM("asm/nonmatchings/net_15BA10", menu_model_set);

INCLUDE_ASM("asm/nonmatchings/net_15BA10", message_disp);

INCLUDE_ASM("asm/nonmatchings/net_15BA10", netfile_load_move);
