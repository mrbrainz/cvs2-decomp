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
void pshl1c_ers();

extern u8 adrs1c_tbl__38[];
s32 pshl1c_00_set();
s32 pshl1c_00_set(PLW *arg0, s32 arg1) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, s32 *, 0x10) = (s32) (((s32 *)adrs1c_tbl__38)[(arg1 & 0xFF)]);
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

extern void (*pshl1c_00_jmp_tbl__45[])();
void pshl1c_00_move();
void pshl1c_00_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl1c_00_jmp_tbl__45[wk->routine_0]();
}

void pshl1c_00_int(PLW *wk);
void pshl1c_00_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;
    extern struct { s32 x, y; } pshl1c_00_spd_tbl[];
    extern struct { s16 x, y; } range1c_tbl[];

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = 0;
    wk->shl_kaesi_ok = 0;
    wk->shl_golf_ok = 0;
    wk->strength = temp_s0->strength;
    wk->vital = wk->strength * 2;
    if (wk->vital == 0) {
        wk->vital = 1;
    }
    wk->unk_146 = wk->vital;
    pshl_tbl_set((s32) wk, (u8) wk->unk_020);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], temp_s0->strength);
    wk->vel_x = pshl1c_00_spd_tbl[wk->unk_020].x;
    wk->vel_y = pshl1c_00_spd_tbl[wk->unk_020].y;
    if (temp_s0->dir == 0) {
        wk->vel_x = -wk->vel_x;
        wk->pos_x = (s16)((f32) temp_s0->pos_x - (temp_s0->scale_x * (f32) range1c_tbl[wk->unk_020].x));
    } else {
        wk->pos_x = (s16)((f32) temp_s0->pos_x + (temp_s0->scale_x * (f32) range1c_tbl[wk->unk_020].x));
    }
    wk->pos_y = (s16)((f32) temp_s0->pos_y + (temp_s0->scale_y * (f32) range1c_tbl[wk->unk_020].y));
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->scale_x *= 0.3f;
    wk->scale_y *= 0.3f;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->timer = 0x12C;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void pshl1c_00_mov(PLW *wk) {
    PLW *temp_s1;
    s16 temp_v1_3;
    s8 temp_v1;
    s32 temp_v1_2;

    temp_s1 = wk->owner;
    if (pshl_hit_stop_ck() == 0) {
        wk->scale_x += 0.2f;
        wk->scale_y += 0.2f;
        if (wk->scale_x >= temp_s1->scale_x) {
            *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s1 + 0x48);
        }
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
        wk->pos_fx_x += wk->vel_x;
        if (screen_lr_ck(wk) == 0) {
            wk->routine_0 += 1;
            wk->disp_on = 0;
        } else {
            temp_v1_3 = wk->timer;
            wk->timer = temp_v1_3 - 1;
            if (temp_v1_3 <= 0) {
                wk->routine_0 += 1;
            }
        }
        shell_char_move(wk);
    }
}

extern void (*pshl1c_00_die_tbl__87[2])();
void pshl1c_00_die();
void pshl1c_00_die(PLW *wk) {
    pshl1c_00_die_tbl__87[wk->routine_1]();
}

void pshl1c_00_die0();
void pshl1c_00_die0(PLW *wk) {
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
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], 0xF);
}

M2C_UNK shell_char_move();
void pshl1c_00_die1();
void pshl1c_00_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->routine_1 = 0;
        wk->disp_on = 0;
    }
    shell_char_move();
}

