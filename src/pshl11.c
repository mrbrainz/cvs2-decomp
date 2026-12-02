#include "common.h"
#include "plw.h"
#include "m2c.h"
void pshl11_02_set(void *arg0, s32 arg1);
typedef struct { f32 x, y, z; } V3f;
void yasakazuki_die();
static void yasakazuki_move(PLW *wk);
s32 Push_hitck();
void pshl11_ers();

void yasakazuki_set(PLW *wk) {
    PLW *temp_s1;
    void *temp_v0;

    temp_s1 = wk->owner;
    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(PLW *), 0x10) = yasakazuki_move;
        M2C_FIELD(temp_v0, PLW **, 0x18) = temp_s1;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) temp_s1->char_id;
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) temp_s1->slot;
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0xAF) = (s8) wk->side;
        M2C_FIELD(temp_v0, u8 *, 0x15C) = (u8) wk->ratio;
        *(V3f *)((u8 *)temp_v0 + 0x3C) = *(V3f *)((u8 *)wk + 0x3C);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) wk->pl_slot;
        M2C_FIELD(temp_v0, u8 *, 0x142) = (u8) wk->strength;
        M2C_FIELD(temp_v0, s16 *, 0x15A) = (s16) wk->oricom_timer;
        M2C_FIELD(temp_v0, s8 *, 0x23) = (s8) wk->unk_023;
        M2C_FIELD(temp_v0, s8 *, 0x20) = 0;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x24) = 2;
        M2C_FIELD(temp_v0, s8 *, 0xA4) = (s8) wk->dir;
    }
}

typedef struct {
    f32 x, y, z, w;
} YasakazukiVec4;
typedef struct {
    f32 x, y, z;
} YasakazukiVec3;
extern void (*pls11_yasakazuki_jmp_tbl__44[])();
extern s32 special_req_ck();
static void yasakazuki_move(PLW *wk);
static void yasakazuki_move(PLW *wk) {
    PLW *temp_a1;

    temp_a1 = wk->owner;
    if (wk->char_id != temp_a1->char_id) {
        Push_hitck(wk);
        return;
    }
    wk->disp_flags = temp_a1->disp_flags;
    M2C_FIELD(wk, YasakazukiVec4 *, 0x60) =
        M2C_FIELD(temp_a1, YasakazukiVec4 *, 0x60);
    M2C_FIELD(wk, YasakazukiVec3 *, 0x48) =
        M2C_FIELD(temp_a1, YasakazukiVec3 *, 0x48);
    if (special_req_ck(wk) == 0) {
        pls11_yasakazuki_jmp_tbl__44[wk->routine_0](wk);
    }
}

void yasakazuki_int(PLW *wk);
void yasakazuki_int(PLW *wk) {
    PLW *owner = wk->owner;
    s32 var_v1_2;

    wk->routine_0 += 1;
    if (wk->strength == 1) {
        wk->timer = 4;
    } else {
        wk->timer = 8;
    }
    wk->timer2 = 1;
    if (wk->dir == 0) {
        var_v1_2 = -0x48000;
        wk->vel_x = var_v1_2;
    } else {
        var_v1_2 = 0x48000;
        wk->vel_x = var_v1_2;
    }
    wk->unk_0A5[0] = 1;
    wk->disp_prio = owner->disp_prio;
    wk->disp_on = 0;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    *((u8 *)wk + 0x26) = 4;
    *((u8 *)wk + 0x27) = 5;
}

void yasakazuki_mov(PLW *wk);
void yasakazuki_mov(PLW *wk) {
    PLW *temp_a1;
    s16 temp_v0;
    s16 temp_v1;

    temp_a1 = wk->owner;
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
    } else {
        temp_v1 = wk->timer2 - 1;
        wk->timer2 = temp_v1;
        if ((s16) temp_v1 == 0) {
            temp_a1->shell_cnt += 1;
            temp_v0 = wk->timer - 1;
            wk->timer = temp_v0;
            if ((s16) temp_v0 == 0) {
                wk->routine_0 += 1;
            }
            pshl11_02_set(wk, wk->timer & 1);
            wk->timer2 = 0xA;
        }
    }
    wk->pos_fx_x += wk->vel_x;
}

