#include "common.h"
#include "plw.h"
s32 VersusResult();
void replay_save();
s32 ReplayResult();
void replay_resave();
void easy_boss_sel();

INCLUDE_ASM("asm/nonmatchings/body", GameMainMove);

INCLUDE_ASM("asm/nonmatchings/body", rival_demo);

INCLUDE_ASM("asm/nonmatchings/body", stage_init);

INCLUDE_ASM("asm/nonmatchings/body", start_demo);

INCLUDE_ASM("asm/nonmatchings/body", game_body);

INCLUDE_ASM("asm/nonmatchings/body", body_load);

INCLUDE_ASM("asm/nonmatchings/body", body_init);

INCLUDE_ASM("asm/nonmatchings/body", body_sync);

INCLUDE_ASM("asm/nonmatchings/body", body_round);

INCLUDE_ASM("asm/nonmatchings/body", body_main);

INCLUDE_ASM("asm/nonmatchings/body", body_wait);

INCLUDE_ASM("asm/nonmatchings/body", body_score);

INCLUDE_ASM("asm/nonmatchings/body", body_exit);

INCLUDE_ASM("asm/nonmatchings/body", clear_demo);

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

INCLUDE_ASM("asm/nonmatchings/body", turbo_init);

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

INCLUDE_ASM("asm/nonmatchings/body", PlDemoMove);

INCLUDE_ASM("asm/nonmatchings/body", ending_set);

INCLUDE_ASM("asm/nonmatchings/body", suv_disp_timer);

INCLUDE_ASM("asm/nonmatchings/body", edit_player_set);

INCLUDE_ASM("asm/nonmatchings/body", pl_gauge_recover);

INCLUDE_ASM("asm/nonmatchings/body", training_check);
