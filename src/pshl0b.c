#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 Push_hitck();
void pshl0b_00_ers();

extern u8 pshl0b_set_tbl__38[];
s32 pshl0b_set();
s32 pshl0b_set(PLW *arg0, s32 arg1) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, s32 *, 0x10) = (s32) (((s32 *)pshl0b_set_tbl__38)[(arg1 & 0xFF)]);
        M2C_FIELD(temp_v0, s8 *, 0x20) = (s8) arg1;
        M2C_FIELD(temp_v0, u8 *, 0x142) = (u8) arg0->strength;
        M2C_FIELD(temp_v0, s8 *, 0xAF) = (s8) arg0->side;
        M2C_FIELD(temp_v0, s16 *, 0x15A) = (s16) arg0->oricom_timer;
        M2C_FIELD(temp_v0, u8 *, 0x15C) = (u8) arg0->ratio;
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) arg0->slot;
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, PLW **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) arg0->char_id;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x24) = 2;
    }
    M2C_FIELD(arg0, void **, 0x3AC) = temp_v0;
    return (s32) temp_v0;
}

extern void (*pshl0b_00_jmp_tbl__45[])();
void pshl0b_00_move();
void pshl0b_00_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl0b_00_jmp_tbl__45[wk->routine_0]();
}

extern void (*pshl0b_01_jmp_tbl__53[])();
void pshl0b_01_move();
void pshl0b_01_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl0b_01_jmp_tbl__53[wk->routine_0]();
}

typedef struct { f32 x, y, z; } V3f;
s32 fptosi(f32);
extern s32 pshl0b_00_spd_tbl[];
extern u8 pshl0b_00_time_tbl[];
void pshl0b_00_int(PLW *wk);
void pshl0b_00_int(PLW *wk) {
    PLW *temp_s0;
    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    if (wk->unk_020 == 4) {
        wk->vital = wk->strength + 2;
    } else {
        wk->vital = 0;
    }
    wk->unk_146 = wk->vital;
    pshl_tbl_set((s32) wk, (s32) (u8) wk->unk_020);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], (s32) wk->strength);
    wk->vel_x = pshl0b_00_spd_tbl[wk->strength];
    wk->vel_y = 0;
    if (temp_s0->dir == 0) {
        wk->vel_x = -wk->vel_x;
        temp_s2 = temp_s0->pos_x;
        wk->pos_x = temp_s2 - fptosi(89.0f * temp_s0->scale_x);
    } else {
        temp_s2_2 = temp_s0->pos_x;
        wk->pos_x = temp_s2_2 + fptosi(89.0f * temp_s0->scale_x);
    }
    
    temp_s2_3 = temp_s0->pos_y;
    wk->pos_y = temp_s2_3 + fptosi(54.0f * temp_s0->scale_y);
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)&wk->scale_x = *(V3f *)&temp_s0->scale_x;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->timer = (s16) *((u8 *)pshl0b_00_time_tbl + wk->strength);
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    wk->unk_154[0] = 1;
    wk->shl_kaesi_ok = 1;
    wk->shl_golf_ok = 1;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void pshl0b_01_int(PLW *wk);
void pshl0b_01_int(PLW *wk) {
    PLW *temp_s0;
    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->vital = wk->strength + 2;
    wk->unk_146 = wk->vital;
    pshl_tbl_set((s32) wk, (s32) (u8) wk->unk_020);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], wk->strength + 3);
    wk->unk_022 = wk->frm_03;
    wk->vel_x = 0x30000;
    wk->vel_y = 0;
    if (temp_s0->dir == 0) {
        wk->vel_x = -wk->vel_x;
        temp_s2 = temp_s0->pos_x;
        wk->pos_x = temp_s2 - fptosi(89.0f * temp_s0->scale_x);
    } else {
        temp_s2_2 = temp_s0->pos_x;
        wk->pos_x = temp_s2_2 + fptosi(89.0f * temp_s0->scale_x);
    }
    
    temp_s2_3 = temp_s0->pos_y;
    wk->pos_y = temp_s2_3 + fptosi(54.0f * temp_s0->scale_y);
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
    wk->unk_154[0] = 0;
    wk->shl_kaesi_ok = 0;
    wk->shl_golf_ok = 0;
    wk->timer2 = 0;
}