void yasakazuki_die(PLW *wk) {
    wk->routine_0 += 1;
}

extern void (*pshl11_set_tbl__78[2])(PLW *);
s32 pshl11_set(PLW *arg0, s32 arg1);
s32 pshl11_set(PLW *arg0, s32 arg1) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        temp_v0->move = pshl11_set_tbl__78[arg1 & 0xFF];
        temp_v0->owner = arg0;
        temp_v0->char_id = arg0->char_id;
        temp_v0->pl_slot = arg0->slot;
        temp_v0->is_square = 0;
        temp_v0->unk_020 = (s8) arg1;
        temp_v0->strength = arg0->strength;
        temp_v0->side = arg0->side;
        temp_v0->ratio = arg0->ratio;
        temp_v0->oricom_timer = arg0->oricom_timer;
        temp_v0->work_status = WORK_STATUS_ACTIVE;
        temp_v0->obj_prio = 2;
    }
    arg0->shell = temp_v0;
    return (s32) temp_v0;
}

extern void (*pshl11_00_jmp_tbl__91[])();
extern void (*pshl11_01_jmp_tbl__99[])();
extern void (*pshl11_02_jmp_tbl__107[])();
static void pshl11_02_move();
extern void (*pshl11_00_die_tbl__179[2])();
extern void (*pshl11_01_die_tbl__200[2])();
extern void (*pshl11_02_die_tbl__221[2])();
struct sample_vec3 { f32 x,y,z; };
void pshl11_02_set(void *arg0, s32 arg1) {
    extern void pshl11_02_move();
    void *temp_s0;
    void *temp_v0;

    temp_s0 = M2C_FIELD(arg0, void **, 0x18);
    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = pshl11_02_move;
        M2C_FIELD(temp_v0, void **, 0x18) = temp_s0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x8C);
        M2C_FIELD(temp_v0, u8 *, 0x8E) = (u8) M2C_FIELD(arg0, u8 *, 0x8E);
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg1;
        M2C_FIELD(temp_v0, u8 *, 0x142) = (u8) M2C_FIELD(arg0, u8 *, 0x142);
        M2C_FIELD(temp_v0, s8 *, 0xAF) = (s8) M2C_FIELD(arg0, s8 *, 0xAF);
        M2C_FIELD(temp_v0, u8 *, 0x15C) = (u8) M2C_FIELD(arg0, u8 *, 0x15C);
        M2C_FIELD(temp_v0, s16 *, 0x15A) = (s16) M2C_FIELD(arg0, s16 *, 0x15A);
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x24) = (s8) M2C_FIELD(arg0, s8 *, 0x24);
        *(struct sample_vec3 *)((u8 *)temp_v0 + 0x3C) = *(struct sample_vec3 *)((u8 *)arg0 + 0x3C);
        M2C_FIELD(temp_v0, s8 *, 0xA4) = (s8) M2C_FIELD(arg0, s8 *, 0xA4);
    }
    M2C_FIELD(temp_s0, void **, 0x3AC) = temp_v0;
}

void pshl11_00_move();
void pshl11_00_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl11_00_jmp_tbl__91[wk->routine_0]();
}

void pshl11_01_move();
void pshl11_01_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl11_01_jmp_tbl__99[wk->routine_0]();
}

static void pshl11_02_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl11_02_jmp_tbl__107[wk->routine_0]();
}

