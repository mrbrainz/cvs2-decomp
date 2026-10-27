#include "common.h"
#include "plw.h"
#include "m2c.h"

void nage_tawara();
void nage_tawara(PLW *wk) {
    if (wk->frm_03 == 1) {
        wk->frm_03 = 0;
        wk->unk_3C0[1] += 1;
        catch_out(wk, 0x4C);
    }
    if (wk->frm_03 == 2) {
        wk->frm_03 = 0;
        wk->dir ^= 1;
        wk->opp_dir ^= 1;
    }
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

extern void (*nage_saba_tbl__891[2])(PLW *, void *);
void nage_saba(PLW *wk);
void nage_saba(PLW *wk) {
    nage_saba_tbl__891[wk->unk_3C0[1]](wk, wk->unk_3C0);
}

M2C_UNK catch_dm_calc3(PLW *, M2C_UNK);
M2C_UNK pl_furi_check(PLW *);
s32 pl_nige_check(PLW *, PLW *);
void nage_saba00();
void nage_saba00(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    struct { s8 p[0x1e]; s16 v; } *fa_wk_1E;
    PLW *temp_s1;

    fa_wk_1E = (void *)wk;
    fa_wk_1C = (void *)wk;
    temp_s1 = wk->opp;
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        pl_tight_sd(temp_s1);
        if (fa_wk_1C->v == 0) {
            fa_wk_1C->v = 1;
            catch_dm_calc3(wk, 0x59);
            ef_phit_set(wk, -0x28, 0x58);
        } else {
            catch_dm_calc3(wk, 0x5E);
            ef_phit_set(wk, -0x28, 0x58);
        }
        if ((temp_s1->unk_144 <= 0) || (fa_wk_1E->v != 0)) {
            wk->unk_3C0[1] += 1;
            pl_char_set(wk, 2, 2);
            return;
        }
        goto block_9;
    }
block_9:
    pl_furi_check(wk);
    if (pl_nige_check(wk, temp_s1) == 1) {
        fa_wk_1E->v = 1;
    }
}

void nage_saba01();
void nage_saba01(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        pl_tight_sd(temp_s0);
        catch_out(wk, 0x85);
        ef_phit_set(wk, -0x28, 0x58);
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}
