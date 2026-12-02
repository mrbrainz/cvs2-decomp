#include "common.h"
#include "plw.h"
#include "m2c.h"
static void sp3_rate_sub(PLW *wk);
void pl2f_spc1(PLW *wk);
static void sp3_se_set(PLW *wk);
static void sp6_shot_ck(void *arg0);
static void sp5_shot_ck(void *arg0);
static void sp4_shot_ck(void *arg0);
static void sp3_cmd_check(PLW *wk);
void catch_hosei4(PLW *wk);
static void em2f_rnd_atck(PLW *wk);
static void pl2f_sp53_e1(PLW *wk);
static void pl2f_spb1();
void pl2f_sp81();
void pl2f_special();
static void pl2f_spb0();
static void pl2f_rate_sub2();
extern void (*pl2f_lose_jmp__155[])();
void pl2f_lost();
static void pl2f_jlv_k1_set();
static void pl2f_atck_clear();
s32 em2f_sp_move02();
s32 em2f_sp_move01();
void pl2f_win35();
void pl2f_win316();
void pl2f_lose36();
void em2f_special();
void em2f_sp_set04();
void em2f_sp_set02();
static s32 em2f_sp_move(PLW *wk);

M2C_UNK efct2f_set();
void pl2f_init();
void pl2f_init(PLW *wk) {
    efct2f_set();
    wk->unk_3D7[9] = 0;
    wk->unk_3D7[0xB] = 0;
}

extern void (*pl2f_win_tbl__42[])();
void pl2f_win();
void pl2f_win(PLW *wk) {
    pl2f_win_tbl__42[wk->step]();
}

void pl2f_win0();
void pl2f_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->opp_dir;
    wk->unk_3D7[0xB] = 0;
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

void pl2f_win1();
void pl2f_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

static void pl2f_sp3_exit(PLW *arg0, s8 arg1);
extern s8 pl2f_win_tbl__57[];
void pl2f_win2(PLW *wk);
void pl2f_win2(PLW *wk) {
    s8 var_a0;

    wk->step += 1;
    wk->unk_3D7[7] = 0;
    wk->timer = 0x66;
    var_a0 = wk->win_pose - 1;
    if (var_a0 < 0) {
        var_a0 = pl2f_win_tbl__57[Rnd() & 0xF] - 1;
    }
    if ((Sys->unk_13B | Sys->unk_032) != 0) {
        if (var_a0 == 1) {
            var_a0 = 5;
        }
    }
    wk->win_pose = var_a0;
    wk->unk_021 = var_a0;
    if (var_a0 != 1) {
        pl_speech(wk, (Rnd() & 1) + 1);
    }
    pl_char_set(wk, ANIM_KIND_SYS, var_a0 + 0x2C);
}

extern void (*pl2f_win3_jmp__77[])();
void pl2f_win3();
void pl2f_win3(PLW *wk) {
    s16 temp_v0;
    s16 temp_v0_2;

    temp_v0 = wk->timer;
    if (temp_v0 != 0) {
        temp_v0_2 = temp_v0 - 1;
        wk->timer = temp_v0_2;
        if ((s16) temp_v0_2 == 0) {
            score_wait_set();
        }
    }
    pl2f_win3_jmp__77[(u8) wk->unk_021](wk);
}

M2C_UNK pls2f_set(PLW *, M2C_UNK, M2C_UNK);
extern s16 scroll_work[];
extern struct WinEntry { s16 x; u16 id; } pl2f_win30_tbl__86[];
void pl2f_win30(PLW *wk);
void pl2f_win30(PLW *wk) {
    s16 temp_s1;
    s32 temp_a1;
    s32 temp_v0;
    u16 temp_s2;

    if (wk->frm_03 == 1) {
        temp_a1 = wk->frm_02 & 0xF;
        temp_s1 = pl2f_win30_tbl__86[temp_a1].x;
        temp_s2 = pl2f_win30_tbl__86[temp_a1].id;
        temp_v0 = pls2f_set(wk, temp_s2 & 0xFF, 0);
        if (temp_v0 != 0) {
            wk->frm_03 = 0;
            M2C_FIELD(temp_v0, s16 *, 0x42) = (s16) (wk->ground_y + 0xF0);
            M2C_FIELD(temp_v0, s16 *, 0x3E) = (s16) ((scroll_work[0x3] + temp_s1) - 0xC0);
            M2C_FIELD(temp_v0, s8 *, 0x22) = (s8) ((s32) temp_s2 >> 8);
        }
    }
    pl_char_move(wk);
}

extern void (*pl2f_win31_jmp__97[])();
void pl2f_win31(PLW *wk);
void pl2f_win31(PLW *wk) {
    pl2f_win31_jmp__97[wk->unk_3D7[7]](wk);
    pl_char_move(wk);
    if (wk->frm_03 == 4) {
        wk->frm_03 = 0;
        wk->timer = 0x72;
    }
}

void pl2f_win310();
void pl2f_win310(PLW *wk) {
    if (wk->frm_03 == 1) {
        pls2f_set(wk, 2, 0);
        wk->unk_3D7[7] += 1;
        wk->frm_03 = 0;
    }
}

void pl2f_win311();
void pl2f_win311(PLW *wk) {
    if (wk->frm_03 == 2) {
        wk->unk_3D7[7] += 1;
        wk->frm_03 = 0;
        wk->unk_3D7[0xB] = 1;
    }
}

M2C_UNK Rolent_fire_pull(PLW *);
void pl2f_win312();
void pl2f_win312(PLW *wk) {
    PLW *temp_s0;
    s8 temp_a2;

    temp_s0 = wk->opp;
    if (wk->frm_03 == 3) {
        temp_a2 = wk->unk_3D7[7] + 1;
        wk->unk_3D7[7] = temp_a2;
        wk->frm_03 = 0;
        wk->vel_y = 0x5C000;
        wk->acc_y = -0x5400;
        temp_s0->air_flag = 1;
        Rolent_fire_pull(temp_s0);
        CpSnd_cm_vo_Req(temp_s0, 0x50);
        pl_char_set(temp_s0, ANIM_KIND_DM, 0x13);
    }
}

static void em_rate_sub();
void pl2f_win313(PLW *wk);
void pl2f_win313(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    em_rate_sub(wk, temp_s0);
    if (land_pos_ck((s32) temp_s0) == 1) {
        wk->unk_3D7[7] += 1;
        temp_s0->air_flag = 0;
        land_pos_set(temp_s0);
        wk->timer2 = 4;
        pl_char_set(temp_s0, ANIM_KIND_DM, 0x14);
        CpSnd_cm_vo_Req(temp_s0, 0x32);
        return;
    }
    pl_char_move(temp_s0);
}

void pl2f_win314();
void pl2f_win314(PLW *wk) {
    PLW *temp_a3;
    s16 temp_v0;

    temp_a3 = wk->opp;
    temp_v0 = wk->timer2 - 1;
    wk->timer2 = temp_v0;
    if ((s16) temp_v0 == 0) {
        wk->unk_3D7[7] += 1;
        temp_a3->air_flag = 1;
        wk->vel_y = 0x28000;
        wk->acc_y = -0x4800;
        pl_char_set(temp_a3, ANIM_KIND_DM, 0x15);
        return;
    }
    pl_char_move(temp_a3);
}

void pl2f_win315(PLW *wk);
void pl2f_win315(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    em_rate_sub(wk, temp_s0);
    if (land_pos_ck((s32) temp_s0) == 1) {
        wk->unk_3D7[7] += 1;
        temp_s0->air_flag = 0;
        land_pos_set(temp_s0);
        pl_char_set(temp_s0, ANIM_KIND_DM, 0x16);
        CpSnd_cm_vo_Req(temp_s0, 0x33);
        return;
    }
    pl_char_move(temp_s0);
}

void pl2f_win316(PLW *wk) {
    pl_char_move(wk->opp);
}

void pl2f_win35(PLW *wk) {
    pl_char_move(wk);
}

static void em_rate_sub(void *arg0, void *arg1) {
    M2C_FIELD(arg1, s32 *, 0x40) = (s32) (M2C_FIELD(arg1, s32 *, 0x40) + M2C_FIELD(arg0, s32 *, 0x94));
    M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) + M2C_FIELD(arg0, s32 *, 0x9C));
}

void pl2f_lost(PLW *wk) {
    pl2f_lose_jmp__155[wk->step]();
}

void pl2f_lose1();
void pl2f_lose1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl2f_lose2();
void pl2f_lose2(PLW *wk) {
    wk->step += 1;
    wk->unk_3D7[7] = 0;
    wk->timer = 0x78;
    if (wk->unk_17C[4] == 2) {
        pl_char_set(wk, ANIM_KIND_SYS, 0x2B);
        return;
    }
    pl_char_set(wk, ANIM_KIND_SYS, 0x2A);
}

extern void (*pl2f_lose3_jmp__173[])();
void pl2f_lose3();
void pl2f_lose3(PLW *wk) {
    s16 temp_v0;
    s16 temp_v0_2;

    temp_v0 = wk->timer;
    if (temp_v0 != 0) {
        temp_v0_2 = temp_v0 - 1;
        wk->timer = temp_v0_2;
        if ((s16) temp_v0_2 == 0) {
            score_wait_set();
        }
    }
    pl2f_lose3_jmp__173[wk->unk_3D7[7]](wk);
    pl_char_move(wk);
}

void pl2f_lose30();
void pl2f_lose30(PLW *wk) {
    if ((wk->frm_03 == 1) && (pls2f_set(wk, 7, 0) != 0)) {
        wk->unk_3D7[7] += 1;
        wk->frm_03 = 0;
    }
}

void pl2f_lose32();
void pl2f_lose32(PLW *wk) {
    if (wk->frm_03 == 3) {
        wk->unk_3D7[7] += 1;
        wk->frm_03 = 0;
        wk->vel_x = 0;
        wk->acc_x = 0;
        Rolent_fire_pull(wk);
        CpSnd_cm_vo_Req(wk, 0x50);
        wk->vel_y = 0x5C000;
        wk->acc_y = -0x5400;
        wk->air_flag = 1;
        pl_char_set(wk, ANIM_KIND_DM, 0x13);
    }
}

void pl2f_lose33();
void pl2f_lose33(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        wk->unk_3D7[7] += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        wk->timer2 = 4;
        pl_char_set(wk, ANIM_KIND_DM, 0x14);
        CpSnd_cm_vo_Req(wk, 0x32);
    }
}

void pl2f_lose34();
void pl2f_lose34(PLW *wk) {
    s16 temp_v1;

    temp_v1 = wk->timer2 - 1;
    wk->timer2 = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->unk_3D7[7] += 1;
        wk->air_flag = 1;
        wk->vel_y = 0x28000;
        wk->acc_y = -0x4800;
        pl_char_set(wk, ANIM_KIND_DM, 0x15);
    }
}

void pl2f_lose35();
void pl2f_lose35(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        wk->unk_3D7[7] += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_char_set(wk, ANIM_KIND_DM, 0x16);
        CpSnd_cm_vo_Req(wk, 0x33);
    }
}

void pl2f_lose36(PLW *wk) {

}

extern void (*pl2f_appear_tbl__218[])();
extern void (*vs2a_appear_tbl__219[])();
void pl2f_appear();
void pl2f_appear(PLW *wk) {
    if (wk->opp->char_id == CHAR_HIB) {
        vs2a_appear_tbl__219[wk->step]();
        return;
    }
    pl2f_appear_tbl__218[wk->step]();
}

void pl2f_appear0();
void pl2f_appear0(PLW *wk) {
    if (wk->slot == Sys->unk_03B[0xD6]) {
        pl_to_normal();
        return;
    }
    wk->step += 1;
    wk->pos_y = wk->ground_y + 0xF0;
    pl_char_set(wk, ANIM_KIND_SYS, 0x24);
    wk->unk_1B1[1] = 1;
}

void pl2f_appear1();
void pl2f_appear1(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        wk->step += 1;
        wk->air_flag = 1;
        wk->vel_y = 0;
        wk->acc_y = -0x2000;
        pl_char_move(wk);
    }
}

void pl2f_appear2();
void pl2f_appear2(PLW *wk) {
    pl_rate_add_y();
    if (wk->ground_y < wk->pos_y) {
        pl_char_move(wk);
        return;
    }
    wk->step += 1;
    wk->air_flag = 0;
    wk->vel_y = 0;
    wk->acc_y = 0;
    land_pos_set(wk);
    pl_land_sd(wk);
    pl_char_set(wk, ANIM_KIND_SYS, 0x11);
}

