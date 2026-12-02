#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef struct { f32 x, y, z; } V3f;
static s32 pshl27_hit_ck(PLW *wk);
static void pshl27_hosei(PLW *wk);
static void pshl27_char_set();
void pshl27_01_die();
extern void (*pshl27_00_03_tbl__146[])();
void pshl27_00_03();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK Push_hitck();
void pshl27_ers();

static void pshl27_move();
s32 pshl27_set();
s32 pshl27_set(PLW *arg0, s32 arg1) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))pshl27_move;
        temp_v0->owner = arg0;
        temp_v0->char_id = (s8) arg0->char_id;
        temp_v0->pl_slot = (s8) arg0->slot;
        temp_v0->is_square = 0;
        temp_v0->unk_020 = (s8) arg1;
        temp_v0->strength = (u8) arg0->strength;
        temp_v0->side = (s8) arg0->side;
        temp_v0->oricom_timer = (s16) arg0->oricom_timer;
        temp_v0->ratio = (u8) arg0->ratio;
    }
    if (arg1 == 0) {
        arg0->shell = temp_v0;
    }
    return (s32) temp_v0;
}

extern void (*pshl27_jmp_tbl__46[2])();
static void pshl27_move();
static void pshl27_move(PLW *wk) {
    pshl27_jmp_tbl__46[wk->unk_020]();
}

extern void (*pshl27_00_jmp_tbl__51[])();
void pshl27_00_move(PLW *wk);
void pshl27_00_move(PLW *wk) {
    PLW *temp_a2;
    PLW *temp_a3;
    s8 temp_a1;
    u8 temp_a1_2;

    temp_a2 = wk->owner;
    temp_a1 = wk->char_id;
    temp_a3 = temp_a2->opp;
    if (temp_a1 != temp_a2->char_id) {
        Push_hitck();
        return;
    }
    wk->disp_on = temp_a2->disp_on;
    wk->oricom_timer = temp_a2->oricom_timer;
    temp_a1_2 = (u8) temp_a2->unk_189[1];
    if (temp_a1_2 == 5) {
        wk->disp_on = 0;
    }
    if ((u8) temp_a3->unk_1A3[1] == 0) {
        pshl27_00_jmp_tbl__51[wk->routine_0]();
    }
}

s32 fptosi(f32);
void pshl27_00_int(PLW *wk);
void pshl27_00_int(PLW *wk) {
    PLW *temp_s0;
    s32 temp_s2;
    s32 temp_s2_2;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->work_status = WORK_STATUS_ACTIVE;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = 0;
    wk->shl_kaesi_ok = 0;
    wk->shl_golf_ok = 0;
    wk->vital = 0;
    wk->unk_146 = wk->vital;
    wk->unk_14A[0] = 1;
    pshl_tbl_set((s32) wk, 0);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], (s32) wk->strength);
    if (temp_s0->dir == 0) {
        temp_s2 = temp_s0->pos_x;
        wk->pos_x = temp_s2 + fptosi(64.0f * temp_s0->scale_x);
    } else {
        temp_s2_2 = temp_s0->pos_x;
        wk->pos_x = temp_s2_2 - fptosi(64.0f * temp_s0->scale_x);
    }
    wk->pos_y = temp_s0->pos_y;
    if (temp_s0->frame->unk_13 == 0x10) {
        if (temp_s0->dir != 0) {
            wk->pos_x = wk->pos_x - 0x70;
        } else {
            wk->vel_x = -wk->vel_x;
            wk->pos_x = wk->pos_x + 0x70;
        }
    }
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    wk->scale_z = 1.0f;
    wk->scale_y = 1.0f;
    wk->scale_x = 1.0f;
    wk->obj_prio = 3;
    wk->sort_prio = -1;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->work_status = WORK_STATUS_HIT;
    wk->disp_on = 0;
    wk->unk_022 = 0;
    wk->step = 0;
    wk->unk_0A8[1] = 0x40;
    wk->unk_0A8[0] = 0x40;
    ((u8 *)wk->unk_0A8)[3] = 0x80;
    ((u8 *)wk->unk_0A8)[2] = 0x80;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_INVSRCALPHA;
}

extern void (*pshl27_00_mov_tbl__77[])();
void pshl27_00_mov();
void pshl27_00_mov(PLW *wk) {
    wk->obj_prio = wk->owner->obj_prio;
    if ((wk->unk_022 == 0x11) && (wk->hit_flag != HIT_NONE)) {
        wk->hit_flag = HIT_NONE;
        pshl27_hosei(wk);
    }
    if (pshl_hit_stop_ck(wk) == 0) {
        pshl27_00_mov_tbl__77[wk->unk_022](wk);
    }
}

extern void (*pshl27_00_00_tbl__87[2])();
void pshl27_00_00();
void pshl27_00_00(PLW *wk) {
    pshl27_00_00_tbl__87[wk->step]();
}

void pshl27_00_001();
void pshl27_00_000(PLW *wk);
void pshl27_00_000(PLW *wk) {
    s32 temp_a2;

    temp_a2 = wk->step + 1;
    wk->step = temp_a2;
    wk->disp_on = 1;
    wk->work_status = WORK_STATUS_HIT;
    pshl27_char_set(wk, 0);
    pshl27_00_001(wk);
}

static s32 pet_iroiro_ck(s32 arg0);
static s32 pet_run_ck(s32 arg0);
static s32 pet_turn_ck(PLW *arg0);
static s32 pet_walk_ck(PLW *wk);
void pshl27_00_001(s32 arg0) {
    if ((pet_sp_sinku_ck() == 0) && (pet_sp_hisyo_ck(arg0) == 0) && (pet_hisyo_ck(arg0) == 0) && (pet_sippu_ck(arg0) == 0) && (pet_kuretu_ck(arg0) == 0) && (pet_iroiro_ck(arg0) == 0) && (pet_turn_ck((PLW *) arg0) == 0) && (pet_run_ck(arg0) == 0) && (pet_walk_ck((PLW *) arg0) == 0)) {
        shell_char_move(arg0);
    }
}

