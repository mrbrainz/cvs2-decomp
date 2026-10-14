#include "common.h"
#include "plw.h"
void fade_screen();

INCLUDE_ASM("asm/nonmatchings/continue", ContinueMainMove);

INCLUDE_ASM("asm/nonmatchings/continue", continue_init);

INCLUDE_ASM("asm/nonmatchings/continue", continue_load);

INCLUDE_ASM("asm/nonmatchings/continue", continue_move);

INCLUDE_ASM("asm/nonmatchings/continue", continue_exit);

INCLUDE_ASM("asm/nonmatchings/continue", continue_cont);

INCLUDE_ASM("asm/nonmatchings/continue", cont_set_move);

INCLUDE_ASM("asm/nonmatchings/continue", cont_player_id_return);

INCLUDE_ASM("asm/nonmatchings/continue", cont_set_0000);

INCLUDE_ASM("asm/nonmatchings/continue", cont_set_0001);

INCLUDE_ASM("asm/nonmatchings/continue", cont_set_0002);

INCLUDE_ASM("asm/nonmatchings/continue", cont_set_0003);

INCLUDE_ASM("asm/nonmatchings/continue", cont_num_move);

INCLUDE_ASM("asm/nonmatchings/continue", cont_fade_move);

INCLUDE_ASM("asm/nonmatchings/continue", cont_set_0002_sub);

void fade_screen(void) {

}

INCLUDE_ASM("asm/nonmatchings/continue", continue_set00);

INCLUDE_ASM("asm/nonmatchings/continue", continue_set01);

INCLUDE_ASM("asm/nonmatchings/continue", continue_set02);

INCLUDE_ASM("asm/nonmatchings/continue", continue_fade);
