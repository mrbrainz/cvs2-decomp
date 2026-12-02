#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef struct { f32 x, y, z; } V3f;
typedef struct { f32 a, b, c, d; } V4f;
extern void (*pls2c_ty00_tbl__54[])();
void type00_move_0028E5D0();
void pls2c_ers();
void pls2c_die();

static void pls2c_move(PLW *wk);

s32 pls2c_set(PLW *arg0, s32 arg1, s32 arg2) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, void (**)(PLW *), 0x10) = pls2c_move;
        M2C_FIELD(temp_v0, s8 *, 0x20) = (s8) arg1;
        M2C_FIELD(temp_v0, s8 *, 0x21) = (s8) arg2;
        M2C_FIELD(temp_v0, PLW **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) arg0->char_id;
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) arg0->slot;
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s16 *, 0xA6) = (s16) arg0->disp_prio;
        M2C_FIELD(temp_v0, s8 *, 0xA5) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x24) = (s8) arg0->obj_prio;
        M2C_FIELD(temp_v0, s8 *, 0x8B) = (s8) (arg0->sort_prio - 1);
        *(V3f *)((u8 *)temp_v0 + 0x3C) = *(V3f *)((u8 *)arg0 + 0x3C);
    }
    return (s32) temp_v0;
}

extern void (*pls2c_jmp_tbl__44[])();
static void pls2c_move(PLW *wk);
static void pls2c_move(PLW *wk) {
    s8 temp_a1;
    PLW *temp_a2;
    PLW *temp_v1;

    temp_v1 = wk->owner;
    temp_a1 = wk->char_id;
    temp_a2 = temp_v1->opp;
    if (temp_a1 != temp_v1->char_id) {
        Push_work(wk, temp_a1, temp_a2);
        return;
    }
    if ((u8)temp_a2->super_freeze == 0) {
        pls2c_jmp_tbl__44[wk->unk_020](wk, temp_a1, temp_a2);
    }
}

void type00_move_0028E5D0(PLW *wk) {
    pls2c_ty00_tbl__54[wk->routine_0]();
}

static void pls2c_char_set();
void type00_int_0028E5F0(PLW *wk);
void type00_int_0028E5F0(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->routine_1 = 0;
    wk->disp_on = 1;
    wk->unk_022 = 0;
    wk->cd = temp_s0->cd;
    pls2c_char_set(wk, 5);
    wk->disp_flags = temp_s0->disp_flags;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s0 + 0x60);
    wk->obj_prio = temp_s0->obj_prio;
    wk->sort_prio = temp_s0->sort_prio + 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->unk_0A5[0] = 1;
    wk->dir = temp_s0->dir;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_INVSRCALPHA;
}

void type00_mov_0028E700();
void type00_mov_0028E700(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        return;
    }
    ef_char_move();
    if (wk->frm_03 == 1) {
        wk->frm_03 = 0;
        pl_speech(temp_s0, 4);
    }
}

extern void (*pls2c_ty01_tbl__72[])();
void type01_move_0028E770();
void type01_move_0028E770(PLW *wk) {
    pls2c_ty01_tbl__72[wk->routine_0]();
}

void type01_int_0028E790(PLW *wk);
void type01_int_0028E790(PLW *wk) {
    PLW *temp_s0;
    s32 t;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->routine_1 = 0;
    wk->disp_on = 1;
    wk->unk_022 = 0;
    wk->cd = temp_s0->cd;
    pls2c_char_set(wk, 6);
    wk->disp_flags = temp_s0->disp_flags;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s0 + 0x60);
    wk->obj_prio = temp_s0->obj_prio;
    wk->sort_prio = temp_s0->sort_prio + 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->unk_0A5[0] = 1;
    wk->dir = temp_s0->dir;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    if (temp_s0->dir == 0) {
        t = (s32)(104.0f * temp_s0->scale_x);
        wk->pos_x = wk->pos_x + t;
        wk->vel_x = -0x40000;
    } else {
        t = (s32)(104.0f * temp_s0->scale_x);
        wk->pos_x = wk->pos_x - t;
        wk->vel_x = 0x40000;
    }
    t = (s32)(208.0f + temp_s0->scale_y);
    wk->pos_y = wk->pos_y + t;
    wk->acc_x = 0;
    wk->vel_y = -0x80000;
    wk->acc_y = 0;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_INVSRCALPHA;
}

