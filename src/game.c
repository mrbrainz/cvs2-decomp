#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 GameoverMainMove();
void game_over_main();
s32 GameMainMove();
void game_main();
s32 EndingMainMove();
void ending_main();
s32 ContinueMainMove();
void continue_main();

extern s8 CS_Pause_Work[];
M2C_UNK PlOverMove();
M2C_UNK sw_set();
extern void (*main_game_jmp__38[2])();
void MainGame();
void MainGame(void) {
    PlOverMove();
    if (*CS_Pause_Work == 0) {
        sw_set();
    }
    if (CS_SoftResetCheck(1) == 0) {
        main_game_jmp__38[Sys->unk_000[1]]();
    }
}

INCLUDE_ASM("asm/nonmatchings/game", game_root_init);

extern void (*gm_root_m_jmp__76[])();
void game_root_main();
void game_root_main(void) {
    gm_root_m_jmp__76[Sys->unk_000[2]]();
}

INCLUDE_ASM("asm/nonmatchings/game", initialize);

M2C_UNK EasySelectMainMove();
M2C_UNK SelectMainMove();
void select_main();
void select_main(void) {
    if (Sys->unk_126[2] != 0) {
        EasySelectMainMove();
        return;
    }
    SelectMainMove();
}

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

void game_exit();
void game_exit(void) {
    Sys->unk_030 = 0x40;
    Sys->unk_000[0] = 1;
    Sys->unk_000[1] = 0;
    Sys->unk_000[2] = 0;
    Sys->unk_000[3] = 0;
    Sys->unk_000[4] = 0;
    Sys->unk_000[5] = 0;
    Sys->unk_000[6] = 0;
    Sys->unk_000[7] = 0;
    M2C_FIELD(Sys, s16 *, 8) = 0;
    M2C_FIELD(Sys, s16 *, 0xA) = 0;
    M2C_FIELD(Sys, s16 *, 0xC) = 0;
    M2C_FIELD(Sys, s16 *, 0xE) = 0;
    Sys->unk_03B[0x1A] = 0;
    Work_init_all(0x40);
    bg_set(0);
}

M2C_UNK make_enemy_tbl_sub(PLW *);
void make_enemy_tbl();
void make_enemy_tbl(void) {
    make_enemy_tbl_sub(player_work);
    make_enemy_tbl_sub(&player_work[1]);
}

INCLUDE_ASM("asm/nonmatchings/game", make_enemy_tbl_sub);

INCLUDE_ASM("asm/nonmatchings/game", same_em_check);
