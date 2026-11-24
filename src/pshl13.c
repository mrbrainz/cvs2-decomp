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
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) arg0->unk_001;
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) arg0->unk_548;
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x20) = (s8) arg1;
        M2C_FIELD(temp_v0, u8 *, 0x142) = (u8) arg0->unk_142;
        M2C_FIELD(temp_v0, u8 *, 0x15C) = (u8) arg0->unk_15C;
        M2C_FIELD(temp_v0, s8 *, 0xAF) = (s8) arg0->unk_0AF;
        M2C_FIELD(temp_v0, s16 *, 0x15A) = (s16) arg0->unk_15A;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x24) = 2;
        arg0->unk_1D6 += 1;
    }
    M2C_FIELD(arg0, void **, 0x3AC) = temp_v0;
    return (s32) temp_v0;
}

extern void (*pshl13_00_jmp_tbl__45[])();
void pshl13_00_move();
void pshl13_00_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl13_00_jmp_tbl__45[wk->unk_004]();
}

void pshl13_00_int(PLW *wk);
void pshl13_00_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->unk_004 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = 1;
    wk->unk_155 = 1;
    wk->unk_156 = 1;
    pshl_tbl_set((s32) wk, (u8) wk->unk_020);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], wk->unk_142 + wk->unk_020 * 3);
    wk->vel_x = pshl13_00_spd_tbl__53[(wk->unk_142 + wk->unk_020 * 3) * 2];
    wk->vel_y = pshl13_00_spd_tbl__53[(wk->unk_142 + wk->unk_020 * 3) * 2 + 1];
    if (temp_s0->dir == 0) {
        wk->vel_x = -wk->vel_x;
        wk->pos_x = temp_s0->pos_x - (s32)(temp_s0->unk_048 * (f32) range13_tbl[wk->unk_020 * 2]);
    } else {
        wk->pos_x = temp_s0->pos_x + (s32)(temp_s0->unk_048 * (f32) range13_tbl[wk->unk_020 * 2]);
    }
    wk->pos_y = temp_s0->pos_y + (s32)(temp_s0->unk_04C * (f32) range13_tbl[wk->unk_020 * 2 + 1]);
    wk->disp_flags = 0;
    wk->scale_z_bits = 0x3F800000;
    wk->scale_y_bits = 0x3F800000;
    wk->scale_x_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(struct V3 *)&wk->unk_048 = *(struct V3 *)&temp_s0->unk_048;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->timer = 0x64;
    wk->unk_002 = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    wk->unk_026 = 4;
    wk->unk_027 = 1;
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
        if (wk->unk_005 != 0) {
            temp_v1 = wk->unk_006;
            if (temp_v1 == 0) {
                wk->unk_006 = temp_v1 + 1;
                *(u8 *)&wk->unk_08F = 2;
                shell_char_move(wk);
            } else {
                temp_v1_2 = *(volatile u8 *)&wk->unk_08F - 1;
                *(u8 *)&wk->unk_08F = temp_v1_2;
                if ((u8)temp_v1_2 == 0) {
                    wk->unk_000 = 1;
                    wk->unk_004 = 1;
                    wk->unk_005 = 0;
                    wk->unk_006 = 0;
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
                wk->unk_004 += 1;
                wk->unk_002 = 0;
            } else {
                temp_v1_3 = wk->timer;
                wk->timer = temp_v1_3 - 1;
                if (temp_v1_3 <= 0) {
                    wk->unk_004 += 1;
                } else if (wk->pos_y < temp_s0->ground_y) {
                    wk->unk_004 += 1;
                    wk->unk_005 = 0;
                    wk->unk_006 = 0;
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
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl13_01_jmp_tbl__83[wk->unk_004]();
}


extern s32 pshl13_01_spd_tbl__91[];
extern s16 range13_tbl[];
void pshl13_01_int(PLW *wk);
void pshl13_01_int(PLW *wk) {
    PLW *temp_s0;
    s16 var_v0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->unk_004 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_144 = wk->unk_142 * 2;
    if (wk->unk_144 == 0) {
        wk->unk_144 = 1;
    }
    wk->unk_146 = wk->unk_144;
    wk->unk_154[0] = 0;
    wk->unk_155 = 0;
    wk->unk_156 = 0;
    pshl_tbl_set((s32) wk, (wk->unk_142 + wk->unk_020) & 0xFF);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, (s32 *) &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], wk->unk_142 + 6);
    wk->vel_x = pshl13_01_spd_tbl__91[wk->unk_142 * 2];
    wk->vel_y = pshl13_01_spd_tbl__91[wk->unk_142 * 2 + 1];
    if (temp_s0->dir == 0) {
        wk->vel_x = -wk->vel_x;
        wk->pos_x = temp_s0->pos_x - (s32)(temp_s0->unk_048 * (f32) (range13_tbl[wk->unk_020 * 2]));
    } else {
        wk->pos_x = temp_s0->pos_x + (s32)(temp_s0->unk_048 * (f32) (range13_tbl[wk->unk_020 * 2]));
    }
    wk->pos_y = temp_s0->pos_y + (s32)(temp_s0->unk_04C * (f32) range13_tbl[wk->unk_020 * 2 + 1]);
    wk->disp_flags = 0;
    wk->scale_z_bits = 0x3F800000;
    wk->scale_y_bits = 0x3F800000;
    wk->scale_x_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(struct V3 *)&wk->unk_048 = *(struct V3 *)&temp_s0->unk_048;
    wk->unk_048 *= 0.3f;
    wk->unk_04C *= 0.3f;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->timer = 0x3C;
    wk->unk_002 = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    wk->unk_026 = 4;
    wk->unk_027 = 1;
    wk->timer2 = (wk->unk_142 * 2) + 7;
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
            wk->unk_048 += 0.1f * temp_s1->unk_048;
            wk->unk_04C += 0.1f * temp_s1->unk_04C;
        }
        if (wk->unk_005 != 0) {
            temp_v1_2 = wk->unk_006;
            if (temp_v1_2 == 0) {
                wk->unk_006 = temp_v1_2 + 1;
                *(u8 *)&wk->unk_08F = 2;
                shell_char_move(wk);
            } else {
                temp_v1_3 = *(volatile u8 *)&wk->unk_08F - 1;
                *(u8 *)&wk->unk_08F = temp_v1_3;
                if ((u8)temp_v1_3 == 0) {
                    wk->unk_000 = 1;
                    wk->unk_004 = 1;
                    wk->unk_005 = 0;
                    wk->unk_006 = 0;
                    wk->step = 0;
                    pshl_tbl_set((s32) wk, (wk->unk_142 + wk->unk_020) & 0xFF);
                }
            }
            return;
        }
        wk->pos_fx_x += wk->vel_x;
        temp_a0 = wk->timer;
        wk->timer = temp_a0 - 1;
        if (temp_a0 <= 0) {
            wk->unk_004 += 1;
            wk->unk_153 = 0;
            return;
        }
        if (screen_lr_ck(wk) == 0) {
            wk->unk_004 += 1;
            wk->unk_002 = 0;
            wk->unk_153 = 0;
            return;
        }
        shell_char_move(wk);
    }
}

