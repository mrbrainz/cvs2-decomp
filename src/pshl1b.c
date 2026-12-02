#include "common.h"
#include "plw.h"
#include "m2c.h"
static void pls1b_pos_set_002AA7C0(PLW *wk);
typedef struct { f32 x, y, z; } V3f;
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK Push_hitck();
void pshl1b_00_ers();

extern u8 pshl1b_set_tbl__38[];
s32 pshl1b_set();
s32 pshl1b_set(PLW *arg0, s32 arg1) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, s32 *, 0x10) = (s32) (((s32 *)pshl1b_set_tbl__38)[(arg1 & 0xFF)]);
        M2C_FIELD(temp_v0, PLW **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) arg0->char_id;
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) arg0->slot;
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x20) = (s8) arg1;
        M2C_FIELD(temp_v0, u8 *, 0x142) = (u8) arg0->strength;
        M2C_FIELD(temp_v0, u8 *, 0x15C) = (u8) arg0->ratio;
        M2C_FIELD(temp_v0, s8 *, 0xAF) = (s8) arg0->side;
        M2C_FIELD(temp_v0, s16 *, 0x15A) = (s16) arg0->oricom_timer;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x24) = 2;
        M2C_FIELD(arg0, void **, 0x14) = temp_v0;
        arg0->shell_cnt += 1;
    }
    M2C_FIELD(arg0, void **, 0x3AC) = temp_v0;
    return (s32) temp_v0;
}

extern void (*pshl1b_00_jmp_tbl__45[])();
void pshl1b_00_move();
void pshl1b_00_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl1b_00_jmp_tbl__45[wk->routine_0]();
}

extern u8 pshl1b_00_spd_tbl[];
void pshl1b_00_int(PLW *wk);
void pshl1b_00_int(PLW *wk) {
    PLW *temp_s0;
    s32 var_v0;
    u8 *temp_a0;
    u8 *temp_a1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    pshl_tbl_set((s32) wk, 9);
    temp_a0 = temp_s0->cd->anim;
    temp_a1 = &temp_a0[M2C_FIELD(temp_a0, s32 *, 8)];
    if (wk->unk_020 == 0) {
        shell_char_set(wk, temp_a1, wk->strength + 3);
    } else {
        shell_char_set(wk, temp_a1, wk->strength + 6);
    }
    if (temp_s0->dir != 0) {
        var_v0 = (((s32 *)pshl1b_00_spd_tbl)[wk->strength]);
    } else {
        var_v0 = -(((s32 *)pshl1b_00_spd_tbl)[wk->strength]);
    }
    wk->vel_x = var_v0;
    wk->vel_y = 0;
    pls1b_pos_set_002AA7C0(wk);
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->timer = (wk->strength * 2) + 0xA;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

M2C_UNK shell_char_move();
void pshl1b_00_mov(PLW *wk);
void pshl1b_00_mov(PLW *wk) {
    s16 temp_v0;
    s32 temp_v1;
    s32 temp_v1_2;
    PLW *temp_s0;

    temp_s0 = wk->owner;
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
                    pshl_tbl_set((s32) wk, 9);
                }
            }
            return;
        }
        if ((u8) temp_s0->unk_190[2] != 0) {
            wk->routine_0 += 1;
            wk->routine_1 = 0;
            wk->routine_2 = 0;
            wk->step = 0;
            wk->disp_on = 0;
            wk->work_status = WORK_STATUS_HIT;
            goto block_19;
        }
        temp_v0 = wk->timer - 1;
        wk->timer = temp_v0;
        if ((s16) temp_v0 <= 0) {
            wk->routine_0 += 1;
            wk->routine_1 = 0;
            wk->routine_2 = 0;
            wk->step = 0;
            goto block_19;
        }
        if ((temp_s0->routine_2 != 7) || (temp_s0->frm_03 != -1)) {
            wk->routine_0 += 1;
            wk->routine_1 = 0;
            wk->routine_2 = 0;
            wk->step = 0;
        }
block_19:
        pls1b_pos_set_002AA7C0(wk);
        shell_char_move(wk);
    }
}