s32 fptosi(f32);
extern s32 pshl11_00_spd_tbl[];
void pshl11_00_int(PLW *wk);
void pshl11_00_int(PLW *wk) {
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
    wk->vel_x = pshl11_00_spd_tbl[wk->strength];
    wk->vel_y = 0;
    if (temp_s0->dir == 0) {
        wk->vel_x = -wk->vel_x;
        temp_s2 = temp_s0->pos_x;
        wk->pos_x = temp_s2 - fptosi(48.0f * temp_s0->scale_x);
    } else {
        temp_s2_2 = temp_s0->pos_x;
        wk->pos_x = temp_s2_2 + fptosi(48.0f * temp_s0->scale_x);
    }
    wk->pos_y = temp_s0->pos_y;
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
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

extern s32 pshl11_01_spd_tbl[];
extern u8 pshl11_01_time_tbl[];
void pshl11_01_int(PLW *wk);
void pshl11_01_int(PLW *wk) {
    PLW *temp_s0;
    s32 temp_s2;
    s32 temp_s2_2;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    pshl_tbl_set((s32) wk, 0);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], 3);
    wk->vel_x = pshl11_01_spd_tbl[wk->strength];
    wk->vel_y = 0;
    if (temp_s0->dir == 0) {
        wk->vel_x = -wk->vel_x;
        temp_s2 = temp_s0->pos_x;
        wk->pos_x = temp_s2 - fptosi(48.0f * temp_s0->scale_x);
    } else {
        temp_s2_2 = temp_s0->pos_x;
        wk->pos_x = temp_s2_2 + fptosi(48.0f * temp_s0->scale_x);
    }
    wk->pos_y = temp_s0->pos_y;
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->timer = ((s16 *)pshl11_01_time_tbl)[wk->strength];
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void pshl11_02_int(PLW *wk);
void pshl11_02_int(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_s1;
    u8 *temp_a0;
    u8 *temp_a1;

    temp_s0 = wk->owner;
    temp_s1 = temp_s0->opp;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    pshl_tbl_set((s32) wk, 0);
    temp_a0 = temp_s0->cd->anim;
    temp_a1 = &temp_a0[M2C_FIELD(temp_a0, s32 *, 8)];
    if (wk->unk_020 == 0) {
        shell_char_set(wk, temp_a1, 4);
    } else {
        shell_char_set(wk, temp_a1, 6);
    }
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
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
    if (temp_s1->poison_flag != 0) {
        wk->no_atk_flag = 1;
        return;
    }
    wk->no_atk_flag = 0;
}

M2C_UNK shell_char_move();
M2C_UNK yami_kasu11_set();
void pshl11_00_mov();
void pshl11_00_mov(PLW *wk) {
    s16 temp_v1;

    if (pshl_hit_stop_ck() == 0) {
        if (screen_lr_ck(wk) == 0) {
            wk->disp_on = 0;
            wk->routine_0 += 1;
            wk->routine_1 = 0;
            wk->routine_2 = 0;
            wk->step = 0;
            goto block_5;
        }
        temp_v1 = wk->timer;
        wk->timer = temp_v1 - 1;
        if (temp_v1 <= 0) {
            wk->routine_0 += 1;
            wk->routine_1 = 0;
            wk->routine_2 = 0;
            wk->step = 0;
block_5:;
        }
        shell_char_move(wk);
        if (wk->frm_03 != 0) {
            wk->frm_03 = 0;
            yami_kasu11_set(wk);
        }
        wk->pos_fx_x += wk->vel_x;
    }
}

M2C_UNK yami_kasu11_set(PLW *);
void pshl11_01_mov();
void pshl11_01_mov(PLW *wk) {
    s16 temp_v1;

    if (pshl_hit_stop_ck() == 0) {
        if (screen_lr_ck(wk) == 0) {
            wk->disp_on = 0;
            wk->routine_0 += 1;
            wk->routine_1 = 0;
            wk->routine_2 = 0;
            wk->step = 1;
        } else {
            temp_v1 = wk->timer;
            wk->timer = (s16) (temp_v1 - 1);
            if (temp_v1 <= 0) {
                wk->routine_0 += 1;
                wk->routine_1 = 0;
                wk->routine_2 = 0;
                wk->step = 0;
            }
        }
        shell_char_move(wk);
        if (wk->frm_03 != 0) {
            wk->frm_03 = 0;
            yami_kasu11_set(wk);
        }
        wk->pos_fx_x = (s32) (wk->pos_fx_x + wk->vel_x);
    }
}