void pl2f_appear3();
void pl2f_appear3(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 = 1;
        wk->routine_1 = 0;
        wk->routine_2 = 0;
        wk->step = 0;
        wk->unk_1B4[0] = 0;
        wk->unk_1B1[1] = 0;
        pl_char_set(wk, ANIM_KIND_SYS, 0);
        return;
    }
    pl_char_move(wk);
}

void vs2a_appear0(PLW *wk);
void vs2a_appear0(PLW *wk) {
    wk->step += 1;
    wk->pos_x += (wk->slot == 0) ? 0x164 : -0x164;
    wk->pos_y = wk->ground_y + 0x40;
    pl_char_set(wk, ANIM_KIND_SYS, 0x50);
    wk->unk_1B1[1] = 1;
    wk->unk_1B1[0] = 1;
    wk->timer = 0x30;
}

void vs2a_appear1();
void vs2a_appear1(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    s16 temp_v1;

    fa_wk_1C = (void *)wk;
    if (Sys->unk_13F[3] == 0) {
        temp_v1 = fa_wk_1C->v - 1;
        fa_wk_1C->v = temp_v1;
        if ((s16) temp_v1 <= 0) {
            wk->step += 1;
            wk->air_flag = 1;
            fa_wk_1C->v = 0;
            wk->vel_x = -0x8E666;
            wk->acc_x = 0;
            wk->vel_y = 0x58000;
            wk->acc_y = -0x4000;
            CpSnd_pl_vo_Req(wk, 0xD);
            CpSnd_cm_vo_Req(wk, 0x3C);
            rate_x_dir(wk);
        }
    }
}

M2C_UNK pl_rate_add(PLW *);
void vs2a_appear2();
void vs2a_appear2(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add(wk);
    if (wk->frm_03 == 1) {
        wk->step += 1;
        wk->frm_03 = 0;
    }
}

void *pshl2f_set(PLW *, M2C_UNK, M2C_UNK);
void vs2a_appear3();
void vs2a_appear3(PLW *wk) {
    void *temp_v0;

    pl_char_move(wk);
    if (wk->frm_03 == 1) {
        temp_v0 = pshl2f_set(wk, 0, 6);
        if (temp_v0 != 0) {
            M2C_FIELD(temp_v0, s8 *, 0x142) = 0;
        }
        wk->vel_x = 0;
        wk->vel_y = 0;
        wk->step += 1;
        wk->frm_03 = 0;
        wk->timer = 2;
    }
}

void vs2a_appear4();
void vs2a_appear4(PLW *wk) {
    s16 temp_v1;

    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 < 0) {
        wk->step += 1;
        wk->vel_y = 0;
        wk->acc_y = -0x8000;
        wk->frm_time = 1;
        pl_char_move(wk);
    }
}

extern u8 pl_init_pos_tbl[];
void vs2a_appear5();
void vs2a_appear5(PLW *wk) {
    s8 temp_a1;

    pl_rate_add(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        temp_a1 = wk->slot;
        wk->pos_fx_x = *(s32 *)((u8 *)pl_init_pos_tbl + (temp_a1 * 0xC));
        pl_land_sd(wk, temp_a1);
        pl_char_set(wk, ANIM_KIND_SP, 0x12);
        return;
    }
    pl_char_move(wk);
}

void vs2a_appear6();
void vs2a_appear6(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 = 1;
        wk->routine_1 = 0;
        wk->routine_2 = 0;
        wk->step = 0;
        wk->unk_1B4[0] = 0;
        wk->unk_1B1[1] = 0;
        wk->unk_1B1[0] = 0;
        pl_char_set(wk, ANIM_KIND_SYS, 0);
        return;
    }
    pl_char_move(wk);
}

extern void (*pl2f_nk_tbl__303[])();
extern void (*pl2f_np_tbl__302[2])();
extern void (*pl2f_sk_tbl__305[])();
extern void (*pl2f_sp_tbl__304[2])();
void pl2f_atck();
void pl2f_atck(PLW *wk) {
    if ((u8) wk->unk_1F8[0] == 0) {
        wk->crouch = 0;
        if ((u8) wk->is_kick == 0) {
            pl2f_np_tbl__302[wk->step]();
            return;
        }
        pl2f_nk_tbl__303[wk->step]();
        return;
    }
    wk->crouch = 1;
    if ((u8) wk->is_kick == 0) {
        pl2f_sp_tbl__304[wk->step]();
        return;
    }
    pl2f_sk_tbl__305[wk->step]();
}

void pl2f_nml_p00(void *arg0, M2C_UNK arg1);
void pl2f_nml_p00(void *arg0, M2C_UNK arg1) {
    M2C_UNK var_a1;
    u8 temp_v0;

    var_a1 = arg1;
    M2C_FIELD(arg0, s8 *, 7) = (s8) (M2C_FIELD(arg0, s8 *, 7) + 1);
    M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
    M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
    temp_v0 = M2C_FIELD(arg0, u8 *, 0x142);
    switch (temp_v0) {
    case 0:
        var_a1 = (M2C_FIELD(arg0, s16 *, 0x202) < 0x20) ? 0 : 1;
        break;
    case 1:
        var_a1 = (M2C_FIELD(arg0, s16 *, 0x202) < 0x2C) ? 2 : 3;
        break;
    case 2:
        var_a1 = (M2C_FIELD(arg0, s16 *, 0x202) < 0x3C) ? 4 : 5;
        break;
    }
    pl_atck_nml(arg0, var_a1);
}

void pl2f_nml_k00(void *arg0, s32 arg1) {
    s32 var_a1;
    u8 temp_v0;

    var_a1 = arg1;
    M2C_FIELD(arg0, s8 *, 7) = (s8) (M2C_FIELD(arg0, s8 *, 7) + 1);
    M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
    ((struct { s8 p[0x1af]; s8 v; } *)arg0)->v = 1;
    temp_v0 = M2C_FIELD(arg0, u8 *, 0x142);
    switch (temp_v0) {                              /* irregular */
    case 0:
        var_a1 = (M2C_FIELD(arg0, s16 *, 0x202) < 0x30) ? 6 : 7;
        break;
    case 1:
        if (M2C_FIELD(arg0, u16 *, 0x206) & 4) {
            ((struct { s8 p[0x7]; s8 v; } *)arg0)->v = 2;
            ((struct { s8 p[0x157]; s8 v; } *)arg0)->v = 1;
            ((struct { s8 p[0x90]; s32 v; } *)arg0)->v = 0;
            ((struct { s8 p[0x98]; s32 v; } *)arg0)->v = 0;
            ((struct { s8 p[0x94]; s32 v; } *)arg0)->v = 0;
            var_a1 = 0x1E;
            M2C_FIELD(arg0, s32 *, 0x9C) = (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x384), s32 *, 0xC);
        } else {
            var_a1 = (M2C_FIELD(arg0, s16 *, 0x202) < 0x30) ? 8 : 9;
        }
        break;
    case 2:
        var_a1 = (M2C_FIELD(arg0, s16 *, 0x202) < 0x34) ? 0xA : 0xB;
        break;
    }
    pl_atck_nml((s32) arg0, var_a1);
}

void pl2f_nml_k02();
void pl2f_nml_k02(PLW *wk) {
    if ((s8) wk->frm_flags >= 0) {
        pl_char_move(wk);
        return;
    }
    wk->air_flag = 0;
    pl_to_normal();
}

void pl2f_sit_p00();
void pl2f_sit_p00(PLW *wk) {
    u8 temp_a1;

    wk->step += 1;
    wk->dir = (s8) wk->opp_dir;
    wk->atck_flag = 1;
    temp_a1 = wk->strength;
    switch (temp_a1) {                              /* irregular */
    case 0:
        pl_atck_nml((s32) wk, NML_ANIM_CROUCH_LP);
        break;
    case 1:
        pl_atck_nml((s32) wk, NML_ANIM_CROUCH_MP);
        break;
    case 2:
        pl_atck_nml((s32) wk, NML_ANIM_CROUCH_HP);
        break;
    }
}

void pl2f_sit_k00(PLW *wk) {
    u8 temp_a1;

    wk->step += 1;
    wk->dir = (s8) wk->opp_dir;
    wk->atck_flag = 1;
    temp_a1 = wk->strength;
    switch (temp_a1) {                              /* irregular */
    case 0:
        pl_atck_nml(wk, NML_ANIM_CROUCH_LK);
        return;
    case 1:
        pl_atck_nml(wk, NML_ANIM_CROUCH_MK);
        return;
    case 2:
        wk->step = 2;
        if (wk->dir == 0) {
            wk->vel_x = -0xA0000;
            wk->acc_x = 0xA000;
        } else {
            wk->vel_x = 0xA0000;
            wk->acc_x = -0xA000;
        }
        pl_sliding_sd(wk);
        pl_atck_nml(wk, NML_ANIM_CROUCH_HK);
    }
}


void pl2f_sit_k02();
void pl2f_sit_k02(PLW *wk) {
    if (wk->frm_03 != 0) {
        pl_rate_add_x();
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_sit(wk);
        return;
    }
    pl_char_move(wk);
}

M2C_UNK pl_atck_sub();

void pl2f_jatck_set(PLW *wk) {
    u8 temp_a0;
    u8 temp_a0_2;
    u8 temp_a0_3;
    u8 temp_a0_4;

    wk->step = 3;
    wk->atck_flag = 1;
    pl_atck_sub();
    if (wk->unk_022 == 0) {
        if ((u8) wk->is_kick == 0) {
            temp_a0 = wk->strength;
            switch (temp_a0) {                      /* switch 1; irregular */
            case 0:                                 /* switch 1 */
                pl_atck_nml(wk, NML_ANIM_NJUMP_LP);
                return;
            case 1:                                 /* switch 1 */
                pl_atck_nml(wk, NML_ANIM_NJUMP_MP);
                return;
            case 2:                                 /* switch 1 */
                pl_atck_nml(wk, NML_ANIM_NJUMP_HP);
                return;
            }
        } else {
            temp_a0_2 = wk->strength;
            switch (temp_a0_2) {                    /* switch 2; irregular */
            case 0:                                 /* switch 2 */
                pl_atck_nml(wk, NML_ANIM_NJUMP_LK);
                return;
            case 1:                                 /* switch 2 */
                if (wk->lever_act & 2) {
                    pl_char_set(wk, ANIM_KIND_SP, 0x39);
                    return;
                }
                pl_atck_nml(wk, NML_ANIM_NJUMP_MK);
                return;
            case 2:                                 /* switch 2 */
                pl_atck_nml(wk, NML_ANIM_NJUMP_HK);
                return;
            }
        }
    } else if ((u8) wk->is_kick == 0) {
        temp_a0_3 = wk->strength;
        switch (temp_a0_3) {                        /* switch 3; irregular */
        case 0:                                     /* switch 3 */
            pl_atck_nml(wk, NML_ANIM_DJUMP_LP);
            return;
        case 1:                                     /* switch 3 */
            pl_atck_nml(wk, NML_ANIM_DJUMP_MP);
            return;
        case 2:                                     /* switch 3 */
            pl_atck_nml(wk, NML_ANIM_DJUMP_HP);
            return;
        }
    } else {
        temp_a0_4 = wk->strength;
        switch (temp_a0_4) {                        /* switch 4; irregular */
        case 0:                                     /* switch 4 */
            pl_atck_nml(wk, NML_ANIM_DJUMP_LK);
            return;
        case 1:                                     /* switch 4 */
            if (wk->lever_act & 2) {
                wk->vel_x = (s32) wk->vel_x >> 1;
                pl_char_set(wk, ANIM_KIND_SP, 0x39);
                return;
            }
            pl_atck_nml(wk, NML_ANIM_DJUMP_MK);
            return;
        case 2:                                     /* switch 4 */
            pl_atck_nml(wk, NML_ANIM_DJUMP_HK);
        }
    }
}


