#include "common.h"
#include "plw.h"
#include "m2c.h"

static void tk_st_cur_mv();
void tk_eff_dummy();
void tk_status_mv();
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

INCLUDE_ASM("asm/nonmatchings/tk_32F5F0", tk_status_mv);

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