void pshl11_02_mov();
void pshl11_02_mov(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner->opp;
    if (pshl_hit_stop_ck() == 0) {
        if (temp_s0->poison_flag != 0) {
            wk->no_atk_flag = 1;
        } else {
            wk->no_atk_flag = 0;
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

void pshl11_00_die();
void pshl11_00_die(PLW *wk) {
    pshl11_00_die_tbl__179[wk->routine_1]();
}

void pshl11_00_die0(PLW *wk);
void pshl11_00_die0(PLW *wk) {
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
    shell_char_set(wk, &temp_v1_2[M2C_FIELD(temp_v1_2, s32 *, 8)], 7);
}

M2C_UNK shell_char_move();
void pshl11_00_die1();
void pshl11_00_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->routine_1 = 0;
    }
    shell_char_move();
}

void pshl11_01_die();
void pshl11_01_die(PLW *wk) {
    pshl11_01_die_tbl__200[wk->routine_1]();
}

void pshl11_01_die0(PLW *wk);
void pshl11_01_die0(PLW *wk) {
    wk->disp_on = 0;
    wk->routine_0 += 1;
    if (wk->strength == 0) {
        pshl11_02_set(wk, 0);
        return;
    }
    yasakazuki_set(wk);
}

void pshl11_01_die1();
void pshl11_01_die1(PLW *wk) {
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_a1_3AC;
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_a2_3AC;
    PLW *temp_a1;
    PLW *temp_a2;

    temp_a1 = wk->owner;

    fa_temp_a1_3AC = (void *)temp_a1;
    temp_a2 = temp_a1->opp;
    fa_temp_a2_3AC = (void *)temp_a2;
    temp_a1->disp_on = 0;
    wk->routine_0 += 1;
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

void pshl11_02_die();
void pshl11_02_die(PLW *wk) {
    pshl11_02_die_tbl__221[wk->routine_1]();
}

void pshl11_02_die0(PLW *wk);
void pshl11_02_die0(PLW *wk) {
    PLW *temp_a1;
    PLW *temp_a3;
    u8 *temp_a1_2;
    u8 *p;
    u8 temp_v0;

    temp_a1 = wk->owner;
    temp_a3 = temp_a1->opp;
    p = (u8 *)temp_a1 + 0x3C0;
    if ((s8) wk->frm_flags < 0) {
        if (((u8) temp_a3->unk_186[0] == 9) && (temp_a3->dm_kind == 0x25) && (temp_v0 = p[4], (temp_v0 == 0))) {
            p[4] = temp_v0 + 1;
            switch (wk->strength) {
            case 0:
                temp_a3->timer2 = 3;
                break;
            case 1:
                temp_a3->timer2 = 4;
                break;
            case 2:
                temp_a3->timer2 = 5;
                break;
            }
            wk->routine_1 += 1;
            temp_a1_2 = temp_a1->cd->anim;
            temp_a1_2 += *(s32 *)(temp_a1_2 + 8);
            wk->pos_x = temp_a3->pos_x;
            shell_char_set(wk, temp_a1_2, wk->obj_prio = 5);
        } else {
            wk->routine_0 += 1;
            wk->routine_1 = 0;
            temp_a1->shell_cnt -= 1;
            temp_a1->shell = 0;
        }
    }
    shell_char_move(wk);
}

void pshl11_02_die1();
void pshl11_02_die1(s32 a0) {
    s8 temp_a1;
    u8 *temp_a2;
    void *temp_a3;
    void *temp_s1;

    temp_a2 = M2C_FIELD(a0, void **, 0x18);
    temp_s1 = M2C_FIELD(temp_a2, void **, 0x3B0);
    temp_a3 = temp_a2 + 0x3C0;
    if ((M2C_FIELD(temp_s1, u8 *, 0x1D2) != 0) || (temp_a1 = M2C_FIELD(temp_s1, s8 *, 0x187), (temp_a1 != 0x25)) || (M2C_FIELD(temp_s1, s8 *, 0x14B) == 0)) {
        M2C_FIELD(a0, s8 *, 4) += 1;
        M2C_FIELD(a0, s8 *, 5) = 0;
        M2C_FIELD(temp_a3, s8 *, 4) = 0;
        M2C_FIELD(temp_a2, u8 *, 0x1D6) -= 1;
        M2C_FIELD(temp_a2, s32 *, 0x3AC) = 0;
        return;
    }
    shell_char_move(a0);
    M2C_FIELD(a0, s16 *, 0x3E) = (s16) M2C_FIELD(temp_s1, s16 *, 0x3E);
}

void pshl11_ers(PLW *wk) {
    Push_hitck();
}
