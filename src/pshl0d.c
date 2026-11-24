#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 Push_hitck();
void pshl0d_00_ers();

extern u8 pshl0d_set_tbl__38[];
s32 pshl0d_set();
s32 pshl0d_set(PLW *arg0, s32 arg1) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, s32 *, 0x10) = (s32) (((s32 *)pshl0d_set_tbl__38)[(arg1 & 0xFF)]);
        M2C_FIELD(temp_v0, s8 *, 0x20) = (s8) arg1;
        M2C_FIELD(temp_v0, u8 *, 0x142) = (u8) arg0->unk_142;
        M2C_FIELD(temp_v0, s8 *, 0xAF) = (s8) arg0->unk_0AF;
        M2C_FIELD(temp_v0, s16 *, 0x15A) = (s16) arg0->unk_15A;
        M2C_FIELD(temp_v0, u8 *, 0x15C) = (u8) arg0->unk_15C;
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) arg0->unk_548;
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, PLW **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) arg0->unk_001;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x24) = 2;
    }
    M2C_FIELD(arg0, void **, 0x3AC) = temp_v0;
    return (s32) temp_v0;
}

extern void (*pshl0d_00_jmp_tbl__45[])();
void pshl0d_00_move();
void pshl0d_00_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl0d_00_jmp_tbl__45[wk->unk_004]();
}

extern void (*pshl0d_01_jmp_tbl__53[])();
void pshl0d_01_move();
void pshl0d_01_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl0d_01_jmp_tbl__53[wk->unk_004]();
}

extern void (*pshl0d_02_jmp_tbl__61[])();
void pshl0d_02_move();
void pshl0d_02_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl0d_02_jmp_tbl__61[wk->unk_004]();
}

extern void (*pshl0d_05_jmp_tbl__69[])();
void pshl0d_05_move();
void pshl0d_05_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl0d_05_jmp_tbl__69[wk->unk_004]();
}

extern void (*pshl0d_08_jmp_tbl__77[])();
void pshl0d_08_move();
void pshl0d_08_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl0d_08_jmp_tbl__77[wk->unk_004]();
}

typedef struct { f32 x, y, z; } V3f;
s32 fptosi(f32);
extern s32 pshl0d_00_spd_tbl[];
void pshl0d_00_int(PLW *wk);
void pshl0d_00_int(PLW *wk) {
    PLW *temp_s0;
    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->unk_004 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = 1;
    wk->unk_155 = 1;
    wk->unk_156 = 1;
    wk->unk_144 = 0;
    wk->unk_146 = wk->unk_144;
    pshl_tbl_set((s32) wk, (s32) (u8) wk->unk_020);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], (s32) wk->unk_142);
    wk->vel_x = pshl0d_00_spd_tbl[wk->unk_142];
    wk->vel_y = 0;
    if (temp_s0->dir == 0) {
        wk->vel_x = -wk->vel_x;
        temp_s2 = temp_s0->pos_x;
        wk->pos_x = temp_s2 - fptosi(87.0f * temp_s0->unk_048);
    } else {
        temp_s2_2 = temp_s0->pos_x;
        wk->pos_x = temp_s2_2 + fptosi(87.0f * temp_s0->unk_048);
    }
    
    temp_s2_3 = temp_s0->pos_y;
    wk->pos_y = temp_s2_3 + fptosi(64.0f * temp_s0->unk_04C);
    wk->disp_flags = 0;
    wk->scale_z_bits = 0x3F800000;
    wk->scale_y_bits = 0x3F800000;
    wk->scale_x_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)&wk->unk_048 = *(V3f *)&temp_s0->unk_048;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->timer = 0xB4;
    wk->unk_002 = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    wk->unk_026 = 4;
    wk->unk_027 = 1;
}