extern void (*pshl13_die_tbl__127[2])();
void pshl13_01_die();
void pshl13_01_die(PLW *wk) {
    pshl13_die_tbl__127[wk->unk_005]();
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
    wk->unk_005 += 1;
    if ((wk->unk_153 == 1) && (wk->unk_144 < 0)) {
        wk->unk_153 = 0;
        CpSnd_cm_vo_Req(temp_s1, 2);
    }
    if (wk->unk_14F[2] != 0) {
        temp_s1->unk_1D6 -= 1;
        if (temp_s1->shell == wk) {
            fa_temp_s1_3AC->v = 0;
        }
    } else {
        temp_s0->unk_1D6 -= 1;
        fa_temp_s0_3AC->v = 0;
    }
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], 0xB);
}

extern void (*pshl13_die_tbl__145[2])();
void pshl13_die();
void pshl13_die(PLW *wk) {
    pshl13_die_tbl__145[wk->unk_005]();
}

void pshl13_die0(PLW *wk);
void pshl13_die0(PLW *wk) {
    PLW *temp_v1;
    PLW *temp_a1;
    u8 *temp_a0;
    u8 *temp_a1_2;

    temp_v1 = wk->owner;
    temp_a1 = temp_v1->opp;
    wk->unk_005 += 1;
    if (wk->unk_14F[2] != 0) {
        temp_a1->unk_1D6 -= 1;
        if (temp_a1->shell == wk) {
            temp_a1->shell = 0;
        }
    } else {
        temp_v1->unk_1D6 -= 1;
        temp_v1->shell = 0;
    }
    temp_a0 = temp_v1->cd->anim;
    temp_a1_2 = &temp_a0[M2C_FIELD(temp_a0, s32 *, 8)];
    if (wk->unk_020 == 0) {
        shell_char_set(wk, temp_a1_2, 0xC);
        return;
    }
    shell_char_set(wk, temp_a1_2, 0xD);
    wk->unk_048 *= 0.8f;
    wk->unk_04C *= 0.8f;
}

void pshl13_die1();
void pshl13_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
    }
    shell_char_move();
}

void pshl13_ers(PLW *wk) {
    Push_hitck();
}
