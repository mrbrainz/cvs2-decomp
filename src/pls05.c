#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef struct { f32 x, y, z; } V3f;
extern void (*pls05_jmp_tbl__53[])();
void type00_move_00276410();
void pls05_ers();
void pls05_die();

static void pls05_move(void *arg0);
void pls05_set(void *arg0, s8 arg1, s8 arg2);
void pls05_set(void *arg0, s8 arg1, s8 arg2) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)pls05_move;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg1;
        M2C_FIELD(temp_v0, s8 *, 0x21) = arg2;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
    }
}

extern void (*type00_mov_tbl__63[2])();
extern void *pls05_jmp_tbl__44[1];
static void pls05_move(void *arg0)
{
    struct pos3 { f32 x, y, z; };
    u8 *a0 = (u8 *)arg0;
    u8 *a2 = *(u8 **)(a0 + 0x18);
    u8 *a3 = *(u8 **)(a2 + 0x3B0);
    s8 idx;
    void (*fn)(void *);

    if ((s8)a0[0x1] != (s8)a2[0x1]) {
        Push_work(arg0, (s8)a0[0x1], a2, a3);
        return;
    }

    a0[0x24] = (u8)*(s8 *)(a2 + 0x24);
    a0[0x8B] = (u8)((s8)a2[0x8B] - 1);

    *(struct pos3 *)((u8 *)a0 + 0x48) = *(struct pos3 *)((u8 *)a2 + 0x48);

    if (a3[0x1A4] == 0) {
        idx = (s8)a0[0x20];
        fn = (void (*)(void *))pls05_jmp_tbl__44[idx];
        fn(arg0);
    }
}

void type00_move_00276410(PLW *wk) {
    pls05_jmp_tbl__53[wk->routine_0]();
}

void type00_mov_002764E0();
void type00_int_00276430(PLW *wk);
void type00_int_00276430(PLW *wk) {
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
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
    type00_mov_002764E0(wk, 1);
}

void type00_mov_002764E0(PLW *wk) {
    type00_mov_tbl__63[wk->routine_1]();
}

void ty00_m00_00276500();
void ty00_m00_00276500(PLW *wk) {
    ef_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->routine_1 += 1;
        wk->timer = 0x1E;
        wk->vel_x = 0;
        wk->acc_x = 0;
        wk->vel_y = -0x2000;
        wk->acc_y = 0;
        wk->alpha_bits = 0x3F800000;
        if (wk->dir != 0) {
            wk->vel_x = -wk->vel_x;
            wk->acc_x = -wk->acc_x;
        }
    }
}

void ty00_m01_00276590();
void ty00_m01_00276590(PLW *wk) {
    s16 temp_a0;

    pl_rate_add();
    wk->disp_flags = 0x20;
    wk->alpha = (f32) (wk->alpha - 0.033333335f);
    temp_a0 = wk->timer;
    wk->timer = (s16) (temp_a0 - 1);
    if (temp_a0 == 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
    }
}

void pls05_die(PLW *wk) {
    wk->routine_0 += 1;
    pls05_ers(wk);
}

void pls05_ers(PLW *wk) {
    Push_work();
}
