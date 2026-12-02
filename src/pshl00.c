#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 Push_hitck();
void pshl00_00_ers();

static void pshl00_01_move();
static void pshl00_00_move();
s32 pshl00_set();
s32 pshl00_set(PLW *arg0, s32 arg1) {
    void (*var_v1)();
    void *temp_v0;

    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        if ((arg1 & 0xFF) != 1) {
            M2C_FIELD(temp_v0, void (**)(), 0x10) = pshl00_00_move;
        } else {
            M2C_FIELD(temp_v0, void (**)(), 0x10) = pshl00_01_move;
        }
        M2C_FIELD(temp_v0, PLW **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) arg0->char_id;
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) arg0->slot;
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x20) = (s8) arg1;
        M2C_FIELD(temp_v0, u8 *, 0x142) = (u8) arg0->strength;
        M2C_FIELD(temp_v0, s8 *, 0xAF) = (s8) arg0->side;
        M2C_FIELD(temp_v0, s16 *, 0x15A) = (s16) arg0->oricom_timer;
        M2C_FIELD(temp_v0, u8 *, 0x15C) = (u8) arg0->ratio;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x24) = 2;
    }
    M2C_FIELD(arg0, void **, 0x3AC) = temp_v0;
    return (s32) temp_v0;
}

extern void (*pshl00_00_jmp_tbl__47[])();
static void pshl00_00_move();
static void pshl00_00_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl00_00_jmp_tbl__47[wk->routine_0]();
}

extern void (*pshl00_01_jmp_tbl__55[])();
static void pshl00_01_move();
static void pshl00_01_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl00_01_jmp_tbl__55[wk->routine_0]();
}

