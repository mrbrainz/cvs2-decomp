#include "common.h"
#include "plw.h"
#include "m2c.h"
extern void (*pshl26_jmp_tbl__44[])();
static void pshl26_move();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK Push_hitck();
void pshl26_ers();

s32 pshl26_set();
s32 pshl26_set(PLW *arg0, s32 arg1) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))pshl26_move;
        temp_v0->owner = arg0;
        temp_v0->char_id = (s8) arg0->char_id;
        temp_v0->pl_slot = (s8) arg0->slot;
        temp_v0->is_square = 0;
        temp_v0->unk_020 = (s8) arg1;
        temp_v0->strength = (u8) arg0->strength;
        temp_v0->side = (s8) arg0->side;
        temp_v0->oricom_timer = (s16) arg0->oricom_timer;
        temp_v0->ratio = (u8) arg0->ratio;
        temp_v0->work_status = WORK_STATUS_ACTIVE;
        arg0->link = temp_v0;
        arg0->shell_cnt += 1;
    }
    arg0->shell = temp_v0;
    return (s32) temp_v0;
}

static void pshl26_move(PLW *wk) {
    pshl26_jmp_tbl__44[wk->unk_020]();
}

extern void (*pshl26_00_jmp_tbl__49[])();
void pshl26_00_move();
void pshl26_00_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl26_00_jmp_tbl__49[wk->routine_0]();
}

void pshl_tbl_set(s32, s32);
s32 fptosi(f32);
extern s32 pshl26_00_spd_tbl[];
void pshl26_00_int(PLW *wk);
void pshl26_00_int(PLW *wk) {
    PLW *temp_s0;
    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    s32 var_v0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = 1;
    wk->shl_kaesi_ok = 1;
    wk->shl_golf_ok = 1;
    wk->vital = 0;
    wk->unk_146 = wk->vital;
    pshl_tbl_set((s32) wk, 0);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], (s32) wk->strength);
    wk->vel_x = pshl26_00_spd_tbl[wk->strength];
    wk->vel_y = 0;
    if (temp_s0->dir == 0) {
        wk->vel_x = -wk->vel_x;
        temp_s2 = temp_s0->pos_x;
        wk->pos_x = temp_s2 - fptosi(36.0f * temp_s0->scale_x);
    } else {
        temp_s2_2 = temp_s0->pos_x;
        wk->pos_x = temp_s2_2 + fptosi(36.0f * temp_s0->scale_x);
    }
    temp_s2_3 = temp_s0->pos_y;
    wk->pos_y = temp_s2_3 + fptosi(52.0f * temp_s0->scale_y);
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    wk->scale_x = 1.0f;
    wk->scale_y = 1.0f;
    wk->obj_prio = 2;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->timer = 0xB4;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

M2C_UNK shell_char_move();
void pshl26_00_mov(PLW *wk);
void pshl26_00_mov(PLW *wk) {
    s16 temp_v1_3;
    s8 temp_v1;
    s32 temp_v1_2;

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
            if (screen_lr_ck(wk) == 0) {
                wk->disp_on = 0;
                wk->routine_0 += 1;
                wk->routine_1 = 0;
                wk->routine_2 = 0;
                wk->step = 0;
                goto block_11;
            }
            temp_v1_3 = wk->timer;
            wk->timer = temp_v1_3 - 1;
            if (temp_v1_3 <= 0) {
                wk->routine_0 += 1;
                wk->routine_1 = 0;
                wk->routine_2 = 0;
                wk->step = 0;
block_11:;
            }
            shell_char_move(wk);
            if (wk->frm_03 == 0) {
                wk->pos_fx_x += wk->vel_x;
            }
        }
    }
}

extern void (*pshl26_00_die_tbl__87[2])();
void pshl26_00_die();
void pshl26_00_die(PLW *wk) {
    pshl26_00_die_tbl__87[wk->routine_1]();
}

