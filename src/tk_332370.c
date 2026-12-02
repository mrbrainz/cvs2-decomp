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
static void tk_eff_mv_003327E0(PLW *wk);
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

void nfSetColor(s32);
void nfSetScale(f32, f32);
void nfDisp(f32, f32, void *, f32);
void nwDispStr_Html(f32, f32, void *, f32);
extern u8 top_rank_now;
extern s32 user_ranking2;
extern s32 user_ranking_total2;
extern char anon_152_003E0450[];
extern char anon_153_003E0460[];
extern char anon_154_003E0468[];
extern char anon_155_003E0470[];
extern char anon_156_003E0478[];
extern char anon_157_003E0480[];
extern char anon_158_003E0488[];
extern char anon_159_003E0490[];
extern char anon_160_003E0498[];
extern char anon_161_003E04A0[];
extern char anon_162_003E04A8[];
extern char anon_163_003E04B0[];
extern f32 rank_index_pos[];
extern f32 rank_kari_pos[];
extern f32 rank_string_pos[];extern u8 top_rank_tag_buffer[];extern u16 user_battle2;
extern u16 user_battle_point21;
extern u16 user_draw2;
extern u16 user_invalid2;
extern u16 user_lose2;
extern u16 user_win2;
static void tk_eff_mv_003327E0(PLW *wk) {
    char buf30[32];
    char buf50[32];
    s32 i;
    u8 *p;
    s32 len;
    u32 n;
    f32 z;

    switch (*((u8 *)wk->link + 0xD)) {
    case 0:
        z = 1245.0f;
        nfSetColor(3);
        nfSetScale(1.0f, 1.0f);
        nfDisp(rank_index_pos[1], rank_index_pos[2], anon_152_003E0450, z);
        nfSetColor(0);
        nfSetScale(0.8f, 0.8f);
        for (i = 0, p = top_rank_tag_buffer; i < top_rank_suu; i++) {
            nfDisp(40.0f, 136.0f + 19.2f * (f32)i, p, z);
            p += 0x40;
        }
        break;
    case 1:
        z = 1245.0f;
        nfSetColor(0);
        nfSetScale(1.0f, 1.0f);
        len = (u8)strlen(top_rank_tag_buffer + (top_rank_now << 6));
        nfDisp(320.0f - (f32)(len * 12 / 2), rank_string_pos[13], top_rank_tag_buffer + (top_rank_now << 6), z);
        nwDispStr_Html(rank_string_pos[0], rank_string_pos[1], top_ranker_buffer, z);
        nwDispStr_Html(rank_string_pos[0], rank_string_pos[3], top_ranker_buffer + 0x300, z);
        nwDispStr_Html(rank_string_pos[0], rank_string_pos[5], top_ranker_buffer + 0x600, z);
        nwDispStr_Html(rank_string_pos[0], rank_string_pos[7], top_ranker_buffer + 0x900, z);
        nwDispStr_Html(rank_string_pos[0], rank_string_pos[9], top_ranker_buffer + 0xC00, z);
        nfSetColor(0);
        nfSetScale(0.8f, 0.8f);
        sprintf(buf50, anon_153_003E0460, user_ranking2);
        nfDisp(rank_kari_pos[0], rank_kari_pos[1], buf50, z);
        nfSetColor(0);
        nfDisp(96.0f + rank_kari_pos[0], rank_kari_pos[3], anon_154_003E0468, z);
        sprintf(buf50, anon_153_003E0460, user_ranking_total2);
        nfDisp(134.40001f + rank_kari_pos[0], rank_kari_pos[5], buf50, z);
        nfDisp(230.40001f + rank_kari_pos[0], rank_kari_pos[7], anon_155_003E0470, z);
        if (top_rank_now == 0) {
            n = user_draw2 + (user_win2 + user_lose2);
            if (n < 100000) {
                sprintf(buf30, anon_156_003E0478, n);
            } else {
                strcpy(buf30, anon_157_003E0480);
            }
            nfSetColor(0);
            nfDisp(rank_kari_pos[10], rank_kari_pos[9], buf30, z);
            nfSetColor(4);
            nfDisp(48.0f + rank_kari_pos[10], rank_kari_pos[9], anon_158_003E0488, z);
            nfSetColor(0);
            sprintf(buf30, anon_156_003E0478, user_win2);
            nfDisp(67.200005f + rank_kari_pos[10], rank_kari_pos[9], buf30, z);
            nfSetColor(4);
            nfDisp(115.200005f + rank_kari_pos[10], rank_kari_pos[9], anon_159_003E0490, z);
            n = user_lose2 + user_draw2;
            if (n < 100000) {
                sprintf(buf30, anon_156_003E0478, n);
            } else {
                strcpy(buf30, anon_157_003E0480);
            }
            nfSetColor(0);
            nfDisp(134.40001f + rank_kari_pos[10], rank_kari_pos[9], buf30, z);
            nfSetColor(4);
            nfDisp(182.40001f + rank_kari_pos[10], rank_kari_pos[9], anon_160_003E0498, z);
            nfSetColor(0);
            sprintf(buf30, anon_156_003E0478, user_invalid2);
            nfDisp(201.6f + rank_kari_pos[10], rank_kari_pos[9], buf30, z);
            nfSetColor(4);
            nfDisp(249.6f + rank_kari_pos[10], rank_kari_pos[9], anon_161_003E04A0, z);
        } else {
            nfSetColor(0);
            sprintf(buf30, anon_156_003E0478, user_battle_point21);
            nfDisp(67.200005f + rank_kari_pos[11], rank_kari_pos[9], buf30, z);
            nfSetColor(4);
            nfDisp(115.200005f + rank_kari_pos[11], rank_kari_pos[9], anon_162_003E04A8, z);
            nfSetColor(0);
            sprintf(buf30, anon_156_003E0478, user_battle2);
            nfDisp(172.8f + rank_kari_pos[11], rank_kari_pos[9], buf30, z);
            nfSetColor(4);
            nfDisp(220.8f + rank_kari_pos[11], rank_kari_pos[9], anon_163_003E04B0, z);
            nfSetColor(0);
            sprintf(buf30, anon_156_003E0478, user_invalid2);
            nfDisp(259.2f + rank_kari_pos[11], rank_kari_pos[9], buf30, z);
            nfSetColor(4);
            nfDisp(307.2f + rank_kari_pos[11], rank_kari_pos[9], anon_161_003E04A0, z);
        }
        break;
    }
}

