#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef struct { f32 x, y, z; } V3f;
extern s32 pshl1d_00_spd_tbl[];
s32 fptosi(f32);
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK Push_hitck();
void pshl1d_00_ers();

extern u8 pshl1d_set_tbl__38[];
void pshl1d_set(void *arg0, u8 arg1);
void pshl1d_set(void *arg0, u8 arg1) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, s32 *, 0x10) = ((s32 *) pshl1d_set_tbl__38)[arg1];
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg1;
        M2C_FIELD(temp_v0, u8 *, 0x142) = (u8) M2C_FIELD(arg0, u8 *, 0x142);
        M2C_FIELD(temp_v0, u8 *, 0x15C) = (u8) M2C_FIELD(arg0, u8 *, 0x15C);
        M2C_FIELD(temp_v0, s8 *, 0xAF) = (s8) M2C_FIELD(arg0, s8 *, 0xAF);
        M2C_FIELD(temp_v0, s16 *, 0x15A) = (s16) M2C_FIELD(arg0, s16 *, 0x15A);
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x24) = 2;
        M2C_FIELD(arg0, u8 *, 0x1D6) += 1;
    }
    M2C_FIELD(arg0, void **, 0x3AC) = temp_v0;
}

extern void (*pshl1d_00_jmp_tbl__45[])();
void pshl1d_00_move();
void pshl1d_00_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl1d_00_jmp_tbl__45[wk->routine_0]();
}

void pshl1d_00_int(PLW *wk) {
    PLW *temp_s0;
    s32 var_v0;
    u8 *temp_a3;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = 1;
    wk->shl_kaesi_ok = 1;
    wk->shl_golf_ok = 1;
    pshl_tbl_set((s32) wk, 3);
    temp_a3 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_a3[M2C_FIELD(temp_a3, s32 *, 8)], wk->strength + (wk->unk_020 * 3));
    wk->vel_x = pshl1d_00_spd_tbl[wk->strength];
    wk->vel_y = 0;
    if (temp_s0->dir == 0) {
        wk->vel_x = -wk->vel_x;
        var_v0 = fptosi((f32) temp_s0->pos_x - (72.0f * temp_s0->scale_x));
    } else {
        var_v0 = fptosi((f32) temp_s0->pos_x + (72.0f * temp_s0->scale_x));
    }
    wk->pos_x = (s16) var_v0;
    wk->pos_y = fptosi((f32) temp_s0->pos_y + (64.0f * temp_s0->scale_y));
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    *(s32 *)&wk->alpha = 0x3F800000;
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

void pshl1d_00_mov();
void pshl1d_00_mov(PLW *wk) {
    s16 temp_v1;

    if (pshl_hit_stop_ck() == 0) {
        if ((screen_lr_ck(wk) == 0) || (temp_v1 = wk->timer, wk->timer = (s16) (temp_v1 - 1), (temp_v1 <= 0))) {
            wk->routine_0 += 1;
            wk->routine_1 = 0;
            wk->routine_2 = 0;
            wk->step = 0;
            wk->disp_on = 0;
        }
        shell_char_move(wk);
        wk->pos_fx_x = (s32) (wk->pos_fx_x + wk->vel_x);
    }
}

extern void (*pshl1d_01_jmp_tbl__70[])();
void pshl1d_01_move();
void pshl1d_01_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl1d_01_jmp_tbl__70[wk->routine_0]();
}

extern u8 pshl1d_01_spd_tbl[];
void pshl1d_01_int();
void pshl1d_01_int(PLW *wk) {
    pshl1d_00_int(wk);
    wk->vel_x = (((s32 *)pshl1d_01_spd_tbl)[wk->strength]);
    wk->vel_y = 0;
    if (wk->dir == 0) {
        wk->vel_x = -wk->vel_x;
    }
}

extern void (*pshl1d_02_jmp_tbl__84[])();
void pshl1d_02_move();
void pshl1d_02_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl1d_02_jmp_tbl__84[wk->routine_0]();
}