void pshl27_00_01();
void pshl27_00_01(PLW *wk) {
    if ((pet_sp_sinku_ck() == 0) && (pet_sp_hisyo_ck(wk) == 0) && (pet_hisyo_ck(wk) == 0) && (pet_sippu_ck(wk) == 0) && (pet_kuretu_ck(wk) == 0) && (pet_iroiro_ck((s32) wk) == 0) && (pet_turn_ck((PLW *)((s32) wk)) == 0) && (pet_run_ck((s32) wk) == 0) && (pet_walk_ck((PLW *)((s32) wk)) != 0)) {
        wk->pos_fx_x = (s32) (wk->pos_fx_x + wk->vel_x);
        shell_char_move(wk);
    }
}

M2C_UNK shell_char_move();
void pshl27_00_02();
void pshl27_00_02(PLW *wk) {
    shell_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->unk_022 = 0;
        wk->step = 0;
    }
}

void pshl27_00_03(PLW *wk) {
    pshl27_00_03_tbl__146[wk->step]();
}

void pshl27_00_030(PLW *wk);
void pshl27_00_030(PLW *wk) {
    wk->step += 1;
    wk->work_status = WORK_STATUS_ACTIVE;
    wk->no_atk_flag = 0;
    wk->hit_flag = HIT_NONE;
    switch (wk->strength) {
    case 0:
        wk->timer = 0x10;
        break;
    case 1:
        wk->timer = 0x20;
        break;
    case 2:
        wk->timer = 0x30;
        break;
    }
    wk->vel_x = 0x60000;
    if (wk->dir == 0) {
        wk->vel_x = -wk->vel_x;
    }
    pshl27_char_set(wk, 0xA);
}

static s32 pet_damage_ck();
M2C_UNK shell_char_move();
M2C_UNK pls27_set(PLW *, M2C_UNK, M2C_UNK);
void pshl27_00_031(PLW *wk);
void pshl27_00_031(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_s1;
    s16 d;
    s32 tv;

    temp_s0 = wk->owner;
    temp_s1 = temp_s0->opp;
    if (pet_damage_ck() == 0) {
        shell_char_move(wk);
        if (wk->frm_03 == 0) {
            wk->pos_fx_x += wk->vel_x;
            if (!(wk->timer & 7)) {
                pls27_set(temp_s0, 5, 0);
            }
        }
        d = temp_s1->pos_x - wk->pos_x;
        tv = wk->timer - 1;
        wk->timer = tv;
        if ((s16)tv == 0 || (d < 0x20 && d > -0x20)) {
            wk->step += 1;
            pshl27_char_set(wk, wk->strength + 0xB);
            pls27_set(temp_s0, 3, 0);
            pls27_set(temp_s0, 3, 1);
            pls27_set(temp_s0, 3, 2);
        }
    }
}

void pshl27_00_032();
void pshl27_00_032(PLW *wk) {
    u8 temp_a0;

    if ((pet_damage_ck() == 0) && (shell_char_move(wk), (wk->frm_03 == 0))) {
        wk->step += 1;
        wk->acc_x = -0x2000;
        wk->acc_y = -0x6000;
        temp_a0 = wk->strength;
        switch (temp_a0) {                          /* irregular */
        case 0:
            wk->vel_x = 0x40000;
            wk->vel_y = 0x80000;
block_12:
            break;
        case 1:
            wk->vel_x = 0x48000;
            wk->vel_y = 0x90000;
            goto block_12;
        case 2:
            wk->vel_x = 0x50000;
            wk->vel_y = 0xA0000;
            goto block_12;
        }
    }
}

void pshl27_00_033(PLW *wk);
void pshl27_00_033(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    if (pet_damage_ck() == 0) {
        shell_char_move(wk);
        wk->pos_fx_y += wk->vel_y;
        wk->vel_y += wk->acc_y;
        if (wk->dir != 0) {
            wk->pos_fx_x += wk->vel_x;
        } else {
            wk->pos_fx_x -= wk->vel_x;
        }
        wk->vel_x += wk->acc_x;
        if ((wk->vel_x < 0) || (wk->vel_y < 0)) {
            wk->acc_x = 0;
            wk->vel_x = 0;
        }
        if (temp_s0->ground_y > wk->pos_y) {
            wk->step += 1;
            wk->pos_y = temp_s0->ground_y;
            wk->pos_y_frac = 0;
            pshl27_char_set(wk, 0xE);
        }
    }
}

void pshl27_00_034();
void pshl27_00_034(PLW *wk) {
    shell_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->unk_022 = 7;
        wk->step = 0;
    }
}

extern void (*pshl27_00_04_tbl__208[])();
void pshl27_00_04();
void pshl27_00_04(PLW *wk) {
    pshl27_00_04_tbl__208[wk->step]();
}

void pshl27_00_040();
void pshl27_00_040(void *a0) {
    void *temp_a2;

    temp_a2 = M2C_FIELD(a0, void **, 0x18);
    M2C_FIELD(a0, s8 *, 7) = (s8) (M2C_FIELD(a0, s8 *, 7) + 1);
    M2C_FIELD(a0, s8 *, 0) = 1;
    M2C_FIELD(a0, s8 *, 0x14C) = 0;
    M2C_FIELD(a0, s8 *, 0x153) = 0;
    M2C_FIELD(a0, s8 *, 0xA4) = (s8) M2C_FIELD(temp_a2, s8 *, 0xA4);
    pshl27_char_set(a0, (void *)0xF, temp_a2);
}

extern s32 scroll_work[];
void pshl27_00_041(PLW *wk);
void pshl27_00_041(PLW *wk) {
    s32 t;
    if (pet_damage_ck() == 0) {
        shell_char_move(wk);
        if (wk->frm_03 == 0) {
            wk->step += 1;
            wk->vel_y = 0x80000;
            wk->acc_y = -0x6000;
            wk->timer = 0x10;
            if (wk->dir != 0) {
                t = scroll_work[1] + 0xFF200000;
                wk->vel_x = (t - wk->pos_fx_x) / 20;
            } else {
                t = scroll_work[1] + 0xE00000;
                wk->vel_x = (t - wk->pos_fx_x) / 20;
            }
        }
    }
}

