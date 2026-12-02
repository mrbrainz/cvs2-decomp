#include "common.h"
#include "plw.h"
#include "m2c.h"
static void tk_eff_mv_00331D70(void *arg0);
static void tk_eff_mv1_00331ED0(void *arg0);
static void tk_eff_mv3_00331FA0(PLW *arg0);

void tk_eff_dummy();
void *tk_eff_set(s32, s16, void *);
s32 Task_bar_ck(s32);
s32 tk_lever_ck(u8 *, s32, s32);
extern s16 info_char_tbl__52[];
extern u8 news_suu;
s32 nwSetMenu_Infomation(u8 *w);
s32 nwSetMenu_Infomation(u8 *w) {
    s32 i;
    s16 *p;
    u8 *e;
    u8 st;

    st = w[2];
    switch (st) {
    case 0:
        w[2] = st + 1;
        tk_bg_set(2);
        *(u8 **)((u8 *)tk_eff_set(1, 0x94, tk_eff_mv_00331D70) + 0x14) = w;
        tk_eff_set(1, 0xB4, tk_eff_dummy);
        p = info_char_tbl__52;
        for (i = 0; i < (s32)news_suu; i++) {
            e = tk_eff_set(1, *p, tk_eff_mv1_00331ED0);
            e[0x20] = i;
            p += 1;
            *(u8 **)(e + 0x14) = w;
        }
        e = tk_eff_set(1, 0x1A, tk_eff_mv3_00331FA0);
        e[0x20] = 0;
        *(u8 **)(e + 0x14) = w;
        net_time_disp();
        break;
    case 1:
        if (Task_bar_ck(2) != 0) {
            return -1;
        }
        if (tk_lever_ck((u8 *)(w + 8), (news_suu - 1) & 0xFF, 3) != 0) {
            w[2] = 2;
            w[3] = 0;
            break;
        }
        if (tk_sw_on_ck(0x20) != 0) {
            w[2] = 3;
            w[3] = 0;
            Sound_Heart_SYSTEM(0, 0x92);
            break;
        }
        if (tk_sw_on_ck(0x10) != 0) {
            Sound_Heart_SYSTEM(0, 0x93);
            return 0;
        }
        break;
    case 2:
        st = w[3];
        switch (st) {
        case 0:
            w[3] = st + 1;
            w[0xC] = 2;
            break;
        case 1:
            w[2] = 1;
            w[3] = 0;
            w[0xC] = 0;
            break;
        }
        break;
    case 3:
        st = w[3];
        switch (st) {
        case 0:
            w[3] = st + 1;
            *(s16 *)w = 0x10;
            w[0xC] = 1;
            break;
        case 1:
            *(s16 *)w = *(s16 *)w - 1;
            if (*(s16 *)w < 0) {
                return 0;
            }
            break;
        }
        break;
    }
    return -1;
}

void nfSetScale(f32, f32);
void nwDispStr_Html(f32, f32, f32, void *);
void nfDisp(f32, f32, f32, void *);
extern f32 info_pos[];
extern f32 news_pos__88[2];
extern u8 news_suu;
extern u8 news_tag_buffer[];
extern u8 news_text_buffer[];
static void tk_eff_mv_00331D70(void *arg0) {
    u8 *temp_s0;
    s32 var_s1;
    u8 *var_s2;
    f32 *var_s3;
    double w;
    double p;
    u8 len;

    temp_s0 = *(u8 **)((u8 *)arg0 + 0x14);
    nfSetColor(0);
    nfSetScale(0.7f, 0.7f);
    var_s2 = news_tag_buffer;
    var_s3 = info_pos;
    for (var_s1 = 0; var_s1 < (s32) news_suu; var_s1++) {
        len = strlen(var_s2);
        p = *var_s3;
        w = 8.39999999999999858 * (double)len;
        nfDisp((f32)(p - w / 2.0), 65.0f, 1245.0f, var_s2);
        var_s2 += 0x40;
        var_s3 += 1;
    }
    nwDispStr_Html(news_pos__88[0], news_pos__88[1], 1245.0f, news_text_buffer + temp_s0[8] * 0x300);
}

