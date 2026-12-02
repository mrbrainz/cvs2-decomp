#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK Push_hitck();
void pshl13_ers();

extern u8 adrs_13_tbl__38[];
s32 pshl13_00_set(); struct V3 { f32 x, y, z; }; extern s32 pshl13_00_spd_tbl__53[]; extern s16 range13_tbl[];
s32 pshl13_00_set(PLW *arg0, s32 arg1) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, s32 *, 0x10) = (s32) (((s32 *)adrs_13_tbl__38)[(arg1 & 0xFF)]);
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
        arg0->shell_cnt += 1;
    }
    M2C_FIELD(arg0, void **, 0x3AC) = temp_v0;
    return (s32) temp_v0;
}

extern void (*pshl13_00_jmp_tbl__45[])();
void pshl13_00_move();
void pshl13_00_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl13_00_jmp_tbl__45[wk->routine_0]();
}

void pshl13_00_int(PLW *wk);
void pshl13_00_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = 1;
    wk->shl_kaesi_ok = 1;
    wk->shl_golf_ok = 1;
    pshl_tbl_set((s32) wk, (u8) wk->unk_020);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], wk->strength + wk->unk_020 * 3);
    wk->vel_x = pshl13_00_spd_tbl__53[(wk->strength + wk->unk_020 * 3) * 2];
    wk->vel_y = pshl13_00_spd_tbl__53[(wk->strength + wk->unk_020 * 3) * 2 + 1];
    if (temp_s0->dir == 0) {
        wk->vel_x = -wk->vel_x;
        wk->pos_x = temp_s0->pos_x - (s32)(temp_s0->scale_x * (f32) range13_tbl[wk->unk_020 * 2]);
    } else {
        wk->pos_x = temp_s0->pos_x + (s32)(temp_s0->scale_x * (f32) range13_tbl[wk->unk_020 * 2]);
    }
    wk->pos_y = temp_s0->pos_y + (s32)(temp_s0->scale_y * (f32) range13_tbl[wk->unk_020 * 2 + 1]);
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(struct V3 *)&wk->scale_x = *(struct V3 *)&temp_s0->scale_x;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->timer = 0x64;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

M2C_UNK shell_char_move();
void pshl13_00_mov(PLW *wk);
void pshl13_00_mov(PLW *wk) {
    PLW *temp_s0;
    s16 temp_v1_3;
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
                    wk->step = 0;
                    pshl_tbl_set((s32) wk, (s32) (u8) wk->unk_020);
                }
            }
            return;
        }
        {
            wk->pos_fx_x += wk->vel_x;
            wk->pos_fx_y += wk->vel_y;
            if (screen_lr_ck(wk) == 0) {
                wk->routine_0 += 1;
                wk->disp_on = 0;
            } else {
                temp_v1_3 = wk->timer;
                wk->timer = temp_v1_3 - 1;
                if (temp_v1_3 <= 0) {
                    wk->routine_0 += 1;
                } else if (wk->pos_y < temp_s0->ground_y) {
                    wk->routine_0 += 1;
                    wk->routine_1 = 0;
                    wk->routine_2 = 0;
                    wk->step = 0;
                    pl_setoff_sd(wk);
                }
            }
            shell_char_move(wk);
        }
    }
}

extern void (*pshl13_01_jmp_tbl__83[])();
void pshl13_01_move();
void pshl13_01_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl13_01_jmp_tbl__83[wk->routine_0]();
}


extern s32 pshl13_01_spd_tbl__91[];
extern s16 range13_tbl[];
void pshl13_01_int(PLW *wk);
void pshl13_01_int(PLW *wk) {
    PLW *temp_s0;
    s16 var_v0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->vital = wk->strength * 2;
    if (wk->vital == 0) {
        wk->vital = 1;
    }
    wk->unk_146 = wk->vital;
    wk->unk_154[0] = 0;
    wk->shl_kaesi_ok = 0;
    wk->shl_golf_ok = 0;
    pshl_tbl_set((s32) wk, (wk->strength + wk->unk_020) & 0xFF);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, (s32 *) &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], wk->strength + 6);
    wk->vel_x = pshl13_01_spd_tbl__91[wk->strength * 2];
    wk->vel_y = pshl13_01_spd_tbl__91[wk->strength * 2 + 1];
    if (temp_s0->dir == 0) {
        wk->vel_x = -wk->vel_x;
        wk->pos_x = temp_s0->pos_x - (s32)(temp_s0->scale_x * (f32) (range13_tbl[wk->unk_020 * 2]));
    } else {
        wk->pos_x = temp_s0->pos_x + (s32)(temp_s0->scale_x * (f32) (range13_tbl[wk->unk_020 * 2]));
    }
    wk->pos_y = temp_s0->pos_y + (s32)(temp_s0->scale_y * (f32) range13_tbl[wk->unk_020 * 2 + 1]);
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(struct V3 *)&wk->scale_x = *(struct V3 *)&temp_s0->scale_x;
    wk->scale_x *= 0.3f;
    wk->scale_y *= 0.3f;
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
    wk->timer2 = (wk->strength * 2) + 7;
}