extern s32 scroll_work[];
void pshl27_00_042(PLW *wk);
void pshl27_00_042(PLW *wk) {
    PLW *temp_s0;
    s16 temp_v1;

    temp_s0 = wk->owner;
    if (pet_damage_ck() == 0) {
        shell_char_move(wk);
        wk->pos_fx_y += wk->vel_y;
        wk->vel_y += wk->acc_y;
        wk->pos_fx_x += wk->vel_x;
        if (temp_s0->ground_y > wk->pos_y) {
            wk->step = 6;
            wk->pos_y = temp_s0->ground_y;
            wk->pos_y_frac = 0;
            pshl27_char_set(wk, 0x14);
            return;
        }
        temp_v1 = wk->timer;
        if (temp_v1 == 0) {
            if (wk->dir != 0) {
                if (wk->pos_fx_x < (scroll_work[0x1] + (s32)-0xC00000)) {
                    wk->step += 1;
                    pshl27_char_set(wk, wk->strength + 0x10);
                }
            } else if (wk->pos_fx_x > (scroll_work[0x1] + 0xC00000)) {
                wk->step += 1;
                pshl27_char_set(wk, wk->strength + 0x10);
            }
        } else {
            wk->timer = temp_v1 - 1;
        }
    }
}

void pshl27_00_043();
void pshl27_00_043(PLW *wk) {

    if (pet_damage_ck() == 0) {
        shell_char_move(wk);
        if (wk->frm_03 == 0) {
            wk->step += 1;
            switch (wk->strength) {
            case 0:
                wk->timer = 0xA;
                break;
            case 1:
                wk->timer = 0x14;
                break;
            case 2:
                wk->timer = 0x1E;
                break;
            }
            wk->timer2 = 4;
            wk->vel_x = 0x80000;
            if (wk->dir == 0) {
                wk->vel_x = -wk->vel_x;
            }
        }
    }
}

void pshl27_00_044();
void pshl27_00_044(PLW *wk) {
    s16 temp_v1;

    if (pet_damage_ck() == 0) {
        wk->pos_fx_x = (s32) (wk->pos_fx_x + wk->vel_x);
        shell_char_move(wk);
        temp_v1 = wk->timer - 1;
        wk->timer = temp_v1;
        if ((s16) temp_v1 == 0) {
            wk->step += 1;
            wk->vel_y = 0;
            wk->acc_y = -0x6000;
        }
    }
}

void pshl27_00_045(PLW *wk);
void pshl27_00_045(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    if (pet_damage_ck() == 0) {
        shell_char_move(wk);
        wk->pos_fx_x += wk->vel_x;
        wk->pos_fx_y += wk->vel_y;
        wk->vel_y += wk->acc_y;
        if (temp_s0->ground_y > wk->pos_y) {
            wk->step += 1;
            wk->pos_y = temp_s0->ground_y;
            wk->pos_y_frac = 0;
            pshl27_char_set(wk, 0x14);
        }
    }
}

void pshl27_00_046();
void pshl27_00_046(PLW *wk) {
    shell_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->unk_022 = 7;
        wk->step = 0;
    }
}

extern void (*pshl27_00_05_tbl__282[])();
void pshl27_00_05();
void pshl27_00_05(PLW *wk) {
    struct { s8 p[0x1e]; s16 v; } *fa_wk_1E;
    s8 temp_v1;

    fa_wk_1E = (void *)wk;
    temp_v1 = wk->hitstop;
    if (temp_v1 != 0) {
        wk->hitstop = temp_v1 - 1;
        return;
    }
    pshl27_00_05_tbl__282[wk->step]();
    if ((wk->frm_03 != 0) && (wk->hit_flag != HIT_NONE) && (fa_wk_1E->v != 0)) {
        wk->work_status = WORK_STATUS_ACTIVE;
        wk->no_atk_flag = 0;
        wk->hit_flag = HIT_NONE;
        wk->frm_02 = 0;
        fa_wk_1E->v = (s16) (fa_wk_1E->v - 1);
    }
}

void pshl27_00_050(PLW *wk);
void pshl27_00_050(PLW *wk) {
    u8 temp_v0;

    wk->step += 1;
    wk->work_status = WORK_STATUS_ACTIVE;
    wk->no_atk_flag = 0;
    wk->hit_flag = HIT_NONE;
    temp_v0 = wk->strength;
    switch (temp_v0) {
    case 0:
        wk->timer = 0x1E;
        wk->timer2 = 1;
        break;
    case 1:
        wk->timer = 0x28;
        wk->timer2 = 2;
        break;
    case 2:
        wk->timer = 0x32;
        wk->timer2 = 3;
        break;
    }
    wk->vel_x = 0x40000;
    if (wk->dir == 0) {
        wk->vel_x = -wk->vel_x;
    }
    pshl27_char_set(wk, wk->strength + 0x15);
}

M2C_UNK CpSnd_cw_vo_Req(PLW *, M2C_UNK);
void pshl27_00_051();
void pshl27_00_051(PLW *wk) {
    PLW *temp_s0;
    s16 temp_v1;

    temp_s0 = wk->owner;
    if (pet_damage_ck() == 0) {
        shell_char_move(wk);
        if (wk->frm_03 == 0) {
            wk->pos_fx_x = (s32) (wk->pos_fx_x + wk->vel_x);
        }
        temp_v1 = wk->timer - 1;
        wk->timer = temp_v1;
        if (((s16) temp_v1 == 0) || (wk->hit_flag != HIT_NONE)) {
            wk->step += 1;
            wk->vel_x = 0x30000;
            wk->acc_x = -0x1000;
            wk->vel_y = 0x60000;
            wk->acc_y = -0x2000;
            if (temp_s0->dir == 0) {
                wk->vel_x = -wk->vel_x;
                wk->acc_x = -wk->acc_x;
            }
            pls27_set(temp_s0, 1, 0);
            CpSnd_cw_vo_Req(wk, 0x54);
        }
    }
}

void pshl27_00_052();
void pshl27_00_052(void *arg0) {
    struct { s8 p[0x3c]; s32 v; } *fa_arg0_3C;
    struct { s8 p[0x40]; s32 v; } *fa_arg0_40;
    struct { s8 p[0x90]; s32 v; } *fa_arg0_90;
    struct { s8 p[0x94]; s32 v; } *fa_arg0_94;
    struct { s8 p[0x9c]; s32 v; } *fa_arg0_9C;
    struct { s8 p[0x7]; s8 v; } *fa_arg0_7;
    fa_arg0_7 = (void *)arg0;
    fa_arg0_9C = (void *)arg0;
    fa_arg0_94 = (void *)arg0;
    fa_arg0_90 = (void *)arg0;
    fa_arg0_40 = (void *)arg0;
    fa_arg0_3C = (void *)arg0;
    if (pet_damage_ck() == 0) {
        shell_char_move(arg0);
        fa_arg0_3C->v = (s32) (fa_arg0_3C->v + fa_arg0_90->v);
        fa_arg0_90->v = (s32) (fa_arg0_90->v + M2C_FIELD(arg0, s32 *, 0x98));
        fa_arg0_40->v = (s32) (fa_arg0_40->v + fa_arg0_94->v);
        fa_arg0_94->v = (s32) (fa_arg0_94->v + fa_arg0_9C->v);
        if (fa_arg0_94->v < 0) {
            fa_arg0_7->v = (s8) (fa_arg0_7->v + 1);
            fa_arg0_9C->v = -0x4000;
            pshl27_char_set(arg0, 0x18);
        }
    }
}

