#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/tk_331B20", nwSetMenu_Infomation);

INCLUDE_ASM("asm/nonmatchings/tk_331B20", tk_eff_mv_00331D70);

static void tk_eff_mv1_00331ED0(void *arg0);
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
static void tk_eff_mv3_00331FA0(PLW *arg0);
static void tk_eff_mv3_00331FA0(PLW *arg0) {
    u8 *temp_s1;

    temp_s1 = (u8 *)arg0->link;
    arg0->unk_030 = eff09_cursor_pos[16];
    arg0->unk_034 = eff09_cursor_pos[17];
    arg0->unk_048 = eff09_cursor_pos[18];
    arg0->unk_04C = eff09_cursor_pos[19];
    switch (arg0->unk_004) {
    case 0:
        arg0->unk_004 += 1;
        arg0->disp_flags |= 0x10;
        netInit_Cursor(arg0);
        /* fallthrough */
    case 1:
        if (temp_s1[0xC] != 0) {
            arg0->unk_004 += 1;
            netInit_Cursor(arg0);
            return;
        }
        tk_bright_sub(arg0);
        break;
    case 2:
        if (temp_s1[0xC] == 0) {
            arg0->unk_004 = 1;
            netInit_Cursor(arg0);
            return;
        }
        tk_kettei_sub(arg0);
        break;
    }
}
