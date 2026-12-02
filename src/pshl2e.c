#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef struct { f32 x, y, z; } V3f;
static void pshl2e_02_pos();
extern void (*pshl2e_00_jmp_tbl__52[])();
void pshl2e_00_move();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK Push_hitck();
void pshl2e_ers();

static void pshl2e_move();
s32 pshl2e_set();
s32 pshl2e_set(PLW *arg0, s32 arg1) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))pshl2e_move;
        temp_v0->owner = arg0;
        temp_v0->char_id = (s8) arg0->char_id;
        temp_v0->pl_slot = (s8) arg0->slot;
        temp_v0->is_square = 0;
        temp_v0->unk_020 = (s8) arg1;
        temp_v0->strength = (u8) arg0->strength;
        temp_v0->ratio = (u8) arg0->ratio;
        temp_v0->side = (s8) arg0->side;
        temp_v0->oricom_timer = (s16) arg0->oricom_timer;
        temp_v0->work_status = WORK_STATUS_ACTIVE;
        temp_v0->obj_prio = 2;
        arg0->link = temp_v0;
        arg0->shell_cnt += 1;
    }
    arg0->shell = temp_v0;
    return (s32) temp_v0;
}

extern void (*pshl2e_jmp_tbl__44[])();
static void pshl2e_move();
static void pshl2e_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl2e_jmp_tbl__44[wk->unk_020]();
}

void pshl2e_00_move(PLW *wk) {
    pshl2e_00_jmp_tbl__52[wk->routine_0]();
}

s32 fptosi(f32);
void pshl2e_00_int(PLW *wk);
void pshl2e_00_int(PLW *wk) {
    PLW *temp_s0;
    s32 temp_s2;
    s32 temp_s2_2;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = 1;
    wk->shl_kaesi_ok = 1;
    wk->shl_golf_ok = 1;
    pshl_tbl_set((s32) wk, 0);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], (s32) wk->strength);
    wk->dir = temp_s0->dir;
    if (temp_s0->dir == 1) {
        temp_s2 = temp_s0->pos_x;
        wk->pos_x = temp_s2 + fptosi(57.0f * temp_s0->scale_x);
    } else {
        temp_s2_2 = temp_s0->pos_x;
        wk->pos_x = temp_s2_2 - fptosi(57.0f * temp_s0->scale_x);
    }
        switch (wk->strength) {
    case 0:
        wk->vel_x = 0x40000;
        break;
    case 1:
        wk->vel_x = 0x50000;
        break;
    case 2:
        wk->vel_x = 0x60000;
        break;
    }
    wk->acc_x = 0;
    wk->vel_y = 0;
    wk->acc_y = 0;
    if (temp_s0->dir == 0) {
        wk->vel_x = -wk->vel_x;
        wk->acc_x = -wk->acc_x;
    }
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->scale_x *= 2.0f;
    wk->scale_y *= 2.0f;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void pshl2e_00_mov();
void pshl2e_00_mov(PLW *wk) {
    PLW *temp_s1;

    temp_s1 = wk->owner;
    if (pshl_hit_stop_ck() == 0) {
        wk->pos_fx_x = (s32) (wk->pos_fx_x + wk->vel_x);
        if (screen_lr_ck(wk) == 0) {
            wk->routine_0 += 1;
            wk->disp_on = 0;
        } else if (temp_s1->routine_0 != ROUTINE_0_MOVE) {
            if (temp_s1->routine_1 != 1) {
                wk->routine_0 += 1;
            }
        }
        shell_char_move(wk);
    }
}

extern void (*pshl2e_00_die_tbl__85[2])();
void pshl2e_00_die();
void pshl2e_00_die(PLW *wk) {
    pshl2e_00_die_tbl__85[wk->routine_1]();
}

