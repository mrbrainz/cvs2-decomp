#include "common.h"
#include "plw.h"
extern void (*tk_eff_mv_jmp__123[])();
void tk_eff_mv_003300D0();
#include "m2c.h"
void tk_eff_mv_00();

static void tk_cursor_mv();
static void tk_string_mv();
static void tk_mask_mv_00(void *arg0);
void tk_eff_dummy();
void set_rest_time();
void * tk_eff_set();
void tk_tournament_entrance();
void tk_tournament_entrance(void) {
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;

    tk_bg_set();
    tk_eff_set(1, 0x1F, (s32 *) tk_eff_dummy);
    tk_eff_set(1, 0xA5, (s32 *) tk_eff_dummy);
    temp_v0 = (void *) (tk_eff_set(1, 0, (s32 *) tk_eff_mv_003300D0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, s8 *, 0x20) = 3;
    }
    temp_v0_2 = (void *) (tk_eff_set(1, 0, (s32 *) tk_string_mv));
    if (temp_v0_2 != 0) {
        M2C_FIELD(temp_v0_2, s8 *, 0x20) = 1;
    }
    temp_v0_3 = (void *) (tk_eff_set(1, 0x1B, (s32 *) tk_cursor_mv));
    if (temp_v0_3 != 0) {
        M2C_FIELD(temp_v0_3, s8 *, 0x20) = 0;
    }
    net_time_disp();
    set_rest_time();
}

void * tk_eff_set();
void *tk_eff_set(M2C_UNK, M2C_UNK, M2C_UNK *);
void set_rest_time();
M2C_UNK nwSetEff_ChatExplain(M2C_UNK);
void tk_tournament_lobby(void);
void tk_tournament_lobby(void) {
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v0_4;
    void *temp_v0_5;
    void *temp_v0_6;
    void *temp_v0_7;
    void *temp_v0_8;

    tk_bg_set();
    temp_v0 = (void *) (tk_eff_set(1, 0x20, (s32 *) tk_eff_mv_003300D0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, s8 *, 2) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x20) = 1;
    }
    temp_v0_2 = (void *) (tk_eff_set(1, 0xA6, (s32 *) tk_eff_mv_003300D0));
    if (temp_v0_2 != 0) {
        M2C_FIELD(temp_v0_2, s8 *, 2) = 1;
        M2C_FIELD(temp_v0_2, s8 *, 0x20) = 1;
    }
    temp_v0_3 = (void *) (tk_eff_set(1, 0x21, (s32 *) tk_eff_mv_003300D0));
    if (temp_v0_3 != 0) {
        M2C_FIELD(temp_v0_3, s8 *, 2) = 0;
        M2C_FIELD(temp_v0_3, s8 *, 0x20) = 2;
    }
    temp_v0_4 = (void *) (tk_eff_set(1, 0xA7, (s32 *) tk_eff_mv_003300D0));
    if (temp_v0_4 != 0) {
        M2C_FIELD(temp_v0_4, s8 *, 2) = 0;
        M2C_FIELD(temp_v0_4, s8 *, 0x20) = 2;
    }
    nwSetEff_ChatExplain(1);
    temp_v0_5 = (void *) (tk_eff_set(1, 0, (s32 *) tk_eff_mv_003300D0));
    if (temp_v0_5 != 0) {
        M2C_FIELD(temp_v0_5, s8 *, 0x20) = 3;
    }
    temp_v0_6 = (void *) (tk_eff_set(1, 0, (s32 *) tk_string_mv));
    if (temp_v0_6 != 0) {
        M2C_FIELD(temp_v0_6, s8 *, 0x20) = 2;
    }
    temp_v0_7 = (void *) (tk_eff_set(1, 0x22, (s32 *) tk_eff_mv_003300D0));
    if (temp_v0_7 != 0) {
        M2C_FIELD(temp_v0_7, s8 *, 0x20) = 4;
    }
    temp_v0_8 = tk_eff_set(1, 0x1B, (s32 *) tk_cursor_mv);
    if (temp_v0_8 != 0) {
        M2C_FIELD(temp_v0_8, s8 *, 0x20) = 1;
    }
    net_time_disp();
    set_rest_time();
}

void tk_tournament_gallery(void);
void tk_tournament_gallery(void) {
    s32 var_s0;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v0_4;
    void *temp_v0_5;
    void *temp_v0_6;

    tk_bg_set();
    temp_v0 = (void *) (tk_eff_set(1, 0x20, (s32 *) tk_eff_mv_003300D0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, s8 *, 2) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x20) = 1;
    }
    temp_v0_2 = (void *) (tk_eff_set(1, 0xA6, (s32 *) tk_eff_mv_003300D0));
    if (temp_v0_2 != 0) {
        M2C_FIELD(temp_v0_2, s8 *, 2) = 1;
        M2C_FIELD(temp_v0_2, s8 *, 0x20) = 1;
    }
    temp_v0_3 = (void *) (tk_eff_set(1, 0, (s32 *) tk_string_mv));
    if (temp_v0_3 != 0) {
        M2C_FIELD(temp_v0_3, s8 *, 0x20) = 2;
    }
    temp_v0_4 = (void *) (tk_eff_set(1, 0x22, (s32 *) tk_eff_mv_003300D0));
    if (temp_v0_4 != 0) {
        M2C_FIELD(temp_v0_4, s8 *, 0x20) = 4;
    }
    temp_v0_5 = (void *) (tk_eff_set(1, 0x1B, (s32 *) tk_cursor_mv));
    if (temp_v0_5 != 0) {
        M2C_FIELD(temp_v0_5, s8 *, 0x20) = 1;
    }
    for (var_s0 = 0; var_s0 < 2; var_s0++) {
        temp_v0_6 = (void *) (tk_eff_set(1, 0x39, (s32 *) tk_mask_mv_00));
        if (temp_v0_6 != 0) {
            M2C_FIELD(temp_v0_6, s8 *, 0x20) = var_s0;
        }
    }
    net_time_disp();
}