void type01_mov_0028E930(PLW *wk);
void type01_mov_0028E930(PLW *wk) {
    PLW *temp_a2;

    temp_a2 = wk->owner;
    if (wk->routine_1 == 0) {
        wk->pos_fx_x += wk->vel_x;
        wk->pos_fx_y += wk->vel_y;
        if (temp_a2->ground_y > wk->pos_y) {
            wk->routine_1 += 1;
            wk->pos_y = temp_a2->ground_y;
            wk->pos_y_frac = 0;
            pls2c_char_set(wk, 7);
            return;
        }
        ef_char_move();
        return;
    }
    ef_char_move();
}

extern void (*pls2c_ty02_tbl__94[])();
void type02_move_0028E9D0();
void type02_move_0028E9D0(PLW *wk) {
    pls2c_ty02_tbl__94[wk->routine_0]();
}

void type02_int_0028E9F0(PLW *wk);
void type02_int_0028E9F0(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->routine_1 = 0;
    wk->disp_on = 0;
    wk->unk_022 = 0;
    wk->cd = temp_s0->cd;
    pls2c_char_set(wk, 0);
    wk->disp_flags = temp_s0->disp_flags;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s0 + 0x60);
    wk->obj_prio = temp_s0->obj_prio;
    wk->sort_prio = temp_s0->sort_prio + 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->unk_0A5[0] = 1;
    wk->dir = temp_s0->dir;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void type02_mov_0028EAF0();
void type02_mov_0028EAF0(PLW *wk) {
    PLW *temp_a2;
    s8 temp_a1;

    temp_a1 = wk->step;
    temp_a2 = wk->owner;
    if (temp_a1 == 0) {
        if (temp_a2->hit_flag != HIT_NONE) {
            wk->step = temp_a1 + 1;
            wk->disp_on = 1;
            return;
        }
        if (temp_a2->frm_02 != 0x11) {
            wk->routine_0 += 1;
            wk->disp_on = 0;
            goto block_7;
        }
    } else {
        ef_char_move(wk);
        if ((s8) wk->frm_flags < 0) {
            wk->routine_0 += 1;
            wk->disp_on = 0;
block_7:;
        }
    }
}

extern void (*pls2c_ty03_tbl__117[])();
void type03_move_0028EB90();
void type03_move_0028EB90(PLW *wk) {
    pls2c_ty03_tbl__117[wk->routine_0]();
}

typedef struct { f32 x, y, z; } V3f_2c;
typedef struct { f32 a, b, c, d; } V4f_2c;
void type03_int_0028EBB0(PLW *wk);
void type03_int_0028EBB0(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->routine_1 = 0;
    wk->disp_on = 1;
    wk->unk_022 = 0;
    wk->cd = temp_s0->cd;
    pls2c_char_set(wk, 4);
    wk->disp_flags = temp_s0->disp_flags;
    *(V3f_2c *)&wk->scale_x = *(V3f_2c *)&temp_s0->scale_x;
    *(V4f_2c *)&wk->alpha = *(V4f_2c *)&temp_s0->alpha;
    wk->obj_prio = temp_s0->obj_prio;
    wk->sort_prio = -1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->unk_0A5[0] = 1;
    wk->dir = temp_s0->dir;
    wk->vel_x = temp_s0->vel_x;
    wk->acc_x = temp_s0->acc_x;
    wk->vel_y = temp_s0->vel_y;
    wk->acc_y = temp_s0->acc_y;
    *(V3f_2c *)&wk->pos_fx_x = *(V3f_2c *)&temp_s0->pos_fx_x;
    wk->pos_x += (wk->dir == 0) ? -0x28 : 0x28;
    wk->pos_y -= 0x27;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_INVSRCALPHA;
}

void type03_mov_0028ED00(PLW *wk);
void type03_mov_0028ED00(PLW *wk) {
    PLW *temp_s1;
    s16 temp_v0;

    temp_s1 = wk->owner;
    if (wk->routine_1 == 0) {
        pl_rate_add();
        if (wk->pos_y <= temp_s1->ground_y) {
            wk->pos_y = temp_s1->ground_y;
            wk->pos_y_frac = 0;
            wk->routine_1 += 1;
            wk->frm_time = 1;
        }
    } else {
        wk->pos_fx_x += wk->vel_x;
        if (screen_lr_ck(wk) == 0) {
            wk->routine_0 += 1;
            wk->routine_1 = 0;
        }
    }
    ef_char_move(wk);
}

extern void (*pls2c_ty04_tbl__141[])();
void type04_move_0028EDB0();
void type04_move_0028EDB0(PLW *wk) {
    pls2c_ty04_tbl__141[wk->routine_0]();
}