void pshl26_00_die0();
void pshl26_00_die0(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_v1;
    u8 *temp_v1_2;

    temp_s0 = wk->owner;
    temp_v1 = temp_s0->opp;
    wk->routine_1 += 1;
    wk->disp_flags |= 0x20;
    if (wk->unk_14F[2] != 0) {
        temp_v1->shell_cnt -= 1;
        if (temp_v1->shell == wk) {
            temp_v1->shell = 0;
        }
    } else {
        temp_s0->shell_cnt -= 1;
        temp_s0->shell = 0;
    }
    temp_v1_2 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1_2[M2C_FIELD(temp_v1_2, s32 *, 8)], 0xC);
    if (wk == temp_s0->link) {
        temp_s0->link = 0;
    }
}

void pshl26_00_die1();
void pshl26_00_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->routine_1 = 0;
    }
    shell_char_move();
}

extern void (*pshl26_01_jmp_tbl__110[])();
void pshl26_01_move();
void pshl26_01_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl26_01_jmp_tbl__110[wk->routine_0]();
}

void pshl26_01_int(PLW *wk);
void pshl26_01_int(PLW *wk) {
    PLW *temp_s0;
    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = -1;
    wk->shl_kaesi_ok = 0;
    wk->shl_golf_ok = 0;
    wk->vital = wk->strength + 1;
    wk->unk_146 = (s16) wk->vital;
    pshl_tbl_set((s32) wk, 1);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], temp_s0->strength + 3);
    if (temp_s0->dir == 0) {
        temp_s2 = temp_s0->pos_x;
        wk->pos_x = temp_s2 - fptosi(54.0f * temp_s0->scale_x);
    } else {
        temp_s2_2 = temp_s0->pos_x;
        wk->pos_x = temp_s2_2 + fptosi(54.0f * temp_s0->scale_x);
    }
    temp_s2_3 = temp_s0->pos_y;
    wk->pos_y = temp_s2_3 + fptosi(60.0f * temp_s0->scale_y);
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    wk->scale_z_bits = 0x3F800000;
    wk->scale_y = 1.0f;
    wk->scale_x = 1.0f;
    wk->obj_prio = temp_s0->obj_prio;
    wk->sort_prio = -1;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->timer = 0x1E;
    wk->timer2 = temp_s0->strength + 1;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    (*(&wk->pal_id + (1))) = 4;
    (*(&wk->pal_id + (2))) = 1;
}

void pshl26_01_mov(PLW *wk);
void pshl26_01_mov(PLW *wk) {
    PLW *temp_s0;
    s16 temp_v0;
    s16 temp_v1_3;
    s8 temp_v1;
    s32 temp_v1_2;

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
                    temp_v0 = wk->timer2 - 1;
                    wk->timer2 = temp_v0;
                    if ((s16) temp_v0 != 0) {
                        wk->work_status = WORK_STATUS_ACTIVE;
                    }
                    wk->routine_0 = ROUTINE_0_MOVE;
                    wk->routine_1 = 0;
                    wk->routine_2 = 0;
                    wk->step = 0;
                    if (wk->vital == 0) {
                        wk->vital = 1;
                    }
                    pshl_tbl_set((s32) wk, 1);
                }
            }
            return;
        }
        {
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
                    wk->work_status = WORK_STATUS_HIT;
                }
            }
            if ((u8) temp_s0->unk_190[2] != 0) {
                wk->disp_on = 0;
                wk->work_status = WORK_STATUS_HIT;
                wk->routine_0 = ROUTINE_0_DIE;
                wk->routine_1 = 0;
                wk->routine_2 = 0;
                wk->step = 0;
            }
            shell_char_move(wk);
            wk->obj_prio = temp_s0->obj_prio;
            wk->sort_prio = -1;
        }
    }
}

extern void (*pshl26_01_die_tbl__152[2])();
void pshl26_01_die();
void pshl26_01_die(PLW *wk) {
    pshl26_01_die_tbl__152[wk->routine_1]();
}

void pshl26_01_die0();
void pshl26_01_die0(PLW *wk) {
    PLW *temp_a2;
    PLW *temp_a3;

    temp_a2 = wk->owner;
    temp_a3 = temp_a2->opp;
    wk->routine_1 += 1;
    wk->disp_flags |= 0x20;
    wk->timer = 0xA;
    if (wk->unk_14F[2] != 0) {
        temp_a3->shell_cnt -= 1;
        if (temp_a3->shell == wk) {
            temp_a3->shell = 0;
        }
    } else {
        temp_a2->shell_cnt -= 1;
        temp_a2->shell = 0;
    }
    wk->alpha = 0.5f;
    if (wk == temp_a2->link) {
        temp_a2->link = 0;
    }
}