extern f32 eff0c_cursol_y[];
extern f32 eff0c_index_y[];
static void tk_eff_mv3_00332FE0(PLW *wk) {
    void *s0 = M2C_FIELD(wk, void **, 0x14);

    if (wk->unk_020 == 0) {
        if (M2C_FIELD(s0, u8 *, 0xD) == 0) {
            wk->disp_on = 1;
            wk->scale_x = eff0c_index_y[0];
            wk->scale_y = eff0c_index_y[1];
            wk->pos3d_x = eff0c_index_y[2];
            wk->pos3d_y = eff0c_index_y[3] - (f32)(u32)M2C_FIELD(s0, u8 *, 8) * eff0c_index_y[4];
        } else {
            wk->disp_on = 0;
        }
    } else if (M2C_FIELD(s0, u8 *, 0xD) == 1) {
        wk->disp_on = 1;
        wk->scale_x_bits = 0x3F800000;
        wk->pos3d_x = eff0c_cursol_y[M2C_FIELD(s0, u8 *, 9)];
        wk->pos3d_y = eff0c_cursol_y[4];
        wk->scale_y = eff0c_cursol_y[5];
    } else {
        wk->disp_on = 0;
    }
    switch (wk->routine_1) {
    case 0:
        wk->routine_1 += 1;
        wk->disp_flags |= 0x10;
        netInit_Cursor(wk);
        /* fallthrough */
    case 1:
        if (M2C_FIELD(s0, u8 *, 0xC) != 0) {
            wk->routine_1 += 1;
            netInit_Cursor(wk);
        } else {
            tk_bright_sub(wk);
        }
        break;
    case 2:
        if (M2C_FIELD(s0, u8 *, 0xC) == 0) {
            wk->routine_1 = 0;
        } else {
            tk_kettei_sub(wk);
        }
        break;
    }
}