extern void (*pshl1b_01_jmp_tbl__90[])();
void pshl1b_01_move();
void pshl1b_01_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl1b_01_jmp_tbl__90[wk->routine_0]();
}

extern u8 pshl1b_damage_tbl[];
void pshl1b_01_int(PLW *wk);
void pshl1b_01_int(PLW *wk) {
    PLW *temp_s0;
    s32 var_v0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->vital = (((s32 *)pshl1b_damage_tbl)[wk->strength]);
    wk->unk_146 = (s16) wk->vital;
    if (wk->unk_020 == 2) {
        pshl_tbl_set((s32) wk, (s32) wk->strength);
    } else {
        pshl_tbl_set((s32) wk, (wk->strength + 3) & 0xFF);
    }
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], (s32) temp_s0->strength);
    if (temp_s0->dir != 0) {
        var_v0 = (((s32 *)pshl1b_00_spd_tbl)[wk->strength]);
    } else {
        var_v0 = -(((s32 *)pshl1b_00_spd_tbl)[wk->strength]);
    }
    wk->vel_x = var_v0;
    wk->vel_y = 0;
    pls1b_pos_set_002AA7C0(wk);
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->timer = 0x3C;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void pshl1b_01_mov(PLW *wk);
void pshl1b_01_mov(PLW *wk) {
    PLW *temp_s0;
    s16 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    u16 temp_a0;

    temp_s0 = wk->owner;
    if (pshl_hit_stop_ck() == 0) {
        pls1b_pos_set_002AA7C0(wk);
        if ((u8) temp_s0->unk_190[2] != 0) {
            wk->routine_0 += 1;
            wk->routine_1 = 0;
            wk->routine_2 = 0;
            wk->step = 0;
            wk->disp_on = 0;
            wk->work_status = WORK_STATUS_HIT;
            goto block_18;
        }
        temp_v1 = wk->timer - 1;
        wk->timer = temp_v1;
        if ((s16) temp_v1 <= 0) {
            wk->routine_0 += 1;
            wk->routine_1 = 0;
            wk->routine_2 = 0;
            wk->step = 0;
            goto block_18;
        }
        if ((temp_s0->routine_2 != 8) || ((temp_a0 = (u16) temp_s0->sp_id, (temp_a0 != 3)) && (temp_a0 != 4)) || (temp_s0->frm_03 != -1)) {
            wk->routine_0 += 1;
            wk->routine_1 = 0;
            wk->routine_2 = 0;
            wk->step = 0;
block_18:
            goto block_19;
        }
        if (wk->routine_1 != 0) {
            temp_v1_2 = wk->routine_2;
            if (temp_v1_2 == 0) {
                wk->routine_2 = temp_v1_2 + 1;
                *(u8 *)&wk->unk_08F = 2;
                shell_char_move(wk);
            } else {
                temp_v1_3 = *(volatile u8 *)&wk->unk_08F - 1;
                *(u8 *)&wk->unk_08F = temp_v1_3;
                if ((u8)temp_v1_3 == 0) {
                    wk->work_status = WORK_STATUS_ACTIVE;
                    wk->routine_0 = ROUTINE_0_MOVE;
                    wk->routine_1 = 0;
                    wk->routine_2 = 0;
                    wk->step = 0;
                    if (wk->unk_020 == 2) {
                        pshl_tbl_set((s32) wk, (s32) wk->strength);
                    } else {
                        pshl_tbl_set((s32) wk, (wk->strength + 3) & 0xFF);
                    }
                }
            }
            return;
        }
        {
block_19:
            shell_char_move(wk);
        }
    }
}

extern void (*pshl1b_02_jmp_tbl__142[])();
void pshl1b_02_move();
void pshl1b_02_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl1b_02_jmp_tbl__142[wk->routine_0]();
}