extern u8 pshl1d_02_spd_tbl[];
extern u8 pshl1d_damage_tbl[];
void pshl1d_02_int();
void pshl1d_02_int(PLW *wk) {
    PLW *temp_s0;
    s32 var_v0;

    temp_s0 = wk->owner;
    pshl1d_00_int(wk);
    if (temp_s0->dir == 0) {
        wk->vel_x = -wk->vel_x;
        var_v0 = fptosi((f32) temp_s0->pos_x - (73.0f * temp_s0->scale_x));
    } else {
        var_v0 = fptosi((f32) temp_s0->pos_x + (73.0f * temp_s0->scale_x));
    }
    wk->pos_x = (s16) var_v0;
    wk->pos_y = fptosi((f32) temp_s0->pos_y + (52.0f * temp_s0->scale_y));
    wk->vel_x = (((s32 *)pshl1d_02_spd_tbl)[wk->strength]);
    wk->vel_y = 0;
    if (wk->dir == 0) {
        wk->vel_x = -wk->vel_x;
    }
    wk->vital = (((s32 *)pshl1d_damage_tbl)[wk->strength]);
    wk->unk_146 = (s16) wk->vital;
    pshl_tbl_set((s32) wk, (s32) wk->strength);
    wk->unk_154[0] = 0;
    wk->shl_kaesi_ok = 0;
    wk->shl_golf_ok = 0;
}

void pshl1d_02_mov(PLW *wk) {
    s16 temp_a0;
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
                    pshl_tbl_set((s32) wk, (s32) wk->strength);
                }
            }
            return;
        }
        wk->pos_fx_x += wk->vel_x;
        if ((screen_lr_ck(wk) == 0) || (temp_a0 = wk->timer, wk->timer = temp_a0 - 1, (temp_a0 <= 0))) {
            wk->routine_0 += 1;
            wk->disp_on = 0;
            return;
        }
        shell_char_move(wk);
    }
}

extern void (*pshl1d_03_jmp_tbl__118[])();
void pshl1d_03_move();
void pshl1d_03_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl1d_03_jmp_tbl__118[wk->routine_0]();
}

void pshl1d_03_int();
void pshl1d_03_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    pshl1d_00_int(wk);
    wk->vel_x = (((s32 *)pshl1d_01_spd_tbl)[wk->strength]);
    wk->vel_y = 0;
    if (wk->dir == 0) {
        wk->vel_x = -wk->vel_x;
    }
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], wk->strength + 6);
}

extern void (*pshl1d_04_jmp_tbl__133[])();
void pshl1d_04_move();
void pshl1d_04_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl1d_04_jmp_tbl__133[wk->routine_0]();
}

void pshl1d_04_int();
void pshl1d_04_int(PLW *wk) {
    PLW *temp_s0;
    s32 var_v0;

    temp_s0 = wk->owner;
    wk->unk_020 = 2;
    pshl1d_00_int(wk);
    if (temp_s0->dir == 0) {
        wk->vel_x = -wk->vel_x;
        var_v0 = fptosi((f32) temp_s0->pos_x - (73.0f * temp_s0->scale_x));
    } else {
        var_v0 = fptosi((f32) temp_s0->pos_x + (73.0f * temp_s0->scale_x));
    }
    wk->pos_x = (s16) var_v0;
    wk->pos_y = fptosi((f32) temp_s0->pos_y + (52.0f * temp_s0->scale_y));
    wk->vel_x = (((s32 *)pshl1d_02_spd_tbl)[wk->strength]);
    wk->vel_y = 0;
    if (wk->dir == 0) {
        wk->vel_x = -wk->vel_x;
    }
    wk->vital = (((s32 *)pshl1d_damage_tbl)[wk->strength]);
    wk->unk_146 = (s16) wk->vital;
    pshl_tbl_set((s32) wk, (wk->strength + 9) & 0xFF);
    wk->unk_154[0] = 0;
    wk->shl_kaesi_ok = 0;
    wk->shl_golf_ok = 0;
}

void pshl1d_04_mov(PLW *wk) {
    s16 temp_a0;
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
                    pshl_tbl_set((s32) wk, (wk->strength + 9) & 0xFF);
                }
            }
            return;
        }
        wk->pos_fx_x += wk->vel_x;
        if (screen_lr_ck(wk) == 0) {
            wk->routine_0 += 1;
            wk->disp_on = 0;
            return;
        }
        temp_a0 = wk->timer;
        wk->timer = temp_a0 - 1;
        if (temp_a0 <= 0) {
            wk->routine_0 += 1;
            return;
        }
        shell_char_move(wk);
    }
}

extern void (*pshl1d_00_die_tbl__169[2])();
void pshl1d_00_die();
void pshl1d_00_die(PLW *wk) {
    pshl1d_00_die_tbl__169[wk->routine_1]();
}

void pshl1d_00_die0(PLW *wk);
void pshl1d_00_die0(PLW *wk) {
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
    shell_char_set(wk, &temp_v1_2[M2C_FIELD(temp_v1_2, s32 *, 8)], 9);
}

M2C_UNK shell_char_move();
void pshl1d_00_die1();
void pshl1d_00_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->routine_1 = 0;
    }
    shell_char_move();
}

void pshl1d_00_ers(PLW *wk) {
    wk->no_atk_flag = 0;
    Push_hitck();
}