void tk_eff_mv_003300D0(void *arg0) {
    tk_eff_mv_jmp__123[M2C_FIELD(arg0, s8 *, 0x20)]();
}

void tk_eff_mv_00(void) {

}

extern u8 Tr_matching_chat;
/* layout UNVERIFIED: offsets from tk_eff_mv_01/02 accesses only */
typedef struct { s8 u0[2]; s8 disp; s8 u3; s8 r0; s8 u5[0x23]; s32 f28; s32 u2c; s32 f30; s32 f34; s32 u38[4]; s32 f48; s32 f4c; s32 f50; } TKEFF_UNK;
void tk_eff_mv_01(TKEFF_UNK *wk) {
    switch (wk->r0) {
    case 0:
        wk->r0 = 1;
        wk->disp = 1;
        wk->f28 |= 0x10;
        wk->f48 = 0x3F800000;
        wk->f4c = 0x3F800000;
        wk->f50 = 0x3F800000;
        wk->f30 = 0;
        wk->f34 = 0;
    case 1:
        if (Tr_matching_chat == 0) {
            wk->disp = 1;
        } else {
            wk->disp = 0;
        }
    case 2:
    case 3:
        break;
    }
}

void tk_eff_mv_02(TKEFF_UNK *wk) {
    switch (wk->r0) {
    case 0:
        wk->r0 = 1;
        wk->disp = 1;
        wk->f28 = wk->f28 | 0x10;
        wk->f48 = 0x3F800000;
        wk->f4c = 0x3F800000;
        wk->f50 = 0x3F800000;
        wk->f30 = 0;
        wk->f34 = 0;
    case 1:
        if (Tr_matching_chat == 0) {
            wk->disp = 0;
        } else {
            wk->disp = 1;
        }
    case 2:
    case 3:
        break;
    }
}

void nfSetScale(f32, f32);
extern s32 sprintf(char *, const char *, ...);
void nfSetColor(s32);
void nfDisp(f32, f32, f32, void *);
typedef struct { u8 u0[2]; u8 num; u8 u3[0xB]; char name[0x12]; } TK_ENTRY_INFO;
extern u8 Tour_start_flag;
extern u8 Tournament_status;
extern u8 ENTRY_MAX;
extern u8 ENTRY_SUU;
extern TK_ENTRY_INFO EntryInfo[];
extern char *string_tbl[];
extern char anon_206_003E01F8[];
extern char anon_207_003E0208[];
extern char anon_208_003E0210[];
void tk_eff_release();
void nfSetSize(f32);
void tk_eff_mv_03(PLW *wk);
void tk_eff_mv_03(PLW *wk) {
    char buf[48];
    f32 y;
    u8 col;
    s32 n;
    s32 i;
    TK_ENTRY_INFO *e;

    wk->disp_on = 0;
    if (Tour_start_flag != 0) {
        tk_eff_release();
        return;
    }
    nfSetSize(0.95f);
    if (Tournament_status != 0) {
        if (Tr_matching_chat != 0) {
            y = 38.0f;
        } else {
            y = 287.5f;
        }
        if (ENTRY_SUU > ENTRY_MAX / 2) {
            col = 0x11;
        } else {
            col = 0x10;
        }
        nfSetColor(0x11);
        sprintf(buf, anon_206_003E01F8, ENTRY_MAX);
        nfDisp(500.0f, y, 1245.0f, buf);
        nfSetColor(col);
        sprintf(buf, anon_207_003E0208, ENTRY_SUU);
        nfDisp(500.0f, y, 1245.0f, buf);
        if (Tr_matching_chat == 0) {
            nfSetScale(1.0f, 1.0f);
            nfSetColor(1);
            e = EntryInfo;
            for (i = 0; i < 8; i++, e++) {
                n = e->num;
                if (n != 0) {
                    sprintf(buf, anon_208_003E0210, (u8)n, e->name);
                    nfDisp(370.0f, 84.0f + 25.5f * i, 1245.0f, buf);
                }
            }
        }
    } else {
        nfSetColor(1);
        nfSetScale(1.0f, 1.0f);
        y = 135.0f;
        nfDisp(428.0f, y, 1245.0f, string_tbl[1]);
        y = 165.0f;
        nfDisp(440.0f, y, 1245.0f, string_tbl[2]);
        y = 195.0f;
        nfDisp(405.0f, y, 1245.0f, string_tbl[3]);
    }
}