void pshl27_00_053(PLW *wk);
void pshl27_00_053(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    if (pet_damage_ck() == 0) {
        shell_char_move(wk);
        wk->pos_fx_y += wk->vel_y;
        wk->vel_y += wk->acc_y;
        if (temp_s0->ground_y > wk->pos_y) {
            wk->step += 1;
            wk->pos_y = temp_s0->ground_y;
            wk->pos_y_frac = 0;
            pshl27_char_set(wk, 0x19);
        }
    }
}

void pshl27_00_054();
void pshl27_00_054(PLW *wk) {
    shell_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->unk_022 = 7;
        wk->step = 0;
    }
}

extern void (*pshl27_00_06_tbl__338[])();
void pshl27_00_06();
void pshl27_00_06(PLW *wk) {
    pshl27_00_06_tbl__338[wk->step]();
}

void pshl27_00_060(PLW *wk);
void pshl27_00_060(PLW *wk) {
    u8 temp_v1;
    PLW *owner = wk->owner;

    wk->step += 1;
    wk->work_status = WORK_STATUS_HIT;
    wk->no_atk_flag = 0;
    wk->hit_flag = HIT_NONE;
    temp_v1 = wk->strength;
    switch (temp_v1) {
    case 0:
        wk->timer = 0x20;
        wk->timer2 = 3;
        break;
    case 1:
        wk->timer = 0x20;
        wk->timer2 = 5;
        break;
    case 2:
        wk->timer = 0x20;
        wk->timer2 = 7;
        break;
    }
    wk->vel_x = 0x40000;
    if (owner->dir == 0) {
        wk->vel_x = -wk->vel_x;
    }
    pshl27_char_set(wk, wk->strength + 0x1A);
}

void pshl27_00_061();
void pshl27_00_061(PLW *wk) {
    PLW *temp_s0;
    s16 temp_v1;
    u8 temp_v1_2;

    temp_s0 = wk->owner;
    if (pet_damage_ck() == 0) {
        if (wk->frm_03 == 0) {
            wk->pos_fx_x += wk->vel_x;
        }
        shell_char_move(wk);
        if (wk->frm_03 == 0) {
            temp_v1 = wk->timer - 1;
            wk->timer = temp_v1;
            if ((s16) temp_v1 == 0) {
                wk->step += 1;
                wk->work_status = WORK_STATUS_ACTIVE;
                wk->timer = 0x78;
                temp_v1_2 = wk->strength;
                switch (temp_v1_2) {                /* irregular */
                case 0:
                    wk->vel_x = 0;
                    wk->acc_x = 0;
block_14:;
                    break;
                case 1:
                    wk->vel_x = 0x8000;
                    wk->acc_x = 0;
                    goto block_14;
                case 2:
                    wk->vel_x = 0x10000;
                    wk->acc_x = 0;
                    goto block_14;
                }
                if (temp_s0->dir == 0) {
                    wk->vel_x = -wk->vel_x;
                }
                CpSnd_pl_vo_Req(temp_s0, 0x2A);
                pls27_set(temp_s0, 2, 0);
            }
        }
    }
}

extern s32 scroll_work[];
void pshl27_00_062(PLW *wk);
void pshl27_00_062(PLW *wk) {
    s16 temp_v0;
    s16 temp_v1;
    s32 temp_a1;
    s32 temp_a1_2;

    if (pet_damage_ck() == 0) {
        if (wk->hit_flag != HIT_NONE) {
            if (wk->frame->atk_idx == 0) {
                temp_v0 = wk->timer2 - 1;
                wk->timer2 = temp_v0;
                if ((s16) temp_v0 != 0) {
                    wk->work_status = WORK_STATUS_ACTIVE;
                    wk->no_atk_flag = 0;
                    wk->hit_flag = HIT_NONE;
                }
            }
        }
        shell_char_move(wk);
        if (wk->dir != 0) {
            temp_a1 = wk->pos_fx_x;
            if ((scroll_work[0x1] - 0xA00000) < temp_a1) {
                wk->pos_fx_x = temp_a1 + wk->vel_x;
                goto block_11;
            }
        } else {
            temp_a1_2 = wk->pos_fx_x;
            if (temp_a1_2 < (scroll_work[0x1] + 0xA00000)) {
                wk->pos_fx_x = temp_a1_2 + wk->vel_x;
block_11:;
            }
        }
        temp_v1 = wk->timer - 1;
        wk->timer = temp_v1;
        if ((s16) temp_v1 == 0) {
            wk->step += 1;
            pshl27_char_set(wk, 0x1D);
        }
    }
}

void pshl27_00_063();
void pshl27_00_063(void *arg0) {
    if (pet_damage_ck() == 0) {
        shell_char_move(arg0);
        if (M2C_FIELD(arg0, s8 *, 0xB3) < 0) {
            M2C_FIELD(arg0, s8 *, 7) = (s8) (M2C_FIELD(arg0, s8 *, 7) + 1);
            pshl27_char_set(arg0, 0x1E);
        }
    }
}

void pshl27_00_064();
void pshl27_00_064(void *arg0) {
    if (pet_damage_ck() == 0) {
        shell_char_move(arg0);
        if (M2C_FIELD(arg0, s8 *, 0xB3) < 0) {
            M2C_FIELD(arg0, s8 *, 0x22) = 7;
            M2C_FIELD(arg0, s8 *, 7) = 0;
        }
    }
}

extern void (*pshl27_00_07_tbl__408[2])();
void pshl27_00_07();
void pshl27_00_07(PLW *wk) {
    pshl27_00_07_tbl__408[wk->step]();
}