void pshl26_01_die1();
void pshl26_01_die1(PLW *wk) {
    s16 temp_v0;

    temp_v0 = wk->timer - 1;
    wk->timer = temp_v0;
    if ((s16) temp_v0 == 0) {
        wk->routine_0 += 1;
        wk->routine_1 = 0;
    }
    wk->scale_x = (f32) (wk->scale_x - 0.1f);
    wk->scale_y = (f32) (wk->scale_y - 0.1f);
    shell_char_move();
}

extern void (*pshl26_02_jmp_tbl__176[])();
void pshl26_02_move();
void pshl26_02_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl26_02_jmp_tbl__176[wk->routine_0]();
}

void pshl26_02_int(PLW *wk);
void pshl26_02_int(PLW *wk) {
    PLW *temp_s0;
    s32 temp_s2;
    u8 *temp_a1;
    u8 *temp_a1_2;
    PLW **p;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    p = (PLW **)&temp_s0->unk_3C0;
    if (wk->unk_020 == 2) {
        *p = wk;
        wk->work_status = WORK_STATUS_ACTIVE;
    } else {
        p[1] = wk;
        wk->work_status = WORK_STATUS_ACTIVE;
    }
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = 0;
    wk->shl_kaesi_ok = 0;
    wk->shl_golf_ok = 0;
    wk->vital = 3;
    wk->unk_146 = wk->vital;
    if (wk->oricom_timer == 0) {
        pshl_tbl_set((s32) wk, 2);
    } else {
        pshl_tbl_set((s32) wk, 4);
    }
    temp_a1 = temp_s0->cd->anim;
    temp_a1_2 = &temp_a1[M2C_FIELD(temp_a1, s32 *, 8)];
    if (wk->unk_020 == 2) {
        shell_char_set(wk, temp_a1_2, temp_s0->strength + 6);
    } else {
        shell_char_set(wk, temp_a1_2, temp_s0->strength + 0xD);
    }
    if (temp_s0->dir == 0) {
        wk->pos_x = temp_s0->pos_x;
    } else {
        wk->pos_x = temp_s0->pos_x;
    }
    temp_s2 = temp_s0->pos_y;
    wk->pos_y = temp_s2 + fptosi(64.0f * temp_s0->scale_y);
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    wk->scale_z = 1.0f;
    wk->scale_y = 1.0f;
    wk->scale_x = 1.0f;
    wk->obj_prio = 2;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    if (wk->unk_020 == 3) {
        wk->dir ^= 1;
    }
    wk->timer = 0x24;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x40;
    wk->unk_0A8[2] = 0x40;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
    wk->timer = (temp_s0->strength + 3) << 5;
    wk->timer2 = 0;
}

void pshl26_02_die();
extern void (*pshl26_02_mov_tbl__205[])();
void pshl26_02_mov(PLW *wk);
void pshl26_02_mov(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    if (pshl_hit_stop_ck() == 0) {
        if (wk->routine_1 != 0) {
            wk->routine_0 = ROUTINE_0_MOVE;
            wk->routine_1 = 0;
            wk->routine_2 = 0;
            wk->step = 0;
            wk->vital = 3;
            wk->unk_146 = 3;
            if (wk->oricom_timer == 0) {
                pshl_tbl_set((s32) wk, 2);
            } else {
                pshl_tbl_set((s32) wk, 4);
            }
            return;
        }
        pshl26_02_mov_tbl__205[wk->step](wk);
        if (screen_lr_ck(wk) == 0) {
            wk->disp_on = 0;
            wk->routine_0 += 1;
            wk->routine_1 = 0;
            wk->routine_2 = 0;
            wk->step = 0;
            return;
        }
        if ((u8) temp_s0->unk_190[2] != 0) {
            wk->work_status = WORK_STATUS_HIT;
            wk->disp_on = 0;
            wk->routine_0 += 1;
            wk->routine_1 = 0;
            wk->routine_2 = 0;
            wk->step = 0;
            pshl26_02_die(wk);
            return;
        }
        if ((u16) temp_s0->sp_id != SP_ATH_SHINING_CRYSTAL_BIT || temp_s0->step < 2) {
            wk->work_status = WORK_STATUS_HIT;
            wk->disp_on = 0;
            wk->routine_0 += 1;
            wk->routine_1 = 0;
            wk->routine_2 = 0;
            wk->step = 0;
            pshl26_02_die(wk);
        } else {
            shell_char_move(wk);
        }
    }
}

