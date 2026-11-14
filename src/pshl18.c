#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef struct { f32 x, y, z; } V3f;
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK Push_hitck();
void pshl18_00_ers();

static void pshl18_00_move();
s32 pshl18_00_set();
s32 pshl18_00_set(PLW *arg0, s32 arg1) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))pshl18_00_move;
        temp_v0->owner = arg0;
        temp_v0->unk_001 = (s8) arg0->unk_001;
        temp_v0->unk_08C = (s8) arg0->unk_548;
        temp_v0->unk_08E = 0;
        arg0->link = temp_v0;
        temp_v0->unk_020 = (s8) arg1;
        temp_v0->unk_142 = (u8) arg0->unk_142;
        temp_v0->unk_15C = (u8) arg0->unk_15C;
        temp_v0->unk_0AF = (s8) arg0->unk_0AF;
        temp_v0->unk_15A = (s16) arg0->unk_15A;
        temp_v0->unk_000 = 1;
        temp_v0->unk_024 = 2;
        arg0->unk_1D6 += 1;
    }
    arg0->shell = temp_v0;
    return (s32) temp_v0;
}

extern void (*pshl18_00_jmp_tbl__44[])();
static void pshl18_00_move();
static void pshl18_00_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl18_00_jmp_tbl__44[wk->unk_004]();
}

void pshl18_00_int(PLW *wk);
void pshl18_00_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_a3;

    temp_s0 = wk->owner;
    wk->unk_004 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = 0;
    wk->unk_155 = 0;
    wk->unk_156 = 0;
    if (wk->unk_020 == 1) {
        wk->unk_144 = wk->unk_142 + 2;
        M2C_FIELD(wk, s16 *, 0x146) = (s16) wk->unk_144;
        pshl_tbl_set((s32) wk, (wk->unk_142 + 1) & 0xFF);
    } else {
        pshl_tbl_set((s32) wk, 0);
    }
    temp_a3 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_a3[M2C_FIELD(temp_a3, s32 *, 8)], wk->unk_142 + (wk->unk_020 * 3));
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->disp_flags = 0;
    wk->scale_z = 0x3F800000;
    wk->scale_y = 0x3F800000;
    wk->scale_x = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->unk_002 = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    wk->unk_026 = 4;
    if (wk->unk_020 == 1) {
        wk->unk_027 = 1;
        return;
    }
    wk->unk_027 = 5;
}

void pshl18_00_mov(PLW *wk);
void pshl18_00_mov(PLW *wk) {
    PLW *temp_s0;
    u8 temp_v1;

    temp_s0 = wk->owner;
    if (pshl_hit_stop_ck() == 0) {
        if (screen_lr_ck(wk) == 0) {
            wk->unk_004 += 1;
        } else if (wk->unk_020 == 1 && (temp_s0->unk_006 != 8 || (u16)temp_s0->unk_200 != 1)) {
            wk->unk_004 += 1;
            wk->unk_005 = 0;
            wk->unk_002 = 0;
        } else if ((u8)temp_s0->unk_190[2] != 0 || (s8)wk->frm_flags < 0) {
            wk->unk_004 += 1;
            wk->unk_005 = 0;
            wk->unk_002 = 0;
        } else if (wk->unk_005 != 0) {
            if (wk->unk_006 == 0) {
                wk->unk_006 += 1;
                M2C_FIELD(wk, u8 *, 0x8F) = 8;
                shell_char_move(wk);
            } else {
                temp_v1 = (M2C_FIELD(wk, u8 *, 0x8F) -= 1);
                if (temp_v1 != 0) {
                } else {
                    wk->unk_000 = 1;
                    wk->unk_004 = 1;
                    wk->unk_005 = 0;
                    wk->unk_006 = 0;
                    wk->step = 0;
                    pshl_tbl_set(wk, (wk->unk_142 + 1) & 0xFF);
                }
            }
            return;
        }
        *(V3f *)((u8 *)wk + 0x3C) = *(V3f *)((u8 *)temp_s0 + 0x3C);
        shell_char_move(wk);
    }
}

extern void (*pshl18_00_die_tbl__88[2])();
void pshl18_00_die();
void pshl18_00_die(PLW *wk) {
    pshl18_00_die_tbl__88[wk->unk_005]();
}

void pshl18_00_die0();
void pshl18_00_die0(PLW *wk) {
    struct { s8 p[0x14]; s32 v; } *fa_temp_a1_14;
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_a1_3AC;
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_a2_3AC;
    PLW *temp_a1;
    PLW *temp_a2;

    temp_a1 = wk->owner;

    fa_temp_a1_3AC = (void *)temp_a1;

    fa_temp_a1_14 = (void *)temp_a1;
    temp_a2 = temp_a1->opp;
    fa_temp_a2_3AC = (void *)temp_a2;
    wk->unk_005 += 1;
    if (wk->unk_14F[2] != 0) {
        temp_a2->unk_1D6 -= 1;
        if (temp_a2->shell == wk) {
            fa_temp_a2_3AC->v = 0;
        }
    } else {
        temp_a1->unk_1D6 -= 1;
        fa_temp_a1_3AC->v = 0;
    }
    if (wk->unk_020 == 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
        wk->unk_002 = 0;
        if (wk == temp_a1->link) {
            fa_temp_a1_14->v = 0;
        }
    }
}

void pshl18_00_die1();
void pshl18_00_die1(PLW *wk) {
    struct { s8 p[0x14]; s32 v; } *fa_temp_v1_14;
    PLW *temp_v1;

    temp_v1 = wk->owner;

    fa_temp_v1_14 = (void *)temp_v1;
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
        if (wk == temp_v1->link) {
            fa_temp_v1_14->v = 0;
        }
    }
    shell_char_move();
}

void pshl18_00_ers(PLW *wk) {
    Push_hitck();
}
