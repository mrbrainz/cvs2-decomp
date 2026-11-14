#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef struct { f32 a, b, c, d; } V4f;
typedef struct { f32 x, y, z; } V3f;
extern void (*pls25_ty00_tbl__54[])();
void type00_move_00287A20();
void pls25_ers();
void pls25_die();

extern void (*pls25_jmp_tbl__44[])();
static void pls25_move(PLW *wk);
extern void (*pls25_ty01_tbl__70[])();
extern void (*pls25_ty02_tbl__81[])();
s32 pls25_set(PLW *arg0, s32 arg1, s32 arg2);
s32 pls25_set(PLW *arg0, s32 arg1, s32 arg2) {
    extern void pls25_move();
    PLW *temp_v0;
    struct Vec { f32 x, y, z; };

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(PLW *), 0x10) = pls25_move;
        M2C_FIELD(temp_v0, PLW **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) arg0->unk_001;
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) arg0->unk_548;
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x20) = (s8) arg1;
        M2C_FIELD(temp_v0, s8 *, 0x21) = (s8) arg2;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        *(struct Vec *)&temp_v0->pos_fx_x = *(struct Vec *)&arg0->pos_fx_x;
    }
    return (s32) temp_v0;
}

static void pls25_move(PLW *wk) {
    PLW *temp_a2;
    PLW *temp_a3;
    s8 temp_a1;

    temp_a2 = wk->owner;
    temp_a1 = wk->unk_001;
    temp_a3 = temp_a2->opp;
    if ((temp_a1 != temp_a2->unk_001) || ((u8) temp_a2->unk_190[2] != 0)) {
        Push_work(wk);
        return;
    }
    if ((u8) temp_a3->unk_1A3[1] == 0) {
        pls25_jmp_tbl__44[wk->unk_020](wk);
    }
}

void type00_move_00287A20(PLW *wk) {
    pls25_ty00_tbl__54[wk->unk_004]();
}

void type00_int_00287A40(PLW *wk);
void type00_int_00287A40(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->unk_004 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], (s32) (u8) wk->unk_021);
    wk->unk_048 = temp_s0->unk_048;
    wk->unk_04C = temp_s0->unk_04C;
    M2C_FIELD(wk, f32 *, 0x50) = (f32) M2C_FIELD(temp_s0, f32 *, 0x50);
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s0 + 0x60);
    wk->disp_flags = temp_s0->disp_flags;
    wk->unk_024 = 2;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->unk_002 = 1;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->unk_026 = 4;
    wk->unk_027 = 1;
}

void type00_mov_00287B40(PLW *wk);
void type00_mov_00287B40(PLW *wk) {
    typedef struct {
        f32 x;
        f32 y;
        f32 z;
    } Position;

    PLW *temp_v0;

    temp_v0 = wk->owner;
    *(Position *)((u8 *)wk + 0x3C) = *(Position *)((u8 *)temp_v0 + 0x3C);
    ef_char_move(wk);
    if ((s8)wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_002 = 0;
    }
}

void type01_move_00287BA0();
void type01_move_00287BA0(PLW *wk) {
    pls25_ty01_tbl__70[wk->unk_004]();
}

void type01_mov_00287BC0();
void type01_mov_00287BC0(PLW *wk) {
    ef_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_002 = 0;
    }
}

void type02_move_00287C00();
void type02_move_00287C00(PLW *wk) {
    pls25_ty02_tbl__81[wk->unk_004]();
}

void type02_int_00287C20(PLW *wk);
void type02_int_00287C20(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_s1;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    temp_s1 = temp_s0->opp;
    wk->unk_004 += 1;
    wk->step = 0;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0x19);
    wk->unk_048 = temp_s0->unk_048;
    wk->unk_04C = temp_s0->unk_04C;
    M2C_FIELD(wk, f32 *, 0x50) = (f32) M2C_FIELD(temp_s0, f32 *, 0x50);
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s0 + 0x60);
    wk->disp_flags = temp_s0->disp_flags;
    wk->unk_024 = 2;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->unk_002 = 0;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s1->pos_fx_x;
    wk->pos_y = temp_s0->ground_y;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->unk_026 = 4;
    wk->unk_027 = 1;
}

void type02_mov_00287D40(PLW *wk);
void type02_mov_00287D40(PLW *wk) {
    PLW *temp_a3;
    PLW *temp_t0;
    s8 temp_a2;

    temp_a3 = wk->owner;
    temp_a2 = wk->step;
    temp_t0 = temp_a3->opp;
    if (temp_a2 == 0) {
        if (temp_a3->unk_157 == 1) {
            if (temp_a3->unk_153 != 0) {
                wk->step = temp_a2 + 1;
                wk->unk_002 = 1;
                *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_t0->pos_fx_x;
                wk->pos_y = temp_a3->ground_y;
                CpSnd_wk_vo_Req(wk, 0x2A);
            }
        } else {
            wk->unk_004 += 1;
            wk->step = 0;
            wk->unk_002 = 0;
            goto block_7;
        }
    } else {
        ef_char_move();
        if ((s8) wk->frm_flags < 0) {
            wk->unk_004 += 1;
            wk->step = 0;
            wk->unk_002 = 0;
block_7:;
        }
    }
}

void pls25_die(PLW *wk) {
    wk->unk_004 += 1;
    pls25_ers(wk);
}

void pls25_ers(PLW *wk) {
    Push_work();
}