void pshl27_00_070(PLW *wk);
void pshl27_00_070(PLW *wk) {
    PLW *temp_v1;
    s16 var_v0;

    temp_v1 = wk->owner;
    wk->vel_x = 0x40000;
    if (temp_v1->dir != 0) {
        var_v0 = (temp_v1->pos_x - wk->pos_x) - 0x40;
    } else {
        var_v0 = (temp_v1->pos_x - wk->pos_x) + 0x40;
    }
    wk->dir = 1;
    if ((s16) var_v0 < 0) {
        wk->dir = 0;
        wk->vel_x = -wk->vel_x;
    }
    wk->step += 1;
    wk->work_status = WORK_STATUS_HIT;
    wk->timer = 0;
    pshl27_char_set(wk, 7);
}

void pshl27_00_071(PLW *wk);
void pshl27_00_071(PLW *wk) {
    PLW *owner;
    s16 diff;

    owner = wk->owner;
    if (owner->dir != 0) {
        diff = (owner->pos_x - wk->pos_x) - 0x40;
    } else {
        diff = (owner->pos_x - wk->pos_x) + 0x40;
    }

    if (diff <= 0xF && diff > -0x10) {
        if (wk->unk_022 != 0) {
            wk->unk_022 = 0;
            wk->step = 0;
            wk->vel_x = 0;
            wk->dir = owner->dir;
        }
    } else {
        if ((diff < 0 && wk->vel_x > 0) || (diff > 0 && wk->vel_x < 0)) { wk->step = 0; }
    }

    wk->pos_fx_x += wk->vel_x;
    shell_char_move(wk);
}

extern void (*pshl27_00_08_tbl__449[])();
void pshl27_00_08();
void pshl27_00_08(PLW *wk) {
    pshl27_00_08_tbl__449[wk->step]();
}

void pshl27_00_080();
void pshl27_00_080(PLW *arg0) {
    arg0->step += 1;
    CpSnd_wk_vo_Req(arg0, ((Rnd() & 1) + 0x23) & 0xFF);
    CpSnd_wk_vo_Req(arg0, 0x25);
    arg0->vel_x = 0x40000;
    arg0->vel_y = 0x60000;
    arg0->acc_y = -0x6000;
    if (arg0->dir != 0) {
        arg0->vel_x = -arg0->vel_x;
    }
    arg0->work_status = WORK_STATUS_HIT;
    pshl27_char_set(arg0, 8);
}

void pshl27_00_081(PLW *wk);
void pshl27_00_081(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    shell_char_move();
    wk->pos_fx_y += wk->vel_y;
    wk->vel_y += wk->acc_y;
    wk->pos_fx_x += wk->vel_x;
    if (temp_s0->ground_y > wk->pos_y) {
        wk->step += 1;
        wk->pos_y = temp_s0->ground_y;
        wk->pos_y_frac = 0;
        pshl27_char_set(wk, 9);
    }
}

void pshl27_00_082();
void pshl27_00_082(PLW *wk) {
    shell_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->unk_022 = 7;
        wk->step = 0;
    }
}

extern void (*pshl27_00_09_tbl__472[])();
void pshl27_00_09();
void pshl27_00_09(PLW *wk) {
    pshl27_00_09_tbl__472[wk->step]();
}

void pshl27_00_090();
void pshl27_00_090(s32 a0) {
    struct { s8 p[0x14c]; s8 v; } *fa_a0_14C;
    struct { s8 p[0x153]; s8 v; } *fa_a0_153;
    struct { s8 p[0x1c]; s16 v; } *fa_a0_1C;
    struct { s8 p[0x90]; s32 v; } *fa_a0_90;
    struct { s8 p[0x7]; s8 v; } *fa_a0_7;
    fa_a0_7 = (void *)a0;
    fa_a0_90 = (void *)a0;
    fa_a0_1C = (void *)a0;
    fa_a0_153 = (void *)a0;
    fa_a0_14C = (void *)a0;
    fa_a0_7->v = (s8) (fa_a0_7->v + 1);
    M2C_FIELD(a0, s8 *, 0) = 1;
    fa_a0_14C->v = 0;
    fa_a0_153->v = 0;
    fa_a0_90->v = 0x60000;
    if (M2C_FIELD(a0, s8 *, 0xA4) == 0) {
        fa_a0_90->v = (s32) -fa_a0_90->v;
    }
    fa_a0_1C->v = 0x3C;
    pshl27_char_set(a0, 0x1F);
}

void pshl27_00_091(PLW *wk);
void pshl27_00_091(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_s1;
    s16 d;
    s32 tv;

    temp_s0 = wk->owner;
    temp_s1 = temp_s0->opp;
    if (pet_damage_ck() == 0) {
        shell_char_move(wk);
        if (wk->frm_03 == 0) {
            wk->pos_fx_x += wk->vel_x;
            if (!(wk->timer & 7)) {
                pls27_set(temp_s0, 5, 0);
            }
        }
        d = temp_s1->pos_x - wk->pos_x;
        tv = wk->timer - 1;
        wk->timer = tv;
        if ((s16)tv == 0 || (d < 0x40 && d > -0x40)) {
            wk->step += 1;
            pshl27_char_set(wk, 0x20);
            pls27_set(temp_s0, 3, 0);
            pls27_set(temp_s0, 3, 1);
            pls27_set(temp_s0, 3, 2);
        }
    }
}

void pshl27_00_092();
void pshl27_00_092(PLW *wk) {
    if (pet_damage_ck() == 0) {
        shell_char_move(wk);
        if (wk->frm_03 == 0) {
            wk->step += 1;
            wk->acc_x = -0x2000;
            wk->acc_y = -0x6000;
            wk->vel_x = 0x30000;
            wk->vel_y = 0x90000;
        }
    }
}

void pshl27_00_093(PLW *wk);
void pshl27_00_093(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    shell_char_move();
    wk->pos_fx_y += wk->vel_y;
    wk->vel_y += wk->acc_y;
    if (wk->dir != 0) {
        wk->pos_fx_x += wk->vel_x;
    } else {
        wk->pos_fx_x -= wk->vel_x;
    }
    wk->vel_x += wk->acc_x;
    if ((wk->vel_x < 0) || (wk->vel_y < 0)) {
        wk->acc_x = 0;
        wk->vel_x = 0;
    }
    if (temp_s0->ground_y > wk->pos_y) {
        wk->step += 1;
        wk->pos_y = temp_s0->ground_y;
        wk->pos_y_frac = 0;
        pshl27_char_set(wk, 0x21);
    }
}

