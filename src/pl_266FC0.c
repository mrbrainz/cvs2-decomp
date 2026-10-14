#include "common.h"
#include "plw.h"
void psyco_set();
void poison_set();
void fire_set();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
void elec_set();
void sleep_param_set();
s32 pl_turn_ck();
void pl_sit_set();
void pl_mv110();
void pl_mv0E3_exit_set();
void pl_mv022();
void pl_mv020();
void pl_dm23();
void pl_com_clr();
#include "m2c.h"
void move1_exit_set();
void dm_chr_dir_set();
extern void (*dm0_jmp_tbl__2552[])();
void damage0();
s32 pl_swalk_ck();
s32 rate_escape0();
void pl_mv131();
s32 rate_dash();
void pl_mv09();
s32 pl_dm01();
void pl_dm00();
void dm_guru();
s32 dm_down_init();
void dm_goro();
void yoke_checker();
void plxx_lost3();
void pl_type_changer();
void pl_r_check();
s32 pl_mv08();
void pl_mv07();
s32 pl_to_ochi();
void pl_mv038();
void pl_mv003();
void joke_ck();
void dm_nage();
s32 dm_down();
void dm_ashi();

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

void pl_com_clr(PLW *wk) {
    wk->unk_000 = 0;
    wk->unk_001 = 0;
    M2C_FIELD(wk, s16 *, 6) = 0;
    wk->unk_002[0] = 0;
    wk->unk_003 = 0;
    wk->unk_004 = 0;
    wk->unk_005 = 0;
}

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_move_2);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_move_00267DC0);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", vit_rcv_time_set);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", vit_rcv_sub);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", timer_dec_sub);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", target_dist);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", hit_type_clr);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_move0);

void pl_r_check(PLW *wk) {

}

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv00);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv000);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv001);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv002);

void pl_mv003(PLW *wk) {
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv01);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv010);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv011);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv012);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv013);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv02);

void pl_mv020(PLW *wk) {
    wk->step += 1;
    wk->unk_1B7 = 0;
    em_mv20(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", em_mv20);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv021);

void pl_mv022(PLW *wk) {
    wk->step += 1;
    wk->unk_1B7 = 1;
    em_mv22(wk);
}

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

void pl_mv038(PLW *wk) {
    pl_to_ochi();
}

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv039);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv03a);

extern void (*pl_mv04_tbl__1528[2])();
void pl_mv04();
void pl_mv04(PLW *wk) {
    wk->unk_1DE[0] = 0;
    pl_mv04_tbl__1528[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv040);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv041);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv05);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv06);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv060);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv061);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv062);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv063);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv064);

void pl_mv07(PLW *wk) {
    pl_mv08();
}

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv08);

void pl_mv09(PLW *wk) {
    wk->unk_1DE[0] = 1;
    rate_dash();
}

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv0A);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv0B);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv0B0);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv0B1);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv0B2);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv0C);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv0C0);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv0C1);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv0C2);

extern void (*pl_mv0D_tbl__1940[2])();
void pl_mv0D();
void pl_mv0D(PLW *wk) {
    wk->unk_1DE[0] = 0;
    pl_mv0D_tbl__1940[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv0D0);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv0E);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv0E0);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv0E1);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv0E2);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv0E3);

void pl_mv0E3_exit_set(PLW *wk) {
    wk->step = 3;
    wk->frm_time = 1;
    M2C_FIELD(wk, s16 *, 0x1C) = 5;
    pl_mv0E3(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv0F);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv0F0);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv0F1);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv0F2);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv10);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv11);

void pl_mv110(PLW *wk) {
    wk->step += 1;
    M2C_FIELD(wk, s16 *, 0x1C) = 7;
    pl_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv111);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv112);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv12);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv120);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv13);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_mv130);

void pl_mv131(PLW *wk) {
    wk->opp->unk_19B[1] = 1;
    rate_escape0();
}

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_move1);

extern void (*pl_dm_init_jmp__2259[])();
void pl_move1_init();
void pl_move1_init(PLW *wk) {
    pl_dm_init_jmp__2259[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm_init0);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_normal);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_seiou);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_tobi);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_down_init);

void dm_ashi(PLW *wk) {
    dm_down();
}

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_down);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_down0);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_vec0);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_vec1);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_vec2);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_vec3);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_vec4);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_land);

void dm_nage(PLW *wk) {
    dm_down();
}

void fire_set(void *a0) {
    M2C_FIELD(a0, s8 *, 0x195) = 1;
    ef_fire_set(a0, (void *)1);
}

void elec_set(void *a0) {
    M2C_FIELD(a0, s8 *, 0x195) = 3;
    ef_fire_set(a0, (void *)3);
}

void psyco_set(void *a0) {
    M2C_FIELD(a0, s8 *, 0x195) = 2;
    ef_fire_set(a0, (void *)2);
}

void poison_set(void *a0) {
    M2C_FIELD(a0, s8 *, 0x195) = 4;
    ef_fire_set(a0, (void *)3);
}

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_fire);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_dfire);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_psy);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_dpsy);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_delec);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_elec);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_dpois);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_pois);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_poison);

