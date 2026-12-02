#include "common.h"
#include "plw.h"
#include "m2c.h"
static void pshl22_init_comn(void *arg0, void *arg1);
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK Push_hitck();
void pshl22_00_ers();

extern u8 pshl22_set_tbl__38[];
s32 pshl22_set();
s32 pshl22_set(PLW *arg0, s32 arg1) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s32 *, 0x10) = (s32) (((s32 *)pshl22_set_tbl__38)[(arg1 & 0xFF)]);
        M2C_FIELD(temp_v0, PLW **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) arg0->char_id;
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) arg0->slot;
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x20) = (s8) arg1;
        M2C_FIELD(temp_v0, u8 *, 0x142) = (u8) arg0->strength;
        M2C_FIELD(temp_v0, s8 *, 0xAF) = (s8) arg0->side;
        M2C_FIELD(temp_v0, u8 *, 0x15C) = (u8) arg0->ratio;
        M2C_FIELD(temp_v0, s16 *, 0x15A) = (s16) arg0->oricom_timer;
        M2C_FIELD(temp_v0, s8 *, 0x24) = 2;
        M2C_FIELD(temp_v0, s8 *, 0x8B) = (s8) (arg0->sort_prio - 1);
    }
    M2C_FIELD(arg0, void **, 0x3AC) = temp_v0;
    return (s32) temp_v0;
}

extern void (*pshl22_00_jmp_tbl__45[])();
void pshl22_00_move();
void pshl22_00_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl22_00_jmp_tbl__45[wk->routine_0]();
}

static void pshl22_char_set();
extern u32 pshl22_00_spd_tbl[];
extern s16 pshl2200_time_tbl__53[4];
void pshl22_00_int(PLW *wk);
void pshl22_00_int(PLW *wk) {
    PLW *temp_s0;
    s32 temp_s2;
    s32 temp_s2_2;
    s32 var_a1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->routine_1 = 0;
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = 1;
    wk->shl_kaesi_ok = 1;
    wk->shl_golf_ok = 1;
    M2C_FIELD(wk, s16 *, 0x146) = 0;
    wk->vital = 0;
    pshl_tbl_set((s32) wk, 0);
    switch (wk->unk_020) {
    case 0:
    case 7:
        if (temp_s0->strength != 2) {
            var_a1 = wk->strength;
            break;
        }
        var_a1 = 9;
        break;
    case 8:
        var_a1 = wk->strength + 0xB;
        break;
    case 9:
        var_a1 = wk->strength + 0xB;
        break;
    default:
        var_a1 = 0;
        break;
    }
    pshl22_char_set(wk, var_a1);
    wk->vel_x = pshl22_00_spd_tbl[wk->strength];
    wk->timer = pshl2200_time_tbl__53[wk->strength];
    wk->dir = temp_s0->dir;
    if (wk->dir == 0) {
        temp_s2 = temp_s0->pos_x;
        wk->pos_x = temp_s2 - (s32)(64.0f * temp_s0->scale_x);
    } else {
        temp_s2_2 = temp_s0->pos_x;
        wk->pos_x = temp_s2_2 + (s32)(64.0f * temp_s0->scale_x);
    }
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
    pshl22_init_comn(wk, temp_s0);
    pls22_set2(wk, 0);
    pls22_set2(wk, 2);
}

M2C_UNK shell_char_move();
void pshl22_00_mov();
void pshl22_00_mov(PLW *wk) {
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
        wk->pos_fx_x += wk->vel_x;
    }
}

extern void (*pshl22_01_jmp_tbl__81[])();
void pshl22_01_move();
void pshl22_01_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl22_01_jmp_tbl__81[wk->routine_0]();
}

extern s32 fptosi(f32 x);
void pshl22_01_int(PLW *wk);
void pshl22_01_int(PLW *wk) {
    PLW *temp_s0;
    s32 temp_s2;
    s32 temp_s2_2;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->routine_1 = 0;
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = 0;
    wk->shl_kaesi_ok = 0;
    wk->shl_golf_ok = 0;
    wk->unk_146 = 0;
    wk->vital = 0;
    pshl_tbl_set((s32) wk, (wk->strength + 1) & 0xFF);
    pshl22_char_set(wk, wk->strength + 3);
    wk->vel_x = 0;
    wk->dir = temp_s0->dir;
    if (wk->dir == 0) {
        temp_s2 = temp_s0->pos_x;
        wk->pos_x = temp_s2 - fptosi(80.0f * temp_s0->scale_x);
    } else {
        temp_s2_2 = temp_s0->pos_x;
        wk->pos_x = temp_s2_2 + fptosi(80.0f * temp_s0->scale_x);
    }
    wk->timer = 0x14;
    pshl22_init_comn(wk, temp_s0);
    pls22_set2(wk, 0);
    pls22_set2(wk, 2);
}

M2C_UNK shell_char_move();
void pshl22_01_mov();
void pshl22_01_mov(PLW *wk) {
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
    }
}

