#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef struct { f32 x, y, z; } V3f;
extern void (*pshl20_00_mov_jp__57[])();
void pshl20_000_mov();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK Push_hitck();
void pshl20_000_ers();

static void pshl20_000_move();
void pshl20_00_set(void *arg0, s8 arg1);
void pshl20_00_set(void *arg0, s8 arg1) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = pshl20_000_move;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x8C);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg1;
        M2C_FIELD(temp_v0, u8 *, 0x142) = (u8) M2C_FIELD(arg0, u8 *, 0x142);
        M2C_FIELD(temp_v0, s8 *, 0xAF) = (s8) M2C_FIELD(arg0, s8 *, 0xAF);
        M2C_FIELD(temp_v0, s16 *, 0x15A) = (s16) M2C_FIELD(arg0, s16 *, 0x15A);
        M2C_FIELD(temp_v0, u8 *, 0x15C) = (u8) M2C_FIELD(arg0, u8 *, 0x15C);
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x24) = 5;
    }
    M2C_FIELD(arg0, void **, 0x3AC) = temp_v0;
}

extern void (*pshl20_000_jmp_tbl__44[])();
static void pshl20_000_move();
static void pshl20_000_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl20_000_jmp_tbl__44[wk->routine_0]();
}

void pshl_tbl_set2(s32, s32);
void pshl20_000_int(PLW *wk);
void pshl20_000_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = 0;
    wk->shl_kaesi_ok = 0;
    wk->shl_golf_ok = 0;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->vital = 0xFF;
    wk->unk_146 = (s16) wk->vital;
    pshl_tbl_set2((s32) wk, 0);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], 0);
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void pshl20_000_mov(PLW *wk) {
    pshl20_00_mov_jp__57[wk->routine_1]();
}

void move_free_002AD670(PLW *wk);
void move_free_002AD670(PLW *wk) {
    PLW *temp_a2;
    u8 *temp_v1;

    temp_a2 = wk->owner;
    if (temp_a2->routine_2 != 8) {
        wk->routine_0 += 1;
        return;
    }
    wk->pos_x = temp_a2->pos_x;
    wk->pos_y = temp_a2->pos_y;
    if (temp_a2->frame->eff_no == 0) {
        wk->work_status = WORK_STATUS_HIT;
    } else {
        wk->work_status = WORK_STATUS_ACTIVE;
    }
    temp_v1 = temp_a2->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], 0);
}

void move_damg_002AD700();
void move_damg_002AD700(s32 a0) {
    M2C_FIELD(a0, s8 *, 0) = 1;
    M2C_FIELD(a0, s16 *, 0x144) = 0xFF;
    M2C_FIELD(a0, s8 *, 5) = 0;
    pshl_tbl_set2(a0, 0);
}

void pshl20_000_die();
void pshl20_000_die(PLW *wk) {
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_a1_3AC;
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_a2_3AC;
    PLW *temp_a1;
    PLW *temp_a2;

    temp_a1 = wk->owner;

    fa_temp_a1_3AC = (void *)temp_a1;
    temp_a2 = temp_a1->opp;
    fa_temp_a2_3AC = (void *)temp_a2;
    wk->routine_0 += 1;
    wk->disp_on = 0;
    if (wk->unk_14F[2] != 0) {
        if (temp_a2->shell == wk) {
            fa_temp_a2_3AC->v = 0;
        }
    } else {
        fa_temp_a1_3AC->v = 0;
    }
}

void pshl20_000_ers(PLW *wk) {
    Push_hitck();
}