void pshl2e_00_die0(PLW *wk);
void pshl2e_00_die0(PLW *wk) {
    typedef struct {
        f32 x;
        f32 y;
        f32 z;
    } Vec3;

    PLW *temp_a2;
    PLW *temp_s0;
    PLW *temp_s1;
    u8 *temp_a1;
    s32 temp_v1;

    temp_s1 = wk;
    temp_s0 = wk->owner;
    temp_a2 = temp_s0->opp;
    temp_a1 = temp_s0->cd->anim;
    temp_v1 = *(s32 *)(temp_a1 + 8);
    temp_a1 += temp_v1;
    wk->routine_1 += 1;
    if (wk->unk_14F[2] != 0) {
        temp_a2->shell_cnt -= 1;
        if (temp_a2->shell == temp_s1) {
            temp_a2->shell = 0;
        }
    } else {
        temp_s0->shell_cnt -= 1;
        temp_s0->shell = 0;
    }
    shell_char_set(temp_s1, temp_a1, 0xE);
    *(Vec3 *)&temp_s1->scale_x = *(Vec3 *)&temp_s0->scale_x;
    temp_s1->scale_x *= 2.0f;
    temp_s1->scale_y *= 2.0f;
    if (temp_s1 == temp_s0->link) {
        temp_s0->link = 0;
    }
}

M2C_UNK shell_char_move();
void pshl2e_00_die1();
void pshl2e_00_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->routine_1 = 0;
        wk->disp_on = 0;
    }
    shell_char_move();
}

extern void (*pshl2e_01_jmp_tbl__110[])();
void pshl2e_01_move();
void pshl2e_01_move(PLW *wk) {
    pshl2e_01_jmp_tbl__110[wk->routine_0]();
}

void pshl2e_01_int(PLW *wk);
void pshl2e_01_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_s1;
    s32 temp_s3;
    s32 temp_s3_2;
    s32 temp_s3_3;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    temp_s1 = (u8 *)temp_s0 + 0x3C0;
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = 1;
    wk->shl_kaesi_ok = 1;
    wk->shl_golf_ok = 1;
    wk->unk_17C[0] = 1;
    wk->vital = (s16) wk->strength;
    wk->unk_146 = wk->vital;
    pshl_tbl_set((s32) wk, (wk->strength + 1) & 0xFF);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], wk->strength + 3);
    wk->dir = temp_s0->dir;
    switch (wk->strength) {
    case 0:
        wk->vel_x = 0x50000;
        break;
    case 1:
        wk->vel_x = 0x60000;
        break;
    case 2:
        wk->vel_x = 0x70000;
        break;
    }
    wk->acc_x = 0;
    wk->vel_y = 0;
    wk->acc_y = 0;
    if (temp_s0->dir == 0) {
        wk->vel_x = -wk->vel_x;
        wk->acc_x = -wk->acc_x;
    }
    if (temp_s0->dir == 1) {
        temp_s3 = temp_s0->pos_x;
        wk->pos_x = temp_s3 + fptosi(104.0f * temp_s0->scale_x);
    } else {
        temp_s3_2 = temp_s0->pos_x;
        wk->pos_x = temp_s3_2 - fptosi(104.0f * temp_s0->scale_x);
    }
    temp_s3_3 = temp_s0->pos_y;
    wk->pos_y = temp_s3_3 + fptosi(72.0f * temp_s0->scale_y);
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->disp_on = 1;
    wk->timer = 0xB4;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
    wk->acc_x = 6;
    temp_s1[2] = 0;
    temp_s1[3] = 0;
}

void pshl2e_01_mov(PLW *wk) {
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
                    pshl_tbl_set((s32) wk, (wk->strength + 1) & 0xFF);
                }
            }
            return;
        }
        if ((screen_lr_ck(wk) == 0) || (temp_v1_3 = wk->timer, wk->timer = temp_v1_3 - 1, (temp_v1_3 <= 0))) {
            wk->disp_on = 0;
            wk->routine_0 += 1;
            wk->routine_1 = 0;
            wk->routine_2 = 0;
            wk->step = 0;
        }
        shell_char_move(wk);
        wk->pos_fx_x += wk->vel_x;
    }
}

extern void (*pshl2e_01_die_tbl__145[2])();
void pshl2e_01_die();
void pshl2e_01_die(PLW *wk) {
    pshl2e_01_die_tbl__145[wk->routine_1]();
}

void pshl2e_01_die0(PLW *wk);
void pshl2e_01_die0(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_v1;
    u8 *temp_v1_2;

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
    temp_v1_2 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1_2[M2C_FIELD(temp_v1_2, s32 *, 8)], 0xF);
    if (wk == temp_s0->link) {
        temp_s0->link = 0;
    }
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->scale_x *= 2.0f;
    wk->scale_y *= 2.0f;
}