void dm_goro(PLW *wk) {
    wk->unk_186[0] = 5;
    dm_down_init();
}

void dm_guru(PLW *wk) {
    wk->unk_186[0] = 4;
    dm_down_init();
}

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_kuzure);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_sleep);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_ranbu);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_grd_init);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", dm_grd_piyo);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm_init1);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm_init2);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_move1_move);

void damage0(PLW *wk) {
    dm0_jmp_tbl__2552[wk->step]();
}

void pl_dm00(PLW *wk) {
    wk->step += 1;
    pl_dm01();
}

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm01);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm02);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm03);

extern void (*dm1_jmp_tbl__2593[])();
void damage1();
void damage1(PLW *wk) {
    dm1_jmp_tbl__2593[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm10);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm11);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm12);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm13);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm14);

extern void (*dm2_jmp_tbl__2666[])();
void damage2();
void damage2(PLW *wk) {
    dm2_jmp_tbl__2666[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm20);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm21);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm22);

void pl_dm23(PLW *wk) {
    wk->step += 1;
    wk->hb_step = 0xA;
    pl_dm24(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm24);

extern void (*dm3_jmp_tbl__2717[2])();
void damage3();
void damage3(PLW *wk) {
    dm3_jmp_tbl__2717[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm30);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm31);

extern void (*dm4_jmp_tbl__2736[])();
void damage4();
void damage4(PLW *wk) {
    dm4_jmp_tbl__2736[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm40);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm41);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm42);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm43);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm44);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm45);

extern void (*dm5_jmp_tbl__2832[])();
void damage5();
void damage5(PLW *wk) {
    dm5_jmp_tbl__2832[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm51);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm52);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", damage6);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", lever_gacha_ck);

extern void (*dm7_jmp_tbl__2888[2])();
void damage7();
void damage7(PLW *wk) {
    dm7_jmp_tbl__2888[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm70);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm71);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", damage8);

extern void (*dm9_jmp_tbl__2921[2])();
void damage9();
void damage9(PLW *wk) {
    dm9_jmp_tbl__2921[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm90);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm91);

void move1_exit_set(PLW *wk) {
    wk->unk_004 = 1;
    wk->unk_005 = 1;
    wk->unk_006 = 2;
    wk->step = 0;
    wk->unk_1A6 = 1;
}

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_move1_exit);

void dm_chr_dir_set(PLW *wk) {
    if ((u8) wk->opp->unk_18C[1] == 0) {
        wk->dir = (s8) wk->unk_1B6;
    }
}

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

void sleep_param_set(PLW *wk) {
    wk->unk_004 = 1;
    wk->unk_005 = 6;
    wk->unk_006 = 0;
    wk->step = 0;
    wk->unk_1D4[0] = 1;
}

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", hit_back_sub);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_dm_to_clr);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_move2);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_move20);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_move21);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_move22);

extern void (*pl_move2_jmp[])();
void pl_move23();
void pl_move23(PLW *wk) {
    pl_move2_jmp[wk->unk_001]();
}

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", nage_dir_set);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_move3);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_move30);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_move31);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_move32);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_ukemi_set);

extern void (*pl_mv04_jmp__3177[])();
void pl_move4();
void pl_move4(PLW *wk) {
    pl_mv04_jmp__3177[wk->unk_006]();
}

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_move40);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_move41);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_move42);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_move43);

extern void (*pl_move5_jmp[])();
void pl_move5();
void pl_move5(PLW *wk) {
    pl_move5_jmp[wk->unk_001]();
}

extern void (*plxx_lost_tbl__3227[])();
void plxx_lost();
void plxx_lost(PLW *wk) {
    plxx_lost_tbl__3227[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", plxx_lost0);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", plxx_lost1);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", plxx_lost2);

void plxx_lost3(PLW *wk) {
    score_wait_wait(wk);
}

extern void (*pl_move6_jmp__3265[2])();
void pl_move6();
void pl_move6(PLW *wk) {
    pl_move6_jmp__3265[wk->unk_006]();
}

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_move60);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_move61);

extern void (*pl_move7_jmp__3302[])();
void pl_move7();
void pl_move7(PLW *wk) {
    pl_move7_jmp__3302[wk->unk_006]();
}

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_move70);

extern void (*pl_move7_jmp[])();
void pl_move71();
void pl_move71(PLW *wk) {
    pl_move7_jmp[wk->unk_001]();
}

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_move72);

s32 pl_turn_ck(void *arg0) {
    return M2C_FIELD(arg0, s8 *, 0xA4) != M2C_FIELD(arg0, u8 *, 0x1B6);
}

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_turn_set);

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_sit_ck);

void pl_sit_set(PLW *wk) {
    wk->unk_004 = 1;
    wk->unk_005 = 0;
    wk->unk_006 = 1;
    wk->step = 0;
    pl_char_set(wk, 0, 7);
}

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

s32 pl_swalk_ck(void) {
    return 0;
}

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

void joke_ck(PLW *wk) {

}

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

void yoke_checker(PLW *wk) {

}

void pl_type_changer(PLW *wk) {

}

INCLUDE_ASM("asm/nonmatchings/pl_266FC0", pl_yusen_set);
