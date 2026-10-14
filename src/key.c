#include "common.h"
#include "plw.h"
s32 apiask_28_OpenDic();
void comkan_init();

INCLUDE_ASM("asm/nonmatchings/key", kbd_exit);

INCLUDE_ASM("asm/nonmatchings/key", kbd_reset_ck);

INCLUDE_ASM("asm/nonmatchings/key", kb_input_ck);

INCLUDE_ASM("asm/nonmatchings/key", kb_input_init);

INCLUDE_ASM("asm/nonmatchings/key", kb_input_sub);

INCLUDE_ASM("asm/nonmatchings/key", skb_on_ck);

INCLUDE_ASM("asm/nonmatchings/key", skb_main);

INCLUDE_ASM("asm/nonmatchings/key", skb_shot_ck);

INCLUDE_ASM("asm/nonmatchings/key", kbd_main);

INCLUDE_ASM("asm/nonmatchings/key", kbd_input);

INCLUDE_ASM("asm/nonmatchings/key", alt_key_ck);

INCLUDE_ASM("asm/nonmatchings/key", shift_key_ck);

INCLUDE_ASM("asm/nonmatchings/key", ctrl_key_ck);

INCLUDE_ASM("asm/nonmatchings/key", inp_mode_get);

INCLUDE_ASM("asm/nonmatchings/key", inp_mode_set);

INCLUDE_ASM("asm/nonmatchings/key", zenkaku_ck);

INCLUDE_ASM("asm/nonmatchings/key", zenkaku_chg);

INCLUDE_ASM("asm/nonmatchings/key", kanainp_ck);

INCLUDE_ASM("asm/nonmatchings/key", kanainp_chg);

INCLUDE_ASM("asm/nonmatchings/key", kanainp_set);

INCLUDE_ASM("asm/nonmatchings/key", kanainp_clr);

INCLUDE_ASM("asm/nonmatchings/key", letlenB);

INCLUDE_ASM("asm/nonmatchings/key", letlenU);

INCLUDE_ASM("asm/nonmatchings/key", insert);

INCLUDE_ASM("asm/nonmatchings/key", dakuten_ck);

INCLUDE_ASM("asm/nonmatchings/key", delete_all);

INCLUDE_ASM("asm/nonmatchings/key", backspace_all);

INCLUDE_ASM("asm/nonmatchings/key", roma_ck_sub);

INCLUDE_ASM("asm/nonmatchings/key", roma_ck);

INCLUDE_ASM("asm/nonmatchings/key", han2zen2);

INCLUDE_ASM("asm/nonmatchings/key", kata_kouho_set);

INCLUDE_ASM("asm/nonmatchings/key", cmd_mode_chg);

INCLUDE_ASM("asm/nonmatchings/key", cmd_mode_chg2);

INCLUDE_ASM("asm/nonmatchings/key", cmd_zenkaku);

INCLUDE_ASM("asm/nonmatchings/key", cmd_hankaku);

INCLUDE_ASM("asm/nonmatchings/key", cmd_han_zen);

INCLUDE_ASM("asm/nonmatchings/key", cmd_exit);

INCLUDE_ASM("asm/nonmatchings/key", cmd_henkan);

INCLUDE_ASM("asm/nonmatchings/key", cmd_muhenkan);

INCLUDE_ASM("asm/nonmatchings/key", cmd_next_bun);

INCLUDE_ASM("asm/nonmatchings/key", cmd_prev_bun);

INCLUDE_ASM("asm/nonmatchings/key", cmd_kakutei_all);

INCLUDE_ASM("asm/nonmatchings/key", cmd_komoji);

INCLUDE_ASM("asm/nonmatchings/key", cmd_dakuten);

INCLUDE_ASM("asm/nonmatchings/key", cmd_handakuten);

INCLUDE_ASM("asm/nonmatchings/key", cmd_delete);

INCLUDE_ASM("asm/nonmatchings/key", cmd_backspace);

INCLUDE_ASM("asm/nonmatchings/key", cmd_input);

INCLUDE_ASM("asm/nonmatchings/key", kbd_input_sub);

INCLUDE_ASM("asm/nonmatchings/key", skb_input_sub);

INCLUDE_ASM("asm/nonmatchings/key", key_enter);

INCLUDE_ASM("asm/nonmatchings/key", key_esc);

INCLUDE_ASM("asm/nonmatchings/key", key_backspace);

INCLUDE_ASM("asm/nonmatchings/key", key_space);

INCLUDE_ASM("asm/nonmatchings/key", key_dakuten);

INCLUDE_ASM("asm/nonmatchings/key", key_handakuten);

INCLUDE_ASM("asm/nonmatchings/key", key_han_zen);

INCLUDE_ASM("asm/nonmatchings/key", key_eisuu);

INCLUDE_ASM("asm/nonmatchings/key", key_f1);

INCLUDE_ASM("asm/nonmatchings/key", key_f2);

INCLUDE_ASM("asm/nonmatchings/key", key_f6);

INCLUDE_ASM("asm/nonmatchings/key", key_f7);

INCLUDE_ASM("asm/nonmatchings/key", key_home);

INCLUDE_ASM("asm/nonmatchings/key", key_delete);

INCLUDE_ASM("asm/nonmatchings/key", key_end);

INCLUDE_ASM("asm/nonmatchings/key", key_r_cursor);

INCLUDE_ASM("asm/nonmatchings/key", key_l_cursor);

INCLUDE_ASM("asm/nonmatchings/key", key_kata_hira);

INCLUDE_ASM("asm/nonmatchings/key", key_henkan);

INCLUDE_ASM("asm/nonmatchings/key", key_muhenkan);

INCLUDE_ASM("asm/nonmatchings/key", disp_input);

INCLUDE_ASM("asm/nonmatchings/key", skb_exec);

INCLUDE_ASM("asm/nonmatchings/key", skb_kill);

INCLUDE_ASM("asm/nonmatchings/key", kmj_exec);

INCLUDE_ASM("asm/nonmatchings/key", kmj_kill);

INCLUDE_ASM("asm/nonmatchings/key", kbd_exec);

INCLUDE_ASM("asm/nonmatchings/key", kbd_kill);

INCLUDE_ASM("asm/nonmatchings/key", tk_eff_mv);

INCLUDE_ASM("asm/nonmatchings/key", tk_eff_mv_window);

INCLUDE_ASM("asm/nonmatchings/key", tk_eff_mv_cursor);

void comkan_init(void) {
    apiask_28_OpenDic();
}