static s32 cmd_delta_air_ck(s32 arg0);
static s32 cmd_delta_atck_ck(s32);
static s32 cmd_delta_esc_ck(s32 arg0);
static s32 cmd_far_jump_ck(s32);
static s32 cmd_feint2_ck(s32 arg0);
s32 cmd_gc2f_ck();
static s32 cmd_patriot_ck(s32 arg0);
static s32 cmd_prisoner_ck();
s32 cmd_provoke_ck_00262EB0(s32);
static s32 cmd_steel_ck(PLW *arg0);
static s32 cmd_stinger_ck(s32 arg0);
static s32 cmd_sweeper_ck(s32 arg0);
void pl2f_special_ck();
void pl2f_special_ck(s32 arg0) {
    if ((cmd_prisoner_ck() == 0) && (cmd_sweeper_ck(arg0) == 0) && (cmd_steel_ck((PLW *) arg0) == 0) && (cmd_stinger_ck(arg0) == 0) && (cmd_patriot_ck(arg0) == 0) && (cmd_delta_atck_ck(arg0) == 0) && (cmd_delta_air_ck(arg0) == 0) && (cmd_delta_esc_ck(arg0) == 0) && (cmd_far_jump_ck(arg0) == 0) && (cmd_feint2_ck(arg0) == 0) && (cmd_provoke_ck_00262EB0(arg0) == 0)) {
        cmd_gc2f_ck(arg0);
    }
}