void pshl26_02_mov0(PLW *wk);
void pshl26_02_mov0(PLW *wk) {
    PLW *temp_s0;
    s16 temp_v1_2;

    temp_s0 = wk->owner;
    if (wk->unk_020 == 2) {
        wk->pos_fx_x = temp_s0->pos_fx_x;
    } else {
        wk->pos_fx_x = temp_s0->pos_fx_x;
    }
    wk->pos_fx_y = temp_s0->pos_fx_y + (s32)(4194304.0f * temp_s0->scale_y);
    if (wk->unk_020 == 2) {
        wk->pos_fx_x = wk->pos_fx_x - (aaSin(temp_s0->timer2) << 6);
    } else {
        wk->pos_fx_x = wk->pos_fx_x + (aaSin(temp_s0->timer2) << 6);
    }
    wk->pos_fx_y = (aaSin(temp_s0->timer2) << 6) + wk->pos_fx_y;
    if ((u16) temp_s0->timer2 == 0) {
        wk->work_status = WORK_STATUS_ACTIVE;
        wk->no_atk_flag = 0;
    }
    if (temp_s0->unk_022 != 0) {
        wk->step = 2;
        wk->vel_x = (temp_s0->pos_fx_x - wk->pos_fx_x) / 8;
        wk->vel_y = (s32)((((f32) temp_s0->pos_fx_y + (8.388608e6f * temp_s0->scale_y)) - (f32) wk->pos_fx_y) / 8.0f);
        wk->acc_x = 0;
        wk->acc_y = 0;
        wk->timer = 8;
        return;
    }
    temp_v1_2 = wk->timer - 1;
    wk->timer = temp_v1_2;
    if (((s16) temp_v1_2 == 0) || (temp_s0->timer == 0)) {
        wk->step += 1;
        wk->timer = 0x24;
        wk->timer2 = 0;
        wk->unk_08F = 0;
        wk->work_status = WORK_STATUS_HIT;
        wk->no_atk_flag = 1;
    }
}

void pshl26_02_mov1(PLW *wk);
void pshl26_02_mov1(PLW *wk) {
    PLW *temp_s0;
    s16 temp_v1_2;
    s32 temp_v1;

    temp_s0 = wk->owner;
    if (wk->unk_020 == 2) {
        wk->pos_x -= (s16) (((u8) wk->unk_08F * aaCos(wk->timer2)));
        wk->pos_y -= (s16) ((u8) wk->unk_08F * aaSin(wk->timer2));
    } else {
        wk->pos_x += (s16) (((u8) wk->unk_08F * aaCos(wk->timer2)));
        wk->pos_y += (s16) ((u8) wk->unk_08F * aaSin(wk->timer2));
    }
    if (temp_s0->unk_022 != 0) {
        wk->step = 2;
        temp_v1 = temp_s0->pos_fx_x - wk->pos_fx_x;
        wk->vel_x = temp_v1 / 8;
        wk->vel_y = (s32)((((f32) temp_s0->pos_fx_y + (8.388608e6f * temp_s0->scale_y)) - (f32) wk->pos_fx_y) / 8.0f);
        wk->acc_x = 0;
        wk->acc_y = 0;
        wk->timer = 8;
        return;
    }
    wk->timer2 += 0x1000;
    (*(u8 *)&wk->unk_08F)++;
    temp_v1_2 = wk->timer - 1;
    wk->timer = temp_v1_2;
    if ((s16) temp_v1_2 == 0) {
        wk->routine_0 += 1;
        wk->routine_1 = 0;
        wk->disp_on = 0;
    }
}

void pshl26_02_mov2();
void pshl26_02_mov2(PLW *wk) {
    s16 temp_v1;

    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->routine_0 += 1;
        wk->routine_1 = 0;
        wk->disp_on = 0;
        return;
    }
    wk->pos_fx_x = (s32) (wk->pos_fx_x + wk->vel_x);
    wk->pos_fx_y = (s32) (wk->pos_fx_y + wk->vel_y);
}