void pshl2e_01_die1();
void pshl2e_01_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->routine_1 = 0;
        wk->disp_on = 0;
    }
    shell_char_move();
}

extern void (*pshl2e_02_jmp_tbl__170[])();
void pshl2e_02_move();
void pshl2e_02_move(PLW *wk) {
    pshl2e_02_jmp_tbl__170[wk->routine_0]();
}

void pshl2e_02_int(PLW *wk);
void pshl2e_02_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = -1;
    wk->shl_kaesi_ok = 0;
    wk->shl_golf_ok = 0;
    pshl_tbl_set((s32) wk, 0);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], wk->strength + 6);
    wk->dir = temp_s0->dir;
    pshl2e_02_pos(wk);
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->scale_x *= 0.2f;
    wk->scale_y *= 0.2f;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
    wk->vel_x = 0xA;
    wk->disp_on = 1;
    switch (wk->strength) {
    case 0:
        wk->timer = 0x1E;
        break;
    case 1:
        wk->timer = 0x3C;
        break;
    case 2:
        wk->timer = 0x4B;
        break;
    }
}

s32 pshl_hit_stop_ck();
extern void (*pshl2e_02_mov_tbl__186[2])();
void pshl2e_02_mov();
void pshl2e_02_mov(PLW *wk) {
    if (pshl_hit_stop_ck() == 0) {
        pshl2e_02_mov_tbl__186[wk->routine_1](wk);
    }
}

void pshl2e_02_mov0(PLW *wk);
void pshl2e_02_mov0(PLW *wk) {
    struct pos3 { f32 x, y, z; };
    PLW *temp_a1;
    PLW *temp_s0;

    temp_s0 = wk;
    temp_a1 = wk->owner;
    wk->vel_x -= 1;
    wk->scale_x += 0.2f * temp_a1->scale_x;
    wk->scale_y += 0.2f * temp_a1->scale_y;
    if (wk->vel_x == 0) {
        f32 f_a;
        f32 f_b;
        f32 f_c;

        temp_s0->routine_1 += 1;
        *(struct pos3 *)((u8 *)temp_s0 + 0x48) = *(struct pos3 *)((u8 *)temp_a1 + 0x48);
        temp_s0->scale_x *= 2.0f;
        temp_s0->scale_y *= 2.0f;
    }
    if (((u8) temp_a1->unk_190[2] != 0) || (temp_a1->hit_flag != HIT_NONE)) {
        temp_s0->routine_0 += 1;
        temp_s0->routine_1 = 0;
        temp_s0->disp_on = 0;
    }
    pshl2e_02_pos(temp_s0);
    shell_char_move(temp_s0);
}

void pshl2e_02_mov1();
void pshl2e_02_mov1(PLW *wk) {
    PLW *temp_a2;
    s16 temp_v1;

    temp_a2 = wk->owner;
    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 <= 0) {
        wk->routine_0 += 1;
        wk->routine_1 = 0;
        return;
    }
    if (((u8) temp_a2->unk_190[2] != 0) || (temp_a2->routine_2 != 7) || ((u16) temp_a2->sp_id != SP_GOD_DARK_BARRIER)) {
        wk->routine_0 += 1;
        wk->routine_1 = 0;
        return;
    }
    pshl2e_02_pos(wk);
    shell_char_move(wk);
}

static void pshl2e_02_pos(PLW *wk) {
    PLW *temp_s0;
    s32 var_v0;

    temp_s0 = wk->owner;
    if (wk->dir == 1) {
        var_v0 = fptosi((f32) temp_s0->pos_x + (72.0f * temp_s0->scale_x));
    } else {
        var_v0 = fptosi((f32) temp_s0->pos_x - (72.0f * temp_s0->scale_x));
    }
    wk->pos_x = (s16) var_v0;
    wk->pos_y = fptosi((f32) temp_s0->pos_y + (52.0f * temp_s0->scale_y));
}

extern void (*pshl2e_02_die_tbl__225[2])();
void pshl2e_02_die();
void pshl2e_02_die(PLW *wk) {
    pshl2e_02_die_tbl__225[wk->routine_2]();
}

void pshl2e_02_die0(PLW *wk);
void pshl2e_02_die0(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_2 += 1;
    wk->vel_x = 0x14;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->scale_x *= 2.0f;
    wk->scale_y *= 2.0f;
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], 9);
    if (wk->hit_flag != HIT_NONE) {
        CpSnd_pl_vo_Req(temp_s0, 0x2B);
    }
    if (wk == temp_s0->link) {
        temp_s0->link = 0;
    }
}