extern s8 Tour_exit_flag;
void tk_eff_mv_04(PLW *arg0);
void tk_eff_mv_04(PLW *arg0) {
    struct { s8 p[0x28]; s32 v; } *fa_arg0_28;
    struct { s8 p[0x30]; s32 v; } *fa_arg0_30;
    struct { s8 p[0x34]; s32 v; } *fa_arg0_34;
    struct { s8 p[0x48]; s32 v; } *fa_arg0_48;
    struct { s8 p[0x4c]; s32 v; } *fa_arg0_4C;
    struct { s8 p[0x50]; s32 v; } *fa_arg0_50;
    struct { s8 p[0x2]; s8 v; } *fa_arg0_2;
    struct { s8 p[0x4]; s8 v; } *fa_arg0_4;
    s8 temp_a1;

    fa_arg0_4 = (void *)arg0;
    fa_arg0_2 = (void *)arg0;
    fa_arg0_50 = (void *)arg0;
    fa_arg0_4C = (void *)arg0;
    fa_arg0_48 = (void *)arg0;
    fa_arg0_34 = (void *)arg0;
    fa_arg0_30 = (void *)arg0;
    fa_arg0_28 = (void *)arg0;
    temp_a1 = fa_arg0_4->v;
    switch (temp_a1) {                              /* irregular */
    case 0:
        fa_arg0_4->v = 1;
        fa_arg0_2->v = 1;
        fa_arg0_28->v = (s32) (fa_arg0_28->v | 0x10);
        fa_arg0_48->v = 0x3F800000;
        fa_arg0_4C->v = 0x3F800000;
        fa_arg0_50->v = 0x3F800000;
        fa_arg0_30->v = 0;
        fa_arg0_34->v = 0;
    case 1:
        if ((u8) Tour_exit_flag == 0) {
            fa_arg0_2->v = 0;
            break;
        }
        fa_arg0_2->v = 1;
    case 2:
    case 3:
        break;
    }
}

extern void (*tk_cursor_mv_jmp__241[2])();
static void tk_cursor_mv();
static void tk_cursor_mv(void *arg0) {
    tk_cursor_mv_jmp__241[M2C_FIELD(arg0, s8 *, 0x20)]();
}

extern u8 COM_R_No_1;
extern u8 COM_R_No_2;
extern s8 Cursor_ptr;
extern s8 Shot_ptr;
extern f32 cur00_pos__246[];
void tk_cursor_mv_00(PLW *wk);
void tk_cursor_mv_00(PLW *wk) {
    switch (wk->routine_0) {
    case 0:
        wk->routine_0 = 1;
        wk->disp_on = 1;
        wk->disp_flags |= 0x410;
        wk->scale_x = 1.0f;
        wk->scale_y = 1.0f;
        wk->scale_z = 1.0f;
        netInit_Cursor(wk);
        /* fallthrough */
    case 1:
        if (COM_R_No_1 == 0x11) {
            if (COM_R_No_2 < 4) {
                wk->disp_on = 0;
            } else {
                goto block_10;
            }
        } else {
block_10:
            wk->disp_on = 1;
        }
        tk_bright_sub(wk);
        M2C_FIELD(wk, f32 *, 0x30) = cur00_pos__246[Cursor_ptr * 3];
        M2C_FIELD(wk, f32 *, 0x34) = cur00_pos__246[Cursor_ptr * 3 + 1];
        wk->scale_x = cur00_pos__246[Cursor_ptr * 3 + 2];
        if (Shot_ptr != 0) {
            wk->routine_0 = 2;
            netInit_Cursor(wk);
        }
        break;
    case 2:
    case 3:
        tk_kettei_sub(wk);
        if (Shot_ptr == 0) {
            wk->routine_0 = 1;
            netInit_Cursor(wk);
        }
        break;
    }
}

extern f32 cursor_pos__266[];
void tk_cursor_mv_01(PLW *wk);
void tk_cursor_mv_01(PLW *wk) {
    switch (wk->routine_0) {
    case 0:
        wk->routine_0 = 1;
        wk->disp_on = 1;
        wk->disp_flags |= 0x410;
        wk->scale_x = 1.0f;
        wk->scale_y = 1.0f;
        wk->scale_z = 1.0f;
        netInit_Cursor(wk);
        /* fallthrough */
    case 1:
        if (COM_R_No_1 == 0x12) {
            if (COM_R_No_2 < 4) {
                wk->disp_on = 0;
            } else {
                goto block_10;
            }
        } else {
block_10:
            wk->disp_on = 1;
        }
        tk_bright_sub(wk);
        M2C_FIELD(wk, f32 *, 0x30) = cursor_pos__266[Cursor_ptr * 3];
        M2C_FIELD(wk, f32 *, 0x34) = cursor_pos__266[Cursor_ptr * 3 + 1];
        wk->scale_x = cursor_pos__266[Cursor_ptr * 3 + 2];
        if (Shot_ptr != 0) {
            wk->routine_0 = 2;
            netInit_Cursor(wk);
        }
        break;
    case 2:
    case 3:
        tk_kettei_sub(wk);
        if (Shot_ptr == 0) {
            wk->routine_0 = 1;
            netInit_Cursor(wk);
        }
        break;
    }
}