extern void (*pshl22_02_jmp_tbl__107[])();
void pshl22_02_move();
void pshl22_02_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl22_02_jmp_tbl__107[wk->routine_0]();
}

extern u32 pshl22_01_spd_tbl[];

void pshl22_02_int(PLW *wk) {
    PLW *temp_s0;
    s32 temp_s2;
    s32 temp_s2_2;
    s16 temp_v0;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->routine_1 = 0;
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = 0;
    wk->shl_kaesi_ok = 0;
    wk->shl_golf_ok = 0;
    temp_v0 = temp_s0->strength + 2;
    wk->unk_146 = temp_v0;
    wk->vital = temp_v0;
    pshl_tbl_set((s32) wk, (wk->strength + 4) & 0xFF);
    pshl22_char_set(wk, wk->strength + 6);
    wk->vel_x = pshl22_01_spd_tbl[wk->strength];
    wk->dir = temp_s0->dir;
    if (temp_s0->dir == 0) {
        temp_s2 = temp_s0->pos_x;
        wk->pos_x = temp_s2 - fptosi(96.0f * temp_s0->scale_x);
    } else {
        temp_s2_2 = temp_s0->pos_x;
        wk->pos_x = temp_s2_2 + fptosi(96.0f * temp_s0->scale_x);
    }
    wk->timer = 0x3C;
    pshl22_init_comn(wk, temp_s0);
    pls22_set2(wk, 1);
    return;
}


