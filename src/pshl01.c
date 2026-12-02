#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 Push_hitck();
void pshl01_00_ers();

void *Pull_hitck(M2C_UNK, M2C_UNK, M2C_UNK);
extern s32 pshl01_set_tbl__38;
s32 pshl01_set();
s32 pshl01_set(PLW *arg0, s32 arg1) {
    PLW *temp_v0;

    temp_v0 = Pull_hitck(0, 0x80, 0);
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))pshl01_set_tbl__38;
        temp_v0->owner = arg0;
        temp_v0->pl_slot = (s8) arg0->pl_slot;
        temp_v0->char_id = (s8) arg0->char_id;
        temp_v0->is_square = 0;
        temp_v0->unk_020 = (s8) arg1;
        temp_v0->strength = (u8) arg0->strength;
        temp_v0->side = (s8) arg0->side;
        temp_v0->oricom_timer = (s16) arg0->oricom_timer;
        temp_v0->ratio = (u8) arg0->ratio;
        temp_v0->work_status = WORK_STATUS_ACTIVE;
        temp_v0->obj_prio = 2;
    }
    arg0->shell = temp_v0;
    return (s32) temp_v0;
}

extern void (*pshl01_00_jmp_tbl__45[])();
void pshl01_00_move();
void pshl01_00_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl01_00_jmp_tbl__45[wk->routine_0]();
}

typedef struct { f32 x, y, z; } V3f;
s32 fptosi(f32);
extern s32 pshl01_00_spd_tbl[];
void pshl01_00_int(PLW *wk);
void pshl01_00_int(PLW *wk) {
    PLW *temp_s0;
    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = 1;
    wk->shl_kaesi_ok = 1;
    wk->shl_golf_ok = 1;
    pshl_tbl_set((s32) wk, (s32) (u8) wk->unk_020);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], (s32) wk->strength);
    wk->vel_x = pshl01_00_spd_tbl[wk->strength];
    wk->vel_y = 0;
    if (temp_s0->dir == 0) {
        wk->vel_x = -wk->vel_x;
        temp_s2 = temp_s0->pos_x;
        wk->pos_x = temp_s2 - fptosi(87.0f * temp_s0->scale_x);
    } else {
        temp_s2_2 = temp_s0->pos_x;
        wk->pos_x = temp_s2_2 + fptosi(87.0f * temp_s0->scale_x);
    }
    
    temp_s2_3 = temp_s0->pos_y;
    wk->pos_y = temp_s2_3 + fptosi(64.0f * temp_s0->scale_y);
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)&wk->scale_x = *(V3f *)&temp_s0->scale_x;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio + wk->unk_020;
    wk->dir = temp_s0->dir;
    wk->timer = 0xB4;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

M2C_UNK shell_char_move();
void pshl01_00_mov();
void pshl01_00_mov(PLW *wk) {
    s16 temp_v1;

    if (pshl_hit_stop_ck() == 0) {
        if (screen_lr_ck(wk) == 0) {
            wk->disp_on = 0;
            wk->routine_0 += 1;
            wk->routine_1 = 0;
            wk->routine_2 = 0;
            wk->step = 0;
            goto block_5;
        }
        temp_v1 = wk->timer;
        wk->timer = temp_v1 - 1;
        if (temp_v1 <= 0) {
            wk->routine_0 += 1;
            wk->routine_1 = 0;
            wk->routine_2 = 0;
            wk->step = 0;
block_5:;
        }
        shell_char_move(wk);
        wk->pos_fx_x += wk->vel_x;
    }
}

extern void (*pshl01_00_die_tbl__72[2])();
void pshl01_00_die();
void pshl01_00_die(PLW *wk) {
    pshl01_00_die_tbl__72[wk->routine_1]();
}

void pshl01_00_die0(PLW *wk);
void pshl01_00_die0(PLW *wk) {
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
    shell_char_set(wk, &temp_v1_2[M2C_FIELD(temp_v1_2, s32 *, 8)], 3);
}

M2C_UNK shell_char_move();
void pshl01_00_die1();
void pshl01_00_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->routine_1 = 0;
    }
    shell_char_move();
}

void pshl01_00_ers(PLW *wk) {
    Push_hitck();
}
