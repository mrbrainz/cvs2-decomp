#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef struct { f32 x, y, z; } V3f;
typedef struct { f32 a, b, c, d; } V4f;
extern void (*pls06_jmp_tbl__53[])();
void type00_move_00276770();
void pls06_ers();
void pls06_die();

static void pls06_move(PLW *wk);
s32 pls06_set();
s32 pls06_set(PLW *arg0, s32 arg1, s32 arg2) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))pls06_move;
        temp_v0->owner = arg0;
        temp_v0->unk_001 = (s8) arg0->unk_001;
        temp_v0->unk_08C = (s8) arg0->unk_548;
        temp_v0->unk_08E = 0;
        temp_v0->unk_020 = (s8) arg1;
        temp_v0->unk_021 = (s8) arg2;
        temp_v0->unk_000 = 1;
    }
    return (s32) temp_v0;
}

extern void (*pls06_jmp_tbl__44[2])();
static void pls06_move(PLW *wk) {
    s8 temp_a1;
    PLW *temp_a2;
    PLW *temp_a3;

    temp_a2 = wk->owner;
    temp_a1 = wk->unk_001;
    temp_a3 = temp_a2->opp;
    if (temp_a1 != temp_a2->unk_001) {
        Push_work(wk);
        return;
    }
    M2C_FIELD(wk, s8 *, 0x24) = (s8) M2C_FIELD(temp_a2, s8 *, 0x24);
    M2C_FIELD(wk, s8 *, 0x8B) = (s8) (M2C_FIELD(temp_a2, s8 *, 0x8B) - 1);
    M2C_FIELD(wk, s32 *, 0x28) = (s32) M2C_FIELD(temp_a2, s32 *, 0x28);
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_a2 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_a2 + 0x48);
    if (M2C_FIELD(temp_a3, u8 *, 0x1A4) == 0) {
        pls06_jmp_tbl__44[M2C_FIELD(wk, s8 *, 0x20)](wk, temp_a1, temp_a2, temp_a3);
    }
}

void type00_move_00276770(PLW *wk) {
    pls06_jmp_tbl__53[wk->unk_004]();
}

void type00_int_00276790(PLW *wk);
void type00_int_00276790(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->unk_004 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->unk_002 = 1;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    M2C_FIELD(wk, s16 *, 0x46) = (s16) (M2C_FIELD(wk, s16 *, 0x46) - 4);
    wk->unk_026 = 4;
    wk->unk_027 = 1;
}

extern void (*type00_mov_tbl__63_003F0F54[2])();
void type00_mov_00276840();
void type00_mov_00276840(PLW *wk) {
    type00_mov_tbl__63_003F0F54[wk->unk_005]();
}

void ty00_m00_00276860();
void ty00_m00_00276860(PLW *wk) {
    ef_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_002 = 0;
    }
}

void pls06_die(PLW *wk) {
    wk->unk_004 += 1;
    pls06_ers(wk);
}

void pls06_ers(PLW *wk) {
    Push_work();
}
