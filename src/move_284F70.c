#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef struct { f32 x, y, z; } V3f;
extern void (*eff_move_tbl__58_003934F0[])();
void pl20_eff_move();
void pl20_eff_die();
s32 Push_work();
void pl20_eff_erase();

void pl20_eff_main(PLW *wk);
void pl20_eff_set(void *arg0, s8 arg1, s8 arg2);
void pl20_eff_set(void *arg0, s8 arg1, s8 arg2) {
    u8 *temp_a0;
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)pl20_eff_main;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg1;
        M2C_FIELD(temp_v0, s8 *, 0x21) = arg2;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x24) = (s8) M2C_FIELD(arg0, s8 *, 0x24);
        M2C_FIELD(temp_v0, s8 *, 0x8B) = -1;
        temp_a0 = M2C_FIELD(M2C_FIELD(arg0, void **, 0xA0), void **, 0x14);
        M2C_FIELD(temp_v0, void **, 0xBC) = (void *) (temp_a0 + M2C_FIELD(temp_a0, s32 *, 0xC));
    }
}

extern void (*eff_jmp_tbl__45[])();
void pl20_eff_main(PLW *wk) {
    struct v3 { f32 v[3]; };
    struct v4 { f32 v[4]; };
    PLW *temp_a2;
    PLW *temp_a3;
    s8 temp_a1;

    temp_a2 = wk->owner;
    temp_a1 = wk->char_id;
    temp_a3 = temp_a2->opp;
    if (temp_a1 != temp_a2->char_id) {
        Push_work(wk, temp_a1, temp_a2, temp_a3);
        return;
    }
    wk->scale_x = temp_a2->scale_x;
    wk->scale_y = temp_a2->scale_y;
    wk->scale_z = temp_a2->scale_z;
    *(struct v4 *)((u8 *)wk + 0x60) = *(struct v4 *)((u8 *)temp_a2 + 0x60);
    wk->disp_flags = temp_a2->disp_flags;
    if (M2C_FIELD(temp_a3, u8 *, 0x1A4) == 0) {
        eff_jmp_tbl__45[wk->routine_0](wk, temp_a1, temp_a2, temp_a3);
    }
}

void pl20_eff_init();
void pl20_eff_init(PLW *wk) {
    PLW *temp_a3;
    s16 temp_a2;

    temp_a3 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_a3->cd;
    temp_a2 = temp_a3->disp_prio;
    wk->disp_prio = temp_a2;
    wk->dir = 0;
    wk->disp_on = 1;
    wk->blend_src = 4;
    wk->blend_dst = 5;
    pl20_eff_move();
}

void pl20_eff_move(PLW *wk) {
    eff_move_tbl__58_003934F0[wk->unk_020]();
}

extern void (*type_0000_jp__63[])();
void type_0000_00285130();
void type_0000_00285130(PLW *wk) {
    type_0000_jp__63[wk->routine_1]();
}

s32 fptosi(f32);
s32 fptosi(f32);
void move_0000_00285150(PLW *wk);
void move_0000_00285150(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    wk->routine_1 += 1;
    wk->dir = temp_s0->dir;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    if (wk->dir != 0) {
        wk->pos_x = wk->pos_x - fptosi(-70.0f * temp_s0->scale_x);
    } else {
        wk->pos_x = wk->pos_x + fptosi(-70.0f * temp_s0->scale_x);
    }
    wk->pos_y = wk->pos_y + fptosi(87.0f * temp_s0->scale_y);
    wk->vel_x = 0x10000;
    wk->acc_x = 0;
    wk->vel_y = 0x10000;
    wk->acc_y = -0x4000;
    ef_char_set(wk, M2C_FIELD(wk, u8 **, 0xBC), 0);
}

void move_0001_00285240(PLW *wk);
void move_0001_00285240(PLW *wk) {
    PLW *temp_s0;
    s8 temp_a1;

    temp_a1 = wk->routine_2;
    temp_s0 = wk->owner;
    switch (temp_a1) {                              /* irregular */
    case 0:
        pl_rate_dir(wk);
        if (wk->pos_y <= temp_s0->ground_y) {
            wk->routine_2 += 1;
            wk->pos_y = temp_s0->ground_y;
            wk->timer = 0x10;
        }
        if (wk->frm_03 != 0) {
            return;
        }
        ef_char_move(wk);
        return;
    case 1:
        ef_char_move();
        break;
    }
}

extern void (*type_1000_jp__86[])();
void type_1000();
void type_1000(PLW *wk) {
    type_1000_jp__86[wk->routine_1]();
}