void pshl27_00_094();
void pshl27_00_094(PLW *wk) {
    shell_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->unk_022 = 7;
        wk->step = 0;
    }
}

void pshl27_00_0a();
void pshl27_00_0a(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    shell_char_move();
    if (temp_s0->frame->unk_13 != 0xB) {
        wk->unk_022 = 7;
        wk->step = 0;
    }
}

void pshl27_00_0b();
void pshl27_00_0b(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    shell_char_move();
    if (temp_s0->frame->unk_13 != 0xC) {
        wk->unk_022 = 7;
        wk->step = 0;
    }
}

void pshl27_00_0c();
void pshl27_00_0c(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    shell_char_move();
    if (temp_s0->frame->unk_13 != 0xD) {
        wk->unk_022 = 7;
        wk->step = 0;
    }
}

void pshl27_00_0d();
void pshl27_00_0d(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    shell_char_move();
    if (temp_s0->frame->unk_13 != 0xE) {
        wk->unk_022 = 7;
        wk->step = 0;
    }
}

void pshl27_00_0e();
void pshl27_00_0e(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    shell_char_move();
    if (temp_s0->frame->unk_13 != 0xF) {
        wk->unk_022 = 7;
        wk->step = 0;
    }
}

extern void (*pshl27_00_0f_tbl__554[])();
void pshl27_00_0f();
void pshl27_00_0f(PLW *wk) {
    pshl27_00_0f_tbl__554[wk->step]();
}

void pshl27_00_0f0(PLW *wk);
void pshl27_00_0f0(PLW *wk) {
    PLW *temp_a1;

    temp_a1 = wk->owner;
    wk->step += 1;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_a1->pos_fx_x;
    wk->vel_x = 0x10000;
    if (temp_a1->dir != 0) {
        wk->pos_x = wk->pos_x - 0x70;
    } else {
        wk->vel_x = -wk->vel_x;
        wk->pos_x = wk->pos_x + 0x70;
    }
    wk->timer = 0x30;
    pshl27_char_set(wk, 0x26);
}

void pshl27_00_0f1();
void pshl27_00_0f1(void *arg0) {
    s16 temp_v1;

    shell_char_move();
    M2C_FIELD(arg0, s32 *, 0x3C) = (s32) (M2C_FIELD(arg0, s32 *, 0x3C) + M2C_FIELD(arg0, s32 *, 0x90));
    temp_v1 = M2C_FIELD(arg0, s16 *, 0x1C) - 1;
    M2C_FIELD(arg0, s16 *, 0x1C) = temp_v1;
    if ((s16) temp_v1 == 0) {
        M2C_FIELD(arg0, s8 *, 7) = (s8) (M2C_FIELD(arg0, s8 *, 7) + 1);
        pshl27_char_set(arg0, 0x2E);
    }
}

void pshl27_00_0f2();
void pshl27_00_0f2(PLW *wk) {
    shell_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->unk_022 = 0;
        wk->step = 0;
    }
}

void pshl27_00_10();
void pshl27_00_10(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    shell_char_move();
    if (temp_s0->frame->unk_13 != 0x11) {
        wk->unk_022 = 7;
        wk->step = 0;
    }
}

void pshl27_00_11();
void pshl27_00_11(PLW *wk) {
    shell_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->unk_022 = 0;
        wk->step = 0;
    }
}

static s32 pet_walk_ck(PLW *wk) {
    PLW *own;
    s32 t;
    s16 lim;
    s16 d;

    own = wk->owner;
    t = wk->unk_022;
    lim = (t != 0) ? 0x20 : 0x30;
    if (own->dir != 0) {
        d = own->pos_x - wk->pos_x - 0x40;
    } else {
        d = own->pos_x - wk->pos_x + 0x40;
    }
    if (d < lim && -lim < d) {
        if ((s8) t != 0) {
            wk->unk_022 = 0;
            wk->step = 0;
            wk->vel_x = 0;
        }
        return 0;
    }
    if ((s8) t == 1) {
        if ((wk->vel_x < 0 && d > 0) || (wk->vel_x > 0 && d < 0)) {
            wk->vel_x = 0x18000;
            if (d < 0) {
                wk->vel_x = -wk->vel_x;
            }
            if ((wk->dir != 0 && wk->vel_x > 0) || (wk->dir == 0 && wk->vel_x < 0)) {
                pshl27_char_set(wk, 1);
            } else {
                pshl27_char_set(wk, 2);
            }
        }
        return 1;
    }
    wk->unk_022 = 1;
    wk->step = 0;
    wk->vel_x = 0x18000;
    if (d < 0) {
        wk->vel_x = -wk->vel_x;
    }
    if ((wk->dir != 0 && wk->vel_x > 0) || (wk->dir == 0 && wk->vel_x < 0)) {
        pshl27_char_set(wk, 1);
    } else {
        pshl27_char_set(wk, 2);
    }
    return 1;
}

static s32 pet_run_ck(s32 arg0) {
    s16 var_v0;
    void *temp_v1;

    temp_v1 = *(void **)(arg0 + 0x18);
    if (*(s8 *)((u8 *)temp_v1 + 0xA4) != 0) {
        var_v0 = *(s16 *)((u8 *)temp_v1 + 0x3E) - *(s16 *)(arg0 + 0x3E) - 0x40;
    } else {
        var_v0 = *(s16 *)((u8 *)temp_v1 + 0x3E) - *(s16 *)(arg0 + 0x3E) + 0x40;
    }

    if ((s16)var_v0 < 0x40 && (s16)var_v0 > -0x40) {
        return 0;
    } else {
        *(s8 *)(arg0 + 0x22) = 7;
        *(s8 *)(arg0 + 0x7) = 0;
        return 1;
    }

}

static s32 pet_turn_ck(PLW *arg0) {
    void *temp_a1 = M2C_FIELD(arg0, void **, 0x18);

    if (arg0->dir != M2C_FIELD(temp_a1, s8 *, 0xA4)) {

    arg0->dir = M2C_FIELD(temp_a1, s8 *, 0xA4);
    arg0->unk_022 = 2;
    arg0->step = 0;
    {
        u8 *temp_v1 = M2C_FIELD(M2C_FIELD(temp_a1, void **, 0xA0), void **, 0x14);
        shell_char_set((PLW *) arg0, temp_v1 + M2C_FIELD(temp_v1, s32 *, 8), 3);
    }
    return 1;
    }
    return 0;
}