void pshl1b_02_int(PLW *wk);
void pshl1b_02_int(PLW *wk) {
    PLW *temp_s0;
    s32 var_v0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->vital = (s16) wk->strength;
    wk->unk_146 = (s16) wk->vital;
    pshl_tbl_set((s32) wk, (wk->strength + 6) & 0xFF);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], wk->strength + 3);
    if (temp_s0->dir != 0) {
        var_v0 = (((s32 *)pshl1b_00_spd_tbl)[wk->strength]);
    } else {
        var_v0 = -(((s32 *)pshl1b_00_spd_tbl)[wk->strength]);
    }
    wk->vel_x = var_v0;
    wk->vel_y = 0;
    pls1b_pos_set_002AA7C0(wk);
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->timer = (wk->strength * 2) + 0xA;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void pshl1b_02_mov(PLW *wk);
void pshl1b_02_mov(PLW *wk) {
    s16 temp_v0;
    s32 temp_v1;
    s32 temp_v1_2;
    PLW *temp_s0;

    temp_s0 = wk->owner;
    if (pshl_hit_stop_ck() == 0) {
        if (wk->routine_1 != 0) {
            temp_v1 = wk->routine_2;
            if (temp_v1 == 0) {
                wk->routine_2 = temp_v1 + 1;
                *(u8 *)&wk->unk_08F = 4;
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
                    pshl_tbl_set((s32) wk, (wk->strength + 6) & 0xFF);
                }
            }
            return;
        }
        if ((u8) temp_s0->unk_190[2] != 0) {
            wk->routine_0 += 1;
            wk->routine_1 = 0;
            wk->routine_2 = 0;
            wk->step = 0;
            wk->disp_on = 0;
            wk->work_status = WORK_STATUS_HIT;
            return;
        }
        temp_v0 = wk->timer - 1;
        wk->timer = temp_v0;
        if ((s16) temp_v0 <= 0) {
            wk->routine_0 += 1;
            wk->routine_1 = 0;
            wk->routine_2 = 0;
            wk->step = 0;
            goto block_19;
        }
        if ((temp_s0->routine_2 != 7) || (temp_s0->frm_03 != -1)) {
            wk->routine_0 += 1;
            wk->routine_1 = 0;
            wk->routine_2 = 0;
            wk->step = 0;
        }
block_19:
        shell_char_move(wk);
        pls1b_pos_set_002AA7C0(wk);
    }
}

extern void (*pshl1b_00_die_tbl__184[2])();
void pshl1b_00_die();
void pshl1b_00_die(PLW *wk) {
    pshl1b_00_die_tbl__184[wk->routine_1]();
}

void pshl1b_00_die0(PLW *wk);
void pshl1b_00_die0(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_v1;
    u8 *temp_a1;
    u8 *temp_a1_2;

    temp_s0 = wk->owner;
    temp_v1 = temp_s0->opp;
    wk->routine_1 += 1;
    if (wk->unk_14F[2] != 0) {
        temp_v1->shell_cnt -= 1;
        if (temp_v1->shell == wk) {
            temp_v1->shell = 0;
        }
    } else {
        temp_s0->shell_cnt -= 1;
        temp_s0->shell = 0;
    }
    temp_a1 = temp_s0->cd->anim;
    temp_a1_2 = &temp_a1[M2C_FIELD(temp_a1, s32 *, 8)];
    if ((wk->unk_020 == 2) || (wk->unk_020 == 3)) {
        shell_char_set(wk, temp_a1_2, 9);
    } else {
        shell_char_set(wk, temp_a1_2, 0xA);
    }
    if (wk == temp_s0->link) {
        temp_s0->link = 0;
    }
}

void pshl1b_00_die1();
void pshl1b_00_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->routine_1 = 0;
    }
    shell_char_move();
}

void pshl1b_00_ers(PLW *wk) {
    wk->no_atk_flag = 0;
    Push_hitck();
}

extern struct { s16 x; s16 y; } pls1b_pos_tbl__216[];
static void pls1b_pos_set_002AA7C0(PLW *wk) {
    PLW *ow;
    s32 dx;

    ow = wk->owner;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&ow->pos_fx_x;
    if (ow->dir != 0) {
        dx = (s16)(ow->scale_x * pls1b_pos_tbl__216[wk->unk_020].x);
    } else {
        dx = -(s16)(ow->scale_x * pls1b_pos_tbl__216[wk->unk_020].x);
    }
    wk->pos_x += (s16)dx;
    wk->pos_y = wk->pos_y + (s32)(ow->scale_y * pls1b_pos_tbl__216[wk->unk_020].y);
}