void type04_int_0028EDD0(PLW *wk);
void type04_int_0028EDD0(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->routine_1 = 0;
    wk->disp_on = 0;
    wk->cd = temp_s0->cd;
    pls2c_char_set(wk, 8);
    wk->disp_flags = temp_s0->disp_flags;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s0 + 0x60);
    wk->obj_prio = temp_s0->obj_prio;
    wk->sort_prio = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->unk_0A5[0] = 1;
    wk->dir = temp_s0->dir;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

extern u8 type04_chr_tbl__151[];
extern s16 type04_pos_tbl__150[][2];
void type04_mov_0028EEB0(PLW *wk);
void type04_mov_0028EEB0(PLW *wk) {
    PLW *temp_a2;
    s8 temp_a1;
    s32 temp_a3;

    temp_a1 = wk->routine_1;
    temp_a2 = wk->owner;
    if (temp_a1 == 0) {
        if ((u8) temp_a2->unk_190[2] != 0) {
            wk->routine_1 = 0;
            return;
        }
        temp_a3 = (s8) temp_a2->frame->unk_0B[1];
        if (temp_a3 != 0) {
            wk->routine_1 = temp_a1 + 1;
            wk->disp_on = 1;
            *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_a2->pos_fx_x;
            wk->dir = temp_a2->dir;
            if (wk->dir == 0) {
                wk->pos_x += type04_pos_tbl__150[(s8) temp_a3][0];
            } else {
                wk->pos_x -= type04_pos_tbl__150[(s8) temp_a3][0];
            }
            wk->pos_y += type04_pos_tbl__150[(s8) temp_a3][1];
            pls2c_char_set(wk, type04_chr_tbl__151[(s8) temp_a3]);
        }
    } else {
        ef_char_move(wk);
        if ((s8) wk->frm_flags < 0) {
            wk->routine_1 = 0;
            wk->disp_on = 0;
        }
    }
}

extern void (*pls2c_ty05_tbl__169[])();
void type05_move_0028F000();
void type05_move_0028F000(PLW *wk) {
    pls2c_ty05_tbl__169[wk->routine_0]();
}

void type05_int_0028F020(PLW *wk);
void type05_int_0028F020(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->routine_1 = 0;
    wk->disp_on = 0;
    wk->cd = temp_s0->cd;
    pls2c_char_set(wk, 8);
    wk->disp_flags = temp_s0->disp_flags;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s0 + 0x60);
    wk->obj_prio = temp_s0->obj_prio;
    wk->sort_prio = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->unk_0A5[0] = 1;
    wk->dir = temp_s0->dir;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

extern s16 type05_pos_tbl__178[][2];
void type05_mov_0028F100(PLW *wk);
void type05_mov_0028F100(PLW *wk) {
    PLW *temp_a2;
    s8 temp_a1;
    s32 temp_a3;

    temp_a1 = wk->routine_1;
    temp_a2 = wk->owner->shell;
    if (temp_a1 == 0) {
        if (temp_a2->routine_0 >= 2) {
            wk->routine_0 += 1;
            wk->disp_on = 0;
            return;
        }
        temp_a3 = (s8) temp_a2->frame->unk_0B[1];
        if (temp_a3 != 0) {
            wk->routine_1 = temp_a1 + 1;
            wk->disp_on = 1;
            *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_a2->pos_fx_x;
            wk->dir = temp_a2->dir;
            if (wk->dir != 0) {
                wk->pos_x += type05_pos_tbl__178[(s8) temp_a3][0];
            } else {
                wk->pos_x = wk->pos_x - type05_pos_tbl__178[(s8) temp_a3][0];
            }
            wk->pos_y += type05_pos_tbl__178[(s8) temp_a3][1];
            pls2c_char_set(wk, 8);
        }
    } else {
        ef_char_move(wk);
        if ((s8) wk->frm_flags < 0) {
            wk->routine_1 = 0;
            wk->disp_on = 0;
        }
    }
}

void pls2c_die(PLW *wk) {
    wk->routine_0 += 1;
    pls2c_ers(wk);
}

void pls2c_ers(PLW *wk) {
    Push_work();
}

static void pls2c_char_set(PLW *arg0, s32 arg1) {
    u8 *temp_v1;

    temp_v1 = arg0->owner->cd->anim;
    ef_char_set(arg0, temp_v1 + M2C_FIELD(temp_v1, s32 *, 0xC), arg1);
}