void move_1000(PLW *wk);
void move_1000(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    wk->routine_1 += 1;
    wk->dir = temp_s0->dir;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    if (wk->dir != 0) {
        wk->pos_x = wk->pos_x - fptosi(70.0f * temp_s0->scale_x);
    } else {
        wk->pos_x = wk->pos_x + fptosi(70.0f * temp_s0->scale_x);
    }
    wk->pos_y = wk->pos_y + fptosi(87.0f * temp_s0->scale_y);
    wk->vel_x = -0x10000;
    wk->acc_x = 0;
    wk->vel_y = 0x10000;
    wk->acc_y = -0x4000;
    ef_char_set(wk, M2C_FIELD(wk, u8 **, 0xBC), 1);
}

extern void (*type_2000_jp__98[])();
void type_2000();
void type_2000(PLW *wk) {
    type_2000_jp__98[wk->routine_1]();
}

extern s16 scroll_work[];
void move_2000();
void move_2000(PLW *wk) {
    PLW *temp_v1;
    s16 var_v0;

    temp_v1 = wk->owner;
    wk->routine_1 += 1;
    wk->dir = temp_v1->dir;
    wk->pos_x = scroll_work[0x3];
    wk->pos_y = temp_v1->pos_y;
    if (wk->dir != 0) {
        var_v0 = wk->pos_x + fptosi(8.0f * temp_v1->scale_x);
        wk->pos_x = var_v0;
    } else {
        var_v0 = wk->pos_x - fptosi(8.0f * temp_v1->scale_x);
        wk->pos_x = var_v0;
    }
    wk->unk_0A8[1] = 0x40;
    wk->unk_0A8[0] = 0x40;
    wk->unk_0A8[3] = 0x40;
    wk->unk_0A8[2] = 0x40;
    ef_char_set(wk, M2C_FIELD(wk, u8 **, 0xBC), 2);
}

void pl_rate_dir_x();
s32 screen_in_ck(PLW *);
void move_2001(PLW *wk);
void move_2001(PLW *wk) {
    PLW *owner = wk->owner;
    switch (wk->routine_2) {
    case 0:
        if (*(s8 *)((u8 *)owner + 0xB0) < 0) {
            s32 dx = owner->pos_x - wk->pos_x;
            if ((s16)(dx - (s16)(176.0f * owner->scale_x)) < 0x161) {
                wk->routine_2 += 1;
            }
        }
        break;
    case 1:
        wk->routine_2 += 1;
        wk->vel_x = 0xC0000;
        wk->acc_x = 0;
        ef_char_move(wk);
        break;
    case 2:
        pl_rate_dir_x();
        if (screen_in_ck(wk) == 0) {
            wk->routine_0 += 1;
        } else {
            ef_char_move(wk);
        }
        break;
    }
}

extern void (*type_3000_jp__125[])();
void type_3000();
void type_3000(PLW *wk) {
    type_3000_jp__125[wk->routine_1]();
}

void move_3000();
void move_3000(PLW *wk) {
    PLW *temp_v1;
    s16 var_v0;

    temp_v1 = wk->owner;
    wk->routine_1 += 1;
    wk->dir = temp_v1->dir;
    wk->pos_x = scroll_work[0x3];
    wk->pos_y = temp_v1->pos_y;
    if (wk->dir != 0) {
        var_v0 = wk->pos_x - fptosi(70.0f * temp_v1->scale_x);
        wk->pos_x = var_v0;
    } else {
        var_v0 = wk->pos_x + fptosi(70.0f * temp_v1->scale_x);
        wk->pos_x = var_v0;
    }
    wk->unk_0A8[1] = 0x40;
    wk->unk_0A8[0] = 0x40;
    wk->unk_0A8[3] = 0x40;
    wk->unk_0A8[2] = 0x40;
    ef_char_set(wk, M2C_FIELD(wk, u8 **, 0xBC), 3);
}

void move_3001(PLW *wk);
void move_3001(PLW *wk) {
    PLW *owner = wk->owner;
    switch (wk->routine_2) {
    case 0:
        if (*(s8 *)((u8 *)owner + 0xB0) < 0) {
            s32 dx = owner->pos_x - wk->pos_x;
            if ((s16)(dx - (s16)(112.0f * owner->scale_x)) < 0xE1) {
                wk->routine_2 += 1;
            }
        }
        ef_char_move(wk);
        break;
    case 1:
        if ((s8)wk->frm_flags < 0) {
            wk->routine_2 += 1;
            wk->timer = 0x20;
        }
        ef_char_move(wk);
        break;
    case 2:
        wk->timer -= 1;
        if (wk->timer < 0) {
            wk->routine_0 += 1;
        }
        break;
    }
}

extern void (*type_4000_jp__153[])();
void type_4000();
void type_4000(PLW *wk) {
    type_4000_jp__153[wk->routine_1]();
}