extern void (*tk_string_mv_jmp__286[])();
static void tk_string_mv();
static void tk_string_mv(void *arg0) {
    tk_string_mv_jmp__286[M2C_FIELD(arg0, s8 *, 0x20)]();
}

void nwDispStr_Html(f32, f32, void *, f32);
extern u8 TOURNAMENT_INFOMATION[];
extern u16 PLAZA_JOIN[];
extern u8 ENTRY_SUU;
extern u8 ENTRY_MAX;
extern u8 anon_298_003E0280[];
extern u8 anon_299_003E0290[];
extern u8 anon_300_003E02C0[];
extern u8 anon_301_003E02C8[];
extern u8 anon_302_003E02E0[];
extern u8 anon_303_003E0308[];
void tk_string_mv_00(void *arg0);
void tk_string_mv_00(void *arg0) {
    void nwDispStr_Html(f32, f32, u8 *, f32);
    char buf[0x70];
    f32 x = 44.0f;
    f32 y = 254.0f;

    M2C_FIELD(arg0, s8 *, 2) = 0;
    nfSetScale(1.0f, 1.0f);
    nfSetColor(0);
    nwDispStr_Html(x, y, TOURNAMENT_INFOMATION, 1245.0f);
    nfSetScale(1.0f, 1.0f);
    nfSetColor(0);
    sprintf(buf, (char *)anon_298_003E0280, anon_299_003E0290, PLAZA_JOIN[0], anon_300_003E02C0);
    nfDisp(x, 327.0f, 1245.0f, buf);
    sprintf(buf, (char *)anon_301_003E02C8, anon_302_003E02E0, ENTRY_SUU, anon_303_003E0308, ENTRY_MAX, anon_300_003E02C0);
    nfDisp(x, 355.0f, 1245.0f, buf);
    nfSetScale(1.0f, 1.0f);
}

extern u8 TOURNAMENT_TITLE[];
extern u8 TOURNAMENT_GAME_RULE[];
void tk_string_mv_01(void *arg0);
void tk_string_mv_01(void *arg0) {
    f32 x = 48.0f;
    f32 scale = 1.0f;

    M2C_FIELD(arg0, s8 *, 2) = 0;
    nwDispStr_Html(22.0f, 37.0f, TOURNAMENT_TITLE, 1245.0f);
    nwDispStr_Html(x, 103.0f, TOURNAMENT_GAME_RULE, 1245.0f);
    nfSetScale(scale, scale);
}

extern void *DispEntryPtr;
extern u8 Tour_start_flag;
extern char anon_338_003E0310[];
void tk_string_mv_02(void *arg0);
void tk_string_mv_02(void *arg0) {
    void nwDispStr_Html(f32, f32, u8 *, f32);
    char buf[0x30];
    u8 i;
    s32 off;

    M2C_FIELD(arg0, s8 *, 2) = 0;
    nwDispStr_Html(22.0f, 37.0f, TOURNAMENT_TITLE, 1245.0f);
    if (Tour_start_flag != 0 && Tr_matching_chat == 0) {
        for (i = 0, off = 0; i < 8; i++, off += 0x20) {
            if (*(u8 *)((s32)DispEntryPtr + off + 5) != 0) {
                nfSetColor(0x10);
            } else {
                nfSetColor(1);
            }
            sprintf(buf, anon_338_003E0310, (u8 *)DispEntryPtr + off + 0xE);
            nfDisp(414.0f, 84.0f + 25.5f * i, 1245.0f, buf);
        }
    }
}

void Set_disp_tour_info();
void Set_disp_tour_info(void) {
    void *temp_v0;

    temp_v0 = (void *) (tk_eff_set(1, 0, (s32 *) tk_string_mv));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, s8 *, 0x20) = 0;
    }
}

extern u8 cursor_pos__393[];
static void tk_mask_mv_00(void *arg0);
static void tk_mask_mv_00(void *arg0) {
    s8 temp_a1;

    temp_a1 = M2C_FIELD(arg0, s8 *, 4);
    switch (temp_a1) {
    case 0:
        ((struct { s8 p[0x4]; s8 v; } *)arg0)->v = 1;
        ((struct { s8 p[0x2]; s8 v; } *)arg0)->v = 1;
        M2C_FIELD(arg0, s32 *, 0x28) = (s32)(M2C_FIELD(arg0, s32 *, 0x28) | 0x10);
        ((struct { s8 p[0x48]; s32 v; } *)arg0)->v = 0x3EA3D70A;
        ((struct { s8 p[0x4c]; s32 v; } *)arg0)->v = 0x3F800000;
        ((struct { s8 p[0x50]; s32 v; } *)arg0)->v = 0x3F800000;
        M2C_FIELD(arg0, f32 *, 0x30) =
            *(f32 *)(cursor_pos__393 + (M2C_FIELD(arg0, s8 *, 0x20) * 8));
        M2C_FIELD(arg0, f32 *, 0x34) =
            ((f32 *)(cursor_pos__393 + 4))[M2C_FIELD(arg0, s8 *, 0x20) * 2];
    case 1:
    case 2:
    case 3:
        break;
    }
}