void pshl2e_02_die1();
void pshl2e_02_die1(s32 a0) {
    void *temp_a1;

    temp_a1 = M2C_FIELD(a0, void **, 0x18);
    M2C_FIELD(a0, s32 *, 0x90) = (s32) (M2C_FIELD(a0, s32 *, 0x90) - 1);
    M2C_FIELD(a0, f32 *, 0x48) -= (0.05f * M2C_FIELD(temp_a1, f32 *, 0x4C));
    M2C_FIELD(a0, f32 *, 0x4C) -= (0.05f * M2C_FIELD(temp_a1, f32 *, 0x4C));
    if (M2C_FIELD(a0, s32 *, 0x90) == 0) {
        M2C_FIELD(a0, s8 *, 4) += 1;
        M2C_FIELD(a0, s8 *, 5) = 0;
        M2C_FIELD(a0, s8 *, 6) = 0;
        M2C_FIELD(a0, s8 *, 2) = 0;
        M2C_FIELD(temp_a1, u8 *, 0x1D6) -= 1;
        M2C_FIELD(temp_a1, s32 *, 0x3AC) = 0;
    }
    shell_char_move(a0, (s32) temp_a1);
}

extern void (*pshl2e_03_jmp_tbl__249[])();
void pshl2e_03_move();
void pshl2e_03_move(PLW *wk) {
    pshl2e_03_jmp_tbl__249[wk->routine_0]();
}

void pshl2e_03_int(PLW *wk);
void pshl2e_03_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = 0;
    wk->shl_kaesi_ok = 0;
    wk->shl_golf_ok = 0;
    pshl_tbl_set((s32) wk, 0);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], 0xA);
    wk->dir = temp_s0->dir;
    if (temp_s0->dir == 1) {
        wk->pos_x = fptosi((f32)temp_s0->pos_x + (96.0f * temp_s0->scale_x));
    } else {
        wk->pos_x = fptosi((f32)temp_s0->pos_x - (96.0f * temp_s0->scale_x));
    }
    wk->pos_y = fptosi((f32)temp_s0->pos_y + (68.0f * temp_s0->scale_y));
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->scale_x *= 0.2f;
    wk->scale_y *= 0.2f;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
    wk->acc_x = 6;
}

extern void (*pshl2e_03_jmp_tblb__264[2])();
void pshl2e_03_mov();
void pshl2e_03_mov(PLW *wk) {
    if (pshl_hit_stop_ck() == 0) {
        pshl2e_03_jmp_tblb__264[wk->step](wk);
    }
}

void pshl2e_03_mov00(PLW *wk);
void pshl2e_03_mov00(PLW *wk) {
    PLW *temp_s0;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f21;
    f32 temp_f21_2;
    s32 temp_s2;

    temp_s0 = wk->owner;
    if (screen_lr_ck(wk) == 0) {
        wk->routine_0 += 1;
    } else if (((u8) temp_s0->unk_190[2] != 0) || (temp_s0->frm_03 == 0)) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
    }
    if (wk->dir == 1) {
        temp_f21 = temp_s0->scale_x;
        temp_s2 = wk->pos_x;
        temp_f20 = (f32) temp_s0->pos_x + (116.0f * temp_f21);
        if (temp_s2 >= (s16) fptosi(temp_f20)) {
            wk->pos_x = fptosi(temp_f20);
        } else {
            wk->pos_x = wk->pos_x + fptosi(4.0f * temp_f21);
        }
    } else {
        temp_f21_2 = temp_s0->scale_x;
        temp_s2 = wk->pos_x;
        temp_f20_2 = (f32) temp_s0->pos_x - (116.0f * temp_f21_2);
        if (temp_s2 <= (s16) fptosi(temp_f20_2)) {
            wk->pos_x = fptosi(temp_f20_2);
        } else {
            temp_s2 = wk->pos_x;
            wk->pos_x = temp_s2 - fptosi(4.0f * temp_f21_2);
        }
    }
    wk->acc_x -= 1;
    wk->scale_x *= 1.2f;
    wk->scale_y *= 1.2f;
    if (wk->acc_x == 0) {
        wk->step = 1;
        wk->scale_x = 0.7f * temp_s0->scale_x;
        wk->scale_y = 0.7f * temp_s0->scale_y;
    }
    shell_char_move(wk);
}

