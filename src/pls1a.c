#include "common.h"
#include "plw.h"
void pls1a_ers();
void pls1a_die();

void free_set_0027FF30(s32, s32);
void pls1a_set();
void pls1a_set(s32 arg0, s32 arg1) {
    u32 temp_s2;

    temp_s2 = arg1 & 0xFF;
    switch (temp_s2) {
    case 0:
        free_set_0027FF30(arg0, 1);
        break;
    case 1:
        free_set_0027FF30(arg0, 2);
        break;
    case 2:
        free_set_0027FF30(arg0, 3);
        break;
    case 3:
        free_set_0027FF30(arg0, 4);
        break;
    case 5:
        free_set_0027FF30(arg0, 5);
        break;
    case 6:
        free_set_0027FF30(arg0, 6);
        break;
    case 7:
        free_set_0027FF30(arg0, 7);
        break;
    case 8:
        free_set_0027FF30(arg0, 8);
        break;
    }
    if ((s32) temp_s2 >= 0x2B) {
        free_set_0027FF30(arg0, arg1);
    }
}

#include "m2c.h"
M2C_UNK pls1a_move(void *, s32);

void free_set_0027FF30(s32 arg0, s32 arg1) {
    s32 temp_a1;
    void *temp_v0;

    if ((temp_v0 = (void *) (Pull_work(0, 0, 0))) != 0) {
        M2C_FIELD(temp_v0, M2C_UNK (**)(void *, s32), 0x10) = pls1a_move;
        M2C_FIELD(temp_v0, s32 *, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x20) = (s8) arg1;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x24) = 2;
    }
    temp_a1 = arg1 & 0xFF;
    if (temp_a1 == 5) {
        pls1a_move(temp_v0, temp_a1);
    }
}


INCLUDE_ASM("asm/nonmatchings/pls1a", pls1a_move);

s32 fptosi(f32);
void pls1a_mov(PLW *wk);
void pls1a_mov(PLW *wk) {
    PLW *temp_s0;
    s8 temp_v1;

    temp_s0 = wk->owner;
    if (wk->unk_020 == 5) {
        if (Sys->unk_13F[3] == 0) {
            if (screen_lr_ck(wk) == 0) {
                wk->unk_004 += 1;
                return;
            }
            if (temp_s0->unk_004 != 1) {
                if (temp_s0->unk_005 != 1) {
                    wk->unk_004 += 1;
                    wk->unk_002 = 0;
                }
            }
            ef_char_move(wk);
            if (wk->frm_03 != 0) {
                pl_rate_add(wk);
            }
        }
    } else {
        if (screen_lr_ck(wk) == 0) {
            wk->unk_004 += 1;
        } else {
            temp_v1 = wk->unk_020;
            switch (temp_v1) {                      /* irregular */
            case 3:
            case 6:
                wk->pos_y = wk->pos_y + fptosi(3.0f * temp_s0->unk_04C);
                if (((temp_s0->unk_004 != 1) && (temp_s0->unk_005 != 1)) || ((s8) wk->frm_flags < 0)) {
                    wk->unk_004 += 1;
                    wk->unk_002 = 0;
                }
                break;
            case 4:
                wk->pos_y = wk->pos_y + fptosi(4.0f * temp_s0->unk_04C);
                if (((temp_s0->unk_004 != 1) && (temp_s0->unk_005 != 1)) || ((s8) wk->frm_flags < 0)) {
                    wk->unk_004 += 1;
                    wk->unk_002 = 0;
                }
                break;
            default:
                wk->vel_x -= 1;
                if (wk->vel_x < 0x12) {
                    wk->unk_048 *= 0.8f;
                }
                if (wk->vel_x < 0x1C) {
                    wk->unk_04C *= 1.2f;
                }
                break;
            }
            if (((temp_s0->unk_004 != 1) && (temp_s0->unk_005 != 1)) || (wk->vel_x == 0)) {
                wk->unk_004 += 1;
                wk->unk_002 = 0;
            }
        }
        ef_char_move(wk);
    }
}

INCLUDE_ASM("asm/nonmatchings/pls1a", pls1a_int1);

INCLUDE_ASM("asm/nonmatchings/pls1a", pls1a_mov1);

INCLUDE_ASM("asm/nonmatchings/pls1a", pls1a_int);

void pls1a_die(PLW *wk) {
    wk->unk_004 += 1;
    pls1a_ers(wk);
}

void pls1a_ers(PLW *wk) {
    Push_work();
}