static s32 pet_damage_ck(PLW *arg0) {
    PLW *temp_s0;

    temp_s0 = arg0->owner;
    if (pshl27_hit_ck(arg0) != 0) {
        arg0->unk_022 = 8;
        arg0->step = 0;
        arg0->hit_flag = HIT_NONE;
        ef_phit_set(arg0, 0, 0x10);
        return 1;
    }
    if (arg0->hit_flag == HIT_CLASH) {
        arg0->unk_022 = 8;
        arg0->routine_1 = 0;
        arg0->step = 0;
        arg0->hit_flag = HIT_NONE;
        ef_phit_set(arg0, 0, 0x10);
        CpSnd_cm_vo_Req(arg0, 0x16);
        return 1;
    }
    if ((u8)temp_s0->unk_190[2] != 0) {
        arg0->unk_022 = 8;
        arg0->step = 0;
        return 1;
    }
    return 0;
}


static s32 pet_iroiro_ck(s32 arg0) {
    u8 temp_a1;
    void *temp_a2;
    void *temp_a3;

    temp_a2 = M2C_FIELD(arg0, void **, 0x18);
    temp_a1 = M2C_FIELD(M2C_FIELD(temp_a2, void **, 0xB8), u8 *, 0x13);
    temp_a3 = M2C_FIELD(temp_a2, void **, 0x3B0);
    switch (temp_a1) {                              /* irregular */
    case 1:
        M2C_FIELD(arg0, s8 *, 0x22) = 2;
        M2C_FIELD(arg0, s8 *, 7) = 0;
        pshl27_char_set(arg0, 4);
        return 1;
    case 2:
        M2C_FIELD(arg0, s8 *, 0x22) = 2;
        M2C_FIELD(arg0, s8 *, 7) = 0;
        if (M2C_FIELD(temp_a3, s8 *, 1) == 0x15) {
            pshl27_char_set(arg0, 0x28);
        } else {
            pshl27_char_set(arg0, 5);
        }
        return 1;
    case 7:
        M2C_FIELD(arg0, s8 *, 0x22) = 2;
        M2C_FIELD(arg0, s8 *, 7) = 0;
        pshl27_char_set(arg0, 6);
        return 1;
    case 10:
        M2C_FIELD(arg0, s8 *, 0x22) = 0x11;
        M2C_FIELD(arg0, s8 *, 7) = 0;
        M2C_FIELD(arg0, s8 *, 0) = 1;
        M2C_FIELD(arg0, s8 *, 0x14C) = 0;
        M2C_FIELD(arg0, s8 *, 0x153) = 0;
        pshl27_char_set(arg0, 0x29);
        return 1;
    case 11:
        M2C_FIELD(arg0, s8 *, 0x22) = 0xA;
        M2C_FIELD(arg0, s8 *, 7) = 0;
        pshl27_char_set(arg0, 0x2A);
        return 1;
    case 12:
        if (M2C_FIELD(temp_a2, s16 *, 0x144) < 0) {
            M2C_FIELD(arg0, s8 *, 0x22) = 0xB;
            M2C_FIELD(arg0, s8 *, 7) = 0;
            pshl27_char_set(arg0, 0x2B);
            return 1;
        }
        return 0;
    case 13:
        M2C_FIELD(arg0, s8 *, 0x22) = 0xC;
        M2C_FIELD(arg0, s8 *, 7) = 0;
        pshl27_char_set(arg0, 0x27);
        return 1;
    case 14:
        M2C_FIELD(arg0, s8 *, 0x22) = 0xD;
        M2C_FIELD(arg0, s8 *, 7) = 0;
        pshl27_char_set(arg0, 0x2C);
        return 1;
    case 15:
        M2C_FIELD(arg0, s8 *, 0x22) = 0xE;
        M2C_FIELD(arg0, s8 *, 7) = 0;
        pshl27_char_set(arg0, 0x2D);
        return 1;
    case 16:
        M2C_FIELD(arg0, s8 *, 0x22) = 0xF;
        M2C_FIELD(arg0, s8 *, 7) = 0;
        return 1;
    case 17:
        M2C_FIELD(arg0, s8 *, 0x22) = 0x10;
        M2C_FIELD(arg0, s8 *, 7) = 0;
        pshl27_char_set(arg0, 0x2F);
        return 1;
    default:
        return 0;
    }
}

static s32 pet_hisyo_ck();
static s32 pet_hisyo_ck(PLW *arg0) {
    void *temp_a1;

    temp_a1 = arg0->owner;
    if (M2C_FIELD(M2C_FIELD(temp_a1, void **, 0xB8), u8 *, 0x13) == 3) {
        arg0->unk_022 = 3;
        arg0->step = 0;
        arg0->strength = (u8) M2C_FIELD(temp_a1, u8 *, 0x142);
        return 1;
    }
    return 0;
}

static s32 pet_kuretu_ck();
static s32 pet_kuretu_ck(PLW *arg0) {
    void *temp_a1;

    temp_a1 = arg0->owner;
    if (M2C_FIELD(M2C_FIELD(temp_a1, void **, 0xB8), u8 *, 0x13) == 4) {
        arg0->unk_022 = 4;
        arg0->step = 0;
        arg0->strength = (u8) M2C_FIELD(temp_a1, u8 *, 0x142);
        return 1;
    }
    return 0;
}

static s32 pet_sippu_ck();
static s32 pet_sippu_ck(PLW *arg0) {
    void *temp_a1;

    temp_a1 = arg0->owner;
    if (M2C_FIELD(M2C_FIELD(temp_a1, void **, 0xB8), u8 *, 0x13) == 5) {
        arg0->unk_022 = 5;
        arg0->step = 0;
        arg0->strength = (u8) M2C_FIELD(temp_a1, u8 *, 0x142);
        arg0->hit_flag = HIT_NONE;
        arg0->hitstop = 0;
        return 1;
    }
    return 0;
}

static s32 pet_sp_sinku_ck();
static s32 pet_sp_sinku_ck(void *arg0) {
    void *temp_a1;

    temp_a1 = M2C_FIELD(arg0, void **, 0x18);
    if (M2C_FIELD(M2C_FIELD(temp_a1, void **, 0xB8), u8 *, 0x13) == 6) {
        M2C_FIELD(arg0, s8 *, 0x22) = 6;
        M2C_FIELD(arg0, s8 *, 7) = 0;
        M2C_FIELD(arg0, u8 *, 0x142) = (u8) M2C_FIELD(temp_a1, u8 *, 0x142);
        return 1;
    }
    return 0;
}