extern s32 pshl0d_01_spd_tbl[];
void pshl0d_01_int(PLW *wk);
void pshl0d_01_int(PLW *wk) {
    PLW *temp_s0;
    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    s32 var_v0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->unk_004 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = 1;
    wk->unk_155 = 1;
    wk->unk_156 = 1;
    wk->unk_144 = 0;
    wk->unk_146 = 0;
    pshl_tbl_set((s32) wk, (s32) (u8) wk->unk_020);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, (s32 *) &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], wk->unk_142 + 3);
    wk->vel_x = *(s32 *)((u8 *)pshl0d_01_spd_tbl + (wk->unk_142 * 8));
    wk->vel_y = (&pshl0d_01_spd_tbl[1])[wk->unk_142 * 2];
    if (temp_s0->dir == 0) {
        wk->vel_x = -wk->vel_x;
        temp_s2 = temp_s0->pos_x;
        wk->pos_x = temp_s2 - (s32)(58.0f * temp_s0->unk_048);
        } else {
        temp_s2_2 = temp_s0->pos_x;
        wk->pos_x = temp_s2_2 + (s32)(58.0f * temp_s0->unk_048);
        }
    temp_s2_3 = temp_s0->pos_y;
    wk->pos_y = temp_s2_3 + (s32)(54.0f * temp_s0->unk_04C);
    wk->disp_flags = 0;
    wk->scale_z_bits = 0x3F800000;
    wk->scale_y_bits = 0x3F800000;
    wk->scale_x_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)&wk->unk_048 = *(V3f *)&temp_s0->unk_048;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->timer = 0xB4;
    wk->unk_002 = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    wk->unk_026 = 4;
    wk->unk_027 = 1;
}

void pshl0d_02_int(PLW *wk);
void pshl0d_02_int(PLW *wk) {
    PLW *temp_s0;
    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->unk_004 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = 1;
    wk->unk_155 = 1;
    wk->unk_156 = 1;
    wk->unk_14F[1] = 1;
    wk->unk_144 = (s16) wk->unk_142;
    wk->unk_146 = wk->unk_144;
    pshl_tbl_set((s32) wk, (s32) (u8) wk->unk_020);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], wk->unk_142 + 6);
    wk->vel_x = pshl0d_00_spd_tbl[wk->unk_142];
    wk->vel_y = 0;
    if (temp_s0->dir == 0) {
        wk->vel_x = -wk->vel_x;
        temp_s2 = temp_s0->pos_x;
        wk->pos_x = temp_s2 - fptosi(87.0f * temp_s0->unk_048);
    } else {
        temp_s2_2 = temp_s0->pos_x;
        wk->pos_x = temp_s2_2 + fptosi(87.0f * temp_s0->unk_048);
    }
    
    temp_s2_3 = temp_s0->pos_y;
    wk->pos_y = temp_s2_3 + fptosi(64.0f * temp_s0->unk_04C);
    wk->disp_flags = 0;
    wk->scale_z_bits = 0x3F800000;
    wk->scale_y_bits = 0x3F800000;
    wk->scale_x_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)&wk->unk_048 = *(V3f *)&temp_s0->unk_048;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->timer = 0xB4;
    wk->unk_002 = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    wk->unk_026 = 4;
    wk->unk_027 = 1;
}

void pshl0d_05_int(PLW *wk);
void pshl0d_05_int(PLW *wk) {
    PLW *temp_s0;
    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->unk_004 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = 0;
    wk->unk_155 = 0;
    wk->unk_156 = 0;
    wk->unk_144 = (wk->unk_142 * 2) + 3;
    wk->unk_146 = wk->unk_144;
    pshl_tbl_set((s32) wk, (s32) (u8) wk->unk_020);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], wk->unk_142 + 9);
    wk->vel_x = pshl0d_00_spd_tbl[wk->unk_142];
    wk->vel_y = 0;
    if (temp_s0->dir == 0) {
        wk->vel_x = -wk->vel_x;
        temp_s2 = temp_s0->pos_x;
        wk->pos_x = temp_s2 - fptosi(87.0f * temp_s0->unk_048);
    } else {
        temp_s2_2 = temp_s0->pos_x;
        wk->pos_x = temp_s2_2 + fptosi(87.0f * temp_s0->unk_048);
    }
    
    temp_s2_3 = temp_s0->pos_y;
    wk->pos_y = temp_s2_3 + fptosi(64.0f * temp_s0->unk_04C);
    wk->disp_flags = 0;
    wk->scale_z_bits = 0x3F800000;
    wk->scale_y_bits = 0x3F800000;
    wk->scale_x_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)&wk->unk_048 = *(V3f *)&temp_s0->unk_048;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->timer = 0xB4;
    wk->unk_002 = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    wk->unk_026 = 4;
    wk->unk_027 = 1;
}

