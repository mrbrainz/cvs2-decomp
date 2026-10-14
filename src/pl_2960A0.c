#include "common.h"
#include "plw.h"
extern void (*rate_run_tbl__1309[])();
void rate_run();
void cancel_time_set();
void pl_rate_clr_y();
void pl_rate_clr_x();
void em_super3_ck();

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", jp_catch_check);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", jp_catch_check2);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", jp_catch_check3);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", jp_catch_check4);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", jp_catch_ck0);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", catch_check);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", dm_catch_check);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", dm_catch_check1);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", catch_ck_0);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", catch_ck_1);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", nage_range_ck);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", jp_nage_range_ck);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", ok_catch);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", catch_out);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", catch_out2);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", catch_dm_calc);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", catch_dm_calc2);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", catch_dm_calc3);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl_furi_check);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl_nige_check);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", catch_hosei0);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", catch_hosei1);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", super3_ck);

void em_super3_ck(PLW *wk) {
    super3_ck(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", super_ck);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", gc_ck);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", em_super_ck);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", oricom_ok_ck);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", max_start_ok_ck);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", super_ok_ck);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", super_ok_ck2);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl_sp_ok_ck);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl_sp_ok_ck2);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl_sp_ok_ck3);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl_btn_ck);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl_btn_ck2);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl_sp_ok);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl_sp_ok_ck_1);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl_sp_ok_ck_2);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl_oricom_ok_ck);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl_max_start_ok_ck);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl_sp_punch);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl_sp_kick);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", combo_punch);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", combo_kick);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", combo_last_ck);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", combo_calc);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", gc_calc);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", super_time_set);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", shl_super_time_set);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl_atck_nml);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl_atck_move);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl_at_mv_x);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl_touroku);

void cancel_time_set(PLW *wk) {
    if (wk->unk_1AE == 0) {
        wk->unk_1B9[0x14] = 2;
    }
}

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl_rensya);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pshl_tbl_set);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pshl_tbl_set2);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pshl_hit_stop_ck);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", rate_dash);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", rate_dash0);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", rate_dash1);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", rate_dash2);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", rate_dash3);

void rate_run(PLW *wk) {
    rate_run_tbl__1309[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", rate_run0);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", rate_run1);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", rate_run2);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", rate_escape);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", rate_escape0);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", rate_escape1);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", special_req_ck);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl0f_auto_atck);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", auto_atck_set);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", auto_atck_ck);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", land_pos_ck);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", land_pos_ck2);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", land_pos_set);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl_rate_clr);

void pl_rate_clr_x(PLW *wk) {
    wk->unk_090 = 0;
    wk->unk_098 = 0;
}

void pl_rate_clr_y(PLW *wk) {
    wk->unk_094 = 0;
    wk->unk_09C = 0;
}

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", rate_x_dir);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl_rate_add);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl_rate_add_x);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl_rate_add_y);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl_rate_dir);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl_rate_dir_x);

INCLUDE_ASM("asm/nonmatchings/pl_2960A0", pl_suki_move);