typedef struct { u8 p[0x100]; f32 u; s32 v; } TUV;
void tournament_uv(TUV *w, f32 u, u8 c);
void tournament_uv(TUV *w, f32 u, u8 c) {
    u = (u < 0.0) ? -u : u;
    w->u = u;
    if (u >= 1.0) {
        w->u -= 1.0f;
    }
    w->v = 0;
}

extern u8 CurrentBlockType;
extern u8 change_current_tbl[];
extern void *DispEntryPtr;
extern f32 *win_tex_u_tbl[];
extern u8 tournament_char_tbl[8];
static void tk_tournament_mv(void *arg0);
static void tk_tournament_mv(void *arg0) {
    struct { s8 u0[2]; s8 disp; s8 u3; s8 state; s8 u5[0x17]; s16 lv; s8 u1e[2]; s8 idx; u8 kind; s8 u22[6]; s32 f28; } *wk = arg0;
    u8 kind;
    s8 idx;
    s32 v;
    f32 *tbl;

    if (((u8) Tr_matching_chat != 0) || (change_current_tbl[CurrentBlockType] != wk->kind)) {
        wk->disp = 0;
        return;
    }
    wk->disp = 1;
    switch (wk->state) {
    case 0:
        wk->state = 1;
        wk->f28 |= 0x4000;
        wk->lv = -1;
    case 1:
        if (wk->lv != *(u8 *)((wk->idx << 5) + (s32)DispEntryPtr + 4)) {
            wk->lv = *(u8 *)((wk->idx << 5) + (s32)DispEntryPtr + 4);
            kind = wk->kind;
            tbl = win_tex_u_tbl[kind];
            idx = wk->idx;
            v = *(u8 *)((idx << 5) + (s32)DispEntryPtr + 4);
            if (v > 3) {
                v = 3;
            }
            tournament_uv(arg0, tbl[v], idx + tournament_char_tbl[kind * 2]);
        }
        break;
    }
}

M2C_UNK tk_eff_change(void *, M2C_UNK);
extern f32 *tk_tor_num_tbl[];
static void tk_block_mv(void *arg0);
static void tk_block_mv(void *arg0) {
    struct { s8 u0[2]; s8 disp; s8 u3[0x1D]; s8 idx; u8 mode; s8 u22[0x12]; f32 f34; } *wk = arg0;
    s8 idx;
    u8 lv;
    f32 *tbl;
    u8 *dep;
    u8 *dep2;

    if ((u8) Tr_matching_chat != 0) {
        wk->disp = 0;
        return;
    }
    switch (wk->mode) {
    case 0:
        tbl = tk_tor_num_tbl[change_current_tbl[CurrentBlockType]];
        idx = wk->idx;
        if (idx < CurrentBlockType && (dep = DispEntryPtr, lv = dep[(idx << 5) + 1]) != 0) {
            if ((lv & 0xFF) > 0x10) {
                wk->disp = 0;
                return;
            }
            wk->f34 = tbl[idx];
            wk->disp = 1;
            tk_eff_change(arg0, (s16) (*(u8 *)((wk->idx << 5) + (s32)DispEntryPtr + 1) + 0x74));
            return;
        }
        wk->disp = 0;
        return;
    case 1:
        if (CurrentBlockType > wk->idx && (dep2 = DispEntryPtr, lv = dep2[(wk->idx << 5) + 1]) != 0) {
            if ((lv & 0xFF) > 0x10) {
                wk->disp = 0;
                return;
            }
            wk->disp = 1;
            tk_eff_change(arg0, (s16) (*(u8 *)((wk->idx << 5) + (s32)DispEntryPtr + 1) + 0x74));
            return;
        }
        wk->disp = 0;
        break;
    }
}

static void tk_number_mv(void *arg0);
static void tk_number_mv(void *arg0) {
    struct { s8 p[2]; s8 disp; s8 q[0x1D]; s8 idx; u8 type; s8 r[0x12]; f32 y; } *w = arg0;
    f32 *tbl;
    u8 v;

    if (Tr_matching_chat != 0) {
        w->disp = 0;
        return;
    }
    switch (w->type) {
    case 0:
        tbl = tk_tor_num_tbl[change_current_tbl[CurrentBlockType]];
        if (w->idx < CurrentBlockType) {
            {
                u8 (*p)[0x20] = DispEntryPtr;
                v = p[w->idx][2];
            }
            if (v != 0) {
                if ((v & 0xFF) > 8) {
                    w->disp = 0;
                    return;
                }
                w->disp = 1;
                w->y = tbl[w->idx];
                tk_eff_change(arg0, (s16) (*(u8 *)((w->idx << 5) + (s32)DispEntryPtr + 2) + 0x6B));
                return;
            }
        }
        w->disp = 0;
        return;
    case 1:
        if (CurrentBlockType > w->idx) {
            {
                u8 (*p)[0x20] = DispEntryPtr;
                v = p[w->idx][2];
            }
            if (v != 0) {
                if ((v & 0xFF) > 8) {
                    w->disp = 0;
                    return;
                }
                w->disp = 1;
                tk_eff_change(arg0, (s16) (*(u8 *)((w->idx << 5) + (s32)DispEntryPtr + 2) + 0x6B));
                return;
            }
        }
        w->disp = 0;
        return;
    }
}

