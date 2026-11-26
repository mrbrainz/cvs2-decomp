#include "common.h"
#include "plw.h"
#include "m2c.h"

static void tk_st_cur_mv();
void tk_eff_dummy();
static void tk_status_mv(void);
void tk_rank_set(s8 rank, f32 x, f32 y);
extern s8 USER_RANK;
void Set_DispPrivateStatus(void);
void Set_DispPrivateStatus(void) {
    tk_bg_set();
    tk_eff_set(1, 0x13, (s32 *) tk_status_mv);
    tk_eff_set(1, 0xA3, (s32 *) tk_eff_dummy);
    tk_eff_set(1, 0x1A, (s32 *) tk_st_cur_mv);
    tk_rank_set(USER_RANK, 200.0f, 45.0f);
    net_time_disp();
}

extern char USER_HANDLE[];
extern char USER_ID[8];
extern s32 USER_RANKING;
extern s32 USER_RANKING_TOTAL;
extern u16 USER_WIN;
extern u16 USER_LOSE;
extern u16 USER_DRAW;
extern u16 Today_Win;
extern u16 Today_Lose;
extern u16 Today_Draw;
extern u32 USER_MONEY;
extern char anon_106_003E0148[];
extern char anon_107_003E0150[];
extern char anon_108_003E0158[];
extern char anon_109_003E0160[];
extern char anon_110_003E0168[];
extern char anon_111_003E0178[];
extern char anon_112_003E0180[];
extern char anon_113_003E0188[];
extern char anon_114_003E0190[];
extern char anon_115_003E01A0[];
extern char anon_116_003E01A8[];
void nfSetColor(s32);
void nfDisp(char *, f32, f32, f32);
void han2zen(char *, char *);
s32 sprintf(char *, const char *, ...);
char *strcpy(char *, const char *);
u32 strlen(const char *);
static void tk_status_mv(void) {
    char buf2[0x20];
    char buf[0x20];
    u32 n;
    f32 y;

    nfSetColor(0x11);
    y = 115.0f;
    nfDisp(USER_HANDLE, (f32)(195 - (u16)strlen(USER_HANDLE) * 12 / 2), y, 1245.0f);
    nfSetColor(0x11);
    han2zen(USER_ID, buf2);
    nfDisp(buf2, 405.0f, y, 1245.0f);
    nfSetColor(0x10);
    sprintf(buf, anon_106_003E0148, USER_RANKING);
    nfDisp(buf, 55.0f, 198.0f, 1245.0f);
    nfSetColor(1);
    nfDisp(anon_107_003E0150, 175.0f, 198.0f, 1245.0f);
    sprintf(buf, anon_106_003E0148, USER_RANKING_TOTAL);
    nfDisp(buf, 223.0f, 198.0f, 1245.0f);
    nfDisp(anon_108_003E0158, 343.0f, 198.0f, 1245.0f);
    n = USER_DRAW + (USER_WIN + USER_LOSE);
    if (n < 100000) {
        sprintf(buf, anon_109_003E0160, n);
        han2zen(buf, buf2);
    } else {
        strcpy(buf2, anon_110_003E0168);
    }
    nfSetColor(0x10);
    nfDisp(buf2, 135.0f, 238.0f, 1245.0f);
    nfSetColor(1);
    nfDisp(anon_111_003E0178, 255.0f, 238.0f, 1245.0f);
    nfSetColor(0x10);
    sprintf(buf, anon_109_003E0160, USER_WIN);
    han2zen(buf, buf2);
    nfDisp(buf2, 288.0f, 238.0f, 1245.0f);
    nfSetColor(1);
    nfDisp(anon_112_003E0180, 408.0f, 238.0f, 1245.0f);
    n = USER_LOSE + USER_DRAW;
    if (n < 100000) {
        sprintf(buf, anon_109_003E0160, n);
        han2zen(buf, buf2);
    } else {
        strcpy(buf2, anon_110_003E0168);
    }
    nfSetColor(0x10);
    nfDisp(buf2, 441.0f, 238.0f, 1245.0f);
    nfSetColor(1);
    nfDisp(anon_113_003E0188, 561.0f, 238.0f, 1245.0f);
    if ((u32)(Today_Draw + (Today_Win + Today_Lose)) < 100000) {
        sprintf(buf, anon_109_003E0160, (u16)Today_Draw + ((u16)Today_Win + (u16)Today_Lose));
        han2zen(buf, buf2);
    } else {
        strcpy(buf2, anon_110_003E0168);
    }
    nfSetColor(0x10);
    nfDisp(buf2, 135.0f, 278.0f, 1245.0f);
    nfSetColor(1);
    nfDisp(anon_111_003E0178, 255.0f, 278.0f, 1245.0f);
    nfSetColor(0x10);
    sprintf(buf, anon_109_003E0160, Today_Win);
    han2zen(buf, buf2);
    nfDisp(buf2, 288.0f, 278.0f, 1245.0f);
    nfSetColor(1);
    nfDisp(anon_112_003E0180, 408.0f, 278.0f, 1245.0f);
    if ((u32)(Today_Lose + Today_Draw) < 100000) {
        sprintf(buf, anon_109_003E0160, (u16)Today_Lose + (u16)Today_Draw);
        han2zen(buf, buf2);
    } else {
        strcpy(buf2, anon_110_003E0168);
    }
    nfSetColor(0x10);
    nfDisp(buf2, 441.0f, 278.0f, 1245.0f);
    nfSetColor(1);
    nfDisp(anon_113_003E0188, 561.0f, 278.0f, 1245.0f);
    nfSetColor(1);
    if (USER_MONEY > 99999999) {
        strcpy(buf, anon_114_003E0190);
    } else {
        sprintf(buf, anon_115_003E01A0, (u64)USER_MONEY);
    }
    nfDisp(buf, 463.0f, 358.0f, 1245.0f);
    nfDisp(anon_116_003E01A8, 559.0f, 358.0f, 1245.0f);
}

extern s8 Shot_ptr;
extern s8 dialog_act;
void tk_bright_sub(s32, s32);
void tk_kettei_sub(s32, s32);
extern s8 TASK_ACT_FLAG;
static void tk_st_cur_mv();
static void tk_st_cur_mv(void *arg0) {
    struct { s8 p[0x30]; s32 v; } *fa_arg0_30;
    struct { s8 p[0x34]; s32 v; } *fa_arg0_34;
    struct { s8 p[0x4]; s8 v; } *fa_arg0_4;
    s8 temp_a1;

    fa_arg0_4 = (void *)arg0;
    fa_arg0_34 = (void *)arg0;
    fa_arg0_30 = (void *)arg0;
    temp_a1 = fa_arg0_4->v;
    switch (temp_a1) {                              /* irregular */
    case 0:
        fa_arg0_4->v = (s8) (temp_a1 + 1);
        fa_arg0_30->v = 0x430C0000;
        fa_arg0_34->v = 0xC33E0000;
        break;
    case 1:
        /* fallthrough */
    case 2:
        tk_bright_sub((s32) arg0, (s32) temp_a1);
        if ((Shot_ptr != 0) && (TASK_ACT_FLAG == 0) && (dialog_act == 0)) {
            fa_arg0_4->v = (s8) (fa_arg0_4->v + 1);
            netInit_Cursor(arg0);
            break;
        }
        break;
    case 3:
        tk_kettei_sub((s32) arg0, (s32) temp_a1);
        break;
    }
}