static s32 cmd_prisoner_ck(PLW *arg0) {
    s8 *temp_s0;

    temp_s0 = (void *) ((u8 *)arg0 + 0x2C0);
    if (cmd_236236p_check(arg0, temp_s0) == 1) {
        if ((super_ck(arg0) == 1) && (super_ok_ck(arg0) == 1)) {
            pl_super_set(arg0);
            arg0->sp_id = SP_ROL_TAKE_NO_PRISONER;
            arg0->atck_flag = 1;
            arg0->dir = (s8) arg0->opp_dir;
            combo_punch(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_sweeper_ck(s32 arg0) {
    s32 temp_v0;
    s8 *temp_s0;

    temp_s0 = (void *) (arg0 + 0x2C8);
    temp_v0 = cmd_214214p_check((PLW *) arg0, temp_s0);
    if (temp_v0 == 1) {
        if ((super_ck((PLW *) arg0) == 1) && (super_ok_ck((PLW *) arg0) == 1)) {
            pl_super_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 1;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            combo_punch((PLW *) arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

M2C_UNK combo_kick(s32, s32);
static s32 cmd_steel_ck(PLW *arg0) {
    s32 temp_s1;

    temp_s1 = (s32)arg0 + 0x2D0;
    if (cmd_236236k_check(arg0, temp_s1) == 1) {
        if (arg0->shell_cnt != 0) {
            return 0;
        }
        if ((super_ck(arg0) == 1) && (super_ok_ck(arg0) == 1)) {
            pl_super_set(arg0);
            arg0->sp_id = SP_ROL_STEEL_RAIN;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            M2C_FIELD(arg0, u8 *, 0xA4) = arg0->opp_dir;
            combo_kick((s32)arg0, temp_s1);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_patriot_ck(s32 arg0) {
    s32 *cmd;

    cmd = (s32 *) (arg0 + 0x2D8);
    if (cmd_236p_check((PLW *) arg0, cmd) == 1) {
        if (pl_sp_ok_ck((PLW *) arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 3;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            pl_sp_punch((PLW *) arg0, cmd);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_stinger_ck(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x2E0;
    if (cmd_623k_check(arg0, temp_s0) == 1) {
        if (M2C_FIELD(arg0, u8 *, 0x1D6) == 0) goto block_pass;
        return 0;
block_pass:
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 4;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            pl_sp_kick(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_delta_atck_ck(s32 arg0) {
    if (cmd_PPP_check() == 1) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 5;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_delta_air_ck(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x2F8;
    if (cmd_214p_check((PLW *) arg0, temp_s0) == 1) {
        if (pl_sp_ok_ck((PLW *) arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 7;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            pl_sp_punch((PLW *) arg0, (s32 *) temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_delta_esc_ck(s32 arg0) {
    void *temp_s0 = (void *) (arg0 + 0x2F0);

    if (cmd_214k_check((void *) arg0, temp_s0) == 1 &&
        pl_sp_ok_ck((void *) arg0) == 1) {
        pl_special_set((PLW *) arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 6;
        M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
        M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
        pl_sp_kick((PLW *) arg0, temp_s0);
        return 1;
    }
    return 0;
}

static s32 cmd_far_jump_ck(s32 arg0) {
    if (cmd_KKK_check() == 1) {
        if (pl_sp_ok_ck(arg0) == 1) {
            M2C_FIELD(arg0, s8 *, 0x22) = (s8) (!(M2C_FIELD(arg0, u16 *, 0x4F4) & 8) ? 1 : -1);
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 0xB;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_feint2_ck(s32 arg0) {
    if (cmd_KKK_check() == 1) {
        if ((pl_sp_ok_ck2(arg0) == 1) && (M2C_FIELD(arg0, s8 *, 0x157) != 0) && (M2C_FIELD(arg0, s32 *, 0x94) < 0) && (((M2C_FIELD(arg0, s16 *, 0x20E) + 0x20) & 0xFFFF) >= (s32) M2C_FIELD(arg0, u16 *, 0x42))) {
            M2C_FIELD(arg0, s8 *, 0x22) = (s8) ((M2C_FIELD(arg0, u16 *, 0x4F4) & 4) == 0 ? -1 : 1);
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 0xC;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
            return 1;
        }
    }
    return 0;
}

s32 cmd_start_check();
s32 cmd_provoke_ck_00262EB0(s32 arg0) {
    if (cmd_start_check() == 1) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 9;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            return 1;
        }
    }
    return 0;
}

s32 cmd_gc_check();
M2C_UNK pl_gc_set(s32);
s32 pl_sp_ok_ck3(s32);
s32 cmd_gc2f_ck(s32 arg0) {
    if (M2C_FIELD(arg0, s8 *, 0x1F1) == 1) {
        if (cmd_gc_check() == 1) {
            if (pl_sp_ok_ck3(arg0) == 1) {
                M2C_FIELD(arg0, s16 *, 0x200) = 0xA;
                M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
                M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
                M2C_FIELD(arg0, s8 *, 0x142) = 1;
                pl_gc_set(arg0);
                return 1;
            }
        }
    }
    return 0;
}

s32 em2f_special_ck();
s32 em2f_special_ck(void *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x200);
    switch (temp_v0) {
    case 11:
        M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
        /* fallthrough */
    case 3:
    case 5:
    case 6:
    case 7:
    case 9:
        return 1;
    case 4:
        if (M2C_FIELD(arg0, u8 *, 0x1D6) == 0) {
            return 1;
        }
        break;
    case 1:
    case 2:
        if (M2C_FIELD(arg0, u8 *, 0x1D6) == 0) {
            return em_super_ck();
        }
        break;
    case 0:
        return em_super_ck();
    }
    return 0;
}

void em2f_special(PLW *wk) {
    pl2f_special(wk);
}

extern void (*pl2f_sp_tbl__637[])();
void pl2f_special(PLW *wk) {
    pl2f_sp_tbl__637[(u16) wk->sp_id]();
}

extern void (*pl2f_sp0_tbl__642[])();
void pl2f_sp0();
void pl2f_sp0(PLW *wk) {
    pl2f_sp0_tbl__642[wk->step]();
}

M2C_UNK combo_calc();
void pl2f_sp00();
void pl2f_sp00(PLW *wk) {
    wk->step += 1;
    M2C_FIELD(wk, s32 *, 0x3D0) = 0;
    wk->unk_3D7[5] = 0;
    wk->unk_196[2] = 1;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, 0x32);
}

extern u8 sp01_rate_tbl__651[];
extern s8 sp6_muteki_tbl__652[3];
void pl2f_sp01(PLW *wk);
void pl2f_sp01(PLW *wk) {
    s8 temp_a0;

    pl_char_move(wk);
    temp_a0 = wk->frm_03;
    if (temp_a0 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
        wk->invuln_timer = sp6_muteki_tbl__652[wk->strength];
        wk->vel_x = (((s32 *)sp01_rate_tbl__651)[wk->strength]);
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
        }
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x35);
        CpSnd_pl_vo_Req(wk, 0x2E);
        return;
    }
    if (temp_a0 != 2) {
        wk->frm_03 = 2;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, -0x1D, 5);
    }
}

M2C_UNK pl2f_wire_efct(PLW *, int);
static void pl2f_sp02_miss(PLW *wk);
s32 rolent_catch_ck(PLW *wk, s32 n, s32 arg2);
void pl2f_sp02(PLW *wk);
void pl2f_sp02(PLW *wk) {
    PLW *opp;
    s16 *sw;
    s32 r;
    s32 x;
    s32 pos;
    s16 d;

    sw = scroll_work;
    opp = wk->opp;
    if ((u8) wk->frm_03 != 0x80) {
        ((s32 *)wk->unk_3C0)[4] += wk->vel_x;
        pl2f_wire_efct(wk, 0);
        if ((s8) wk->frm_flags >= 0) {
            pos = ((s32 *)wk->unk_3C0)[4] + wk->pos_fx_x;
            if ((u32) (pos - (*(s32 *)(sw + 2) + 0xFF400000)) < 0x01800001U) {
                r = rolent_catch_ck(wk, wk->strength + 0x3E, pos);
                if (r == 0) {
                    pl_char_move(wk);
                    return;
                }
                if (r < 0) {
                    if (r == -1) {
                        x = (s16) (((s32 *)wk->unk_3C0)[4] >> 16);
                        if (x >= 0) {
                            x = (s16) -x;
                        }
                        ef_pguard_sp_set(wk, x, 0);
                        CpSnd_cm_vo_Req(opp, 0x2C);
                    }
                } else {
                    wk->step += 1;
                    pl2f_atck_clear(wk);
                    wk->invuln_timer = -1;
                    opp->unk_1B1[1] = 0;
                    wk->unk_1B1[1] = 1;
                    d = opp->pos_x - wk->pos_x;
                    if (d < 0) {
                        d = -d;
                    }
                    d -= 0x10;
                    d >>= 3;
                    if ((d & 0xFFFF) >= 0x2D) {
                        d = 0x2C;
                    }
                    pl_char_set(wk, ANIM_KIND_SP, 0x41);
                    wk->frame = &wk->frame[d];
                    char_set3(wk, wk->frame);
                    pls2f_set(wk, 0, 0);
                    catch_hosei4(wk);
                    return;
                }
            }
        }
        pl2f_sp02_miss(wk);
        return;
    }
    pl_char_move(wk);
}

static void pl2f_sp02_miss(PLW *wk) {
    wk->step = 4;
    pl2f_wire_efct(wk, 1);
    pl_char_set(wk, ANIM_KIND_SP, 0x38);
}

extern void (*pl2f_sp0_lv0_jmp__699[])();
void pl2f_sp03(PLW *wk);
void pl2f_sp03(PLW *wk) {
    pl2f_sp0_lv0_jmp__699[wk->unk_3D7[1]](wk);
    catch_hosei4(wk);
}

void pl2f_sp000(PLW *wk);
void pl2f_sp000(PLW *wk) {
    s32 var_a1;

    wk->unk_3D7[1] += 1;
    wk->timer = 0x20;
    var_a1 = (s16) ((s32) M2C_FIELD(wk, s32 *, 0x3D0) >> 0x10);
    if (var_a1 >= 0) {
        var_a1 = (s16) -var_a1;
    }
    ef_phit_sup_set(wk, var_a1, 0);
}

void pl2f_sp001();
void pl2f_sp001(PLW *wk) {
    s16 temp_v1;

    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 < 0) {
        wk->unk_3D7[1] += 1;
        wk->invuln_timer = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0x33);
    }
}

void pl2f_sp002();
void pl2f_sp002(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->unk_3D7[1] += 1;
        wk->air_flag = 1;
        wk->vel_x = 0x90000;
        wk->acc_x = -0xC000;
        wk->vel_y = 0x78000;
        wk->acc_y = -0x8000;
    }
    pl_char_move(wk);
}

void pl2f_sp003();
void pl2f_sp003(PLW *wk) {
    pl2f_rate_sub2(wk);
    if (wk->vel_y < 0) {
        wk->unk_3D7[1] += 1;
        wk->timer = 6;
        wk->vel_x = 0;
        wk->acc_x = 0;
        wk->vel_y = 0;
        wk->acc_y = -0x17000;
        CpSnd_pl_vo_Req(wk, 0x2F);
        return;
    }
    pl_char_move(wk);
}

void pl2f_sp004();
void pl2f_sp004(PLW *wk) {
    PLW *temp_s1;
    s16 temp_v0;

    temp_s1 = wk->opp;
    temp_v0 = wk->timer - 1;
    wk->timer = temp_v0;
    if ((s16) temp_v0 < 0) {
        pl2f_rate_sub2(wk);
        wk->unk_3D7[1] += 1;
        M2C_FIELD(wk, s32 *, 0x3C4) = 0;
        M2C_FIELD(wk, s32 *, 0x3CC) = 0xA800;
        M2C_FIELD(wk, s32 *, 0x3C8) = 0;
        M2C_FIELD(wk, s32 *, 0x3C0) = (s32) ((s32) (wk->pos_fx_x - temp_s1->pos_fx_x) >> 4);
    }
    pl_char_move(wk);
}

static void pl2f_catch_rate();
void pl2f_sp005();
void pl2f_sp005(PLW *wk) {
    wk->unk_1B1[1] = 0;
    pl2f_catch_rate();
    pl2f_rate_sub2(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->unk_3D7[1] += 1;
        land_pos_set(wk);
        pl_land_sd(wk);
        wk->frm_time = 1;
        wk->air_flag = 0;
        CpSnd_pl_vo_Req(wk, 0x1D);
    }
    pl_char_move(wk);
}

M2C_UNK catch_dm_calc(PLW *, s32);
void pl2f_sp006();
void pl2f_sp006(PLW *wk) {
    pl2f_catch_rate();
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->unk_3D7[1] += 1;
        cam_shake_set(0U);
        wk->frm_03 = 0;
        M2C_FIELD(wk, s32 *, 0x3C0) = 0;
        M2C_FIELD(wk, s32 *, 0x3C8) = 0;
        M2C_FIELD(wk, s32 *, 0x3C4) = 0xFFF80000;
        M2C_FIELD(wk, s32 *, 0x3CC) = -0x8000;
        catch_dm_calc(wk, wk->strength + 0x3E);
        pl_char_set(wk, ANIM_KIND_SP, 0x34);
    }
}

void pl2f_sp007();
void pl2f_sp007(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        pl2f_catch_rate(wk);
        if (land_pos_ck((s32) temp_s0) == 1) {
            wk->step += 1;
            cam_shake_set(0U);
            wk->unk_3D7[1] = 0;
            temp_s0->pos_x_frac = 0;
            land_pos_set(temp_s0);
            temp_s0->down_flag = 1;
            ef_sp_gr_hit_set(temp_s0, 0, 0);
            catch_out(wk, 0x43);
            wk->unk_3D7[5] = 1;
        }
    }
}

static void pl2f_rate_sub2(PLW *wk) {
    s32 temp_a1;

    temp_a1 = wk->vel_x;
    if (temp_a1 != 0) {
        if (wk->dir == 0) {
            wk->pos_fx_x = wk->pos_fx_x - temp_a1;
        } else {
            wk->pos_fx_x = wk->pos_fx_x + temp_a1;
        }
        wk->vel_x += wk->acc_x;
        if (wk->vel_x < 0) {
            wk->vel_x = 0;
        }
    }
    wk->pos_fx_y = (s32) (wk->pos_fx_y + wk->vel_y);
    wk->vel_y += wk->acc_y;
}

static void pl2f_catch_rate();
static void pl2f_catch_rate(PLW *wk) {
    PLW *temp_a2;

    temp_a2 = wk->opp;
    temp_a2->pos_fx_x = (s32) (temp_a2->pos_fx_x + M2C_FIELD(wk, s32 *, 0x3C0));
    temp_a2->pos_fx_y = (s32) (temp_a2->pos_fx_y + M2C_FIELD(wk, s32 *, 0x3C4));
    M2C_FIELD(wk, s32 *, 0x3C0) = (s32) (M2C_FIELD(wk, s32 *, 0x3C0) + M2C_FIELD(wk, s32 *, 0x3C8));
    M2C_FIELD(wk, s32 *, 0x3C4) = (s32) (M2C_FIELD(wk, s32 *, 0x3C4) + M2C_FIELD(wk, s32 *, 0x3CC));
}

extern void (*pl2f_sp1_tbl__773[])();
void pl2f_sp1();
void pl2f_sp1(PLW *wk) {
    pl2f_sp1_tbl__773[wk->step]();
}

M2C_UNK combo_calc();
void pl2f_sp10();
void pl2f_sp10(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, 0x2F);
}

static void pl2f_bomb_pull();
void pl2f_sp11(PLW *wk);
void pl2f_sp11(PLW *wk) {
    s8 temp_a0;
    s8 temp_a1;

    pl_char_move(wk);
    temp_a0 = wk->frm_03;
    if (temp_a0 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        shl_super_time_set(wk);
        temp_a1 = wk->dir;
        wk->vel_x = (temp_a1 == 0) ? 0x50000 : -0x50000;
        wk->acc_x = 0;
        wk->vel_y = 0;
        wk->acc_y = 0;
        wk->timer = wk->strength + 1;
        wk->timer2 = 0;
        pl2f_bomb_pull(wk, temp_a1);
        pl_char_set(wk, ANIM_KIND_SP, 0x30);
        CpSnd_cm_vo_Req(wk, 0x3F);
        return;
    }
    if (temp_a0 != 2) {
        wk->frm_03 = 2;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, -0x25, 0x3A);
    }
}

static void pl2f_bomb_pull();
void pl2f_sp12();
void pl2f_sp12(PLW *wk) {
    s16 temp_v0;

    pl_rate_add(wk);
    if (wk->frm_03 == 1) {
        if (wk->timer2 == 2) {
            CpSnd_pl_vo_Req(wk, 0x1A);
        }
        temp_v0 = wk->timer - 1;
        wk->timer = temp_v0;
        if ((s16) temp_v0 < 0) {
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SP, 0x31);
            return;
        }
        wk->frm_03 = 0;
        pl2f_bomb_pull(wk);
        goto block_7;
    }
block_7:
    pl_char_move(wk);
}

static void pl2f_bomb_pull();
static void pl2f_bomb_pull(PLW *wk) {
    if (pshl2f_set(wk, 1, (s32) M2C_FIELD(wk, u8 *, 0x1E)) != 0) {
        wk->timer2 += 1;
    }
}

extern void (*pl2f_sp2_tbl__812[])();
void pl2f_sp2();
void pl2f_sp2(PLW *wk) {
    wk->unk_3D7[9] += 1;
    pl2f_sp2_tbl__812[wk->step]();
}

void pl2f_sp20();
void pl2f_sp20(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, 0x3E);
}

void pl2f_sp21();
void pl2f_sp21(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->frm_03 = 0;
        wk->super_freeze = 0;
        shl_super_time_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x3F);
        return;
    }
    if (wk->frm_03 != 2) {
        wk->frm_03 = 2;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, -0x57, 0x31);
    }
}

static void sp2_rain_pull();
void pl2f_sp22(PLW *wk);
void pl2f_sp22(PLW *wk) {
    s32 i;
    s32 n;

    pl_char_move(wk);
    if ((s8) wk->frm_flags >= 0) {
        if (wk->frm_03 != 0) {
            wk->frm_03 = 0;
            n = (wk->strength * 2) + 3;
            for (i = 0; i < n; i++) {
                sp2_rain_pull(wk, i);
            }
        }
    } else {
        pl_to_normal(wk);
    }
}

extern struct { s32 a; s32 b; } sp2_data_tbl__848[];
extern u8 sp2_type_tbl__849[];
static void sp2_rain_pull(PLW *arg0, s32 arg1) {
    s32 temp_a1;
    void *temp_v0;

    temp_v0 = (void *) (pshl2f_set(arg0, 0, (s32) *(sp2_type_tbl__849 + arg1)));
    if (temp_v0 != 0) {
        temp_a1 = arg1 * 8;
        M2C_FIELD(temp_v0, s32 *, 0x90) = sp2_data_tbl__848[arg1].a;
        M2C_FIELD(temp_v0, s32 *, 0x94) = sp2_data_tbl__848[arg1].b;
    }
}

extern void (*pl2f_sp3_tbl__857[])();
void pl2f_sp3();
void pl2f_sp3(PLW *wk) {
    wk->unk_3D7[9] += 1;
    pl2f_sp3_tbl__857[wk->step]();
}

static void sp3_rate_set();
static void sp3_rate_set();
static void em2f_sp_set();
static void em2f_sp_set();
static void em2f_sp_set();
void pl2f_sp30(PLW *wk);
void pl2f_sp30(PLW *wk) {
    int temp_a1;

    temp_a1 = wk->step + 1;
    wk->step = temp_a1;
    wk->unk_240[5] = 1;
    wk->timer = 0x3C;
    wk->timer2 = 0x3C;
    wk->unk_3D7[6] = 0;
    wk->unk_3D7[8] = 0;
    pl_com_clr(wk->unk_2D8, temp_a1);
    sp3_rate_set(wk);
    super_add(wk, 4);
    em2f_sp_set(wk);
    pl_char_set(wk, ANIM_KIND_SP, 0x13);
}

static void pl2f_sp3_exit(PLW *arg0, s8 arg1);
void pl2f_sp31(PLW *arg0, void *arg1);
void pl2f_sp31(PLW *arg0, void *arg1) {
    s16 temp_v0;
    s16 temp_v0_2;
    void *temp_s0;
    u8 *temp_v1;
    void *var_a1;

    var_a1 = arg1;
    temp_v0 = arg0->timer - 1;
    arg0->timer = temp_v0;
    temp_s0 = (u8 *)arg0 + 0x2D8;
    if ((s16) temp_v0 >= 0) {
        if (arg0->frm_02 & 1) {
            temp_v1 = (u8 *)arg0 + 0x3C0;
            var_a1 = &((u8 *)((u16 *)temp_v1))[29];
            if (arg0->unk_3D7[6] != 0) {
                arg0->step += 1;
                arg0->timer = 0x3C;
                arg0->timer2 = 0x3C;
                *(s8 *)var_a1 = 0;
                arg0->unk_3D7[8] = 0;
                pl_com_clr(temp_s0, var_a1);
                M2C_FIELD(temp_s0, s8 *, 4) = 1;
                sp3_rate_set(arg0);
                pl_char_set(arg0, ANIM_KIND_SP, 0x14);
                return;
            }
        }
        temp_v0_2 = arg0->timer2 - 1;
        arg0->timer2 = temp_v0_2;
        if ((s16) temp_v0_2 >= 0) {
            sp3_cmd_check(arg0);
        }
        pl_char_move(arg0);
        sp3_rate_sub(arg0);
        goto block_8;
    }
    pl2f_sp3_exit(arg0, 0);
block_8:
    sp3_se_set(arg0);
}

void pl2f_sp32(PLW *wk);
void pl2f_sp32(PLW *wk) {
    s16 temp_v0;
    s16 temp_v0_2;

    temp_v0 = wk->timer - 1;
    wk->timer = temp_v0;
    if ((s16) temp_v0 >= 0) {
        if ((wk->frm_02 & 1) && (wk->unk_3D7[6] != 0)) {
            wk->step += 1;
            wk->timer = 0x28;
            wk->unk_3D7[8] = 0;
            sp3_rate_set();
            pl_char_set(wk, ANIM_KIND_SP, 0x15);
            sp3_rate_sub(wk);
            return;
        }
        temp_v0_2 = wk->timer2 - 1;
        wk->timer2 = temp_v0_2;
        if ((s16) temp_v0_2 >= 0) {
            sp3_cmd_check(wk);
        }
        pl_char_move(wk);
        sp3_rate_sub(wk);
        goto block_8;
    }
    pl2f_sp3_exit(wk, 1);
block_8:
    sp3_se_set(wk);
}

void pl2f_sp33(PLW *wk);
void pl2f_sp33(PLW *wk) {
    s16 temp_v0;

    temp_v0 = wk->timer - 1;
    wk->timer = temp_v0;
    if ((s16) temp_v0 < 0) {
        wk->unk_240[5] = 0;
        pl2f_sp3_exit(wk, 2);
        return;
    }
    pl_char_move(wk);
    sp3_rate_sub(wk);
    sp3_se_set(wk);
}

void pl2f_sp34();
void pl2f_sp34(PLW *wk) {
    if ((s8) wk->frm_flags >= 0) {
        pl_char_move(wk);
        sp3_rate_sub(wk);
        return;
    }
    pl_to_normal();
}

static s32 em2f_sp_move();
static void sp3_cmd_check(PLW *wk) {
    s8 *temp_s0;

    temp_s0 = wk->unk_2D8;
    if (wk->is_cpu == 0) {
        temp_s0[4] = 1;
        if (cmd_236p_check(wk, temp_s0) == 0) {
            return;
        }
        goto block_4;
    }
    if (em2f_sp_move() != 0) {
block_4:
        wk->unk_3D7[6] = -1;
        pl_com_clr(temp_s0);
        temp_s0[4] = 1;
    }
}

static void pl2f_sp3_exit(PLW *arg0, s8 arg1) {
    arg0->step = 4;
    pl_char_set(arg0, ANIM_KIND_SP, arg1 + 0x16);
    sp3_rate_sub(arg0);
}

extern struct { s32 a; s32 b; } sp3_rate_tbl__922[];
static void sp3_rate_set(PLW *wk) {
    wk->vel_x = sp3_rate_tbl__922[wk->strength].a;
    wk->acc_x = sp3_rate_tbl__922[wk->strength].b;
    if (wk->dir == 0) {
        wk->vel_x = -wk->vel_x;
        wk->acc_x = -wk->acc_x;
    }
}

static void sp3_rate_sub(PLW *wk) {
    s32 temp_v1;
    s32 temp_a0;

    temp_v1 = wk->frm_03;
    if (temp_v1 != 0) {
        temp_a0 = (s8) temp_v1;
        if (temp_a0 >= 0) {
            if (wk->dir == 0) {
                wk->pos_x = wk->pos_x - temp_a0;
            } else {
                wk->pos_x = wk->pos_x + temp_a0;
            }
            wk->frm_03 = 0;
        }
        if (wk->vel_x != 0) {
            pl_rate_add_x(wk);
            if ((wk->vel_x ^ wk->acc_x) >= 0) {
                wk->vel_x = 0;
                wk->acc_x = 0;
            }
        }
    }
}

static void sp3_se_set(PLW *wk) {
    s8 *p = (s8 *)((u8 *)wk + 0x3C0) + 0x1F;
    u32 temp_v1;
    s8 temp_v1_2;

    if (wk->unk_3D7[8] == 0) {
        if (wk->frm_02 & 2) {
            *p = 2;
            wk->unk_08F = 0x10;
            CpSnd_pl_vo_Req(wk, 0x29);
        }
    } else {
        temp_v1 = *((volatile u8 *)wk + 0x8F);
        temp_v1--;
        wk->unk_08F = temp_v1;
        if (!(temp_v1 & 0xFF)) {
            temp_v1_2 = *p;
            if (temp_v1_2 != 0) {
                *p = temp_v1_2 - 1;
                wk->unk_08F = 0x10;
                CpSnd_pl_vo_Req(wk, 0x29);
            }
        }
    }
}

extern void (*pl2f_sp4_tbl__959[])();
void pl2f_sp4();
void pl2f_sp4(PLW *wk) {
    wk->unk_3D7[9] += 1;
    pl2f_sp4_tbl__959[wk->step]();
}

void pl2f_sp40();
void pl2f_sp40(PLW *wk) {
    wk->step += 1;
    wk->vel_y = 0;
    wk->acc_y = 0;
    wk->unk_3D7[6] = 0;
    super_add(wk, 4);
    em2f_sp_set(wk);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xC);
}

extern struct { s32 a[3]; s32 b[3]; } pl2f_sp41_tbl__968;
void pl2f_sp41(PLW *wk);
void pl2f_sp41(PLW *wk) {
    if (wk->unk_3D7[6] == 0) {
        sp4_shot_ck(wk);
    }
    if (wk->frm_03 == 1) {
        wk->step += 1;
        wk->frm_03 = 0;
        wk->air_flag = 1;
        wk->vel_x = 0;
        wk->acc_x = 0;
        wk->vel_y = pl2f_sp41_tbl__968.a[wk->strength];
        wk->acc_y = pl2f_sp41_tbl__968.b[wk->strength];
        CpSnd_pl_vo_Req(wk, 8);
        CpSnd_cm_vo_Req(wk, 0x3C);
    }
    pl_char_move(wk);
}

static void pl2f_sp45_land();
static void pl2f_sp45_land();
void pl2f_sp42(PLW *wk);
void pl2f_sp42(PLW *wk) {
    s8 *flag = (s8 *) ((u8 *) wk + 0x3C0) + 0x1D;
    if (wk->unk_3D7[6] == 0) {
        sp4_shot_ck(wk);
    }
    pl_rate_add(wk);
    if (land_pos_ck((s32) wk) == 1) {
        pl2f_sp45_land(wk);
        return;
    }
    if (((wk->ground_y + 0x18) & 0xFFFF) < (s32) (u16) wk->pos_y) {
        if (*flag != 0) {
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xF);
            return;
        }
        goto block_8;
    }
block_8:
    pl_char_move(wk);
}

void pl2f_sp43();
void pl2f_sp43(PLW *wk) {
    void *temp_v0;

    if (wk->frm_03 == 1) {
        temp_v0 = (void *) (pshl2f_set(wk, 0, (s32) (u8) wk->unk_022));
        if (temp_v0 != 0) {
            M2C_FIELD(temp_v0, s8 *, 0x142) = (s8) wk->unk_022;
            wk->vel_x = 0;
            wk->vel_y = 0;
        }
        wk->step += 1;
        wk->frm_03 = 0;
        wk->timer = 2;
    }
    pl_char_move(wk);
}

void pl2f_sp44();
void pl2f_sp44(PLW *wk) {
    s16 temp_v1;

    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 < 0) {
        wk->step += 1;
        wk->vel_y = 0;
        wk->acc_y = -0x8000;
        wk->frm_time = 1;
        pl_char_move(wk);
    }
}

void pl2f_sp45();
void pl2f_sp45(PLW *wk) {
    pl_rate_add(wk);
    if (land_pos_ck((s32) wk) == 1) {
        pl2f_sp45_land(wk);
        return;
    }
    pl_char_move(wk);
}

M2C_UNK pl_land_sd(PLW *);
static void pl2f_sp45_land(PLW *wk) {
    wk->step = 6;
    wk->air_flag = 0;
    land_pos_set(wk);
    pl_land_sd(wk);
    pl_char_set(wk, ANIM_KIND_SP, 0x12);
}

static void pl2f_sp_atck_sub(u8 *arg0, void *arg1);
static void sp4_shot_ck(void *arg0) {
    u8 sp2C[4];

    if (M2C_FIELD(arg0, s8 *, 0x549) != 0) {
        if (em2f_sp_move() != 0) {
            pl2f_sp_atck_sub(sp2C, arg0);
            M2C_FIELD(arg0, u8 *, 0x22) = sp2C[0];
        }
    } else if (M2C_FIELD(arg0, u16 *, 0x4FE) & M2C_FIELD(arg0, u16 *, 0x4F8) & 0x770) {
        pl2f_sp_atck_sub(sp2C, arg0);
        M2C_FIELD(arg0, u8 *, 0x22) = sp2C[0];
    }
}

extern void (*pl2f_sp6_tbl__1027[])();
void pl2f_sp5();
void pl2f_sp5(PLW *wk) {
    pl2f_sp6_tbl__1027[wk->step]();
}

void pl2f_sp50();
void pl2f_sp50(PLW *wk) {
    wk->step += 1;
    wk->unk_3D7[6] = 0;
    em2f_sp_set(wk);
    pl_char_set(wk, ANIM_KIND_SP, 0x20);
}

void pl2f_sp51();
void pl2f_sp51(PLW *wk) {

    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->air_flag = 1;
        if (wk->dir == 0) {
            wk->vel_x = 0x50000;
            wk->acc_x = -0x1800;
        } else {
            wk->vel_x = -0x50000;
            wk->acc_x = 0x1800;
        }
        wk->vel_y = 0x48000;
        wk->acc_y = -0x5000;
        CpSnd_pl_vo_Req(wk, 8);
        CpSnd_cm_vo_Req(wk, 0x3C);
    }
    pl_char_move(wk);
}

void pl2f_sp52();
void pl2f_sp52(PLW *wk) {
    if ((wk->frm_03 == 0) && (wk->unk_3D7[6] == 0)) {
        sp5_shot_ck(wk);
    }
    pl_rate_add(wk);
    if (land_pos_ck((s32) wk) != 0) {
        wk->step += 1;
        wk->air_flag = 0;
        wk->hit_flag = 0;
        land_pos_set(wk);
        pl_land_sd(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x21);
        return;
    }
    pl_char_move(wk);
}

static void pl2f_sp53_e3();
void pl2f_sp53();
void pl2f_sp53(PLW *wk) {
    s8 temp_v0;

    if ((wk->frm_03 == 0) && (wk->unk_3D7[6] == 0)) {
        sp5_shot_ck(wk);
    }
    if ((s8) wk->frm_flags < 0) {
        temp_v0 = wk->unk_3D7[6];
        if (temp_v0 == 0) {
            pl_to_sit(wk);
            return;
        }
        if (temp_v0 < 0) {
            pl2f_sp53_e3(wk);
            return;
        }
        pl2f_sp53_e1(wk);
        return;
    }
    pl_char_move(wk);
}

extern s8 sp53_time_tbl__1074[4];
static void pl2f_sp53_e1(PLW *wk) {

    wk->step += 1;
    super_add(wk, 4);
    pl_sliding_sd(wk);
    CpSnd_pl_vo_Req(wk, 0x1D);
    wk->vel_y = 0;
    wk->acc_y = 0;
    wk->timer2 = 7;
    wk->timer = (s16) sp53_time_tbl__1074[(wk->unk_022 & 3)];
    if (wk->dir == 0) {
        wk->vel_x = -0x30000;
        wk->acc_x = -0x8000;
    } else {
        wk->vel_x = 0x30000;
        wk->acc_x = 0x8000;
    }
    pl_char_set(wk, ANIM_KIND_SP, wk->unk_022 + 0x22);
}

static void pl2f_sp53_e3();
static void pl2f_sp53_e3(PLW *wk) {
    if ((Sys->unk_03B[0xCC] | Sys->unk_13B) == 0) {
        wk->step += 1;
        wk->unk_3D7[6] = 0;
        super_add(wk, 4);
        pl_char_set(wk, ANIM_KIND_SP, 0x20);
        return;
    }
    pl_to_sit();
}

static void pl2f_sp54_e();
static void pl2f_sp54_miss();
void pl2f_sp54(PLW *arg0);
void pl2f_sp54(PLW *arg0) {
    s16 temp_v0;

    pl_rate_add(arg0);
    if (arg0->hit_flag == 0) {
        temp_v0 = arg0->timer - 1;
        arg0->timer = temp_v0;
        if ((s16) temp_v0 >= 0) {
            if ((u8)arg0->unk_1DE[2] != (s8)((arg0->dir == 0) ? 1 : 2)) {
                arg0->timer2 += 1;
                arg0->timer2 &= 7;
                pl_char_move(arg0);
                return;
            }
            goto block_7;
        }
        pl2f_sp54_miss(arg0);
        return;
    }
block_7:
    pl2f_sp54_e(arg0);
}

static void pl2f_sp54_e(PLW *wk) {

    wk->step += 1;
    wk->air_flag = 1;
    wk->vel_y = 0x80000;
    wk->acc_y = -0x8000;
    if (wk->dir == 0) {
        wk->vel_x = 0x20000;
        wk->acc_x = 0x1000;
    } else {
        wk->vel_x = -0x20000;
        wk->acc_x = -0x1000;
    }
    pl_char_move(wk);
}

static void pl2f_sp54_miss(PLW *wk) {
    wk->step = 7;
    wk->air_flag = 0;
    wk->pos_x_frac = 0;
    land_pos_set(wk);
    pl_char_set(wk, ANIM_KIND_SP, 0x26);
}

void pl2f_sp55();
void pl2f_sp55(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->air_flag = 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x25);
        return;
    }
    pl_char_move(wk);
}

void pl2f_sp56();
void pl2f_sp56(PLW *wk) {
    pl_rate_add(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step = 7;
        wk->air_flag = 0;
        wk->pos_x_frac = 0;
        land_pos_set(wk);
        pl_land_sd(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x26);
        return;
    }
    pl_char_move(wk);
}

static void sp5_shot_ck(void *arg0) {
    u8 sp2C[4];

    if (M2C_FIELD(arg0, s8 *, 0x549) != 0) {
        if (em2f_sp_move() != 0) {
            pl2f_sp_atck_sub(sp2C, arg0);
            M2C_FIELD(arg0, u8 *, 0x22) = sp2C[0];
            M2C_FIELD(arg0, s8 *, 0x3DD) = 1;
        }
    } else if (M2C_FIELD(arg0, u16 *, 0x4FE) & M2C_FIELD(arg0, u16 *, 0x4F8) & 0x700) {
        pl2f_sp_atck_sub(sp2C, arg0);
        M2C_FIELD(arg0, u8 *, 0x22) = sp2C[0];
        M2C_FIELD(arg0, s8 *, 0x3DD) = 1;
    }
}

extern void (*pl2f_sp6_tbl__1142[])();
void pl2f_sp6();
void pl2f_sp6(PLW *wk) {
    pl2f_sp6_tbl__1142[wk->step]();
}

void pl2f_sp60();
void pl2f_sp60(PLW *wk) {
    wk->step += 1;
    wk->unk_3D7[6] = 0;
    super_add(wk, 4);
    em2f_sp_set(wk);
    pl_char_set(wk, ANIM_KIND_SP, 0x27);
}

void pl2f_sp61(PLW *wk);
void pl2f_sp61(PLW *wk) {
    s32 temp_v1;
    s32 var_v0;
    s32 var_v1;
    PLW *hp_opp = wk->opp;

    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->air_flag = 1;
        wk->vel_y = 0x68000;
        wk->acc_y = -0x4800;
        var_v1 = hp_opp->pos_fx_x - wk->pos_fx_x;
        if (var_v1 >= 0) {
            var_v1 = -var_v1;
        }
        temp_v1 = var_v1 + 0x01800000;
        if (wk->dir != 0) temp_v1 = -temp_v1;
        wk->vel_x = temp_v1 >> 5;
        wk->acc_x = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0x28);
        CpSnd_pl_vo_Req(wk, 6);
        CpSnd_cm_vo_Req(wk, 0x3C);
        return;
    }
    pl_char_move(wk);
}

static void pl2f_sp6_land();
static void pl2f_sp6_land();
void pl2f_sp62(PLW *arg0);
void pl2f_sp62(PLW *arg0) {
    s16 temp_a0;
    s16 temp_v1;

    pl_rate_add(arg0);
    temp_a0 = arg0->ground_y;
    temp_v1 = arg0->pos_y;
    if (temp_v1 >= temp_a0) {
        if ((u16)temp_v1 >= (u16)(temp_a0 + 0x30)) {
            if ((u8)arg0->wall_edge == (s8)((arg0->dir == 0) ? 2 : 1)) {
                arg0->step += 1;
                arg0->vel_y = 0;
                arg0->acc_y = 0;
                pl_char_set(arg0, ANIM_KIND_SP, 0x29);
                pl_trijump_sd(arg0);
                return;
            }
        }
        pl_char_move(arg0);
        return;
    }
    pl2f_sp6_land(arg0);
}

void pl2f_sp63(PLW *wk);
void pl2f_sp63(PLW *wk) {
    if (wk->unk_3D7[6] == 0) {
        sp6_shot_ck(wk);
    }
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->acc_x = 0;
        wk->vel_y = 0x90000;
        wk->acc_y = -0x8000;
        wk->vel_x = (wk->dir == 0) ? -0x60000 : 0x60000;
        pl_char_set(wk, ANIM_KIND_SP, 0x2A);
        return;
    }
    pl_char_move(wk);
}