extern void (*pshl26_02_die_tbl__261[2])();
void pshl26_02_die(PLW *wk) {
    pshl26_02_die_tbl__261[wk->routine_1]();
}

void pshl26_02_die0(PLW *wk);
void pshl26_02_die0(PLW *wk) {
    PLW *temp_a2;
    PLW *temp_a3;
    s32 *temp_t0;

    temp_a2 = wk->owner;
    temp_a3 = temp_a2->opp;
    wk->disp_on = 0;
    wk->routine_1 += 1;
    wk->timer = 1;
    temp_t0 = (s32 *)((u8 *)temp_a2 + 0x3C0);
    if (wk->unk_14F[2] != 0) {
        temp_a3->shell_cnt -= 1;
        if (temp_a3->shell == wk) {
            temp_a3->shell = 0;
        }
    } else {
        temp_a2->shell_cnt -= 1;
        temp_a2->shell = 0;
    }
    if (wk == temp_a2->link) {
        temp_a2->link = 0;
    }
    if (wk->unk_020 == 2) {
        temp_t0[0] = 0;
        return;
    }
    temp_t0[1] = 0;
}

void pshl26_02_die1();
void pshl26_02_die1(PLW *wk) {
    s16 temp_v1;

    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->routine_0 += 1;
    }
}

extern void (*pshl26_04_jmp_tbl__286[])();
void pshl26_04_move();
void pshl26_04_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl26_04_jmp_tbl__286[wk->routine_0]();
}

static void pshl26_04_pos(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void pshl26_04_int();
void pshl26_04_int(PLW *arg0) {
    PLW *temp_s0;
    s8 temp_a2;
    u8 *temp_v1;

    temp_s0 = arg0->owner;
    arg0->routine_0 += 1;
    arg0->unk_022 = 0;
    arg0->cd = temp_s0->cd;
    arg0->unk_154[0] = 0;
    arg0->shl_kaesi_ok = 0;
    arg0->shl_golf_ok = 0;
    arg0->vital = arg0->strength + 1;
    arg0->unk_146 = (s16) arg0->vital;
    arg0->unk_14A[0] = 1;
    if (arg0->oricom_timer == 0) {
        pshl_tbl_set((s32) arg0, 3);
    } else {
        pshl_tbl_set((s32) arg0, 5);
    }
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(arg0, temp_v1 + M2C_FIELD(temp_v1, s32 *, 8), temp_s0->strength + 9);
    arg0->disp_flags = 0;
    arg0->color_b_bits = 0x3F800000;
    arg0->color_g_bits = 0x3F800000;
    arg0->color_r_bits = 0x3F800000;
    arg0->alpha_bits = 0x3F800000;
    arg0->scale_z_bits = 0x3F800000;
    arg0->scale_y_bits = 0x3F800000;
    arg0->scale_x_bits = 0x3F800000;
    arg0->obj_prio = 2;
    arg0->unk_0A5[0] = 1;
    arg0->disp_prio = (s16) temp_s0->disp_prio;
    arg0->dir = temp_s0->dir;
    arg0->disp_on = 1;
    arg0->timer = (s16) temp_s0->timer2;
    temp_a2 = temp_s0->air_flag;
    arg0->unk_021 = temp_a2;
    arg0->unk_0A8[1] = 0x10;
    arg0->unk_0A8[0] = 0x10;
    arg0->unk_0A8[3] = 0x20;
    arg0->unk_0A8[2] = 0x20;
    arg0->blend_src = BLEND_SRCALPHA;
    arg0->blend_dst = BLEND_ONE;
    pshl26_04_pos((s32) arg0, 0x10, (s32) temp_a2, 1);
}

extern u8 pshl26_04_pos_tbl__304[];
static void pshl26_04_pos(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    void *temp_s0;
    void *temp_s1;

    temp_s1 = (void *)arg0;
    temp_s0 = M2C_FIELD(temp_s1, void **, 0x18);
    if (M2C_FIELD(temp_s0, s8 *, 0xA4) == 0) {
        M2C_FIELD(temp_s1, s16 *, 0x3E) = M2C_FIELD(temp_s0, s16 *, 0x3E) + (s32)(M2C_FIELD(temp_s0, f32 *, 0x48) * (f32)*(s16 *)((u8 *)pshl26_04_pos_tbl__304 + (M2C_FIELD(temp_s0, s8 *, 0xB1) * 4)));
    } else {
        M2C_FIELD(temp_s1, s16 *, 0x3E) = M2C_FIELD(temp_s0, s16 *, 0x3E) - (s32)(M2C_FIELD(temp_s0, f32 *, 0x48) * (f32)*(s16 *)((u8 *)pshl26_04_pos_tbl__304 + (M2C_FIELD(temp_s0, s8 *, 0xB1) * 4)));
    }
    M2C_FIELD(temp_s1, s16 *, 0x42) = M2C_FIELD(temp_s0, s16 *, 0x42) + (s32)(M2C_FIELD(temp_s0, f32 *, 0x4C) * (f32)*(s16 *)((u8 *)(pshl26_04_pos_tbl__304 + 2) + (M2C_FIELD(temp_s0, s8 *, 0xB1) * 4)));
}

void pshl26_04_die();
extern void (*pshl26_04_mov_tbl__312[])();
void pshl26_04_mov(PLW *wk);
void pshl26_04_mov(PLW *wk) {
    PLW *temp_s0;
    s8 temp_v1;
    s32 temp_v1_2;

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
                    if (wk->oricom_timer == 0) {
                        pshl_tbl_set((s32) wk, 3);
                    } else {
                        pshl_tbl_set((s32) wk, 5);
                    }
                }
            }
            return;
        }
        {
            pshl26_04_mov_tbl__312[wk->unk_022](wk);
            if (screen_lr_ck(wk) == 0) {
                wk->disp_on = 0;
                wk->routine_0 += 1;
                wk->routine_1 = 0;
                wk->routine_2 = 0;
                wk->step = 0;
                return;
            }
            if (((u8) temp_s0->unk_190[2] != 0) && (wk->unk_022 == 0)) {
                wk->work_status = WORK_STATUS_HIT;
                wk->disp_on = 0;
                wk->routine_0 += 1;
                wk->routine_1 = 0;
                wk->routine_2 = 0;
                wk->step = 0;
                pshl26_04_die(wk);
                return;
            }
            shell_char_move(wk);
        }
    }
}

