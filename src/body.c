#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 VersusResult();
void replay_save();
s32 ReplayResult();
void replay_resave();
void easy_boss_sel();

INCLUDE_ASM("asm/nonmatchings/body", GameMainMove);

s32 Dm20_set();
void rival_demo();
void rival_demo(void) {
    if (Dm20_set() != 0) {
        Sys->unk_000[3] = 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/body", stage_init);

INCLUDE_ASM("asm/nonmatchings/body", start_demo);

extern void (*game_body_jmp__259[])();
void game_body();
void game_body(void) {
    game_body_jmp__259[Sys->unk_000[4]]();
}

INCLUDE_ASM("asm/nonmatchings/body", body_load);

INCLUDE_ASM("asm/nonmatchings/body", body_init);

INCLUDE_ASM("asm/nonmatchings/body", body_sync);

INCLUDE_ASM("asm/nonmatchings/body", body_round);

INCLUDE_ASM("asm/nonmatchings/body", body_main);

INCLUDE_ASM("asm/nonmatchings/body", body_wait);

INCLUDE_ASM("asm/nonmatchings/body", body_score);

INCLUDE_ASM("asm/nonmatchings/body", body_exit);

M2C_UNK SurvivalClearDemo();
M2C_UNK WinDemo();
void clear_demo();
void clear_demo(void) {
    if (Sys->unk_03B[0xB] == 1) {
        SurvivalClearDemo();
        return;
    }
    WinDemo();
}

INCLUDE_ASM("asm/nonmatchings/body", boss_demo);

void replay_save(void) {
    VersusResult();
}

void replay_resave(void) {
    ReplayResult();
}

INCLUDE_ASM("asm/nonmatchings/body", net_wait);

INCLUDE_ASM("asm/nonmatchings/body", round_work_init);

INCLUDE_ASM("asm/nonmatchings/body", body_score_sub);

INCLUDE_ASM("asm/nonmatchings/body", round_timer_set);

INCLUDE_ASM("asm/nonmatchings/body", round_timer_type_set);

INCLUDE_ASM("asm/nonmatchings/body", round_timer_calc);

INCLUDE_ASM("asm/nonmatchings/body", game_move_sub);

INCLUDE_ASM("asm/nonmatchings/body", game_sort_sub);

INCLUDE_ASM("asm/nonmatchings/body", game_round_end_ck);

INCLUDE_ASM("asm/nonmatchings/body", game_round_next);

INCLUDE_ASM("asm/nonmatchings/body", next_demo_ck);

INCLUDE_ASM("asm/nonmatchings/body", pl_hp_recover);

INCLUDE_ASM("asm/nonmatchings/body", recover_hp_calc);

INCLUDE_ASM("asm/nonmatchings/body", recover_hp_calc_s);

INCLUDE_ASM("asm/nonmatchings/body", stage_clr_check);

INCLUDE_ASM("asm/nonmatchings/body", round_win_cnt_up);

INCLUDE_ASM("asm/nonmatchings/body", complete_check);

INCLUDE_ASM("asm/nonmatchings/body", ToSelect);

INCLUDE_ASM("asm/nonmatchings/body", ToFileSelect);

INCLUDE_ASM("asm/nonmatchings/body", ToFileSelect2);

INCLUDE_ASM("asm/nonmatchings/body", ToReplayResult);

void turbo_init();
void turbo_init(void) {
    s8 temp_a0;

    Sys->unk_03B[0xDD] = 0;
    Sys->unk_03B[0xDB] = 1;
    Sys->unk_03B[0xDF] = 0;
    temp_a0 = Sys->unk_03B[0xDC];
    if (temp_a0 != 0) {
        Sys->unk_03B[0xDF] = 9 - temp_a0;
    }
    Sys->unk_03B[0xDE] = Sys->unk_03B[0xDF];
}

INCLUDE_ASM("asm/nonmatchings/body", turbo_check);

INCLUDE_ASM("asm/nonmatchings/body", next_stage_set);

void easy_boss_sel(void) {
    Sys->unk_13F[0xA] = 0;
}

INCLUDE_ASM("asm/nonmatchings/body", player_face_type_check);

INCLUDE_ASM("asm/nonmatchings/body", oder_select);

INCLUDE_ASM("asm/nonmatchings/body", oder_sel_sub);

INCLUDE_ASM("asm/nonmatchings/body", oder_shot_ck);

INCLUDE_ASM("asm/nonmatchings/body", Pl_color_set);

INCLUDE_ASM("asm/nonmatchings/body", pl_color_ck);

M2C_UNK GameTransSet(M2C_UNK *);
M2C_UNK game_move_sub();
M2C_UNK game_sort_sub();
M2C_UNK nando_move();
extern u8 draw_game[];
void PlDemoMove();
void PlDemoMove(void) {
    nando_move();
    game_move_sub();
    game_sort_sub();
    GameTransSet((void *)draw_game);
}

INCLUDE_ASM("asm/nonmatchings/body", ending_set);

INCLUDE_ASM("asm/nonmatchings/body", suv_disp_timer);

INCLUDE_ASM("asm/nonmatchings/body", edit_player_set);

INCLUDE_ASM("asm/nonmatchings/body", pl_gauge_recover);

INCLUDE_ASM("asm/nonmatchings/body", training_check);