static void pl2f_lever_sub(s32 arg0, s32 arg1);
static void sp6_jatck_sub();
static s32 pl2f_jlv_k1_ck();
void pl2f_sp64(PLW *wk);
void pl2f_sp64(PLW *wk) {
    s8 *flag = (s8 *)&wk->unk_3C0[0] + 0x1D;
    if (wk->unk_3D7[6] == 0) {
        sp6_shot_ck(wk);
    }
    pl_rate_add(wk);
    pl2f_lever_sub((s32) wk, 3);
    if ((cmd_KKK_check(wk) == 1) && (wk->air_flag != 0) && (wk->vel_y < 0) && (((wk->ground_y + 0x20) & 0xFFFF) >= (s32) (u16) wk->pos_y)) {
        wk->unk_022 = (wk->lever & 4) == 0 ? -1 : 1;
        pl_special_set(wk);
        wk->sp_id = SP_ROL_SCOUTER_JUMP_FEINT;
        wk->dir = (s8) wk->opp_dir;
        wk->atck_flag = 0;
        return;
    }
    if (*flag != 0) {
        wk->step += 1;
        if (pl2f_jlv_k1_ck(wk) != 0) {
            pl2f_jlv_k1_set(wk);
            return;
        }
        sp6_jatck_sub(wk);
        return;
    }
    if (land_pos_ck((s32) wk) == 1) {
        pl2f_sp6_land(wk);
        return;
    }
    pl_char_move(wk);
}