M2C_UNK shell_char_move();
void pshl0b_00_mov(PLW *wk);
void pshl0b_00_mov(PLW *wk) {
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

void pshl0b_01_mov(PLW *wk);
void pshl0b_01_mov(PLW *wk) {
    s16 temp_v1_3;
    s8 temp_v1;
    s32 temp_v1_2;

    if (pshl_hit_stop_ck() == 0) {
        if (wk->routine_1 != 0) {
            temp_v1 = wk->routine_2;
            if (temp_v1 == 0) {
                wk->routine_2 = temp_v1 + 1;
                wk->unk_08F = 2;
                shell_char_move(wk);
                goto exit_first;
            } else {
                temp_v1_2 = *(u8 *)&wk->unk_08F - 1;
                wk->unk_08F = temp_v1_2;
                if ((u8)temp_v1_2 == 0) {
                    wk->work_status = WORK_STATUS_ACTIVE;
                    wk->routine_0 = ROUTINE_0_MOVE;
                    wk->routine_1 = 0;
                    wk->routine_2 = 0;
                    wk->step = 0;
                    pshl_tbl_set((s32) wk, (s32) (u8) wk->unk_020);
                }
            }
        exit_first:
            return;
        } else {
            if (wk->unk_022 != wk->frm_03) {
                wk->unk_022 = wk->frm_03;
                if (wk->vital != 0) {
                    wk->vital = wk->vital - 1;
                    pshl_tbl_set((s32) wk, (s32) (u8) wk->unk_020);
                }
            }
            if (screen_lr_ck(wk) == 0) {
                wk->disp_on = 0;
                wk->routine_0 += 1;
                wk->routine_1 = 0;
                wk->routine_2 = 0;
                wk->step = 0;
                wk->timer2 = 1;
                goto block_17;
            }
            temp_v1_3 = wk->timer;
            wk->timer = temp_v1_3 - 1;
            if (temp_v1_3 <= 0) {
                wk->routine_0 += 1;
                wk->routine_1 = 0;
                wk->routine_2 = 0;
                wk->step = 0;
                wk->timer2 = 1;
                goto block_17;
            }
            if ((s8) wk->frm_flags < 0) {
                wk->routine_0 += 1;
                wk->routine_1 = 0;
                wk->routine_2 = 0;
                wk->step = 0;
                wk->timer2 = 1;
block_17:;
            }
            shell_char_move(wk);
            wk->pos_fx_x += wk->vel_x;
        }
    }
}

extern void (*pshl0b_04_jmp_tbl__124[])();
void pshl0b_04_move();
void pshl0b_04_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl0b_04_jmp_tbl__124[wk->routine_0]();
}

void pshl0b_04_int(PLW *wk);
void pshl0b_04_int(PLW *wk) {
    PLW *temp_s0;
    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->vital = (s16) wk->strength;
    wk->unk_146 = (s16) wk->vital;
    pshl_tbl_set((s32) wk, (s32) (u8) wk->unk_020);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], wk->strength + 0xF);
    wk->acc_x = 0;
    wk->vel_x = 0;
    wk->acc_y = 0;
    wk->vel_y = 0;
    if (temp_s0->dir == 0) {
        temp_s2 = temp_s0->pos_x;
        wk->pos_x = temp_s2 - fptosi(89.0f * temp_s0->scale_x);
    } else {
        temp_s2_2 = temp_s0->pos_x;
        wk->pos_x = temp_s2_2 + fptosi(89.0f * temp_s0->scale_x);
    }
    
    temp_s2_3 = temp_s0->pos_y;
    wk->pos_y = temp_s2_3 + fptosi(54.0f * temp_s0->scale_y);
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)&wk->scale_x = *(V3f *)&temp_s0->scale_x;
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
    wk->unk_154[0] = 0;
    wk->shl_kaesi_ok = 0;
    wk->shl_golf_ok = 0;
}