extern u8 chr1c_tbl[];
extern struct { s32 x, y; } pshl1c_00_spd_tbl[];
extern struct { s16 x, y; } range1c_tbl[];
void pshl1c_01_int(PLW *wk);
void pshl1c_01_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_a1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = 1;
    wk->shl_kaesi_ok = 1;
    wk->shl_golf_ok = 1;
    pshl_tbl_set((s32) wk, 3);
    temp_a1 = temp_s0->cd->anim;
    shell_char_set(wk, (s32 *) &temp_a1[M2C_FIELD(temp_a1, s32 *, 8)], (((s32 *)chr1c_tbl)[wk->unk_020]));
    wk->vel_x = pshl1c_00_spd_tbl[wk->unk_020].x;
    wk->vel_y = pshl1c_00_spd_tbl[wk->unk_020].y;
    if (temp_s0->dir == 0) {
        wk->vel_x = -wk->vel_x;
        wk->pos_x = (s16)((f32) temp_s0->pos_x - (temp_s0->scale_x * (f32) range1c_tbl[wk->unk_020].x));
    } else {
        wk->pos_x = (s16)((f32) temp_s0->pos_x + (temp_s0->scale_x * (f32) range1c_tbl[wk->unk_020].x));
    }
    wk->pos_y = (s16)((f32) temp_s0->pos_y + (temp_s0->scale_y * (f32) range1c_tbl[wk->unk_020].y));
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->timer = 0x12C;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

extern void (*pshl1c_02_jmp_tbl__119[])();
void pshl1c_02_move();
void pshl1c_02_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl1c_02_jmp_tbl__119[wk->routine_0]();
}

void pshl1c_02_mov(PLW *wk) {
    PLW *temp_s1;
    void *temp_v0;

    temp_s1 = wk->owner;
    if (pshl_hit_stop_ck() == 0) {
        if (screen_lr_ck(wk) == 0) {
            wk->routine_0 += 1;
            wk->disp_on = 0;
            goto block_8;
        }
        if (wk->pos_y <= temp_s1->ground_y) {
            wk->routine_0 += 1;
            wk->disp_on = 0;
            temp_v0 = (void *)pshl1c_00_set(temp_s1, (wk->strength + 0xC) & 0xFF);
            if (temp_v0 != 0) {
                *(V3f *)((u8 *)temp_v0 + 0x3C) = *(V3f *)&wk->pos_fx_x;
                M2C_FIELD(temp_v0, u8 *, 0x142) = (u8) wk->strength;
            }
            pl_setoff_sd(wk);
            return;
        }
block_8:
        shell_char_move(wk);
        wk->pos_fx_x += wk->vel_x;
        wk->pos_fx_y += wk->vel_y;
    }
}

extern void (*pshl1c_02_die_tbl__140[2])();
void pshl1c_02_die();
void pshl1c_02_die(PLW *wk) {
    pshl1c_02_die_tbl__140[wk->routine_1]();
}

void pshl1c_02_die0(PLW *wk);
void pshl1c_02_die0(PLW *wk) {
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
    shell_char_set(wk, &temp_v1_2[M2C_FIELD(temp_v1_2, s32 *, 8)], 0x10);
}

void pshl1c_02_die1();
void pshl1c_02_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->routine_1 = 0;
    }
    shell_char_move();
}

extern void (*pshl1c_03_jmp_tbl__161[])();
void pshl1c_03_move();
void pshl1c_03_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl1c_03_jmp_tbl__161[wk->routine_0]();
}

void pshl1c_03_int();
void pshl1c_03_int(PLW *wk) {
    pshl1c_01_int(wk);
    wk->unk_154[0] = 1;
    wk->shl_kaesi_ok = 1;
    wk->shl_golf_ok = 1;
}

void pshl1c_03_mov();
void pshl1c_03_mov(PLW *wk) {
    PLW *temp_s1;
    s16 temp_v1;

    temp_s1 = wk->owner;
    if (pshl_hit_stop_ck() == 0) {
        if (temp_s1->routine_1 != 0) {
            wk->routine_0 += 1;
            wk->disp_on = 0;
            return;
        }
        wk->pos_fx_x += wk->vel_x;
        if ((s8) wk->frm_flags < 0) {
            wk->routine_0 += 1;
            wk->disp_on = 0;
            goto block_7;
        }
        temp_v1 = wk->timer;
        wk->timer = temp_v1 - 1;
        if (temp_v1 <= 0) {
            wk->routine_0 += 1;
            wk->disp_on = 0;
block_7:;
        }
        shell_char_move(wk);
    }
}

