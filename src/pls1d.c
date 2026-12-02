#include "common.h"
#include "plw.h"
#include "m2c.h"
static void pls1d_pos_set(PLW *wk);
typedef struct { f32 x, y, z; } V3f;
typedef struct { f32 a, b, c, d; } V4f;
extern void (*pls1d_mv0_jmp_tbl__75[])();
void pls1d_mov0();
void pls1d_ers();
void pls1d_mv0_03();
void pls1d_die();

void free_set_00282900(void *arg0, s8 arg1, s32 arg2, s8 arg3);
void pls1d_set();
void pls1d_set(PLW *arg0, s32 arg1) {
    s32 temp_v1;

    temp_v1 = arg1 & 0xFF;
    switch (temp_v1) {                              /* irregular */
    case 0:
        free_set_00282900((void *)((s32) arg0), 5, 0, 0);
        break;
    case 1:
        free_set_00282900((void *)((s32) arg0), 6, 1, 1);
        break;
    case 2:
        free_set_00282900((void *)((s32) arg0), 7, 2, 2);
        break;
    }
}


extern u8 free_mv_tbl__46[];

void free_set_00282900(void *arg0, s8 arg1, s32 arg2, s8 arg3) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, s32 *, 0x10) = (s32) (((s32 *)free_mv_tbl__46)[(arg2 & 0xFF)]);
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg1;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x21) = arg3;
    }
}

static void pls1d_int();
static void pls1d_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], (s32) wk->unk_020);
    wk->unk_054_bits = 0;
    wk->unk_058_bits = 0;
    pls1d_pos_set(wk);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = (s16) temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_INVSRCALPHA;
    wk->timer = (s16) M2C_FIELD(temp_s0, s16 *, 0x23C);
}

extern void (*pls1d_jmp_tbl__60[])();
void pls1d_move(PLW *wk);
void pls1d_move(PLW *wk) {
    PLW *temp_a2;
    PLW *temp_a3;
    s8 temp_a1;
    s32 temp_a1_2;

    temp_a2 = wk->owner;
    temp_a1 = wk->char_id;
    temp_a3 = temp_a2->opp;
    if (temp_a1 != temp_a2->char_id) {
        Push_work(wk);
        return;
    }
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_a2 + 0x60);
    wk->disp_flags = temp_a2->disp_flags;
    wk->scale_x = temp_a2->scale_x;
    wk->scale_y = temp_a2->scale_y;
    wk->scale_z = (f32) temp_a2->scale_z;
    temp_a1_2 = temp_a2->obj_prio;
    wk->obj_prio = temp_a1_2;
    wk->sort_prio = -1;
    if ((u8) temp_a3->unk_1A3[1] == 0) {
        pls1d_jmp_tbl__60[wk->routine_0](wk, temp_a1_2, temp_a2, temp_a3);
    }
}

void pls1d_int0();
void pls1d_int0(PLW *wk) {
    if (wk->owner->frm_02 != 0) {
        pls1d_int(wk);
    }
}

void pls1d_mov0(PLW *wk) {
    pls1d_mv0_jmp_tbl__75[wk->routine_1]();
}

void pls1d_mv0_00(PLW *wk);
void pls1d_mv0_00(PLW *wk) {
    ef_char_move();
    if (wk->frm_02 != 0) {
        wk->routine_1 += 1;
        wk->vel_x = (wk->dir != 0) ? 0x4400 : -0x4400;
        wk->acc_x = 0;
        wk->vel_y = -0x2C00;
        wk->acc_y = -0x580;
    }
}

M2C_UNK pl_rate_add();
void pls1d_mv0_01(PLW *wk);
void pls1d_mv0_01(PLW *wk) {
    PLW *temp_s0;
    s16 temp_v1;
    u8 *temp_v1_2;

    temp_s0 = wk->owner;
    ef_char_move();
    pl_rate_add(wk);
    if (wk->pos_y <= (temp_v1 = temp_s0->ground_y)) {
        wk->pos_y = temp_v1;
        wk->routine_1 += 1;
        temp_v1_2 = temp_s0->cd->anim;
        ef_char_set(wk, &temp_v1_2[M2C_FIELD(temp_v1_2, s32 *, 0xC)], 8);
    }
}