void pl2f_sp65(s32 arg0) {
    pl_rate_add((PLW *) arg0);
    pl2f_lever_sub(arg0, 5);
    if (land_pos_ck(arg0) == 1) {
        pl2f_sp6_land(arg0);
        return;
    }
    pl_char_move((PLW *) arg0);
}

void pl2f_sp66();
void pl2f_sp66(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

static void pl2f_sp6_land(PLW *wk) {
    wk->step = 6;
    wk->air_flag = 0;
    land_pos_set(wk);
    pl_land_sd(wk);
    pl_char_set(wk, ANIM_KIND_SP, 0x2B);
}

static void pl2f_lever_sub(s32 arg0, s32 arg1) {
    s32 var_a1;
    s8 temp_a3;
    u16 temp_a2;

    var_a1 = arg1;
    if (M2C_FIELD(arg0, s8 *, 0x549) == 0) {
        temp_a2 = M2C_FIELD(arg0, u16 *, 0x4F4);
        if (temp_a2 & 0xC) {
            temp_a3 = M2C_FIELD(arg0, s8 *, 0xA4);
            if ((temp_a3 == 0 && (temp_a2 & 4)) || (temp_a3 != 0 && (temp_a2 & 8))) {
                var_a1 = (s16) -var_a1;
            }
            M2C_FIELD(arg0, s16 *, 0x3E) = (s16) (M2C_FIELD(arg0, s16 *, 0x3E) + var_a1);
        }
    }
}

static void sp6_jatck_sub(PLW *wk) {
    if ((u8) wk->is_kick == 0) {
        pl_char_set(wk, ANIM_KIND_NML, wk->strength + 0x18);
    } else {
        pl_char_set(wk, ANIM_KIND_NML, wk->strength + 0x1B);
    }
    wk->unk_022 = 1;
}

static void sp6_shot_ck(void *arg0) {
    u8 sp2C[4];

    if (M2C_FIELD(arg0, s8 *, 0x549) != 0) {
        if (em2f_sp_move() != 0) {
            pl2f_sp_atck_sub(sp2C, arg0);
            M2C_FIELD(arg0, u8 *, 0x142) = sp2C[0];
            M2C_FIELD(arg0, u8 *, 0x1F9) = sp2C[1];
        }
    } else if (M2C_FIELD(arg0, u16 *, 0x4FE) & M2C_FIELD(arg0, u16 *, 0x4F8) & 0x770) {
        pl2f_sp_atck_sub(sp2C, arg0);
        M2C_FIELD(arg0, u8 *, 0x142) = sp2C[0];
        M2C_FIELD(arg0, u8 *, 0x1F9) = sp2C[1];
    }
}

extern void (*pl2f_sp7_tbl__1267[])();
void pl2f_sp7();
void pl2f_sp7(PLW *wk) {
    pl2f_sp7_tbl__1267[wk->step]();
}

void pl2f_sp70(PLW *wk);
void pl2f_sp70(PLW *wk) {
    wk->step += 1;
    em2f_sp_set();
    wk->timer = 8;
    wk->vel_x = (wk->dir == 0) ? 0x50000 : -0x50000;
    wk->acc_x = 0;
    wk->vel_y = 0;
    wk->acc_y = 0;
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x19);
    CpSnd_cm_vo_Req(wk, 0x3F);
    CpSnd_pl_vo_Req(wk, 0xD);
}

static void pl2f_sp7_atck_set();
static void pl2f_atck_sub_ck();
static s32 sp7_shot_ck(PLW *wk);
void pl2f_sp71(PLW *arg0);
void pl2f_sp71(PLW *arg0) {
    u8 sp3C[4];
    PLW *temp_s0;

    temp_s0 = arg0->opp;
    if (arg0->frm_03 == 0) {
        if (sp7_shot_ck(arg0) != 0) {
            pl2f_atck_sub_ck(arg0, sp3C);
            arg0->unk_022 = (s8) sp3C[0];
            pl2f_sp7_atck_set(arg0);
            return;
        }
        goto block_4;
    }
block_4:
    pl_rate_add(arg0);
    if ((s8) arg0->frm_flags < 0) {
        temp_s0->unk_190[0] = 5;
        pl_to_sit(arg0);
        pl_land_sd(arg0);
        return;
    }
    pl_char_move(arg0);
}

extern struct { s32 f0; s32 f1; s32 f2; s32 f3; } sp72_rate_tbl__1290[];
void pl2f_sp72();
void pl2f_sp72(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
        wk->vel_x = sp72_rate_tbl__1290[wk->unk_022].f0;
        wk->acc_x = sp72_rate_tbl__1290[wk->unk_022].f1;
        wk->vel_y = sp72_rate_tbl__1290[wk->unk_022].f2;
        wk->acc_y = sp72_rate_tbl__1290[wk->unk_022].f3;
        if (wk->dir != 0) {
            wk->vel_x = -wk->vel_x;
            wk->acc_x = -wk->acc_x;
        }
    }
    pl_char_move(wk);
}

void pl2f_sp73();
void pl2f_sp73(PLW *wk) {
    pl_rate_add(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_land_sd(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x1F);
        return;
    }
    pl_char_move(wk);
}

static void pl2f_sp7_atck_set(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->unk_022 + 0x1C);
}

static s32 sp7_shot_ck(PLW *wk) {
    if (wk->is_cpu == 0) {
        return (u16)((*(u16 *)((u8 *)wk + 0x4FE) & *(u16 *)((u8 *)wk + 0x4F8)) & 0x700);
    }
    return (u16)em2f_sp_move(wk);
}

extern void (*pl2f_sp8_tbl__1321[])();
void pl2f_sp8();
void pl2f_sp8(PLW *wk) {
    pl2f_sp8_tbl__1321[wk->step]();
}

void pl2f_sp80();
void pl2f_sp80(PLW *wk) {
    wk->step += 1;
    wk->vel_x = (s32) wk->vel_x >> 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x39);
    pl2f_sp81(wk);
    wk->unk_3D7[0xA] = 1;
    wk->hit_flag = 0;
}

void pl2f_sp81(PLW *wk) {
    if (pl_jump_sub() != 0) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        wk->atck_flag = 0;
        if (wk->hit_flag == 0) {
            pl_char_set(wk, ANIM_KIND_SP, 2);
            CpSnd_pl_vo_Req(wk, 0x2B);
            return;
        }
        pl_land_sd(wk);
        pl_to_sit(wk);
        return;
    }
    pl_char_move(wk);
}

void pl2f_sp82();
void pl2f_sp82(PLW *wk) {
    s32 var_a2;

    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->air_flag = 1;
        wk->vel_y = 0x50000;
        wk->acc_y = -0x5000;
        if (wk->unk_022 < 0) {
            wk->vel_x = 0x40000;
            wk->acc_x = -0x500;
            var_a2 = 4;
        } else {
            wk->vel_x = -0x38000;
            wk->acc_x = 0x500;
            var_a2 = 3;
        }
        if (wk->dir != 0) {
            wk->vel_x = -wk->vel_x;
            wk->acc_x = -wk->acc_x;
        }
        pl_char_set(wk, ANIM_KIND_SP, var_a2);
        return;
    }
    pl_char_move(wk);
}

void pl2f_sp83();
void pl2f_sp83(PLW *wk) {
    pl_jump_sub();
    if (wk->vel_y < 0) {
        wk->routine_0 = 1;
        wk->routine_1 = 0;
        wk->routine_2 = 3;
        wk->step = 1;
    }
    pl_char_move(wk);
}

void pl2f_sp84();
void pl2f_sp84(PLW *wk) {
    pl_jump_sub();
    if (land_pos_ck((s32) wk) == 1) {
        wk->air_flag = 0;
        wk->pos_x_frac = 0;
        land_pos_set(wk);
        pl_land_sd(wk);
        pl_to_sit(wk);
        return;
    }
    pl_char_move(wk);
}

