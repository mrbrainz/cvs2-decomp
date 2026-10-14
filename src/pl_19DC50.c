#include "common.h"
#include "plw.h"
void pl_move00();

INCLUDE_ASM("asm/nonmatchings/pl_19DC50", com_load_set);

INCLUDE_ASM("asm/nonmatchings/pl_19DC50", ret_lobby_init);

INCLUDE_ASM("asm/nonmatchings/pl_19DC50", PlOverMove);

INCLUDE_ASM("asm/nonmatchings/pl_19DC50", pl_over_main);

INCLUDE_ASM("asm/nonmatchings/pl_19DC50", pl_wait);

INCLUDE_ASM("asm/nonmatchings/pl_19DC50", pl_move);

void pl_move00(PLW *wk) {
    wk->unk_3C2[0x10B] += 1;
}

INCLUDE_ASM("asm/nonmatchings/pl_19DC50", pl_move01);

INCLUDE_ASM("asm/nonmatchings/pl_19DC50", pl_move02);

INCLUDE_ASM("asm/nonmatchings/pl_19DC50", pl_continue);

INCLUDE_ASM("asm/nonmatchings/pl_19DC50", pl_entry);

INCLUDE_ASM("asm/nonmatchings/pl_19DC50", pl_entry_init);

INCLUDE_ASM("asm/nonmatchings/pl_19DC50", pl_entry_mv);

INCLUDE_ASM("asm/nonmatchings/pl_19DC50", name_time_limit);

INCLUDE_ASM("asm/nonmatchings/pl_19DC50", ne_flash_sub);

INCLUDE_ASM("asm/nonmatchings/pl_19DC50", ne_flash_reset);

INCLUDE_ASM("asm/nonmatchings/pl_19DC50", ne_to_end);

INCLUDE_ASM("asm/nonmatchings/pl_19DC50", rename_sub);

INCLUDE_ASM("asm/nonmatchings/pl_19DC50", rename_sub2);

INCLUDE_ASM("asm/nonmatchings/pl_19DC50", slang_check);

INCLUDE_ASM("asm/nonmatchings/pl_19DC50", pl_entry_mv00);

INCLUDE_ASM("asm/nonmatchings/pl_19DC50", pl_entry_mv01);

INCLUDE_ASM("asm/nonmatchings/pl_19DC50", pl_entry_mv02);

INCLUDE_ASM("asm/nonmatchings/pl_19DC50", pl_entry_mv03);

INCLUDE_ASM("asm/nonmatchings/pl_19DC50", pl_over);

INCLUDE_ASM("asm/nonmatchings/pl_19DC50", to_game_init);

INCLUDE_ASM("asm/nonmatchings/pl_19DC50", to_continue_init);

INCLUDE_ASM("asm/nonmatchings/pl_19DC50", to_attend_sub);

INCLUDE_ASM("asm/nonmatchings/pl_19DC50", to_continue_sub);

INCLUDE_ASM("asm/nonmatchings/pl_19DC50", to_over_sub);