void pshl13_01_mov(PLW *wk) {
    PLW *temp_s1;
    s16 temp_a0;
    s16 temp_v1;
    s8 temp_v1_2;
    s32 temp_v1_3;

    temp_s1 = wk->owner;
    if (pshl_hit_stop_ck() == 0) {
        temp_v1 = wk->timer2;
        if (temp_v1 != 0) {
            wk->timer2 = temp_v1 - 1;
            wk->scale_x += 0.1f * temp_s1->scale_x;
            wk->scale_y += 0.1f * temp_s1->scale_y;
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
                    pshl_tbl_set((s32) wk, (wk->strength + wk->unk_020) & 0xFF);
                }
            }
            return;
        }
        wk->pos_fx_x += wk->vel_x;
        temp_a0 = wk->timer;
        wk->timer = temp_a0 - 1;
        if (temp_a0 <= 0) {
            wk->routine_0 += 1;
            wk->hit_flag = HIT_NONE;
            return;
        }
        if (screen_lr_ck(wk) == 0) {
            wk->routine_0 += 1;
            wk->disp_on = 0;
            wk->hit_flag = HIT_NONE;
            return;
        }
        shell_char_move(wk);
    }
}

extern void (*pshl13_die_tbl__127[2])();
void pshl13_01_die();
void pshl13_01_die(PLW *wk) {
    pshl13_die_tbl__127[wk->routine_1]();
}

void pshl13_01_die0();
void pshl13_01_die0(PLW *wk) {
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_s0_3AC;
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_s1_3AC;
    PLW *temp_s0;
    PLW *temp_s1;
    u8 *temp_v1;

    temp_s0 = wk->owner;

    fa_temp_s0_3AC = (void *)temp_s0;
    temp_s1 = temp_s0->opp;
    fa_temp_s1_3AC = (void *)temp_s1;
    wk->routine_1 += 1;
    if ((wk->hit_flag == HIT_LANDED) && (wk->vital < 0)) {
        wk->hit_flag = HIT_NONE;
        CpSnd_cm_vo_Req(temp_s1, 2);
    }
    if (wk->unk_14F[2] != 0) {
        temp_s1->shell_cnt -= 1;
        if (temp_s1->shell == wk) {
            fa_temp_s1_3AC->v = 0;
        }
    } else {
        temp_s0->shell_cnt -= 1;
        fa_temp_s0_3AC->v = 0;
    }
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], 0xB);
}

extern void (*pshl13_die_tbl__145[2])();
void pshl13_die();
void pshl13_die(PLW *wk) {
    pshl13_die_tbl__145[wk->routine_1]();
}

void pshl13_die0(PLW *wk);
void pshl13_die0(PLW *wk) {
    PLW *temp_v1;
    PLW *temp_a1;
    u8 *temp_a0;
    u8 *temp_a1_2;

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
    temp_a0 = temp_v1->cd->anim;
    temp_a1_2 = &temp_a0[M2C_FIELD(temp_a0, s32 *, 8)];
    if (wk->unk_020 == 0) {
        shell_char_set(wk, temp_a1_2, 0xC);
        return;
    }
    shell_char_set(wk, temp_a1_2, 0xD);
    wk->scale_x *= 0.8f;
    wk->scale_y *= 0.8f;
}

void pshl13_die1();
void pshl13_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->routine_1 = 0;
    }
    shell_char_move();
}

void pshl13_ers(PLW *wk) {
    Push_hitck();
}