void move_4000();
void move_4000(PLW *wk) {
    PLW *temp_v1;

    temp_v1 = wk->owner;
    wk->routine_1 += 1;
    wk->dir = temp_v1->dir;
    wk->pos_x = temp_v1->pos_x;
    wk->pos_y = temp_v1->ground_y;
    if (wk->dir != 0) {
        wk->pos_x = wk->pos_x - fptosi(48.0f * temp_v1->scale_x);
    } else {
        wk->pos_x = wk->pos_x + fptosi(48.0f * temp_v1->scale_x);
    }
    wk->vel_y = 0;
    wk->acc_y = 0x3000;
    ef_char_set(wk, M2C_FIELD(wk, u8 **, 0xBC), 4);
}

M2C_UNK pl_rate_add_y();
void move_4001();
void move_4001(PLW *wk) {
    pl_rate_add_y();
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        return;
    }
    ef_char_move(wk);
}

extern void (*type_5000_jp__172[])();
void type_5000();
void type_5000(PLW *wk) {
    PLW *temp_s1;
    s8 var_v1;

    temp_s1 = wk->owner;
    type_5000_jp__172[wk->routine_1](wk);
    wk->obj_prio = temp_s1->obj_prio;
    if (wk->unk_0BC[4] != 4) {
        var_v1 = -1;
        wk->sort_prio = var_v1;
    } else {
        var_v1 = 1;
        wk->sort_prio = var_v1;
    }
}

void move_5000(PLW *wk);
void move_5000(PLW *wk) {
    PLW *temp_v1;
    u8 *temp_v1_2;

    temp_v1 = wk->owner;
    wk->routine_1 += 1;
    wk->dir = temp_v1->dir;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_v1->pos_fx_x;
    temp_v1_2 = temp_v1->cd->anim;
    ef_char_set(wk, &temp_v1_2[M2C_FIELD(temp_v1_2, s32 *, 0xC)], 4);
    wk->unk_0BC[4] = 0;
    wk->disp_on = 0;
}

void move_5001(PLW *wk);
void move_5001(PLW *wk) {
    PLW *temp_s0;
    s8 temp_a1;

    temp_s0 = wk->owner;
    temp_a1 = wk->routine_2;
    switch (temp_a1) {                              /* irregular */
    case 0:
        if (temp_s0->frm_02 != 0) {
            wk->routine_2 = temp_a1 + 1;
            wk->timer = 0x78;
            wk->disp_on = 1;
        case 1:
            ef_char_move(wk, temp_a1);
            if ((temp_s0->frm_02 >= 0) && (temp_s0->routine_2 == 8)) {
                wk->timer -= 1;
                if (wk->timer > 0) {
                    ef_char_move(wk);
                    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
                    wk->unk_0BC[4] = wk->frm_03;
                    break;
                }
            }
            wk->routine_0 += 1;
        } else {
            break;
        }
        break;
    }
}

extern void (*type_7000_jp__200[])();
void type_7000();
void type_7000(PLW *wk) {
    type_7000_jp__200[wk->routine_1]();
}

void move_7000(PLW *wk);
void move_7000(PLW *wk) {
    PLW *temp_v1;

    temp_v1 = wk->owner;
    wk->routine_1 += 1;
    wk->dir = temp_v1->dir;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_v1->pos_fx_x;
    wk->unk_0BC[4] = 0;
    wk->timer = 0;
    ef_char_set(wk, M2C_FIELD(wk, u8 **, 0xBC), 4);
}

void move_7001(PLW *wk);
void move_7001(PLW *wk) {
    PLW *temp_a3;
    s16 temp_s2;
    s16 temp_s2_2;
    s32 var_s0;

    temp_a3 = wk->owner;
    var_s0 = 0;
    if (temp_a3->vel_x < 0) {
        var_s0 = 1;
    } else if (temp_a3->routine_2 != 8) {
        var_s0 = 1;
    } else {
        if (temp_a3->dir != 0) {
            temp_s2 = temp_a3->pos_x;
            wk->pos_x = temp_s2 - (s16)(80.0f * temp_a3->scale_x);
        } else {
            temp_s2_2 = temp_a3->pos_x;
            wk->pos_x = temp_s2_2 + (s16)(80.0f * temp_a3->scale_x);
        }
        ef_char_move(wk);
        wk->timer += 1;
        wk->timer &= 1;
        wk->disp_on = (s8) M2C_FIELD(wk, s16 *, 0x1C);
    }
    if (var_s0 != 0) {
        wk->routine_0 += 1;
    }
}

void pl20_eff_die(PLW *wk) {
    wk->routine_0 += 1;
    wk->disp_on = 0;
}

void pl20_eff_erase(PLW *wk) {
    Push_work();
}