void pls1d_mv0_02();
void pls1d_mv0_02(PLW *wk) {
    ef_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->routine_1 += 1;
    }
}

void pls1d_mv0_03(PLW *wk) {

}

extern void (*pls1d_jmp_tbl1__107[])();
void pls1d_move1(PLW *wk);
void pls1d_move1(PLW *wk) {
    PLW *temp_a2;
    PLW *temp_a3;
    s32 temp_a1_2;
    s8 temp_a1;

    temp_a2 = wk->owner;
    temp_a1 = wk->char_id;
    temp_a3 = temp_a2->opp;
    if (temp_a1 != temp_a2->char_id) {
        Push_work(wk);
        return;
    }
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_a2 + 0x60);
    temp_a1_2 = temp_a2->disp_flags;
    wk->disp_flags = temp_a1_2;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_a2 + 0x48);
    wk->obj_prio = 2;
    wk->sort_prio = temp_a2->sort_prio - 1;
    if ((u8) temp_a3->unk_1A3[1] == 0) {
        pls1d_jmp_tbl1__107[wk->routine_0](wk, temp_a1_2, temp_a2, temp_a3);
    }
}

void pls1d_int1(PLW *wk) {
    PLW *temp_s1;

    temp_s1 = wk->owner;
    if (temp_s1->frm_02 != 0) {
        pls1d_int(wk);
        wk->vel_x = (temp_s1->dir != 0) ? -0x6C000 : 0x6C000;
        wk->acc_x = 0;
        wk->vel_y = 0x3C000;
        wk->acc_y = -0x3800;
    }
}

s32 screen_lr_ck(PLW *);
void pls1d_mov1();
void pls1d_mov1(PLW *wk) {
    pl_rate_add();
    if (screen_lr_ck(wk) == 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
    }
}

extern void (*pls1d_jmp_tbl2__131[])();
void pls1d_move2(PLW *wk);
void pls1d_move2(PLW *wk) {
    PLW *temp_a2;
    PLW *temp_s0;
    s8 temp_a1;
    s32 temp_a1_2;

    temp_s0 = wk->owner;
    temp_a1 = wk->char_id;
    temp_a2 = temp_s0->opp;
    if (temp_a1 != temp_s0->char_id) {
        Push_work(wk);
        return;
    }
    wk->disp_flags = temp_s0->disp_flags;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    temp_a1_2 = temp_s0->obj_prio;
    wk->obj_prio = temp_a1_2;
    wk->sort_prio = -1;
    if ((u8) temp_a2->unk_1A3[1] == 0) {
        pls1d_jmp_tbl2__131[wk->routine_0](wk);
    }
    if (wk->frm_03 != 0) {
        if (!(temp_s0->alpha < 0.7f)) {
            wk->alpha = 0.7f;
            return;
        }
        *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s0 + 0x60);
        return;
    }
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s0 + 0x60);
}

void pls1d_int2();
void pls1d_int2(PLW *wk) {
    if (wk->owner->frm_02 == 2) {
        pls1d_int(wk);
        wk->blend_src = BLEND_SRCALPHA;
        wk->blend_dst = BLEND_ONE;
    }
}

void pls1d_mov2();
void pls1d_mov2(PLW *wk) {
    pls1d_pos_set(wk);
    ef_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
    }
}

void pls1d_die(PLW *wk) {
    wk->routine_0 += 1;
    pls1d_ers(wk);
}

void pls1d_ers(PLW *wk) {
    Push_work();
}

extern struct { s16 x; s16 y; } pls1d_pos_tbl[];
static void pls1d_pos_set(PLW *wk) {
    PLW *mwk;
    s16 dx;

    mwk = wk->owner;
    wk->pos_x = mwk->pos_x;
    wk->pos_y = mwk->pos_y;
    dx = mwk->scale_x * pls1d_pos_tbl[(u8)wk->unk_021].x;
    wk->pos_y += (s16)(mwk->scale_y * pls1d_pos_tbl[(u8)wk->unk_021].y);
    if (mwk->dir == 0) {
        wk->pos_x += dx;
    } else {
        wk->pos_x -= dx;
    }
}