extern s32 pshl0d_06_spd_tbl[];
void pshl0d_08_int(PLW *wk);
void pshl0d_08_int(PLW *wk) {
    PLW *temp_s0;
    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    s32 var_v0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->unk_004 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = 0;
    wk->unk_155 = 0;
    wk->unk_156 = 0;
    wk->unk_144 = (wk->unk_142 * 2) + 3;
    wk->unk_146 = wk->unk_144;
    pshl_tbl_set((s32) wk, (s32) (u8) wk->unk_020);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, (s32 *) &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], wk->unk_142 + 0xC);
    wk->vel_x = *(s32 *)((u8 *)pshl0d_06_spd_tbl + (wk->unk_142 * 8));
    wk->vel_y = (&pshl0d_06_spd_tbl[1])[wk->unk_142 * 2];
    if (temp_s0->dir == 0) {
        wk->vel_x = -wk->vel_x;
        temp_s2 = temp_s0->pos_x;
        wk->pos_x = temp_s2 - (s32)(62.0f * temp_s0->unk_048);
        } else {
        temp_s2_2 = temp_s0->pos_x;
        wk->pos_x = temp_s2_2 + (s32)(62.0f * temp_s0->unk_048);
        }
    temp_s2_3 = temp_s0->pos_y;
    wk->pos_y = temp_s2_3 + (s32)(49.0f * temp_s0->unk_04C);
    wk->disp_flags = 0;
    wk->scale_z_bits = 0x3F800000;
    wk->scale_y_bits = 0x3F800000;
    wk->scale_x_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)&wk->unk_048 = *(V3f *)&temp_s0->unk_048;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->timer = 0xB4;
    wk->unk_002 = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    wk->unk_026 = 4;
    wk->unk_027 = 1;
}

M2C_UNK shell_char_move();
void pshl0d_00_mov(PLW *wk);
void pshl0d_00_mov(PLW *wk) {
    PLW *temp_s1;
    s16 temp_v1_3;
    s8 temp_v1;
    s32 temp_v1_2;

    temp_s1 = wk->owner;
    if (pshl_hit_stop_ck() == 0) {
        if (wk->unk_005 != 0) {
            temp_v1 = wk->unk_006;
            if (temp_v1 == 0) {
                wk->unk_006 = temp_v1 + 1;
                *(u8 *) &wk->unk_08F = 2;
                shell_char_move(wk);
            } else {
                temp_v1_2 = *(volatile u8 *) &wk->unk_08F - 1;
                *(u8 *) &wk->unk_08F = temp_v1_2;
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

        if (screen_lr_ck(wk) == 0) {
            wk->unk_002 = 0;
            wk->unk_004 += 1;
            wk->unk_005 = 0;
            wk->unk_006 = 0;
            wk->step = 0;
        } else {
            temp_v1_3 = wk->timer;
            wk->timer = temp_v1_3 - 1;
            if (temp_v1_3 <= 0) {
                wk->unk_004 += 1;
                wk->unk_005 = 0;
                wk->unk_006 = 0;
                wk->step = 0;
            } else if (temp_s1->ground_y > wk->pos_y) {
                wk->unk_004 += 1;
                wk->unk_005 = 0;
                wk->unk_006 = 0;
                wk->step = 0;
                pl_setoff_sd(wk);
            }
        }
        shell_char_move(wk);
        wk->pos_fx_x += wk->vel_x;
        wk->pos_fx_y += wk->vel_y;
    }
}

extern void (*pshl0d_00_die_tbl__146[2])();
void pshl0d_00_die();
void pshl0d_00_die(PLW *wk) {
    pshl0d_00_die_tbl__146[wk->unk_005]();
}

void pshl0d_00_die0(PLW *wk);
void pshl0d_00_die0(PLW *wk) {
    PLW *temp_v1;
    PLW *temp_a1;
    s8 temp_v0;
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
    temp_v0 = wk->unk_020;
    temp_a0 = temp_v1->cd->anim;
    temp_a1_2 = &temp_a0[M2C_FIELD(temp_a0, s32 *, 8)];
    switch (temp_v0) {
    default:
        shell_char_set(wk, temp_a1_2, 0xF);
        return;
    case 1:
        shell_char_set(wk, temp_a1_2, 0x10);
        wk->unk_048 *= 0.8f;
        wk->unk_04C *= 0.8f;
        return;
    case 2:
    case 3:
    case 4:
        shell_char_set(wk, temp_a1_2, 0x11);
        return;
    case 5:
    case 6:
    case 7:
        shell_char_set(wk, temp_a1_2, 0x12);
        return;
    case 8:
    case 9:
    case 10:
        shell_char_set(wk, temp_a1_2, 0x13);
        return;
    }
}

void pshl0d_00_die1();
void pshl0d_00_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
    }
    shell_char_move();
}

void pshl0d_00_ers(PLW *wk) {
    Push_hitck();
}
