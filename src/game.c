#include "common.h"
#include "plw.h"
s32 GameoverMainMove();
void game_over_main();
s32 GameMainMove();
void game_main();
s32 EndingMainMove();
void ending_main();
s32 ContinueMainMove();
void continue_main();

INCLUDE_ASM("asm/nonmatchings/game", MainGame);

INCLUDE_ASM("asm/nonmatchings/game", game_root_init);

INCLUDE_ASM("asm/nonmatchings/game", game_root_main);

INCLUDE_ASM("asm/nonmatchings/game", initialize);

INCLUDE_ASM("asm/nonmatchings/game", select_main);

void game_main(void) {
    GameMainMove();
}

void continue_main(void) {
    ContinueMainMove();
}

void game_over_main(void) {
    GameoverMainMove();
}

void ending_main(void) {
    EndingMainMove();
}

INCLUDE_ASM("asm/nonmatchings/game", game_exit);

INCLUDE_ASM("asm/nonmatchings/game", make_enemy_tbl);

INCLUDE_ASM("asm/nonmatchings/game", make_enemy_tbl_sub);

INCLUDE_ASM("asm/nonmatchings/game", same_em_check);
