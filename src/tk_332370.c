#include "common.h"
#include "plw.h"
#include "m2c.h"

static void tk_eff_mv3_00332FE0(PLW *wk);
void tk_eff_dummy();
void *tk_eff_set(s32, s16, void *);
s32 Task_bar_ck();
s32 tk_lever_ck(u8 *, s32, s32);
void nwReq_TopRankingData(u16);
void nwReq_TopRankingSuu(u8);
void tk_eff_mv_003327E0(PLW *);
extern u8 top_rank_suu;
extern u8 top_ranker_buffer[];
extern u16 top_ranker_suu;
s32 nwSetMenu_DbRanking(u8 *w);
s32 nwSetMenu_DbRanking(u8 *w) {
    u8 *e;
    u8 st;

    st = w[2];
    switch (st) {
    case 0:
        switch (w[3]) {
        case 0:
            tk_bg_set(1);
            *(u8 **)((u8 *)tk_eff_set(1, 0x97, tk_eff_mv_003327E0) + 0x14) = w;
            tk_eff_set(1, 0xB6, tk_eff_dummy);
            e = tk_eff_set(1, 0x38, tk_eff_mv3_00332FE0);
            e[0x20] = 0;
            *(u8 **)(e + 0x14) = w;
            e = tk_eff_set(1, 0x1B, tk_eff_mv3_00332FE0);
            e[0x20] = 1;
            *(u8 **)(e + 0x14) = w;
            net_time_disp();
            memset(top_ranker_buffer, 0, 0xF00);
            if (top_rank_suu < 2) {
                w[3] += 1;
                w[0xD] = 1;
                nwReq_TopRankingSuu(0);
            } else {
                w[2] = 1;
                w[3] = 0;
                w[0xD] = 0;
            }
            break;
        case 1:
            w[2] = 2;
            w[3] = 0;
            nwReq_TopRankingData(1);
            break;
        }
        break;
    case 1:
        switch (w[3]) {
        case 0:
            if (Task_bar_ck() == 0) {
                tk_lever_ck(w + 8, (top_rank_suu - 1) & 0xFF, 2);
                if (tk_sw_on_ck(0x20) != 0) {
                    Sound_Heart_SYSTEM(0, 0x92);
                    w[3] += 1;
                    w[0xC] = 1;
                    nwReq_TopRankingSuu(w[8]);
                } else if (tk_sw_on_ck(0x10) != 0) {
                    Sound_Heart_SYSTEM(0, 0x93);
                    return -2;
                }
            }
            break;
        case 1:
            w[2] = st + 1;
            w[3] = 0;
            w[0xC] = 0;
            w[7] = 0;
            w[9] = 0;
            w[0xD] = 1;
            nwReq_TopRankingData(1);
            break;
        }
        break;
    case 2:
        switch (w[3]) {
        case 0:
            if (Task_bar_ck() == 0) {
                tk_lever_ck(w + 9, 3, 3);
                if (tk_sw_on_ck(0x20) != 0) {
                    w[3] += 1;
                    w[0xC] = 1;
                    *(s16 *)w = 0x10;
                    Sound_Heart_SYSTEM(0, 0x92);
                    switch (w[9]) {
                    case 0:
                        if (w[7] != 0) {
                            w[7] = 0;
                            nwReq_TopRankingData(w[7] * 5 + 1);
                        }
                        break;
                    case 1:
                        if (w[7] != 0) {
                            w[7] -= 1;
                            nwReq_TopRankingData(w[7] * 5 + 1);
                        }
                        break;
                    case 2:
                        if (w[7] < (top_ranker_suu - 1) / 5) {
                            w[7] += 1;
                            nwReq_TopRankingData(w[7] * 5 + 1);
                        }
                        break;
                    case 3:
                        if (w[7] < (top_ranker_suu - 1) / 5) {
                            w[7] = (top_ranker_suu - 1) / 5;
                            nwReq_TopRankingData(w[7] * 5 + 1);
                        }
                        break;
                    }
                } else if (tk_sw_on_ck(0x10) != 0) {
                    Sound_Heart_SYSTEM(0, 0x93);
                    if (top_rank_suu < 2) {
                        return -2;
                    }
                    w[2] = 1;
                    w[3] = 0;
                    w[0xD] = 0;
                }
            }
            break;
        case 1:
            *(s16 *)w -= 1;
            if (*(s16 *)w < 0) {
                w[0xC] = 0;
                w[3] = 0;
            }
            break;
        }
        break;
    case 3:
        break;
    }
    return -1;
}

INCLUDE_ASM("asm/nonmatchings/tk_332370", tk_eff_mv_003327E0);

extern f32 eff0c_cursol_y[];
extern f32 eff0c_index_y[];
static void tk_eff_mv3_00332FE0(PLW *wk) {
    void *s0 = M2C_FIELD(wk, void **, 0x14);

    if (wk->unk_020 == 0) {
        if (M2C_FIELD(s0, u8 *, 0xD) == 0) {
            wk->unk_002 = 1;
            wk->unk_048 = eff0c_index_y[0];
            wk->unk_04C = eff0c_index_y[1];
            wk->unk_030 = eff0c_index_y[2];
            wk->unk_034 = eff0c_index_y[3] - (f32)(u32)M2C_FIELD(s0, u8 *, 8) * eff0c_index_y[4];
        } else {
            wk->unk_002 = 0;
        }
    } else if (M2C_FIELD(s0, u8 *, 0xD) == 1) {
        wk->unk_002 = 1;
        wk->unk_048_bits = 0x3F800000;
        wk->unk_030 = eff0c_cursol_y[M2C_FIELD(s0, u8 *, 9)];
        wk->unk_034 = eff0c_cursol_y[4];
        wk->unk_04C = eff0c_cursol_y[5];
    } else {
        wk->unk_002 = 0;
    }
    switch (wk->unk_005) {
    case 0:
        wk->unk_005 += 1;
        wk->disp_flags |= 0x10;
        netInit_Cursor(wk);
        /* fallthrough */
    case 1:
        if (M2C_FIELD(s0, u8 *, 0xC) != 0) {
            wk->unk_005 += 1;
            netInit_Cursor(wk);
        } else {
            tk_bright_sub(wk);
        }
        break;
    case 2:
        if (M2C_FIELD(s0, u8 *, 0xC) == 0) {
            wk->unk_005 = 0;
        } else {
            tk_kettei_sub(wk);
        }
        break;
    }
}
