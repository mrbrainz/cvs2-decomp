#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef struct { f32 x, y, z; } V3f;
extern void (*pshl12_00_jmp_tbl__52[])();
void pshl12_00_move();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK Push_hitck();
void pshl12_ers();

static void pshl12_move();
s32 pshl12_00_set();
s32 pshl12_00_set(PLW *arg0, s32 arg1) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))pshl12_move;
        temp_v0->owner = arg0;
        temp_v0->char_id = (s8) arg0->char_id;
        temp_v0->pl_slot = (s8) arg0->slot;
        temp_v0->is_square = 0;
        temp_v0->unk_020 = (s8) arg1;
        temp_v0->strength = (u8) arg0->strength;
        temp_v0->side = (s8) arg0->side;
        temp_v0->ratio = (u8) arg0->ratio;
        temp_v0->oricom_timer = (s16) arg0->oricom_timer;
        temp_v0->work_status = WORK_STATUS_ACTIVE;
        temp_v0->obj_prio = 2;
        arg0->shell_cnt += 1;
    }
    arg0->shell = temp_v0;
    return (s32) temp_v0;
}

extern void (*pshl12_jmp_tbl__44[])();
static void pshl12_move();
static void pshl12_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl12_jmp_tbl__44[wk->unk_020]();
}

void pshl12_00_move(PLW *wk) {
    pshl12_00_jmp_tbl__52[wk->routine_0]();
}

s32 fptosi(f32);
void pshl12_00_int(PLW *wk);
void pshl12_00_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_s1;
    s32 temp_s3;
    s32 temp_s3_2;
    s32 sum;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    temp_s1 = (u8 *)temp_s0 + 0x3C0;
    wk->cd = temp_s0->cd;
    pshl_tbl_set((s32) wk, (s32) (u8) wk->unk_020);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], wk->strength + 1);
    wk->dir = temp_s0->dir;
    if (wk->dir == 1) {
        temp_s3 = temp_s0->pos_x;
        sum = temp_s3 + fptosi(48.0f * temp_s0->scale_x);
        wk->pos_x = sum + temp_s1[0] * 0x28;
    } else {
        temp_s3_2 = temp_s0->pos_x;
        wk->pos_x = (temp_s3_2 - fptosi(48.0f * temp_s0->scale_x)) - (temp_s1[0] * 0x28);
    }
    wk->pos_y = temp_s0->pos_y;
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->scale_x *= 2.0f;
    wk->scale_y *= 2.0f;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
    ef_sp_gr_hit_set(temp_s0, 0, 0);
}

M2C_UNK shell_char_move();
void pshl12_00_mov();
void pshl12_00_mov(PLW *wk) {
    PLW *temp_s1;

    temp_s1 = wk->owner;
    if (pshl_hit_stop_ck() == 0) {
        if (screen_lr_ck(wk) == 0) {
            wk->routine_0 = wk->routine_0 + 1;
            goto block_7;
        }
        if (((temp_s1->routine_0 != ROUTINE_0_MOVE) && (temp_s1->routine_1 != 1)) || ((s8) wk->frm_flags < 0)) {
            wk->routine_0 = wk->routine_0 + 1;
block_7:;
        }
        shell_char_move(wk);
    }
}

M2C_UNK shell_char_move();
void pshl12_00_die();
void pshl12_00_die(PLW *wk) {
    PLW *temp_v1;

    temp_v1 = wk->owner;
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
        temp_v1->shell_cnt -= 1;
        temp_v1->shell = 0;
    } else {
        wk->no_atk_flag = 1;
    }
    shell_char_move();
}

void pshl12_ers(PLW *wk) {
    Push_hitck();
}

extern void (*pshl12_08_jmp_tbl__91[])();
void pshl12_08_move();
void pshl12_08_move(PLW *wk) {
    pshl12_08_jmp_tbl__91[wk->routine_0]();
}

void pshl12_08_int(PLW *wk);
void pshl12_08_int(PLW *wk) {
    PLW *temp_s0;
    s32 temp_s2;
    s32 temp_s2_2;
    u8 *temp_v1;
    u8 temp_v1_2;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = 1;
    wk->shl_kaesi_ok = 1;
    wk->shl_golf_ok = 1;
    pshl_tbl_set((s32) wk, (s32) (u8) wk->unk_020);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], wk->strength + 7);
    wk->dir = temp_s0->dir;
    temp_v1_2 = wk->strength;
    switch (temp_v1_2) {                            /* irregular */
    case 0:
        wk->vel_x = 0x30000;
        wk->acc_x = 0;
        break;
    case 1:
        wk->vel_x = 0x40000;
        wk->acc_x = 0;
        break;
    case 2:
        wk->vel_x = 0x50000;
        wk->acc_x = 0;
        break;
    }
    if (wk->dir == 0) {
        wk->vel_x = -wk->vel_x;
        wk->acc_x = -wk->acc_x;
    }
    if (wk->dir == 1) {
        temp_s2 = temp_s0->pos_x;
        wk->pos_x = temp_s2 + fptosi(57.0f * temp_s0->scale_x);
    } else {
        temp_s2_2 = temp_s0->pos_x;
        wk->pos_x = temp_s2_2 - fptosi(57.0f * temp_s0->scale_x);
    }
    wk->pos_y = temp_s0->pos_y;
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void pshl12_08_mov();
void pshl12_08_mov(PLW *wk) {
    if (pshl_hit_stop_ck() == 0) {
        wk->pos_fx_x = (s32) (wk->pos_fx_x + wk->vel_x);
        if (screen_lr_ck(wk) == 0) {
            wk->routine_0 += 1;
            wk->disp_on = 0;
        }
        shell_char_move(wk);
    }
}

extern void (*pshl12_08_die_tbl__118[2])();
void pshl12_08_die();
void pshl12_08_die(PLW *wk) {
    pshl12_08_die_tbl__118[wk->routine_1]();
}

void pshl12_08_die0(PLW *wk);
void pshl12_08_die0(PLW *wk) {
    PLW *temp_v1;
    PLW *temp_a1;
    u8 *temp_v1_2;

    temp_v1 = wk->owner;
    temp_a1 = temp_v1->opp;
    wk->routine_1 += 1;
    if (wk->unk_14F[2] != 0) {
        temp_a1->shell_cnt -= 1;
        if (temp_a1->shell == wk) {
            temp_a1->shell = 0;
        }
    } else {
        temp_v1->shell_cnt -= 1;
        temp_v1->shell = 0;
    }
    temp_v1_2 = temp_v1->cd->anim;
    shell_char_set(wk, &temp_v1_2[M2C_FIELD(temp_v1_2, s32 *, 8)], 0xC);
}

M2C_UNK shell_char_move();
void pshl12_08_die1();
void pshl12_08_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->routine_1 = 0;
    }
    shell_char_move();
}