extern void (*pl2f_sp9_tbl__1385[])();
void pl2f_sp9();
void pl2f_sp9(PLW *wk) {
    pl2f_sp9_tbl__1385[wk->step]();
}

void pl2f_sp90();
void pl2f_sp90(PLW *wk) {
    wk->step += 1;
    wk->crouch = 0;
    provoke_gauge_up();
    CpSnd_pl_vo_Req(wk, ((Rnd() & 1) + 0x10) & 0xFF);
    pl_char_set(wk, ANIM_KIND_SP, 0x2E);
}

void pl2f_sp91(PLW *wk);
void pl2f_sp91(PLW *wk) {
    s32 temp_v0;
    void *temp_v0_2;

    pl_char_move(wk);
    if (wk->frm_03 == 1) {
        wk->frm_03 = 0;
        wk->step += 1;
        if ((temp_v0 = pls2f_set(wk, 6, 0)) != 0) {
            if ((temp_v0_2 = (void *) (pshl2f_set(wk, 2, 0))) != 0) {
                M2C_FIELD(temp_v0_2, s32 *, 0x14) = temp_v0;
            }
        }
    }
}

extern void (*pl2f_sp3_tbl__1404[2])();
void pl2f_spa();
void pl2f_spa(PLW *wk) {
    pl2f_sp3_tbl__1404[wk->step]();
}

void pl2f_spa0();
void pl2f_spa0(PLW *wk) {

    wk->step += 1;
    if (wk->dir == 0) {
        wk->vel_x = -0xA0000;
        wk->acc_x = 0xA000;
    } else {
        wk->vel_x = 0xA0000;
        wk->acc_x = -0xA000;
    }
    pl_sliding_sd(wk);
    pl_char_set(wk, ANIM_KIND_SP, 0x2C);
}

void pl2f_spa1();
void pl2f_spa1(PLW *wk) {
    if (wk->frm_03 != 0) {
        pl_rate_add_x();
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_sit(wk);
        return;
    }
    pl_char_move(wk);
}

void pl2f_spb();
void pl2f_spb(PLW *wk) {
    if (wk->step == 0) {
        pl2f_spb0(wk);
        return;
    }
    pl2f_spb1(wk);
}

static void pl2f_spb0(PLW *wk) {
    wk->step += 1;
    if (wk->is_cpu != 0) {
        wk->unk_022 = (s8) (*(u8 *)&wk->unk_49C[5]);
    }
    pl_char_set(wk, ANIM_KIND_SP, 8);
}

static void pl2f_spb1(PLW *wk) {
    s32 var_a2;

    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 = 1;
        wk->routine_1 = 0;
        wk->routine_2 = 3;
        wk->step = 1;
        wk->air_flag = 1;
        wk->crouch = 0;
        if (wk->unk_022 < 0) {
            wk->vel_x = 0x78000;
            wk->vel_y = 0x74000;
            wk->acc_x = -0x500;
            var_a2 = 0xB;
            wk->acc_y = -0x5A00;
        } else {
            wk->vel_x = -0x78000;
            wk->vel_y = 0x70000;
            wk->acc_x = 0x500;
            var_a2 = 0xA;
            wk->acc_y = -0x5A00;
        }
        if (wk->dir != 0) {
            wk->vel_x = -wk->vel_x;
            wk->acc_x = -wk->acc_x;
        }
        pl_char_set(wk, ANIM_KIND_SP, var_a2);
        return;
    }
    pl_char_move(wk);
}

extern void (*pl2f_spc_tbl__1450[])();
void pl2f_spc();
void pl2f_spc(PLW *wk) {
    pl2f_spc_tbl__1450[wk->step]();
}

void pl2f_spc0();
void pl2f_spc0(PLW *wk) {
    wk->step += 1;
    wk->acc_y = -0x6000;
    super_add(wk, 4);
    pl2f_spc1(wk);
}

void pl2f_spc1(PLW *wk) {
    s16 diff;

    if (pl_jump_sub(wk)) {
        wk->step++;
        land_pos_set(wk);
        wk->air_flag = 0;
        wk->atck_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, 2);
        return;
    }
    diff = wk->pos_y - wk->ground_y;
    if ((u16)diff < 0x11) {
        pl_char_set(wk, ANIM_KIND_SP, 7);
    } else if ((u16)diff < 0x21) {
        pl_char_set(wk, ANIM_KIND_SP, 6);
    } else {
        pl_char_move(wk);
    }
}

void pl2f_spc2();
void pl2f_spc2(PLW *wk) {
    s32 var_a2;

    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->air_flag = 1;
        wk->vel_y = 0x50000;
        wk->acc_y = -0x5000;
        if (wk->unk_022 < 0) {
            wk->vel_x = 0x40000;
            wk->acc_x = -0x500;
            var_a2 = 4;
        } else {
            wk->vel_x = -0x38000;
            wk->acc_x = 0x500;
            var_a2 = 3;
        }
        if (wk->dir != 0) {
            wk->vel_x = -wk->vel_x;
            wk->acc_x = -wk->acc_x;
        }
        pl_char_set(wk, ANIM_KIND_SP, var_a2);
        return;
    }
    pl_char_move(wk);
}

void pl2f_spc3();
void pl2f_spc3(PLW *wk) {
    if (wk->vel_y < 0) {
        wk->routine_0 = 1;
        wk->routine_1 = 0;
        wk->routine_2 = 3;
        wk->step = 1;
        return;
    }
    if (pl_jump_sub() != 0) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        wk->atck_flag = 0;
        pl_land_sd(wk);
        pl_char_set(wk, ANIM_KIND_SP, 5);
        return;
    }
    pl_char_move(wk);
}

extern void (*pl2f_nage0_tbl__1498[])();
extern void (*pl2f_nage1_tbl__1499[])();
void pl2f_nage();
void pl2f_nage(PLW *wk) {
    if (wk->unk_1DA[2] == 0) {
        pl2f_nage0_tbl__1498[wk->step]();
        catch_hosei0(wk);
        return;
    }
    pl2f_nage1_tbl__1499[wk->step]();
}

extern s16 scroll_work[];
void pl2f_nage00();
void pl2f_nage00(PLW *wk) {
    wk->step += 1;
    wk->dir ^= 1;
    if (wk->is_cpu != 0) {
        wk->dir = 0;
        if (scroll_work[0x3] < wk->pos_x) {
            wk->dir += 1;
        }
    }
    pl_char_set(wk, ANIM_KIND_SP, 0);
}

void pl2f_nage01();
void pl2f_nage01(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        catch_out(wk, 0x26);
    }
    pl_char_move(wk);
}

void pl2f_nage02();
void pl2f_nage02(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->dir ^= 1;
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

void pl2f_nage10();
void pl2f_nage10(PLW *wk) {
    wk->step += 1;
    wk->dir ^= 1;
    wk->unk_3D7[0xB] = 0;
    if (wk->is_cpu != 0) {
        wk->dir = 0;
        if (scroll_work[0x3] < wk->pos_x) {
            wk->dir += 1;
        }
    }
    pl_char_set(wk, ANIM_KIND_SP, 1);
    catch_hosei1(wk);
}

void pl2f_nage11();
void pl2f_nage11(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->frm_03 = 0;
        temp_s0->unk_1B1[1] = 0;
        pls2f_set(wk, 5, 0);
        pls2f_set(wk, 5, 1);
        pls2f_set(wk, 5, 2);
        return;
    }
    catch_hosei1(wk);
}

void pl2f_nage12();
void pl2f_nage12(PLW *wk) {

    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->air_flag = 1;
        wk->frm_03 = 0;
        wk->vel_y = 0x28000;
        wk->acc_y = -0x4000;
        if (wk->dir == 0) {
            wk->vel_x = -0xA0000;
            wk->acc_x = 0x2000;
        } else {
            wk->vel_x = 0xA0000;
            wk->acc_x = -0x2000;
        }
    }
    catch_hosei4(wk);
}

void pl2f_nage13();
void pl2f_nage13(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_rate_add(wk);
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->frm_03 = 0;
        if (temp_s0->down_flag != 0) {
            wk->unk_3D7[0xB] = 1;
            CpSnd_pl_vo_Req(wk, 0x1A);
        }
    }
    catch_hosei4(wk);
}

void pl2f_nage14();
void pl2f_nage14(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_rate_add(wk);
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->frm_03 = 0;
        temp_s0->pos_x_frac = 0;
        if (temp_s0->down_flag == 0) {
            catch_out(wk, 0x28);
            return;
        }
        catch_out(wk, 0x27);
        return;
    }
    catch_hosei4(wk);
}

void pl2f_nage15();
void pl2f_nage15(PLW *wk) {
    pl_rate_add(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        wk->pos_x_frac = 0;
        land_pos_set(wk);
        pl_land_sd(wk);
        wk->frm_time = 1;
        pl_char_move(wk);
        return;
    }
    catch_hosei4(wk);
}

void pl2f_nage16();
void pl2f_nage16(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->dir ^= 1;
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

typedef struct {
    u8 a;
    u8 b;
} Sp2cPair;
static void pl2f_sp_atck_sub(u8 *arg0, void *arg1) {
    Sp2cPair sp2C;

    M2C_FIELD(arg1, s8 *, 0x3DD) = -1;
    if (M2C_FIELD(arg1, s8 *, 0x549) == 0) {
        pl2f_atck_sub_ck(arg1, &sp2C);
    } else {
        sp2C.a = M2C_FIELD(arg1, s8 *, 0x3D6);
        sp2C.b = M2C_FIELD(arg1, s8 *, 0x3D7);
    }
    *(Sp2cPair *)arg0 = sp2C;
}

extern void (*em2f_sp_move_jmp__1591[])();
static s32 em2f_sp_move(PLW *wk) {
    em2f_sp_move_jmp__1591[(wk->lever_act & 0xF)]();
}

s32 em2f_sp_move00();
s32 em2f_sp_move00(void *arg0) {
    s16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, s16 *, 0x3D4) - 1;
    M2C_FIELD(arg0, s16 *, 0x3D4) = temp_v0;
    return (s16) temp_v0 < 0;
}

s32 em2f_sp_move01(void) {
    return 0;
}

s32 em2f_sp_move02(void) {
    return 1;
}

typedef long long s64;
typedef unsigned long long u64;
#define M2C_MACROS_H
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_LWL(expr) (expr)
#define M2C_FIRST3BYTES(expr) (expr)
#define M2C_UNALIGNED32(expr) (expr)
#define M2C_ERROR(desc) (0)
#define M2C_TRAP_IF(cond) (0)
#define M2C_BREAK() (0)
#define M2C_SYNC() (0)
#define M2C_DCACHE_CLEAN(addr) (0)
#define M2C_DCACHE_INVALIDATE(addr) (0)
#define M2C_DCACHE_CLEAN_INVALIDATE(addr) (0)
#define M2C_DCACHE_BLOCK_SETZERO(addr) (0)
#define M2C_DCACHE_BLOCK_SETZERO_LOCKED(addr) (0)
#define M2C_ICACHE_INVALIDATE(addr) (0)
#define M2C_PREFETCH(addr) (0)
#define M2C_PREFETCH_STORE(addr) (0)
#define GLUE_F64(a, b) (0.0)
#define MULT_HI(a, b) (0)
#define MULTU_HI(a, b) (0)
#define DMULT_HI(a, b) (0)
#define DMULTU_HI(a, b) (0)
#define CLZ(x) (0)
#define REVERSE_BITS(x) (0)
#define ROTATE_RIGHT(x, shift) (0)
#define ARM_RRX(x, carry) (0)
#define BSWAP32(x) (0)
#define BSWAP16(x) (0)
#define BSWAP16X2(x) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#define M2C_MEMCPY_ALIGNED memcpy
#define M2C_MEMCPY_UNALIGNED memcpy
#define M2C_STRUCT_COPY memcpy
#define M2C_LOAD_SR() (0)
#define M2C_LOAD_GBR() (0)
#define M2C_LOAD_VBR() (0)
#define M2C_STORE_SR(a)
#define M2C_STORE_GBR(a)
#define M2C_STORE_VBR(a)
#define M2C_CMP_STR(a, b) (0)
#define M2C_TAS_B(a) (0)
s32 em2f_sp_move03();
s32 em2f_sp_move03(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x94) < 0;
}