void pshl1c_03_die();
void pshl1c_03_die(PLW *wk) {
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_s0_3AC;
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_s1_3AC;
    PLW *temp_s0;
    PLW *temp_s1;

    temp_s0 = wk->owner;

    fa_temp_s0_3AC = (void *)temp_s0;
    temp_s1 = temp_s0->opp;
    fa_temp_s1_3AC = (void *)temp_s1;
    shell_char_move();
    if (((s8) wk->frm_flags < 0) || (wk->disp_on == 0)) {
        wk->routine_0 += 1;
        wk->routine_1 = 0;
        wk->disp_on = 0;
        if (wk->unk_14F[2] != 0) {
            temp_s1->shell_cnt -= 1;
            if (temp_s1->shell == wk) {
                fa_temp_s1_3AC->v = 0;
            }
        } else {
            temp_s0->shell_cnt -= 1;
            fa_temp_s0_3AC->v = 0;
        }
    }
}

extern void (*pshl1c_04_jmp_tbl__198[])();
void pshl1c_04_move();
void pshl1c_04_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl1c_04_jmp_tbl__198[wk->routine_0]();
}

void pshl1c_04_int();
void pshl1c_04_int(PLW *wk) {
    pshl1c_01_int(wk);
    wk->unk_154[0] = 0;
    wk->shl_kaesi_ok = 0;
    wk->shl_golf_ok = 0;
    wk->timer = (s16) (wk->strength + 1);
}

void pshl1c_04_mov();
void pshl1c_04_mov(PLW *wk) {
    PLW *temp_s1;
    s16 temp_v0;

    temp_s1 = wk->owner;
    if (pshl_hit_stop_ck() == 0) {
        if ((s8) wk->frm_flags < 0) {
            temp_v0 = wk->timer - 1;
            wk->timer = temp_v0;
            if ((s16) temp_v0 < 0) {
                wk->routine_0 += 1;
                wk->disp_on = 0;
                goto block_7;
            }
        } else if ((temp_s1->routine_2 != 7) || ((u16) temp_s1->sp_id != SP_YUR_SAIHA)) {
            wk->routine_0 += 1;
            wk->disp_on = 0;
block_7:;
        }
        shell_char_move(wk);
    }
}

extern void (*pshl1c_05_jmp_tbl__224[])();
void pshl1c_05_move();
void pshl1c_05_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl1c_05_jmp_tbl__224[wk->routine_0]();
}

void pshl1c_05_int(PLW *wk);
void pshl1c_05_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = 0;
    wk->shl_kaesi_ok = 0;
    wk->shl_golf_ok = 0;
    wk->vital = 0;
    wk->unk_146 = 0;
    pshl_tbl_set((s32) wk, 3);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], temp_s0->strength + 6);
    wk->vel_x = 0;
    wk->vel_y = 0;
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->timer = 0x12C;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void pshl1c_05_mov();
void pshl1c_05_mov(PLW *wk) {
    if (pshl_hit_stop_ck() == 0) {
        if (screen_lr_ck(wk) == 0) {
            wk->routine_0 += 1;
            wk->disp_on = 0;
        } else if ((s8) wk->frm_flags < 0) {
            wk->routine_0 += 1;
        }
        shell_char_move(wk);
    }
}

void pshl1c_die();
void pshl1c_die(PLW *wk) {
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_a1_3AC;
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_a2_3AC;
    PLW *temp_a1;
    PLW *temp_a2;

    temp_a1 = wk->owner;

    fa_temp_a1_3AC = (void *)temp_a1;
    temp_a2 = temp_a1->opp;
    fa_temp_a2_3AC = (void *)temp_a2;
    wk->routine_0 += 1;
    wk->routine_1 = 0;
    if (wk->unk_14F[2] != 0) {
        temp_a2->shell_cnt -= 1;
        if (temp_a2->shell == wk) {
            fa_temp_a2_3AC->v = 0;
        }
    } else {
        temp_a1->shell_cnt -= 1;
        fa_temp_a1_3AC->v = 0;
    }
}

void pshl1c_ers(PLW *wk) {
    Push_hitck();
}