static s32 pet_sp_hisyo_ck();
static s32 pet_sp_hisyo_ck(PLW *arg0) {
    void *temp_a1;

    temp_a1 = arg0->owner;
    if (M2C_FIELD(M2C_FIELD(temp_a1, void **, 0xB8), u8 *, 0x13) == 9) {
        arg0->unk_022 = 9;
        arg0->step = 0;
        arg0->strength = (u8) M2C_FIELD(temp_a1, u8 *, 0x142);
        return 1;
    }
    return 0;
}

extern struct { s16 x; s16 y; } hosei_tbl__734[];
static void pshl27_hosei(PLW *wk) {
    PLW *temp_v1;

    temp_v1 = wk->owner->opp;
    if (wk->dir == 0) {
        temp_v1->pos_x = wk->pos_x + hosei_tbl__734[temp_v1->char_id].x;
    } else {
        temp_v1->pos_x = wk->pos_x - hosei_tbl__734[temp_v1->char_id].x;
    }
    temp_v1->pos_y = wk->pos_y - hosei_tbl__734[temp_v1->char_id].y;
}

extern void (*pshl27_00_die_tbl__742[2])();
void pshl27_00_die();
void pshl27_00_die(PLW *wk) {
    pshl27_00_die_tbl__742[wk->routine_1]();
}

void pshl27_00_die0();
void pshl27_00_die0(PLW *wk) {
    PLW *temp_a1;
    PLW *temp_a2;

    temp_a1 = wk->owner;
    temp_a2 = temp_a1->opp;
    wk->routine_1 += 1;
    wk->disp_flags |= 0x20;
    if (wk->unk_14F[2] != 0) {
        temp_a2->shell_cnt -= 1;
        if (temp_a2->shell == wk) {
            temp_a2->shell = 0;
        }
    } else {
        temp_a1->shell_cnt -= 1;
        temp_a1->shell = 0;
    }
}

void pshl27_00_die1();
void pshl27_00_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->routine_1 = 0;
    }
    shell_char_move();
}

extern void (*pshl27_01_jmp_tbl__762[])();
void pshl27_01_move(PLW *wk);
void pshl27_01_move(PLW *wk) {
    s8 temp_a1;
    PLW *temp_a2;
    PLW *temp_v1;

    temp_v1 = wk->owner;
    temp_a1 = wk->char_id;
    temp_a2 = temp_v1->opp;
    if (temp_a1 != temp_v1->char_id) {
        Push_hitck(wk, temp_a1, temp_a2);
        return;
    }
    if ((u8) temp_a2->super_freeze == 0) {
        pshl27_01_jmp_tbl__762[wk->routine_0](wk, temp_a1, temp_a2);
    }
}

void pshl27_01_int(PLW *wk);
void pshl27_01_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;
    s32 tmp;
    s16 py;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = 0;
    wk->shl_kaesi_ok = 0;
    wk->shl_golf_ok = 0;
    wk->vital = 0;
    wk->unk_146 = wk->vital;
    wk->unk_14A[0] = 1;
    pshl_tbl_set((s32) wk, 0);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], wk->strength + 0x22);
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    wk->scale_z = 1.0f;
    wk->scale_y = 1.0f;
    wk->scale_x = 1.0f;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    tmp = fptosi(144.0f * wk->scale_y);
    py = wk->pos_y;
    wk->pos_y = py + tmp;
    wk->obj_prio = 2;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x40;
    wk->unk_0A8[0] = 0x40;
    *(u8 *)&wk->unk_0A8[3] = 0x80;
    *(u8 *)&wk->unk_0A8[2] = 0x80;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_INVSRCALPHA;
}

void pshl27_01_mov(PLW *wk);
void pshl27_01_mov(PLW *wk) {
    PLW *temp_a2;

    temp_a2 = wk->owner;
    if ((temp_a2->routine_0 == ROUTINE_0_MOVE) && (temp_a2->routine_1 == 0) && (temp_a2->routine_2 == 7) && (temp_a2->frm_02 < 0) && ((u8) temp_a2->unk_190[2] == 0)) {
        if (wk->timer == 0) {
            wk->work_status = WORK_STATUS_ACTIVE;
            wk->no_atk_flag = 0;
        }
        wk->timer += 0x800;
        *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_a2->pos_fx_x;
        if (temp_a2->dir != 0) {
            wk->pos_fx_x += aaSin(wk->timer) * 0x70;
            wk->pos_fx_y += fptosi((8.388608e6f * wk->scale_y) + (f32) (aaSin(0x2000 - wk->timer) * 0x30));
            return;
        }
        wk->pos_fx_x -= aaSin(wk->timer) * 0x70;
        wk->pos_fx_y += fptosi((8.388608e6f * wk->scale_y) + (f32) (aaSin(0x2000 - wk->timer) * 0x30));
        return;
    }
    wk->routine_0 += 1;
    wk->disp_on = 0;
}

void pshl27_01_die(PLW *wk) {
    wk->routine_0 += 1;
    wk->routine_1 = 0;
}

void pshl27_ers(PLW *wk) {
    Push_hitck();
}

static void pshl27_char_set(PLW *arg0, s32 arg1) {
    u8 *temp_v1;

    temp_v1 = arg0->owner->cd->anim;
    shell_char_set(arg0, temp_v1 + M2C_FIELD(temp_v1, s32 *, 8), arg1);
}

extern u8 pshl27_hit_sd_tbl__807[];
static s32 pshl27_hit_ck(PLW *wk) {
    PLW *opp;
    ATKBOX *box;
    u8 idx;

    opp = wk->owner->opp;
    idx = opp->frame->atk_idx;
    if (idx != 0) {
        box = &opp->atk_tbl[idx];
        if (hit_range_ck(wk, opp, &wk->hurt_tbl[0][*wk->hurt_idx], &box->box) == 1) {
            if (box->unk_0F != -1) {
                CpSnd_cm_vo_Req(wk, (s32) *((u8 *) pshl27_hit_sd_tbl__807 + box->unk_0F));
            }
            return 1;
        }
    }
    return 0;
}
