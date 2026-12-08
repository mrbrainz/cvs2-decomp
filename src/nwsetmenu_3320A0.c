#include "common.h"
#include "plw.h"
#include "m2c.h"

void tk_eff_dummy();
s32 Task_bar_ck();
M2C_UNK tk_lever_ck4(void *, M2C_UNK, M2C_UNK, M2C_UNK *);
extern u8 download_suu;
extern M2C_UNK menu_sel_tbl__52;
static void tk_eff_mv3_003322A0(PLW *arg0);
s32 nwSetMenu_DataBase(void *arg0);
s32 nwSetMenu_DataBase(void *arg0) {
    u8 *w = arg0;
    u8 temp_v1;
    PLW *temp_v0;
    PLW *temp_v0_2;

    temp_v1 = *(u8 *)(w + 2);
    switch (temp_v1) {                              /* irregular */
    case 0:
        *(u8 *)(w + 2) = (u8) (temp_v1 + 1);
        tk_bg_set();
        tk_eff_set(1, 0x96, (s32 *) tk_eff_dummy);
        tk_eff_set(1, 0xB5, (s32 *) tk_eff_dummy);
        temp_v0 = (PLW *) tk_eff_set(1, 0x1A, (s32 *) tk_eff_mv3_003322A0);
        temp_v0->unk_020 = 0;
        temp_v0->link = arg0;
        if (download_suu == 0) {
            temp_v0_2 = (PLW *) tk_eff_set(1, 0x1C, (s32 *) tk_eff_dummy);
            temp_v0_2->disp_flags = (s32) (temp_v0_2->disp_flags | 0x10);
            temp_v0_2->pos3d_x_bits = 0xC0A00000;
            temp_v0_2->pos3d_y_bits = 0x42860000;
            temp_v0_2->pos3d_z_bits = 0x3F800000;
            temp_v0_2->scale_x_bits = 0x3FD9999A;
            temp_v0_2->scale_y_bits = 0x3F8CCCCD;
        }
        net_time_disp();
block_21:
        break;
    case 1:
        if (Task_bar_ck() == 0) {
            if (download_suu == 0) {
                tk_lever_ck4(w + 8, 3, 2, &menu_sel_tbl__52 + 1);
            } else {
                tk_lever_ck4(w + 8, 3, 2, &menu_sel_tbl__52);
            }
            if (tk_sw_on_ck(0x20) != 0) {
                w[2] += 1;
                *(s8 *)(w + 0xC) = 1;
                *(s16 *)(w + 0) = 0x10;
                Sound_Heart_SYSTEM(0, 0x92);
            } else if ((tk_sw_on_ck(0x10) != 0) && (*(u8 *)(w + 8) != 3)) {
                *(u8 *)(w + 8) = 3U;
                Sound_Heart_SYSTEM(0, 0x93);
            }
        }
        goto block_21;
    case 2:
        *(s16 *)(w + 0) = (s16) (*(s16 *)(w + 0) - 1);
        if (*(s16 *)(w + 0) < 0) {
            return *(u8 *)(w + 8);
        }
        goto block_21;
    }
    return -1;
}

extern f32 cursor_pos__115[];
void netInit_Cursor(PLW *);
void tk_bright_sub(PLW *);
void tk_kettei_sub(PLW *);
static void tk_eff_mv3_003322A0(PLW *arg0) {
    u8 *temp_s0;

    temp_s0 = (u8 *)arg0->link;
    switch (arg0->routine_1) {
    case 0:
        arg0->routine_1 += 1;
        *(s32 *)&arg0->pos3d_x = 0xC0A00000;
        netInit_Cursor(arg0);
        /* fallthrough */
    case 1:
    case 2:
        arg0->pos3d_y = cursor_pos__115[temp_s0[8]];
        if (temp_s0[0xC] != 0) {
            arg0->routine_1 = 3;
            netInit_Cursor(arg0);
            return;
        }
        tk_bright_sub(arg0);
        break;
    case 3:
        tk_kettei_sub(arg0);
        break;
    }
}