void pshl2e_03_mov01();
void pshl2e_03_mov01(PLW *wk) {
    PLW *temp_s0;
    s32 var_v0;

    temp_s0 = wk->owner;
    if (screen_lr_ck(wk) == 0) {
        wk->routine_0 += 1;
    } else if (((u8) temp_s0->unk_190[2] != 0) || (temp_s0->frm_03 == 0)) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
    }
    if (wk->dir == 1) {
        var_v0 = fptosi((f32) temp_s0->pos_x + (116.0f * temp_s0->scale_x));
    } else {
        var_v0 = fptosi((f32) temp_s0->pos_x - (116.0f * temp_s0->scale_x));
    }
    wk->pos_x = (s16) var_v0;
    shell_char_move(wk);
}

void pshl2e_03_die();
void pshl2e_03_die(PLW *wk) {
    struct { s8 p[0x14]; s32 v; } *fa_temp_a1_14;
    PLW *temp_a1;

    temp_a1 = wk->owner;

    fa_temp_a1_14 = (void *)temp_a1;
    if (wk == temp_a1->link) {
        fa_temp_a1_14->v = 0;
    }
    wk->routine_0 += 1;
    temp_a1->shell_cnt -= 1;
}

extern void (*pshl2e_04_jmp_tbl__319[])();
void pshl2e_04_move();
void pshl2e_04_move(PLW *wk) {
    pshl2e_04_jmp_tbl__319[wk->routine_0]();
}

void pshl2e_04_int(PLW *wk);
void pshl2e_04_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = 0;
    wk->shl_kaesi_ok = 0;
    wk->shl_golf_ok = 0;
    wk->unk_146 = 1;
    wk->vital = 1;
    pshl_tbl_set((s32) wk, 0);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], 0x10);
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->scale_x *= 2.0f;
    wk->scale_y *= 2.0f;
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
    wk->timer2 = 0;
}

void pshl2e_04_die();
typedef struct {
    f32 x, y, z;
} Vec3F;
void pshl2e_04_mov(PLW *wk);
void pshl2e_04_mov(PLW *wk) {
    PLW *temp_s0;
    s8 temp_v1;
    u8 *temp_v1_3;

    temp_s0 = wk->owner;
    if (pshl_hit_stop_ck() == 0) {
        if (wk->routine_1 != 0) {
            temp_v1 = wk->routine_2;
            if (temp_v1 == 0) {
                wk->routine_2 = temp_v1 + 1;
                (*(u8 *)&wk->unk_08F) = 2;
                shell_char_move(wk);
            } else {
                if (--(*(u8 *)&wk->unk_08F) == 0) {
                    wk->work_status = WORK_STATUS_HIT;
                    wk->routine_0 = ROUTINE_0_MOVE;
                    wk->routine_1 = 0;
                    wk->routine_2 = 0;
                    wk->step = 0;
                    wk->unk_146 = 1;
                    wk->vital = 1;
                    pshl_tbl_set((s32) wk, 0);
                }
            }
            return;
        }
        if (temp_s0->frm_03 == 2) {
            wk->timer2 = 1;
            temp_v1_3 = temp_s0->cd->anim;
            shell_char_set(wk, &temp_v1_3[M2C_FIELD(temp_v1_3, s32 *, 8)], 0xA);
        }
        if (screen_lr_ck(wk) == 0) {
            wk->routine_0 += 1;
            goto block_16;
        }
        if (((u8) temp_s0->unk_190[2] != 0) || ((u16) temp_s0->sp_id != SP_GOD_DARK_SMASH) || (temp_s0->routine_2 != 7)) {
            wk->routine_0 += 1;
            wk->disp_on = 0;
            pshl2e_04_die(wk);
            return;
        }
        *(Vec3F *)&wk->pos_fx_x = *(Vec3F *)&temp_s0->pos_fx_x;
block_16:
        shell_char_move(wk);
    }
}