s32 em2f_sp_move04();
s32 em2f_sp_move04(void *arg0) {
    s16 temp_v0;
    s8 var_a1;
    u16 temp_v1;

    temp_v0 = M2C_FIELD(arg0, s16 *, 0x3D4) - 1;
    M2C_FIELD(arg0, s16 *, 0x3D4) = temp_v0;
    if ((s16) temp_v0 < 0) {
        temp_v1 = M2C_FIELD(arg0, u16 *, 0x202);
        if ((s32) temp_v1 >= 0x58) {
            var_a1 = 0;
            if ((s32) temp_v1 >= 0x90) {
                var_a1 = 1;
                if ((s32) temp_v1 >= 0xC0) {
                    var_a1 = 2;
                }
            }
            M2C_FIELD(arg0, s8 *, 0x3D6) = var_a1;
            return 1;
        }
    }
    return 0;
}

static s32 em2f_rnd_time();
s32 em2f_sp_move05();
s32 em2f_sp_move05(void *arg0) {
    s16 temp_v0;
    s8 temp_v0_2;

    if (M2C_FIELD(arg0, s8 *, 0x3DD) == 0) {
        temp_v0 = M2C_FIELD(arg0, s16 *, 0x3D4) - 1;
        M2C_FIELD(arg0, s16 *, 0x3D4) = temp_v0;
        if ((s16) temp_v0 < 0) {
            temp_v0_2 = M2C_FIELD(arg0, s8 *, 0x3D6) - 1;
            M2C_FIELD(arg0, s8 *, 0x3D6) = temp_v0_2;
            if ((s8) temp_v0_2 >= 0) {
                em2f_rnd_time();
                /* Duplicate return node #7. Try simplifying control flow for better match */
                return 1;
            }
            goto block_5;
        }
block_5:
        return 0;
    }
    return 1;
}

extern void (*em2f_sp_set_jmp__1642[])();
static void em2f_sp_set(PLW *wk) {
    if (wk->is_cpu != 0) {
        em2f_sp_set_jmp__1642[(wk->lever_act & 0xF)]();
    }
}

void em2f_sp_set00();
void em2f_sp_set00(PLW *wk) {
    em2f_rnd_time(wk);
    em2f_rnd_atck(wk);
}

void em2f_sp_set02(PLW *wk) {
    wk->unk_3D6 = (s8) wk->strength;
    wk->unk_3D7[0] = 0;
}

void em2f_sp_set04(PLW *wk) {
    em2f_rnd_time(wk);
}

void em2f_sp_set05();
void em2f_sp_set05(PLW *wk) {
    s16 temp_a0;

    wk->unk_3D6 = (s8) wk->strength;
    wk->unk_3D7[0] = 0;
    em2f_rnd_time(wk);
    temp_a0 = wk->unk_3D4;
    wk->unk_3D4 = (s16) (temp_a0 + (temp_a0 >> 1));
}

extern u8 rnd_time_tbl__1667[];
static s32 em2f_rnd_time(arg0)
void *arg0;
{
u32 r = Rnd();
s16 new_var;
s16 v = (s16)(r & 31);
new_var = v;
{ s32 t = ((s16 *)rnd_time_tbl__1667)[M2C_FIELD(arg0, u8 *, 0x1DD)]; M2C_FIELD(arg0,s16 *,0x3D4) = t + new_var; } return r;
}

extern M2C_UNK rnd_atck_tbl__1672;
static void em2f_rnd_atck(PLW *wk) {
    wk->unk_3D6 = *((s8 *)&rnd_atck_tbl__1672 + (Rnd() % 3U));
    wk->unk_3D7[0] = Rnd() & 1;
}

static void pl2f_atck_sub_ck(void *arg0, void *arg1) {
    u16 temp_a0;

    temp_a0 = M2C_FIELD(arg0, u16 *, 0x4FE);
    if (temp_a0 & 0x100) {
        M2C_FIELD(arg1, s8 *, 0) = 0;
        M2C_FIELD(arg1, s8 *, 1) = 0;
        return;
    }
    if (temp_a0 & 0x200) {
        M2C_FIELD(arg1, s8 *, 0) = 1;
        M2C_FIELD(arg1, s8 *, 1) = 0;
        return;
    }
    if (temp_a0 & 0x400) {
        M2C_FIELD(arg1, s8 *, 0) = 2;
        M2C_FIELD(arg1, s8 *, 1) = 0;
        return;
    }
    if (temp_a0 & 0x10) {
        M2C_FIELD(arg1, s8 *, 0) = 0;
        M2C_FIELD(arg1, s8 *, 1) = 1;
        return;
    }
    if (temp_a0 & 0x20) {
        M2C_FIELD(arg1, s8 *, 0) = 1;
        M2C_FIELD(arg1, s8 *, 1) = 1;
        return;
    }
    if (temp_a0 & 0x40) {
        M2C_FIELD(arg1, s8 *, 0) = 2;
        M2C_FIELD(arg1, s8 *, 1) = 1;
        return;
    }
    M2C_FIELD(arg1, s8 *, 0) = 0;
block_18:
    M2C_FIELD(arg1, s8 *, 1) = 0;
}

static s32 pl2f_jlv_k1_ck(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x1F9) != 0) {
        if ((M2C_FIELD(arg0, u8 *, 0x142) == 1) && (M2C_FIELD(arg0, u16 *, 0x206) & 2)) {
            return 1;
        }
    }
    return 0;
}

static void pl2f_jlv_k1_set(PLW *wk) {
    wk->vel_x = (s32) wk->vel_x >> 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x39);
}

extern s8 auto_grd_timer[2];
s32 hit_range_ck3(void *arg0, void *arg1, void *arg2, void *arg3, s32 arg4);
s8 blocking_ok_ck(PLW *wk, ATKBOX *ab);
void blocking_set(PLW *wk, PLW *atk, u8 kind);
s8 jd_ok_ck(PLW *wk, ATKBOX *ab);
void jd_set(PLW *wk, PLW *atk, u8 kind, ATKBOX *ab);
void ok_catch(PLW *wk);
void pl_punch2_sd(PLW *wk);
s32 rolent_catch_ck(PLW *wk, s32 n, s32 arg2) {
    PLW *opp = wk->opp;
    ATKBOX *ab;
    u8 r;
    s8 attr;
    u8 c;

    if ((u8)opp->unk_190[0] != 0 || (u8)opp->invuln_flag != 0 || opp->invuln_timer || opp->unk_14F[0] || opp->unk_252[3]) return 0;
    if (!((opp->routine_0 == 1 && opp->routine_1 == 2) || (opp->routine_0 == 1 && opp->routine_1 == 0) || opp->gcrush_timer)) {
        if (opp->routine_0 != 1 || opp->routine_1 != 1) return 0;
        c = opp->unk_186[0];
        if (c != 6 && c != 0 && c != 1) return 0;
    }
    if (Sys->unk_13E || opp->air_flag || opp->catch_state) return 0;
    if (!opp->hurt_idx[0] && !opp->hurt_idx[1] && !opp->hurt_idx[2]) return 0;
    if (!hit_range_ck3(wk, opp, &wk->atk_tbl[n], &opp->box_tbl3[opp->hurt_idx[4]], arg2)) return 0;
    ab = &wk->atk_tbl[n];
    r = blocking_ok_ck(opp, ab);
    if (r) {
        blocking_set(opp, wk, r);
        return -2;
    }
    r = jd_ok_ck(opp, ab);
    if (r) {
        opp->hit_atk = ab;
        jd_set(opp, wk, r, ab);
        return -2;
    }
    wk->gc_rnd_cnt = 0;
    if (Sys->unk_12E[opp->slot] && !opp->air_flag) {
        if ((opp->routine_1 == 0 && (opp->routine_2 == 0 || (u32)(opp->routine_2 - 1) <= 1 || opp->routine_2 == 4 || opp->routine_2 == 13 || opp->routine_2 == 6))
            || (opp->routine_1 == 1 && opp->dm_kind == -1) || (opp->routine_1 == 1 && opp->routine_2 == 2)) {
            switch (Sys->unk_12E[opp->slot]) {
            case 0: case 1: case 2: case 4: case 5: case 6: case 7:
                break;
            case 3:
                if (Rnd() & 1) break;
            case 8: case 9: case 10: case 11: case 12:
                auto_grd_timer[opp->slot] = 1;
                break;
            }
        }
    }
    if (opp->gcrush_timer || opp->guard_crush || opp->oricom_timer || Sys->unk_12E[opp->slot] == 13 || (u8)opp->unk_190[2] != 0) {
        auto_grd_timer[opp->slot] = 0;
    }
    attr = opp->frame->unk_0D;
    if (attr == 2) {
        opp->hitstop = 14;
        opp->unk_190[0] = 20;
        return -1;
    }
    if (attr == 0 || attr >= 4 || !opp->crouch) {
        if (auto_grd_timer[opp->side]) {
            opp->crouch = 1;
            pl_char_set(opp, ANIM_KIND_DM, 15);
            opp->dir = opp->opp_dir;
            opp->routine_0 = 1;
            opp->routine_1 = 0;
            opp->routine_2 = 6;
            opp->step = 2;
            opp->hitstop = 14;
            opp->unk_190[0] = 20;
            return -1;
        }
        ok_catch(wk);
        pl_punch2_sd(opp);
        return 1;
    }
    opp->hitstop = 14;
    opp->unk_190[0] = 20;
    return -1;
}

s32 hit_range_ck3(void *arg0, void *arg1, void *arg2, void *arg3, s32 arg4) {
    s16 x1;
    s16 d;
    s16 y0;

    if (M2C_FIELD(arg0, s8 *, 0xA4) == 0) {
        arg4 = (s16) (M2C_FIELD(arg2, s16 *, 0) + (s16) (arg4 >> 16));
    } else {
        arg4 = (s16) ((s16) (arg4 >> 16) - M2C_FIELD(arg2, s16 *, 0));
    }
    if (M2C_FIELD(arg1, s8 *, 0xA4) == 0) {
        x1 = M2C_FIELD(arg3, s16 *, 0);
        x1 += M2C_FIELD(arg1, s16 *, 0x3E);
    } else {
        x1 = M2C_FIELD(arg1, s16 *, 0x3E) - M2C_FIELD(arg3, s16 *, 0);
    }
    d = x1 - (s16) arg4;
    if (d < 0) {
        d = -d;
    }
    if ((u16) (s16) (M2C_FIELD(arg2, s16 *, 4) + M2C_FIELD(arg3, s16 *, 4)) >= (u16) d) {
        y0 = M2C_FIELD(arg3, s16 *, 2) + M2C_FIELD(arg1, s16 *, 0x42);
        y0 -= M2C_FIELD(arg2, s16 *, 2) + M2C_FIELD(arg0, s16 *, 0x42);
        if (y0 < 0) {
            y0 = -y0;
        }
        if ((u16) (s16) (M2C_FIELD(arg2, s16 *, 6) + M2C_FIELD(arg3, s16 *, 6)) >= (u16) y0) {
            return 1;
        }
    }
    return 0;
}

M2C_UNK catch_char_set(PLW *, u8, void *, u8 *);
void catch_hosei4(PLW *wk) {
    PLW *temp_t0;
    u8 *temp_a3;
    u8 *temp_t1;
    void *temp_a2;

    temp_t0 = wk->opp;
    temp_t1 = wk->cd->hit;
    temp_a3 = &temp_t1[M2C_FIELD(temp_t1, s32 *, 0x10)];
    temp_a2 = &temp_t1[*(s32 *)(temp_a3 + (temp_t0->char_id * 4))] + (wk->frame->unk_0F[1] * 8);
    if (wk->catch_state != 0) {
        temp_t0->dir = wk->dir ^ M2C_FIELD(temp_a2, s8 *, 4);
        M2C_FIELD(temp_t0, u16 *, 0x380) = (u16) (M2C_FIELD(temp_a2, s8 *, 7) << 8);
        M2C_FIELD(temp_t0, u16 *, 0xAC) = (u16) M2C_FIELD(temp_t0, u16 *, 0x380);
        if (M2C_FIELD(temp_a2, s8 *, 5) == 0) {
            temp_t0->unk_14F[3] = 0;
        } else {
            temp_t0->unk_14F[3] = 1;
        }
        catch_char_set(temp_t0, M2C_FIELD(temp_a2, u8 *, 6), temp_a2, temp_a3);
    }
}

static void pl2f_atck_clear(PLW *wk) {
    wk->unk_3D7[1] = 0;
    wk->unk_3D7[2] = 0;
    wk->unk_3D7[3] = 0;
    wk->unk_3D7[4] = 0;
}