typedef struct { f32 x, y, z; } V3f;
s32 fptosi(f32);
extern s32 pshl00_00_spd_tbl[];
extern s32 pshl00_01_spd_tbl[];
void pshl00_00_int(PLW *wk);
void pshl00_00_int(PLW *wk) {
    PLW *temp_s0;
    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    
    s32 var_v0_2;
    s8 temp_v0;
    u8 *temp_a0;
    u8 *temp_a1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    if (wk->unk_020 < 2) {
        wk->unk_154[0] = 1;
        wk->shl_kaesi_ok = 1;
        wk->shl_golf_ok = 1;
    } else {
        wk->vital = wk->strength + 2;
        wk->unk_146 = wk->vital;
        wk->unk_154[0] = 0;
        wk->shl_kaesi_ok = 0;
        wk->shl_golf_ok = 0;
    }
    pshl_tbl_set((s32) wk, (s32) (u8) wk->unk_020);
    temp_a0 = temp_s0->cd->anim;
    temp_a1 = &temp_a0[M2C_FIELD(temp_a0, s32 *, 8)];
    if (wk->unk_020 == 0) {
        shell_char_set(wk, temp_a1, (s32) wk->strength);
    } else if (wk->unk_020 == 1) {
        switch (wk->strength) {
        case 0:
            wk->timer2 = 0x13;
            break;
        case 1:
            wk->timer2 = 0x14;
            break;
        case 2:
            wk->timer2 = 0x15;
            break;
        }
        shell_char_set(wk, temp_a1, wk->strength + 3);
    } else {
        shell_char_set(wk, temp_a1, 6);
    }
    if (wk->unk_020 < 2) {
        wk->vel_x = pshl00_00_spd_tbl[wk->strength];
    } else {
        wk->vel_x = pshl00_01_spd_tbl[wk->strength];
    }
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
    wk->disp_prio = temp_s0->disp_prio;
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
void pshl00_00_mov(PLW *wk);
void pshl00_00_mov(PLW *wk) {
    s16 temp_v1_3;
    s8 temp_v1;
    s32 temp_v1_2;

    if (pshl_hit_stop_ck() == 0) {
        if (wk->routine_1 != 0) {
            temp_v1 = wk->routine_2;
            if (temp_v1 == 0) {
                wk->routine_2 = temp_v1 + 1;
                *(u8 *) &wk->unk_08F = 2;
                shell_char_move(wk);
            } else {
                temp_v1_2 = *(volatile u8 *) &wk->unk_08F - 1;
                *(u8 *) &wk->unk_08F = temp_v1_2;
                if ((u8)temp_v1_2 == 0) {
                    wk->work_status = WORK_STATUS_ACTIVE;
                    wk->routine_0 = ROUTINE_0_MOVE;
                    wk->routine_1 = 0;
                    wk->routine_2 = 0;
                    wk->step = 0;
                    pshl_tbl_set((s32) wk, (s32) (u8) wk->unk_020);
                }
            }
            return;
        }

        if (screen_lr_ck(wk) == 0) {
            wk->disp_on = 0;
            wk->routine_0 += 1;
            wk->routine_1 = 0;
            wk->routine_2 = 0;
            wk->step = 0;
        } else {
            temp_v1_3 = wk->timer;
            wk->timer = temp_v1_3 - 1;
            if (temp_v1_3 <= 0) {
                wk->routine_0 += 1;
                wk->routine_1 = 0;
                wk->routine_2 = 0;
                wk->step = 0;
            }
        }
        shell_char_move(wk);
        wk->pos_fx_x += wk->vel_x;
    }
}

void pshl00_01_mov(PLW *wk);
void pshl00_01_mov(PLW *wk) {
    PLW *temp_s1;
    s16 temp_v0;
    s16 temp_v0_2;
    s16 temp_v1_4;
    s8 temp_v1;
    s32 temp_v1_2;
    u8 *temp_v1_3;

    temp_s1 = wk->owner;
    if (pshl_hit_stop_ck() == 0) {
        if (wk->routine_1 != 0) {
            temp_v1 = wk->routine_2;
            if (temp_v1 == 0) {
                wk->routine_2 = temp_v1 + 1;
                *(u8 *)&wk->unk_08F = 2;
                shell_char_move(wk);
            } else {
                temp_v1_2 = *(volatile u8 *)&wk->unk_08F - 1;
                *(u8 *)&wk->unk_08F = temp_v1_2;
                if ((u8)temp_v1_2 == 0) {
                    wk->work_status = WORK_STATUS_ACTIVE;
                    wk->routine_0 = ROUTINE_0_MOVE;
                    wk->routine_1 = 0;
                    wk->routine_2 = 0;
                    wk->step = 0;
                    pshl_tbl_set((s32) wk, (s32) (u8) wk->unk_020);
                }
            }
            return;
        }
        {
            temp_v0 = wk->timer2;
            if (temp_v0 != 0) {
                temp_v0_2 = temp_v0 - 1;
                wk->timer2 = temp_v0_2;
                if ((s16) temp_v0_2 == 0) {
                    temp_v1_3 = temp_s1->cd->anim;
                    shell_char_set(wk, &temp_v1_3[M2C_FIELD(temp_v1_3, s32 *, 8)], wk->strength + 0xA);
                }
            }
            if (screen_lr_ck(wk) == 0) {
                wk->disp_on = 0;
                wk->routine_0 += 1;
                wk->routine_1 = 0;
                wk->routine_2 = 0;
                wk->step = 0;
                goto block_15;
            }
            temp_v1_4 = wk->timer;
            wk->timer = temp_v1_4 - 1;
            if (temp_v1_4 <= 0) {
                wk->routine_0 += 1;
                wk->routine_1 = 0;
                wk->routine_2 = 0;
                wk->step = 0;
block_15:;
            }
            shell_char_move(wk);
            wk->pos_fx_x += wk->vel_x;
        }
    }
}

extern void (*pshl00_00_die_tbl__129[2])();
void pshl00_00_die();
void pshl00_00_die(PLW *wk) {
    pshl00_00_die_tbl__129[wk->routine_1]();
}

void pshl00_00_die0(PLW *wk);
void pshl00_00_die0(PLW *wk) {
    PLW *temp_v1;
    PLW *temp_a1;
    s8 temp_v1_2;
    u8 *temp_a1_2;
    u8 *temp_a1_3;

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
    temp_a1_2 = temp_v1->cd->anim;
    temp_v1_2 = wk->unk_020;
    temp_a1_3 = &temp_a1_2[M2C_FIELD(temp_a1_2, s32 *, 8)];
    if (temp_v1_2 == 0) {
        shell_char_set(wk, temp_a1_3, 7);
        return;
    }
    if (temp_v1_2 == 1) {
        shell_char_set(wk, temp_a1_3, 8);
        return;
    }
    shell_char_set(wk, temp_a1_3, 9);
}

void pshl00_00_die1();
void pshl00_00_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->routine_1 = 0;
    }
    shell_char_move();
}

void pshl00_00_ers(PLW *wk) {
    Push_hitck();
}