void pshl2e_04_die(PLW *wk) {
    struct { s8 p[0x14]; s32 v; } *fa_temp_a1_14;
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_a1_3AC;
    PLW *temp_a1;

    temp_a1 = wk->owner;

    fa_temp_a1_3AC = (void *)temp_a1;

    fa_temp_a1_14 = (void *)temp_a1;
    if (wk == temp_a1->link) {
        fa_temp_a1_14->v = 0;
    }
    wk->routine_0 += 1;
    temp_a1->shell_cnt -= 1;
    fa_temp_a1_3AC->v = 0;
}

extern void (*pshl2e_05_jmp_tbl__361[])();
void pshl2e_05_move();
void pshl2e_05_move(PLW *wk) {
    pshl2e_05_jmp_tbl__361[wk->routine_0]();
}

void pshl2e_05_int(PLW *wk);
void pshl2e_05_int(PLW *wk) {
    PLW *temp_s0;
    s32 var_v0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = 0;
    wk->shl_kaesi_ok = 0;
    wk->shl_golf_ok = 0;
    pshl_tbl_set((s32) wk, 0);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], wk->strength + 0xB);
    wk->dir = temp_s0->dir;
    if (wk->dir != 1) {
        var_v0 = fptosi((f32) temp_s0->pos_x - (80.0f * temp_s0->scale_x));
    } else {
        var_v0 = fptosi((f32) temp_s0->pos_x + (80.0f * temp_s0->scale_x));
    }
    wk->pos_x = (s16) var_v0;
    wk->pos_y = temp_s0->pos_y;
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->scale_x *= 1.5f;
    wk->scale_y *= 1.5f;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x20;
    wk->unk_0A8[0] = 0x20;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
    wk->vel_x = 0x58;
    CpSnd_pl_vo_Req(temp_s0, 0x33);
}

void pshl2e_05_mov();
void pshl2e_05_mov(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    if (pshl_hit_stop_ck() == 0) {
        if (screen_lr_ck(wk) == 0) {
            wk->routine_0 += 1;
        } else {
            wk->vel_x -= 1;
        }
        if (wk->vel_x < 0x1C) {
            wk->scale_x *= 0.8f;
        }
        if (wk->vel_x < 0x30) {
            wk->scale_y *= 1.2f;
        }
        if (((u8) temp_s0->unk_190[2] != 0) || (wk->vel_x == 0)) {
            wk->routine_0 += 1;
            wk->disp_on = 0;
        }
        shell_char_move(wk);
    }
}

void pshl2e_05_die();
void pshl2e_05_die(PLW *wk) {
    struct { s8 p[0x14]; s32 v; } *fa_temp_a1_14;
    PLW *temp_a1;

    temp_a1 = wk->owner;

    fa_temp_a1_14 = (void *)temp_a1;
    if (wk == temp_a1->link) {
        fa_temp_a1_14->v = 0;
    }
    wk->routine_0 += 1;
    temp_a1->shell_cnt -= 1;
}

extern void (*pshl2e_06_jmp_tbl__398[])();
void pshl2e_06_move();
void pshl2e_06_move(PLW *wk) {
    pshl2e_06_jmp_tbl__398[wk->routine_0]();
}

void pshl2e_06_int(PLW *wk);
void pshl2e_06_int(PLW *wk) {
    PLW *temp_s0;
    s32 var_v0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = 0;
    wk->shl_kaesi_ok = 0;
    wk->shl_golf_ok = 0;
    pshl_tbl_set((s32) wk, 0);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], temp_s0->timer + 0xC);
    wk->dir = temp_s0->dir;
    if (wk->dir != 1) {
        var_v0 = fptosi((f32) temp_s0->pos_x - (26.0f * temp_s0->scale_x));
    } else {
        var_v0 = fptosi((f32) temp_s0->pos_x + (26.0f * temp_s0->scale_x));
    }
    wk->pos_x = (s16) var_v0;
    wk->pos_y = temp_s0->pos_y;
    wk->disp_flags = 0x400;
    wk->alpha = 1.0f;
    wk->color_b_bits = 0x3EB33333;
    wk->color_g_bits = 0x3EB33333;
    wk->color_r_bits = 0x3EB33333;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->scale_x *= 1.5f;
    wk->scale_y *= 1.5f;
    wk->obj_prio = 2;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x20;
    wk->unk_0A8[0] = 0x20;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
    wk->vel_x = 0x58;
    CpSnd_pl_vo_Req(temp_s0, 0x33);
}

void pshl2e_ers(PLW *wk) {
    Push_hitck();
}
