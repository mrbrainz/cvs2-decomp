#include "common.h"
#include "plw.h"

extern u8 dm_bound_tbl[];
extern s32 dm_vector_tbl[][4];

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", player_move);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", player_move_main);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_lever_set);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", chr_dir_sub);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_main);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_init);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", gc_init);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", gc_ctr_set);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_com_all_clr);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_command_clr);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_com_clr);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_move_2);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_move_00267DC0);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", vit_rcv_time_set);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", vit_rcv_sub);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", timer_dec_sub);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", target_dist);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", hit_type_clr);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_move0);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_r_check);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv00);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv000);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv001);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv002);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv003);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv01);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv010);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv011);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv012);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv013);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv02);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv020);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", em_mv20);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv021);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv022);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", em_mv22);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv023);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv03);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv030);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv031);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv032);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv033);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv034);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv035);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv036);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv037);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv038);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv039);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv03a);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv04);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv040);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv041);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv05);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv06);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv060);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv061);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv062);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv063);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv064);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv07);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv08);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv09);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv0A);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv0B);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv0B0);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv0B1);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv0B2);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv0C);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv0C0);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv0C1);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv0C2);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv0D);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv0D0);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv0E);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv0E0);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv0E1);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv0E2);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv0E3);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv0E3_exit_set);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv0F);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv0F0);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv0F1);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv0F2);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv10);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv11);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv110);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv111);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv112);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv12);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv120);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv13);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv130);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv131);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_move1);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_move1_init);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm_init0);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_normal);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_seiou);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_tobi);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_down_init);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_ashi);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_down);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_down0);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_vec0);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_vec1);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_vec2);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_vec3);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_vec4);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_land);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_nage);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", fire_set);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", elec_set);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", psyco_set);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", poison_set);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_fire);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_dfire);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_psy);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_dpsy);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_delec);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_elec);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_dpois);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_pois);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_poison);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_goro);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_guru);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_kuzure);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_sleep);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_ranbu);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_grd_init);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_grd_piyo);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm_init1);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm_init2);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_move1_move);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", damage0);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm00);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm01);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm02);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm03);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", damage1);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm10);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm11);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm12);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm13);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm14);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", damage2);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm20);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm21);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm22);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm23);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm24);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", damage3);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm30);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm31);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", damage4);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm40);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm41);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm42);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm43);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm44);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm45);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", damage5);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm51);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm52);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", damage6);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", lever_gacha_ck);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", damage7);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm70);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm71);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", damage8);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", damage9);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm90);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm91);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", move1_exit_set);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_move1_exit);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_chr_dir_set);

void dm_rate_set(PLW *wk, s32 kind) {
    s32 *v = dm_vector_tbl[(dm_bound_tbl + kind)[(u8)wk->unk_18B * 2]];

    if (wk->unk_185 == 0) {
        wk->unk_090 = -v[0];
        wk->unk_098 = -v[1];
    } else {
        wk->unk_090 = v[0];
        wk->unk_098 = v[1];
    }
    wk->unk_094 = v[2];
    wk->unk_09C = v[3];
}

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_sleep_set);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", sleep_param_set);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", hit_back_sub);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm_to_clr);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_move2);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_move20);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_move21);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_move22);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_move23);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", nage_dir_set);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_move3);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_move30);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_move31);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_move32);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_ukemi_set);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_move4);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_move40);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_move41);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_move42);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_move43);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_move5);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", plxx_lost);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", plxx_lost0);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", plxx_lost1);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", plxx_lost2);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", plxx_lost3);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_move6);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_move60);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_move61);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_move7);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_move70);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_move71);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_move72);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_turn_ck);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_turn_set);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_sit_ck);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_sit_set);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_stand_set);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_jump_ck);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_jump_set);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_jump_rate);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_land_set);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_nage_ck);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", block_nage_ck);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_nage_on);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_nage_set);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_atck_ck);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", block_atck_ck);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_atck_set);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", sake_atck_set);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_atck_sub);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_fdash_ck);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_fdash_set);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_bdash_ck);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_bdash_set);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_escape_ck);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_escape_set);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", down_esc_ck);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", down_esc_set);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", sp_gauge_up_ck);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", sp_gauge_up_set);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", sp_gauge_up);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", sp_gauge_up_sub);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", sp_gauge_sub);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_delta_ck);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_delta_set);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_guard_ck);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_guard_ck2);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_guard_set);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_walk_ck);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_walk_set);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_walk_rate);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_swalk_ck);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_swalk_set);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_win_ck);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_win_set);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_here_ck);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_time_over);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_to_normal);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_to_sit);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_to_ochi);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_to_clr);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_type_set);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_ism_set);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_walk_sub);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_jump_sub);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", joke_ck);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", oricom_ck);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_oricom_set);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", max_start_ck);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", max_start_set);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", blocking_ck);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", jd_ck);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_special_set);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_super_set);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_gc_set);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_gc_roll_ck);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_gc_roll_set);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_range_ck);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", catch_range);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", yoke_checker);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_type_changer);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_yusen_set);
