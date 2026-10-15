#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/tk_32F5F0", Set_DispPrivateStatus);

INCLUDE_ASM("asm/nonmatchings/tk_32F5F0", tk_status_mv);

extern s8 Shot_ptr;
extern s8 dialog_act;
void tk_bright_sub(s32, s32);
void tk_kettei_sub(s32, s32);
extern s8 TASK_ACT_FLAG;
void tk_st_cur_mv();
void tk_st_cur_mv(void *arg0) {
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
