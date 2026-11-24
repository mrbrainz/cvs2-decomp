#include "common.h"
#include "plw.h"
#include "m2c.h"
void type00_mov_0029D0F0(PLW *wk);
typedef struct { f32 x, y, z; } V3f;
extern void (*type00_move_jmp_tbl__52_00394460[])();
void type00_move_0029CFE0();
void pshl04_die();
s32 Push_hitck();
void pshl04_ers();

static void pshl04_move();
s32 pshl04_set();
s32 pshl04_set(PLW *arg0, s32 arg1, s32 arg2) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))pshl04_move;
        temp_v0->unk_020 = (s8) arg1;
        temp_v0->unk_021 = (s8) arg2;
        temp_v0->unk_142 = (u8) arg0->unk_142;
        temp_v0->unk_08E = 0;
        temp_v0->owner = arg0;
        temp_v0->unk_0AF = (s8) arg0->unk_0AF;
        temp_v0->unk_15A = (s16) arg0->unk_15A;
        temp_v0->unk_15C = (u8) arg0->unk_15C;
        temp_v0->unk_08C = (s8) arg0->unk_548;
        temp_v0->unk_001 = (s8) arg0->unk_001;
        temp_v0->unk_000 = 1;
        temp_v0->unk_024 = 2;
    }
    arg0->shell = temp_v0;
    return (s32) temp_v0;
}

extern void (*pshl04_move_jmp_tbl__44[2])();
static void pshl04_move();
static void pshl04_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl04_move_jmp_tbl__44[wk->unk_020]();
}

void type00_move_0029CFE0(PLW *wk) {
    type00_move_jmp_tbl__52_00394460[wk->unk_004]();
}

void type00_int_0029D000(PLW *wk);
void type00_int_0029D000(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->unk_004 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_146 = 0;
    wk->unk_144 = 0;
    pshl_tbl_set((s32) wk, 0);
    wk->unk_154[0] = 0;
    wk->unk_155 = 0;
    wk->unk_156 = 0;
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], (s32) wk->unk_142);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_flags = 0;
    wk->scale_z_bits = 0x3F800000;
    wk->scale_y_bits = 0x3F800000;
    wk->scale_x_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->unk_002 = 1;
    wk->unk_0A8[1] = 0;
    wk->unk_0A8[0] = 0;
    wk->unk_0A8[3] = 0;
    wk->unk_0A8[2] = 0;
    wk->unk_026 = 4;
    wk->unk_027 = 1;
    type00_mov_0029D0F0(wk);
}

void type00_mov_0029D0F0(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    if ((temp_s0->unk_004 != 1) || (temp_s0->unk_005 != 0) || (temp_s0->unk_006 != 7)) {
        wk->unk_002 = 0;
        wk->unk_004 += 1;
        wk->unk_000 = 2;
        return;
    }
    if (temp_s0->frm_02 == 0) {
        wk->unk_004 += 1;
        wk->unk_002 = 0;
        wk->unk_000 = 2;
        return;
    }
    if (temp_s0->dir == 0) {
        wk->pos_x = temp_s0->pos_x - (s32)(75.0f * temp_s0->unk_048);
    } else {
        wk->pos_x = temp_s0->pos_x + (s32)(75.0f * temp_s0->unk_048);
    }
    wk->pos_y = temp_s0->pos_y + (s32)(71.0f * temp_s0->unk_04C);
}

void pshl04_die(PLW *wk) {
    wk->unk_004 += 1;
    wk->unk_002 = 0;
}

void pshl04_ers(PLW *wk) {
    Push_hitck();
}