extern u8 Tr_matching_chat;
extern u8 CurrentBlockType;
extern u8 change_current_tbl[];

static void tk_dummy_mv(void *arg0) {
    if (((u8) Tr_matching_chat != 0) || (*(change_current_tbl + CurrentBlockType) != M2C_FIELD(arg0, u8 *, 0x21))) {
        M2C_FIELD(arg0, s8 *, 2) = 0;
        return;
    }
    M2C_FIELD(arg0, s8 *, 2) = 1;
}

s32 GetMaxLevel();
extern u8 DispBlockLevel;
static void tk_medal_mv(void *arg0);
static void tk_medal_mv(void *arg0) {
    s64 var_a0;
    u8 temp_s1;

    if ((u8) Tr_matching_chat != 0) {
        ((struct { s8 p[0x2]; s8 v; } *)arg0)->v = 0;
        return;
    }
    ((struct { s8 p[0x2]; s8 v; } *)arg0)->v = 1;
    temp_s1 = DispBlockLevel;
    if (temp_s1 != (GetMaxLevel() & 0xFF)) {
        var_a0 = 0x85;
    } else {
        if (temp_s1 == 3) {
            var_a0 = 0x8D;
        } else {
            var_a0 = 0x86;
        }
    }
    if (M2C_FIELD(arg0, s8 *, 2) != 0) {
        tk_eff_change(arg0, (s16) var_a0);
    }
}

extern u8 DispBlockLevel;
extern u8 Tr_matching_chat;
static void tk_tor_plate_mv();
static void tk_tor_plate_mv(void *arg0) {
    u8 temp_s0;

    if (Tr_matching_chat != 0) {
        M2C_FIELD(arg0, s8 *, 2) = 0;
        return;
    }
    M2C_FIELD(arg0, s8 *, 2) = 1;
    temp_s0 = DispBlockLevel;
    if (temp_s0 == (GetMaxLevel() & 0xFF)) {
        if (temp_s0 != 1) {
            tk_eff_change(arg0, 0x8C);
            return;
        }
        goto block_6;
    }
block_6:
    tk_eff_change(arg0, 0x74);
}

static void tk_tor_honsen_mv(void *arg0);
static void tk_tor_honsen_mv(void *arg0) {
    struct { s8 p[0x2]; s8 v; } *fa_arg0_2;
    s32 var_s0;

    fa_arg0_2 = (void *)arg0;
    if ((u8) Tr_matching_chat != 0) {
        fa_arg0_2->v = 0;
        return;
    }
    fa_arg0_2->v = 1;
    if ((GetMaxLevel() & 0xFF) == 3) {
        if (DispBlockLevel == 1) {
            var_s0 = 0x88;
        } else if (DispBlockLevel == 2) {
            var_s0 = 0x89;
        } else {
            fa_arg0_2->v = 0;
        }
    } else if (DispBlockLevel == 1) {
        var_s0 = 0x89;
    } else {
        fa_arg0_2->v = 0;
    }
    if (fa_arg0_2->v != 0) {
        tk_eff_change(arg0, (s16) var_s0);
    }
}

extern u8 DispBlockNumber;
static void tk_tor_number_mv(PLW *arg0);
static void tk_tor_number_mv(PLW *arg0) {
    s32 var_s0;

    if ((u8) Tr_matching_chat != 0) {
        arg0->disp_on = 0;
        return;
    }
    arg0->disp_on = 1;
    if ((GetMaxLevel() & 0xFF) == 3) {
        switch (DispBlockLevel) {
        case 1:
            if (DispBlockNumber > 0x10) {
                arg0->disp_on = 0;
            } else {
                var_s0 = DispBlockNumber + 0x74;
            }
            break;
        case 2:
            if (DispBlockNumber == 1) {
                var_s0 = 0x8A;
            } else {
                var_s0 = 0x8B;
            }
            break;
        default:
            arg0->disp_on = 0;
            break;
        }
    } else if (DispBlockLevel == 1) {
        if (DispBlockNumber > 0x10) {
            arg0->disp_on = 0;
        } else {
            var_s0 = DispBlockNumber + 0x74;
        }
    } else {
        arg0->disp_on = 0;
    }
    if (arg0->disp_on != 0) {
        tk_eff_change(arg0, (s16) var_s0);
    }
}

extern u8 MyEntryInfo[];
extern void *DispEntryPtr;
extern u8 my_name_cursor_tbl[];
extern f32 tr_pos[2];
static void tk_tor_waku_mv(void *arg0);
static void tk_tor_waku_mv(void *arg0) {
    s32 i;
    u8 *entry;
    f32 *p = (f32 *)arg0;

    p[12] = tr_pos[0];
    p[13] = tr_pos[1];
    if (((u8) Tr_matching_chat != 0) || (MyEntryInfo[1] == 0) || (MyEntryInfo[2] == 0)) {
        *((s8 *)arg0 + 2) = 0;
        return;
    }
    entry = (u8 *)DispEntryPtr;
    for (i = 0; i < (s32) (u8) CurrentBlockType; i++) {
        if ((MyEntryInfo[1] == entry[1]) && (MyEntryInfo[2] == entry[2])) {
            *((s8 *)arg0 + 2) = 1;
            *(f32 *)((u32)arg0 + 0x34) = *(f32 *)((u8 *)my_name_cursor_tbl + (u32)i * 4);
            return;
        }
        entry += 0x20;
    }
    *((s8 *)arg0 + 2) = 0;
}