static void tk_eff_mv1_00331ED0(void *arg0) {
    struct { s8 p[0x28]; s32 v; } *fa_arg0_28;
    struct { s8 p[0x30]; s32 v; } *fa_arg0_30;
    struct { s8 p[0x34]; s32 v; } *fa_arg0_34;
    struct { s8 p[0x38]; s32 v; } *fa_arg0_38;
    struct { s8 p[0x60]; s32 v; } *fa_arg0_60;
    struct { s8 p[0x64]; s32 v; } *fa_arg0_64;
    struct { s8 p[0x68]; s32 v; } *fa_arg0_68;
    struct { s8 p[0x6c]; s32 v; } *fa_arg0_6C;
    struct { s8 p[0x4]; s8 v; } *fa_arg0_4;
    struct { s8 p[0x5]; s8 v; } *fa_arg0_5;
    s8 temp_a1;
    void *temp_a2;

    fa_arg0_5 = (void *)arg0;
    fa_arg0_4 = (void *)arg0;
    fa_arg0_6C = (void *)arg0;
    fa_arg0_68 = (void *)arg0;
    fa_arg0_64 = (void *)arg0;
    fa_arg0_60 = (void *)arg0;
    fa_arg0_38 = (void *)arg0;
    fa_arg0_34 = (void *)arg0;
    fa_arg0_30 = (void *)arg0;
    fa_arg0_28 = (void *)arg0;
    temp_a1 = fa_arg0_4->v;
    temp_a2 = M2C_FIELD(arg0, void **, 0x14);
    switch (temp_a1) {
    case 0:
        fa_arg0_4->v = (s8)(temp_a1 + 1);
        fa_arg0_30->v = 0;
        fa_arg0_34->v = 0;
        fa_arg0_28->v = 0x421;
        if (M2C_FIELD(arg0, s8 *, 0x20) == 0) {
            fa_arg0_38->v = 0;
        } else {
            fa_arg0_38->v = 0xBF000000;
        }
        /* fallthrough */
    case 1:
        if (M2C_FIELD(temp_a2, u8 *, 8) == M2C_FIELD(arg0, s8 *, 0x20)) {
            fa_arg0_38->v = 0;
            fa_arg0_28->v = 0x421;
            fa_arg0_68->v = 0x3E400000;
            fa_arg0_6C->v = 0;
            fa_arg0_64->v = 0x3F800000;
            fa_arg0_60->v = 0x3F800000;
            return;
        }
        fa_arg0_38->v = 0xBF000000;
        fa_arg0_5->v = 0;
        fa_arg0_64->v = 0x3F800000;
        fa_arg0_60->v = 0x3F800000;
        fa_arg0_6C->v = 0x3F800000;
        fa_arg0_68->v = 0x3F800000;
        fa_arg0_28->v = 1;
    case 2:
        break;
    }
}

extern f32 eff09_cursor_pos[];
void netInit_Cursor(PLW *);
void tk_bright_sub(PLW *);
void tk_kettei_sub(PLW *);
static void tk_eff_mv3_00331FA0(PLW *arg0) {
    u8 *temp_s1;

    temp_s1 = (u8 *)arg0->link;
    arg0->pos3d_x = eff09_cursor_pos[16];
    arg0->pos3d_y = eff09_cursor_pos[17];
    arg0->scale_x = eff09_cursor_pos[18];
    arg0->scale_y = eff09_cursor_pos[19];
    switch (arg0->routine_0) {
    case 0:
        arg0->routine_0 += 1;
        arg0->disp_flags |= 0x10;
        netInit_Cursor(arg0);
        /* fallthrough */
    case 1:
        if (temp_s1[0xC] != 0) {
            arg0->routine_0 += 1;
            netInit_Cursor(arg0);
            return;
        }
        tk_bright_sub(arg0);
        break;
    case 2:
        if (temp_s1[0xC] == 0) {
            arg0->routine_0 = 1;
            netInit_Cursor(arg0);
            return;
        }
        tk_kettei_sub(arg0);
        break;
    }
}
