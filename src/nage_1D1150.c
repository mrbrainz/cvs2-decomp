#include "common.h"
#include "plw.h"
#include "m2c.h"
extern void (*nage_pdrive_tbl__995[])();
void nage_pdrive();

void nage_jman(PLW *arg0);
void nage_jman(PLW *arg0) {
    u8 *p = arg0->unk_3C0;
    u8 *p5 = (u8 *)((u32)p + 5);
    if (arg0->unk_3C0[5] == 0) {
        pl_char_move(arg0);
        if (arg0->frm_03 == 1) {
            arg0->frm_03 = 0;
            *p5 += 1;
            catch_out(arg0, 0x46);
        }
        if (arg0->frm_03 == 2) {
            arg0->frm_03 = 0;
            catch_dm_calc(arg0, 0x6C);
            CpSnd_cm_vo_Req(arg0, 0x34);
            CpSnd_cm_vo_Req(arg0, 5);
            ef_sp_gr_hit_set(arg0, -0x80, 0);
        }
    } else {
        pl_suki_move();
    }
}

void nage_pdrive(PLW *wk) {
    nage_pdrive_tbl__995[(u8) wk->unk_3C5[0]]();
}

void nage_pdrive00(PLW *wk) {

    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        ((u8 *)wk->unk_3C5)[0] += 1;
        wk->air_flag = 1;
        wk->vel_x = 0x40000;
        wk->acc_x = -0x1000;
        wk->vel_y = 0x48000;
        wk->acc_y = -0x5000;
        rate_x_dir(wk);
        pl_jump_sd(wk);
    }
}

void nage_pdrive01();
void nage_pdrive01(s32 arg0) {
    pl_jump_sub();
    if (land_pos_ck(arg0) == 1) {
        M2C_FIELD(arg0, u8 *, 0x3C5) += 1;
        M2C_FIELD(arg0, s8 *, 0x157) = 0;
        land_pos_set((PLW *) arg0);
        pl_char_set((PLW *) arg0, 2, 6);
        catch_dm_calc((PLW *) arg0, 0x72);
        CpSnd_pl_vo_Req((PLW *) arg0, 9);
        CpSnd_cm_vo_Req((PLW *) arg0, 0x34);
        CpSnd_cm_vo_Req((PLW *) arg0, 5);
        ef_sp_gr_hit_set((PLW *) arg0, -0x30, 0);
    }
}

void nage_pdrive02();
void nage_pdrive02(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 1) {
        wk->frm_03 = 0;
        (*(u8 *)&wk->unk_3C5[0]) += 1;
        catch_out(wk, 0x46);
        pl_jump_sd(wk);
        wk->air_flag = 1;
        wk->vel_x = -0x30000;
        wk->acc_x = 0x1000;
        wk->vel_y = 0x38000;
        wk->acc_y = -0x5000;
        rate_x_dir(wk);
    }
}

void nage_pdrive03();
void nage_pdrive03(PLW *wk) {
    pl_char_move(wk);
    pl_jump_sub(wk);
    if (land_pos_ck((s32) wk) == 1) {
        (*(u8 *)&wk->unk_3C5[0]) += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_char_set(wk, 2, 7);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
    }
}

extern void (*nage_kami_tbl__1024[2])();
void nage_kami();
void nage_kami(PLW *wk) {
    nage_kami_tbl__1024[(u8) wk->unk_3C5[0]]();
}

void nage_kami00();
void nage_kami00(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        ef_phit_set(wk, -0x44, 0x59);
        CpSnd_cm_vo_Req(wk, 0x14);
        if (wk->timer == 0) {
            wk->timer = 1;
            catch_dm_calc3(wk, 0x6D);
        } else {
            catch_dm_calc3(wk, 0x6E);
        }
        if ((temp_s0->vital <= 0) || (wk->timer2 != 0)) {
            (*(u8 *)&wk->unk_3C5[0]) += 1;
            pl_char_set(wk, 2, 0x2F);
        }
    }
    pl_furi_check(wk);
    if (pl_nige_check(wk, temp_s0) == 1) {
        wk->timer2 = 1;
    }
}

void nage_kami01();
void nage_kami01(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        catch_out(wk, 0x75);
        CpSnd_cm_vo_Req(wk, 0x14);
        ef_phit_set(wk, -0x44, 0x59);
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        temp_s0->invuln_flag = 1;
    }
}