s32 pshl_hit_stop_ck();
M2C_UNK shell_char_move();
void pshl22_02_mov(PLW *wk);
void pshl22_02_mov(PLW *wk) {
    s16 temp_v1_3;
    s8 temp_v1;
    s32 temp_v1_2;

    if (pshl_hit_stop_ck() == 0) {
        if (wk->routine_1 != 0) {
            temp_v1 = wk->routine_2;
            if (temp_v1 == 0) {
                wk->routine_2 = temp_v1 + 1;
                *(u8 *) &wk->unk_08F = 3;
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

extern void (*pshl22_03_jmp_tbl__140[])();
void pshl22_03_move();
void pshl22_03_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl22_03_jmp_tbl__140[wk->routine_0]();
}

typedef struct { f32 x, y, z; } V3f;
void pshl22_03_int(PLW *wk);
void pshl22_03_int(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->routine_1 = 0;
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = 0;
    wk->shl_kaesi_ok = 0;
    wk->shl_golf_ok = 0;
    wk->unk_146 = 0xB;
    wk->vital = 0xB;
    pshl_tbl_set((s32) wk, 7);
    wk->dir = temp_s0->dir;
    *(V3f *)((u8 *)wk + 0x3C) = *(V3f *)((u8 *)temp_s0 + 0x3C);
    wk->pos_x += (s16) (temp_s0->dir == 0 ? -1 : 1);
    wk->vel_x = 0;
    wk->timer = 0x3C;
    pshl22_init_comn(wk, temp_s0);
    wk->obj_prio = temp_s0->obj_prio;
    wk->sort_prio = temp_s0->sort_prio;
    pshl22_char_set(wk, 0xE);
    pls22_set2(wk, 5);
    pls22_set2(wk, 6);
}

void pshl22_03_mov(PLW *wk);
void pshl22_03_mov(PLW *wk) {
    PLW *temp_s1;
    s16 temp_v1_3;
    s8 temp_v1;
    s32 temp_v1_2;

    temp_s1 = wk->owner;
    if (pshl_hit_stop_ck() == 0) {
        if ((u8) temp_s1->unk_190[2] != 0) {
            wk->routine_0 += 1;
            wk->routine_1 = 0;
            wk->routine_2 = 0;
            wk->step = 0;
            return;
        }
        if (wk->routine_1 != 0) {
            temp_v1 = wk->routine_2;
            if (temp_v1 == 0) {
                wk->routine_2 = temp_v1 + 1;
                (*(&wk->unk_08F + (0))) = 4;
                shell_char_move(wk);
            } else {
                temp_v1_2 = *(u8 *)&wk->unk_08F - 1;
                *(u8 *)&wk->unk_08F = temp_v1_2;
                if ((u8)temp_v1_2 == 0) {
                    wk->work_status = WORK_STATUS_ACTIVE;
                    wk->routine_0 = ROUTINE_0_MOVE;
                    wk->routine_1 = 0;
                    wk->routine_2 = 0;
                    wk->step = 0;
                    pshl_tbl_set((s32) wk, 7);
                }
            }
            return;
        } else {
            if (screen_lr_ck(wk) == 0) {
                wk->disp_on = 0;
                wk->routine_0 += 1;
                wk->routine_1 = 0;
                wk->routine_2 = 0;
                wk->step = 0;
                goto block_13;
            }
            temp_v1_3 = wk->timer;
            wk->timer = temp_v1_3 - 1;
            if (temp_v1_3 <= 0) {
                wk->routine_0 += 1;
                wk->routine_1 = 0;
                wk->routine_2 = 0;
                wk->step = 0;
block_13:;
            }
            shell_char_move(wk);
        }
    }
}

extern void (*pshl22_00_die_tbl__175[2])();
void pshl22_00_die();
void pshl22_00_die(PLW *wk) {
    if (pshl_hit_stop_ck() == 0) {
        pshl22_00_die_tbl__175[wk->routine_1](wk);
    }
}

void pshl22_00_die0(PLW *wk);
void pshl22_00_die0(PLW *wk) {
    PLW *temp_v1;
    PLW *temp_a1;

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
    pshl22_char_set(wk, 10);
}

void pshl22_00_die1();
void pshl22_00_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->routine_1 = 0;
    }
    shell_char_move();
}

void pshl22_00_ers(PLW *wk) {
    Push_hitck();
}

static void pshl22_char_set(PLW *arg0, s32 arg1) {
    u8 *temp_v1;

    temp_v1 = arg0->owner->cd->anim;
    shell_char_set(arg0, temp_v1 + M2C_FIELD(temp_v1, s32 *, 8), arg1);
}

static void pshl22_init_comn(void *arg0, void *arg1) {
    struct { s8 p[0x26]; s8 v; } *fa_arg0_26;
    struct { s8 p[0x27]; s8 v; } *fa_arg0_27;
    struct { s8 p[0x28]; s32 v; } *fa_arg0_28;
    struct { s8 p[0x42]; s16 v; } *fa_arg0_42;
    struct { s8 p[0x48]; f32 v; } *fa_arg0_48;
    struct { s8 p[0x4c]; s64 v; } *fa_arg0_4C;
    struct { s8 p[0x60]; s32 v; } *fa_arg0_60;
    struct { s8 p[0x64]; s32 v; } *fa_arg0_64;
    struct { s8 p[0x68]; s32 v; } *fa_arg0_68;
    struct { s8 p[0x6c]; s32 v; } *fa_arg0_6C;
    struct { s8 p[0x90]; s32 v; } *fa_arg0_90;
    struct { s8 p[0x94]; s32 v; } *fa_arg0_94;
    struct { s8 p[0xa5]; s8 v; } *fa_arg0_A5;
    struct { s8 p[0xa6]; s16 v; } *fa_arg0_A6;
    struct { s8 p[0xa8]; s8 v; } *fa_arg0_A8;
    struct { s8 p[0xa9]; s8 v; } *fa_arg0_A9;
    struct { s8 p[0xaa]; s8 v; } *fa_arg0_AA;
    struct { s8 p[0xab]; s8 v; } *fa_arg0_AB;
    struct { s8 p[0x2]; s8 v; } *fa_arg0_2;
    fa_arg0_2 = (void *)arg0;
    fa_arg0_AB = (void *)arg0;
    fa_arg0_AA = (void *)arg0;
    fa_arg0_A9 = (void *)arg0;
    fa_arg0_A8 = (void *)arg0;
    fa_arg0_A6 = (void *)arg0;
    fa_arg0_A5 = (void *)arg0;
    fa_arg0_94 = (void *)arg0;
    fa_arg0_90 = (void *)arg0;
    fa_arg0_6C = (void *)arg0;
    fa_arg0_68 = (void *)arg0;
    fa_arg0_64 = (void *)arg0;
    fa_arg0_60 = (void *)arg0;
    fa_arg0_4C = (void *)arg0;
    fa_arg0_48 = (void *)arg0;
    fa_arg0_42 = (void *)arg0;
    fa_arg0_28 = (void *)arg0;
    fa_arg0_27 = (void *)arg0;
    fa_arg0_26 = (void *)arg0;
    fa_arg0_42->v = (s16) M2C_FIELD(arg1, s16 *, 0x42);
    fa_arg0_94->v = 0;
    if (M2C_FIELD(arg0, s8 *, 0xA4) == 0) {
        fa_arg0_90->v = (s32) -fa_arg0_90->v;
    }
    fa_arg0_2->v = 1;
    fa_arg0_28->v = 0;
    fa_arg0_6C->v = 0x3F800000;
    fa_arg0_68->v = 0x3F800000;
    fa_arg0_64->v = 0x3F800000;
    fa_arg0_60->v = 0x3F800000;
    { struct vec3 { f32 x, y, z; }; *(struct vec3 *)((char *)arg0 + 0x48) = *(struct vec3 *)((char *)arg1 + 0x48); }
    fa_arg0_A9->v = 0x10;
    fa_arg0_A8->v = 0x10;
    fa_arg0_AB->v = 0x20;
    fa_arg0_AA->v = 0x20;
    fa_arg0_A5->v = 1;
    fa_arg0_A6->v = (s16) M2C_FIELD(arg1, s16 *, 0xA6);
    fa_arg0_26->v = 4;
    fa_arg0_27->v = 1;
}