void pshl0b_04_mov(PLW *wk);
void pshl0b_04_mov(PLW *wk) {
    PLW *temp_s1;
    s8 temp_v1;
    s32 temp_v1_2;

    temp_s1 = wk->owner;
    if (pshl_hit_stop_ck() == 0) {
        if (wk->routine_1 != 0) {
            temp_v1 = wk->routine_2;
            if (temp_v1 == 0) {
                wk->routine_2 = temp_v1 + 1;
                *(u8 *)&wk->unk_08F = 0xC;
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
            if ((u8) temp_s1->unk_190[2] != 0) {
                wk->routine_0 += 1;
                wk->routine_1 = 0;
                wk->routine_2 = 0;
                wk->step = 0;
                wk->disp_on = 0;
                return;
            }
            if ((s8) wk->frm_flags < 0) {
                wk->routine_0 += 1;
                wk->routine_1 = 0;
                wk->routine_2 = 0;
                wk->step = 0;
            }
            shell_char_move(wk);
        }
    }
}

extern void (*pshl0b_00_die_tbl__157[2])();
void pshl0b_00_die();
void pshl0b_00_die(PLW *wk) {
    pshl0b_00_die_tbl__157[wk->routine_1]();
}

void pshl0b_00_die0();
void pshl0b_00_die0(PLW *wk) {
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_a1_3AC;
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_a2_3AC;
    PLW *temp_a1;
    PLW *temp_a2;
    u8 *temp_v1;

    temp_a1 = wk->owner;

    fa_temp_a1_3AC = (void *)temp_a1;
    temp_a2 = temp_a1->opp;
    fa_temp_a2_3AC = (void *)temp_a2;
    wk->routine_1 += 1;
    wk->work_status = WORK_STATUS_HIT;
    if (wk->unk_14F[2] != 0) {
        temp_a2->shell_cnt -= 1;
        if (temp_a2->shell == wk) {
            fa_temp_a2_3AC->v = 0;
        }
    } else {
        temp_a1->shell_cnt -= 1;
        fa_temp_a1_3AC->v = 0;
    }
    temp_v1 = temp_a1->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], wk->strength + 6);
}

void pshl0b_00_die1();
void pshl0b_00_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->routine_1 = 0;
    }
    shell_char_move();
}

extern void (*pshl0b_01_die_tbl__178[2])();
void pshl0b_01_die();
void pshl0b_01_die(PLW *wk) {
    pshl0b_01_die_tbl__178[wk->routine_1]();
}

void pshl0b_01_die0();
void pshl0b_01_die0(PLW *wk) {
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_a1_3AC;
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_a2_3AC;
    PLW *temp_a1;
    PLW *temp_a2;
    u8 *temp_a1_2;
    u8 *temp_a1_3;

    temp_a1 = wk->owner;

    fa_temp_a1_3AC = (void *)temp_a1;
    temp_a2 = temp_a1->opp;
    fa_temp_a2_3AC = (void *)temp_a2;
    wk->routine_1 += 1;
    wk->work_status = WORK_STATUS_HIT;
    if (wk->unk_14F[2] != 0) {
        temp_a2->shell_cnt -= 1;
        if (temp_a2->shell == wk) {
            fa_temp_a2_3AC->v = 0;
        }
    } else {
        temp_a1->shell_cnt -= 1;
        fa_temp_a1_3AC->v = 0;
    }
    temp_a1_2 = temp_a1->cd->anim;
    temp_a1_3 = &temp_a1_2[M2C_FIELD(temp_a1_2, s32 *, 8)];
    if (wk->timer2 != 0) {
        shell_char_set(wk, temp_a1_3, wk->strength + 9);
        return;
    }
    shell_char_set(wk, temp_a1_3, wk->strength + 0x15);
}

void pshl0b_01_die1();
void pshl0b_01_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->routine_1 = 0;
    }
    shell_char_move();
}

extern void (*pshl0b_04_die_tbl__202[2])();
void pshl0b_04_die();
void pshl0b_04_die(PLW *wk) {
    pshl0b_04_die_tbl__202[wk->routine_1]();
}

void pshl0b_04_die0();
void pshl0b_04_die0(PLW *wk) {
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_a1_3AC;
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_a2_3AC;
    PLW *temp_a1;
    PLW *temp_a2;

    temp_a1 = wk->owner;

    fa_temp_a1_3AC = (void *)temp_a1;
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
    wk->work_status = WORK_STATUS_HIT;
}

void pshl0b_04_die1(void *arg0, void *arg1);
void pshl0b_04_die1(void *arg0, void *arg1) {
    void *var_a1;

    if (M2C_FIELD(arg0, s8 *, 0xB3) < 0) {
        var_a1 = M2C_FIELD(arg0, void **, 0x18);
        M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
        M2C_FIELD(arg0, s8 *, 5) = 0;
        M2C_FIELD(var_a1, s8 *, 0x3C3) = 1;
    }
    shell_char_move(arg0);
}

void pshl0b_00_ers(PLW *wk) {
    Push_hitck();
}
