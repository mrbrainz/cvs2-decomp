#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef struct { f32 x, y, z; } V3f;
extern void (*type00_mov_tbl__68[])();
void type00_mov();
void pls02_ers();
void pls02_die();

static void pls02_move(PLW *wk);
void pls02_set(void *arg0, s8 arg1, s8 arg2);
void pls02_set(void *arg0, s8 arg1, s8 arg2) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)pls02_move;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg1;
        M2C_FIELD(temp_v0, s8 *, 0x21) = arg2;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
    }
}

typedef struct { f32 x, y, z, w; } V4f;
extern void (*pls02_jmp_tbl__44[2])();
static void pls02_move(PLW *wk) {
    PLW *own;
    PLW *opp;

    own = wk->owner;
    opp = own->opp;
    if (wk->char_id != own->char_id) {
        Push_work();
        return;
    }
    wk->obj_prio = own->obj_prio;
    wk->sort_prio = own->sort_prio - 1;
    wk->disp_flags = own->disp_flags;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)own + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)own + 0x48);
    if (M2C_FIELD(opp, u8 *, 0x1A4) == 0) {
        pls02_jmp_tbl__44[wk->unk_020]();
    }
}

extern void (*pls02_jmp_tbl__53[])();
void type00_move();
void type00_move(PLW *wk) {
    pls02_jmp_tbl__53[wk->routine_0]();
}

M2C_UNK ef_char_set(PLW *, u8 *, M2C_UNK);
s32 fptosi(f32);
void type00_int(PLW *wk);
void type00_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_on = 1;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    if (wk->dir != 0) {
        wk->pos_x = wk->pos_x - fptosi(128.0f * wk->scale_x);
    } else {
        wk->pos_x = wk->pos_x + fptosi(128.0f * wk->scale_x);
    }
        wk->pos_y = wk->pos_y + fptosi(64.0f * wk->scale_y);
    wk->vel_x = -0x70000;
    wk->acc_x = 0x1000;
    wk->vel_y = 0x30000;
    wk->acc_y = -0x5000;
    if (wk->dir != 0) {
        wk->vel_x = -wk->vel_x;
        wk->acc_x = -wk->acc_x;
    }
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_INVSRCALPHA;
}

void type00_mov(PLW *wk) {
    type00_mov_tbl__68[wk->routine_1]();
}

void ty00_m00();
void ty00_m00(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    ef_char_move();
    pl_rate_add(wk);
    if (wk->pos_y < temp_s0->ground_y) {
        wk->routine_1 += 1;
        temp_v1 = temp_s0->cd->anim;
        ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 1);
        pl_land_sd(temp_s0);
    }
}

void ty00_m01();
void ty00_m01(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    ef_char_move();
    if (temp_s0->timer2 != 0) {
        wk->routine_1 += 1;
        temp_v1 = temp_s0->cd->anim;
        ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 3);
    }
}

M2C_UNK ef_phit_spe_set(PLW *, M2C_UNK, M2C_UNK);
M2C_UNK pl_punch1_sd(PLW *);
void ty00_m02();
void ty00_m02(PLW *wk) {
    PLW *temp_s1;
    u8 *temp_v1;

    temp_s1 = wk->owner;
    ef_char_move();
    if (temp_s1->unk_3C0[1] == 1) {
        wk->routine_1 += 1;
        temp_v1 = temp_s1->cd->anim;
        ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 2);
        ef_phit_spe_set(wk, 0, 0x30);
        pl_punch1_sd(temp_s1);
        wk->vel_x = 0x40000;
        wk->acc_x = 0;
        wk->vel_y = 0;
        wk->acc_y = 0;
        if (wk->dir != 0) {
            wk->vel_x = -wk->vel_x;
            wk->acc_x = -wk->acc_x;
        }
    }
}

M2C_UNK pl_rate_add(PLW *);
s32 screen_lr_ck(PLW *);
void ty00_m03();
void ty00_m03(PLW *wk) {
    ef_char_move();
    pl_rate_add(wk);
    if (screen_lr_ck(wk) == 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
    }
}

void pls02_die(PLW *wk) {
    wk->routine_0 += 1;
    pls02_ers(wk);
}

void pls02_ers(PLW *wk) {
    Push_work();
}