void pshl26_04_mov0(PLW *wk);
void pshl26_04_mov0(PLW *wk) {
    s32 uninit_a1;
    s32 uninit_a2;
    s32 uninit_a3;
    PLW *temp_s0;
    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    s32 temp_s2_4;
    s32 temp_s2_5;
    s32 temp_s2_6;
    s16 temp_v1;

    temp_s0 = wk->owner;
    pshl26_04_pos((s32) wk, uninit_a1, uninit_a2, uninit_a3);
    if (wk->no_atk_flag != 0) {
        temp_v1 = wk->unk_146;
        if (temp_v1 != 0) {
            wk->unk_146 = temp_v1 - 1;
            wk->no_atk_flag = 0;
        }
    }
    if (temp_s0->frm_03 != 0x77) {
        wk->unk_022 += 1;
        wk->timer2 = 0x20;
        wk->unk_14A[0] = 0;
        wk->no_atk_flag = 0;
        wk->work_status = WORK_STATUS_ACTIVE;
        if (temp_s0->air_flag != AIR_GROUND) {
            if (temp_s0->dir == 0) {
                temp_s2 = temp_s0->pos_x;
                wk->pos_x = temp_s2 + (s32)(-40.0f * temp_s0->scale_x);
            } else {
                temp_s2_2 = temp_s0->pos_x;
                wk->pos_x = temp_s2_2 + (s32)(40.0f * temp_s0->scale_x);
            }
            temp_s2_3 = temp_s0->pos_y;
            wk->pos_y = temp_s2_3 + (s32)(82.0f * temp_s0->scale_y);
        } else {
            if (temp_s0->dir == 0) {
                temp_s2_4 = temp_s0->pos_x;
                wk->pos_x = temp_s2_4 + (s32)(-56.0f * temp_s0->scale_x);
            } else {
                temp_s2_5 = temp_s0->pos_x;
                wk->pos_x = temp_s2_5 + (s32)(56.0f * temp_s0->scale_x);
            }
            temp_s2_6 = temp_s0->pos_y;
            wk->pos_y = temp_s2_6 + (s32)(52.0f * temp_s0->scale_y);
        }
        if ((u8) wk->unk_021 == 0) {
            wk->vel_x = 0x50000;
            wk->vel_y = 0;
            wk->acc_x = 0;
            wk->acc_y = 0;
        } else {
            wk->vel_x = 0x40000;
            wk->vel_y = -0x40000;
            wk->acc_x = 0;
            wk->acc_y = 0;
        }
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
        }
    }
}