static void tk_lose_mv(void *arg0);
static void tk_lose_mv(void *arg0) {
    struct { s8 p[2]; s8 disp; s8 q[0x1D]; s8 idx; u8 type; s8 r[0x12]; f32 y; } *w = arg0;
    u8 (*p)[0x20];

    if (Tr_matching_chat != 0) {
        w->disp = 0;
        return;
    }
    if (CurrentBlockType > w->idx && (p = DispEntryPtr, p[w->idx][5] != 0)) {
        w->disp = 1;
        w->y = tk_tor_num_tbl[change_current_tbl[CurrentBlockType]][w->idx];
        return;
    }
    w->disp = 0;
}

static void tk_tournament_mv(void *arg0);
static void tk_block_mv(void *arg0);
static void tk_number_mv(void *arg0);
static void tk_lose_mv(void *arg0);
extern u8 tk_tor_ent_tbl[];
extern u8 tournament_char_tbl[8];
void set_tournament(void);
void set_tournament(void) {
    s32 i;
    u8 *e;

    for (i = 0; i < 8; i++) {
    e = tk_eff_set(1, (s16) (tournament_char_tbl[0] + i), (s32 *) tk_tournament_mv);
        if (e != 0) {
            M2C_FIELD(e, s8 *, 0x20) = i;
            M2C_FIELD(e, s8 *, 0x21) = 0;
            M2C_FIELD(e, s8 *, 0x2) = 0;
        }
    e = tk_eff_set(1, 0x75, (s32 *) tk_block_mv);
        if (e != 0) {
            M2C_FIELD(e, s8 *, 0x20) = i;
            M2C_FIELD(e, s8 *, 0x2) = 0;
            M2C_FIELD(e, s8 *, 0x21) = 0;
            M2C_FIELD(e, s32 *, 0x30) = 0xC3880000;
        }
    e = tk_eff_set(1, 0x6C, (s32 *) tk_number_mv);
        if (e != 0) {
            M2C_FIELD(e, s8 *, 0x20) = i;
            M2C_FIELD(e, s8 *, 0x2) = 0;
            M2C_FIELD(e, s8 *, 0x21) = 0;
            M2C_FIELD(e, s32 *, 0x30) = 0xC3720000;
        }
    e = tk_eff_set(1, 0x75, (s32 *) tk_block_mv);
        if (e != 0) {
            M2C_FIELD(e, s8 *, 0x20) = i;
            M2C_FIELD(e, s8 *, 0x2) = 0;
            M2C_FIELD(e, s8 *, 0x21) = 1;
            M2C_FIELD(e, s32 *, 0x28) = M2C_FIELD(e, s32 *, 0x28) | 0x10;
            M2C_FIELD(e, f32 *, 0x34) = ((f32 *) tk_tor_ent_tbl)[M2C_FIELD(e, s8 *, 0x20)];
            M2C_FIELD(e, s32 *, 0x30) = 0x42700000;
            M2C_FIELD(e, s32 *, 0x4C) = 0x3F0CCCCD;
            M2C_FIELD(e, s32 *, 0x48) = 0x3F0CCCCD;
            M2C_FIELD(e, s32 *, 0x50) = 0x3F800000;
        }
    e = tk_eff_set(1, 0x6C, (s32 *) tk_number_mv);
        if (e != 0) {
            M2C_FIELD(e, s8 *, 0x20) = i;
            M2C_FIELD(e, s8 *, 0x2) = 0;
            M2C_FIELD(e, s8 *, 0x21) = 1;
            M2C_FIELD(e, s32 *, 0x28) = M2C_FIELD(e, s32 *, 0x28) | 0x10;
            M2C_FIELD(e, f32 *, 0x34) = ((f32 *) tk_tor_ent_tbl)[M2C_FIELD(e, s8 *, 0x20)];
            M2C_FIELD(e, s32 *, 0x30) = 0x42A00000;
            M2C_FIELD(e, s32 *, 0x4C) = 0x3F0CCCCD;
            M2C_FIELD(e, s32 *, 0x48) = 0x3F0CCCCD;
            M2C_FIELD(e, s32 *, 0x50) = 0x3F800000;
        }
    e = tk_eff_set(1, 0x42, (s32 *) tk_lose_mv);
        if (e != 0) {
            M2C_FIELD(e, s8 *, 0x20) = i;
            M2C_FIELD(e, s32 *, 0x30) = 0xC37F0000;
            M2C_FIELD(e, s8 *, 0x2) = 0;
        }
    }
    e = tk_eff_set(1, tournament_char_tbl[1], (s32 *) tk_dummy_mv);
    M2C_FIELD(e, s8 *, 0x21) = 0;
    M2C_FIELD(e, s8 *, 0x2) = 0;
    for (i = 0; i < 4; i++) {
    e = tk_eff_set(1, (s16) (tournament_char_tbl[2] + i), (s32 *) tk_tournament_mv);
        if (e != 0) {
            M2C_FIELD(e, s8 *, 0x20) = i;
            M2C_FIELD(e, s8 *, 0x21) = 1;
            M2C_FIELD(e, s8 *, 0x2) = 0;
        }
    }
    e = tk_eff_set(1, tournament_char_tbl[3], (s32 *) tk_dummy_mv);
    M2C_FIELD(e, s8 *, 0x21) = 1;
    M2C_FIELD(e, s8 *, 0x2) = 0;
    for (i = 0; i < 2; i++) {
    e = tk_eff_set(1, (s16) (tournament_char_tbl[4] + i), (s32 *) tk_tournament_mv);
        if (e != 0) {
            M2C_FIELD(e, s8 *, 0x20) = i;
            M2C_FIELD(e, s8 *, 0x21) = 2;
            M2C_FIELD(e, s8 *, 0x2) = 0;
        }
    }
    e = tk_eff_set(1, tournament_char_tbl[5], (s32 *) tk_dummy_mv);
    M2C_FIELD(e, s8 *, 0x2) = 0;
    M2C_FIELD(e, s8 *, 0x21) = 2;
    e = tk_eff_set(1, 0x85, (s32 *) tk_medal_mv);
    if (e != 0) {
        M2C_FIELD(e, s8 *, 0x2) = 0;
    }
    e = tk_eff_set(1, 0x74, (s32 *) tk_tor_plate_mv);
    if (e != 0) {
        M2C_FIELD(e, s8 *, 0x2) = 0;
        M2C_FIELD(e, s32 *, 0x30) = 0xC2A00000;
        M2C_FIELD(e, s32 *, 0x34) = 0x42F00000;
    }
    e = tk_eff_set(1, 0x89, (s32 *) tk_tor_honsen_mv);
    if (e != 0) {
        M2C_FIELD(e, s8 *, 0x2) = 0;
        M2C_FIELD(e, s32 *, 0x30) = 0xC2A00000;
        M2C_FIELD(e, s32 *, 0x34) = 0x42F00000;
    }
    e = tk_eff_set(1, 0x8A, (s32 *) tk_tor_number_mv);
    if (e != 0) {
        M2C_FIELD(e, s8 *, 0x2) = 0;
        M2C_FIELD(e, s32 *, 0x30) = 0xC2A00000;
        M2C_FIELD(e, s32 *, 0x34) = 0x42F00000;
    }
    e = tk_eff_set(1, 0x3A, (s32 *) tk_tor_waku_mv);
    if (e != 0) {
        M2C_FIELD(e, s8 *, 0x2) = 0;
        M2C_FIELD(e, s32 *, 0x30) = 0;
        M2C_FIELD(e, s32 *, 0x38) = 0x3F000000;
    }
}

