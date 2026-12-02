#include "common.h"
#include "plw.h"
#include "m2c.h"
void pl0c_eff_die();
s32 Push_work();
void pl0c_eff_erase();

s32 pl_jump_sub(s32, s32);
void type_0000(PLW *arg0);
void type_0000(PLW *arg0) {
    PLW *temp_s0;
    s8 temp_a1;

    temp_a1 = arg0->routine_1;
    temp_s0 = arg0->owner;
    switch (temp_a1) {                              /* irregular */
    case 0:
        arg0->routine_1 = temp_a1 + 1;
        arg0->disp_flags = 0;
        ef_char_set(arg0, M2C_FIELD(arg0, u8 **, 0xC0), 1);
        arg0->dir = temp_s0->dir;
        arg0->pos_x = temp_s0->pos_x;
        arg0->pos_y = temp_s0->ground_y;
        arg0->disp_on = 0;
        break;
    case 1:
        if ((Sys->unk_13F[3] == 0) && (temp_s0->frm_03 != 0)) {
            arg0->routine_1 = temp_a1 + 1;
            arg0->disp_on = 1;
            arg0->timer = 0x13;
            arg0->vel_x = 0x20000;
            arg0->acc_x = 0;
            arg0->vel_y = 0x60000;
            arg0->acc_y = -0x4000;
            if (arg0->dir != 0) {
                arg0->vel_x = -arg0->vel_x;
                break;
            }
        }
        break;
    case 2:
        arg0->timer -= 1;
        if (arg0->timer <= 0) {
            arg0->routine_1 += 1;
            arg0->timer = 0x20;
            arg0->alpha = 1.0f;
        }
        pl_jump_sub((s32) arg0, (s32) temp_a1);
        ef_char_move(arg0);
        break;
    case 3:
        arg0->disp_flags = 0x20;
        arg0->alpha -= 0.03125f;
        arg0->timer -= 1;
        if (arg0->timer <= 0) {
            arg0->routine_0 += 1;
            break;
        }
        pl_jump_sub((s32) arg0, (s32) temp_a1);
        ef_char_move(arg0);
        break;
    }
}

void pl0c_eff_die(PLW *wk) {
    wk->routine_0 += 1;
    wk->disp_on = 0;
}

void pl0c_eff_erase(PLW *wk) {
    Push_work();
}