void pshl26_04_mov1(PLW *wk);
void pshl26_04_mov1(PLW *wk) {
    PLW *temp_a2;
    s16 temp_a1;
    s16 temp_a1_2;
    s16 temp_v1;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_3;

    temp_a2 = wk->owner;
    wk->pos_fx_x += wk->vel_x;
    wk->pos_fx_y += wk->vel_y;
    if ((u8) wk->unk_021 == 0) {
        temp_v1 = wk->timer2 - 1;
        wk->timer2 = temp_v1;
        if ((s16) temp_v1 == 0) {
            wk->unk_022 += 1;
            temp_a1 = wk->timer;
            if (temp_a1 != 2) {
                var_v1 = 0x40000;
                switch (temp_a1) {                  /* switch 1; irregular */
                case 0:                             /* switch 1 */
                    wk->vel_x = 0x50000;
                    wk->vel_y = 0;
                    break;
                case 1:                             /* switch 1 */
                    wk->vel_x = 0x40000;
                    wk->vel_y = var_v1;
                    goto block_12;
                }
            } else {
                wk->vel_x = 0x30000;
                var_v1 = 0x50000;
                wk->vel_y = var_v1;
block_12:;
            }
            if (wk->dir == 0) {
                var_v1_2 = -wk->vel_x;
                wk->vel_x = var_v1_2;
                goto block_29;
            }
        }
    } else if (temp_a2->ground_y > (wk->pos_y - 0x40)) {
        wk->unk_022 += 1;
        temp_a1_2 = wk->timer;
        switch (temp_a1_2) {                        /* switch 2; irregular */
        case 0:                                     /* switch 2 */
            wk->vel_x = 0x50000;
            var_v1_3 = 0x8000;
            wk->vel_y = var_v1_3;
block_26:;
            break;
        case 1:                                     /* switch 2 */
            wk->vel_x = 0x50000;
            var_v1_3 = 0x10000;
            wk->vel_y = var_v1_3;
            goto block_26;
        case 2:                                     /* switch 2 */
            wk->vel_x = 0x50000;
            var_v1_3 = 0x18000;
            wk->vel_y = var_v1_3;
            goto block_26;
        }
        if (wk->dir == 0) {
            var_v1_2 = -wk->vel_x;
            wk->vel_x = var_v1_2;
block_29:;
        }
    }
}

void pshl26_04_mov2();
void pshl26_04_mov2(PLW *wk) {
    wk->pos_fx_x = (s32) (wk->pos_fx_x + wk->vel_x);
    wk->pos_fx_y = (s32) (wk->pos_fx_y + wk->vel_y);
}

extern void (*pshl26_04_die_tbl__385[2])();
void pshl26_04_die(PLW *wk) {
    pshl26_04_die_tbl__385[wk->routine_1]();
}

void pshl26_04_die0();
void pshl26_04_die0(PLW *wk) {
    PLW *temp_a1;
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    temp_a1 = temp_s0->opp;
    wk->routine_1 += 1;
    wk->timer = 1;
    if (wk->unk_14F[2] != 0) {
        temp_a1->shell_cnt -= 1;
        if (temp_a1->shell == wk) {
            temp_a1->shell = 0;
        }
    } else {
        temp_s0->shell_cnt -= 1;
        temp_s0->shell = 0;
    }
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], 0xC);
    if (wk == temp_s0->link) {
        temp_s0->link = 0;
    }
}

void pshl26_04_die1();
void pshl26_04_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->routine_1 = 0;
        wk->disp_on = 0;
    }
    shell_char_move();
}

void pshl26_ers(PLW *wk) {
    Push_hitck();
}
