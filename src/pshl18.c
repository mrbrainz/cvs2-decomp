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
        temp_v0->char_id = (s8) arg0->char_id;
        temp_v0->pl_slot = (s8) arg0->slot;
        temp_v0->is_square = 0;
        arg0->link = temp_v0;
        temp_v0->unk_020 = (s8) arg1;
        temp_v0->strength = (u8) arg0->strength;
        temp_v0->ratio = (u8) arg0->ratio;
        temp_v0->side = (s8) arg0->side;
        temp_v0->oricom_timer = (s16) arg0->oricom_timer;
        temp_v0->work_status = WORK_STATUS_ACTIVE;
        temp_v0->obj_prio = 2;
        arg0->shell_cnt += 1;
    }
    arg0->shell = temp_v0;
    return (s32) temp_v0;
}

extern void (*pshl18_00_jmp_tbl__44[])();
static void pshl18_00_move();
static void pshl18_00_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl18_00_jmp_tbl__44[wk->routine_0]();
}

void pshl18_00_int(PLW *wk);
void pshl18_00_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_a3;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = 0;
    wk->shl_kaesi_ok = 0;
    wk->shl_golf_ok = 0;
    if (wk->unk_020 == 1) {
        wk->vital = wk->strength + 2;
        wk->unk_146 = (s16) wk->vital;
        pshl_tbl_set((s32) wk, (wk->strength + 1) & 0xFF);
    } else {
        pshl_tbl_set((s32) wk, 0);
    }
    temp_a3 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_a3[M2C_FIELD(temp_a3, s32 *, 8)], wk->strength + (wk->unk_020 * 3));
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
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
    if (wk->unk_020 == 1) {
        wk->blend_dst = BLEND_ONE;
        return;
    }
    wk->blend_dst = BLEND_INVSRCALPHA;
}

void pshl18_00_mov(PLW *wk);
void pshl18_00_mov(PLW *wk) {
    PLW *temp_s0;
    u8 temp_v1;

    temp_s0 = wk->owner;
    if (pshl_hit_stop_ck() == 0) {
        if (screen_lr_ck(wk) == 0) {
            wk->routine_0 += 1;
        } else if (wk->unk_020 == 1 && (temp_s0->routine_2 != 8 || (u16)temp_s0->sp_id != SP_RAI_FLAME_BREATH)) {
            wk->routine_0 += 1;
            wk->routine_1 = 0;
            wk->disp_on = 0;
        } else if ((u8)temp_s0->unk_190[2] != 0 || (s8)wk->frm_flags < 0) {
            wk->routine_0 += 1;
            wk->routine_1 = 0;
            wk->disp_on = 0;
        } else if (wk->routine_1 != 0) {
            if (wk->routine_2 == 0) {
                wk->routine_2 += 1;
                M2C_FIELD(wk, u8 *, 0x8F) = 8;
                shell_char_move(wk);
            } else {
                temp_v1 = (M2C_FIELD(wk, u8 *, 0x8F) -= 1);
                if (temp_v1 != 0) {
                } else {
                    wk->work_status = WORK_STATUS_ACTIVE;
                    wk->routine_0 = ROUTINE_0_MOVE;
                    wk->routine_1 = 0;
                    wk->routine_2 = 0;
                    wk->step = 0;
                    pshl_tbl_set(wk, (wk->strength + 1) & 0xFF);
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
    pshl18_00_die_tbl__88[wk->routine_1]();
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
    wk->routine_1 += 1;
    if (wk->unk_14F[2] != 0) {
        temp_a2->shell_cnt -= 1;
        if (temp_a2->shell == wk) {
            fa_temp_a2_3AC->v = 0;
        }
    } else {
        temp_a1->shell_cnt -= 1;
        fa_temp_a1_3AC->v = 0;
    }
    if (wk->unk_020 == 0) {
        wk->routine_0 += 1;
        wk->routine_1 = 0;
        wk->disp_on = 0;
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
        wk->routine_0 += 1;
        wk->routine_1 = 0;
        if (wk == temp_v1->link) {
            fa_temp_v1_14->v = 0;
        }
    }
    shell_char_move();
}

void pshl18_00_ers(PLW *wk) {
    Push_hitck();
}