extern s8 TASK_ACT_FLAG;
extern u16 rest_entry_time;
extern s8 kbd_act_flag;
extern char anon_713_003E0340[];
extern char anon_714_003E0360[];
extern s32 strlen(const char *);
static void rest_time_move(PLW *wk);
static void rest_time_move(PLW *wk) {
    char buf[32];
    s32 mins;
    s32 tens;
    u16 t;
    s32 n;
    s32 len;

    if (TASK_ACT_FLAG != 0 || rest_entry_time == 0 || kbd_act_flag != 0) {
        wk->disp_on = 0;
        return;
    }
    {
        wk->disp_on = 1;
        t = rest_entry_time;
        mins = t / 60;
        tens = (t - mins * 60) / 10;
        if (mins > 9999) {
            mins = 9999;
        }
        if (mins == 0) {
            sprintf((char *)buf, anon_713_003E0340);
        } else {
            sprintf((char *)buf, anon_714_003E0360, mins, tens * 10);
        }
        n = 1;
        do {
            mins /= 10;
            if (mins <= 0) {
                break;
            }
            n++;
        } while (n < 4);
        len = strlen(buf);
        nfSetColor(0);
        nfDisp(350.0f - 12.0f * len / 2.0f, 435.0f, 1139.0f, buf);
    }
}

static void rest_time_move(PLW *);
void set_rest_time(void) {
    void *temp_v0;

    temp_v0 = tk_eff_set(1, 0x2B, (void *)rest_time_move);
    M2C_FIELD(temp_v0, s32 *, 0x28) = (s32) (M2C_FIELD(temp_v0, s32 *, 0x28) | 0x10);
    M2C_FIELD(temp_v0, s32 *, 0x30) = 0x41E00000;
    M2C_FIELD(temp_v0, s32 *, 0x34) = 0xC34F0000;
    M2C_FIELD(temp_v0, s32 *, 0x48) = 0x4009999A;
    M2C_FIELD(temp_v0, s32 *, 0x50) = 0x3F800000;
    M2C_FIELD(temp_v0, s32 *, 0x4C) = 0x3F800000;
}
