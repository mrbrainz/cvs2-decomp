#include "common.h"
#include "plw.h"
#include "m2c.h"
static void type03_pos_set_002AD060(PLW *wk, PLW *mk);
void type01_mov_002ACA00(void *arg0);
typedef struct { f32 a, b, c, d; } V4f;
typedef struct { f32 x, y, z; } V3f;
static void pshl1e_die();
extern void (*type00_jmp_tbl__58[])();
void type00_move_002AC650();
void type04_die();
void type01_die_002ACA90();
void type00_die_002AC890();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK Push_hitck();
void pshl1e_ers();

static void pshl1e_move();
void *pshl1e_set(void *arg0, s8 arg1, s8 arg2);
void *pshl1e_set(void *arg0, s8 arg1, s8 arg2) {
    void *temp_s0;
    void *temp_v0;

    temp_s0 = M2C_FIELD(arg0, void **, 0x18);
    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = pshl1e_move;
        M2C_FIELD(temp_v0, void **, 0x18) = temp_s0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(temp_s0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(temp_s0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, void **, 0x14) = arg0;
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg1;
        M2C_FIELD(temp_v0, s8 *, 0x21) = arg2;
        M2C_FIELD(temp_v0, u8 *, 0x142) = (u8) M2C_FIELD(temp_s0, u8 *, 0x142);
        M2C_FIELD(temp_v0, u8 *, 0x15C) = (u8) M2C_FIELD(temp_s0, u8 *, 0x15C);
        M2C_FIELD(temp_v0, s8 *, 0xAF) = (s8) M2C_FIELD(temp_s0, s8 *, 0xAF);
        M2C_FIELD(temp_v0, s16 *, 0x15A) = (s16) M2C_FIELD(temp_s0, s16 *, 0x15A);
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x24) = 2;
        M2C_FIELD(temp_v0, s8 *, 0x8B) = -1;
        M2C_FIELD(temp_s0, u8 *, 0x1D6) += 1;
    }
    M2C_FIELD(temp_s0, void **, 0x3AC) = temp_v0;
    return temp_v0;
}

static void pshl1e_move();
void pshl1e_set2(void *arg0, s8 arg1, s8 arg2);
void pshl1e_set2(void *arg0, s8 arg1, s8 arg2) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = pshl1e_move;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, void **, 0x14) = arg0;
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg1;
        M2C_FIELD(temp_v0, s8 *, 0x21) = arg2;
        M2C_FIELD(temp_v0, u8 *, 0x142) = (u8) M2C_FIELD(arg0, u8 *, 0x142);
        M2C_FIELD(temp_v0, u8 *, 0x15C) = (u8) M2C_FIELD(arg0, u8 *, 0x15C);
        M2C_FIELD(temp_v0, s8 *, 0xAF) = (s8) M2C_FIELD(arg0, s8 *, 0xAF);
        M2C_FIELD(temp_v0, s16 *, 0x15A) = (s16) M2C_FIELD(arg0, s16 *, 0x15A);
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x24) = 2;
        M2C_FIELD(temp_v0, s8 *, 0x8B) = -1;
        M2C_FIELD(arg0, u8 *, 0x1D6) += 1;
    }
    M2C_FIELD(arg0, void **, 0x3AC) = temp_v0;
}

extern void (*pshl1e_jmp_tbl__50[])();
static void pshl1e_move();
static void pshl1e_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl1e_jmp_tbl__50[wk->unk_020]();
}

void type00_move_002AC650(PLW *wk) {
    type00_jmp_tbl__58[wk->routine_0]();
}

void type00_mov_002AC7A0(PLW *wk);
void type00_int_002AC670(PLW *wk);
void type00_int_002AC670(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_s1;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    temp_s1 = wk->link;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = 0;
    wk->shl_kaesi_ok = 0;
    wk->shl_golf_ok = 0;
    wk->unk_146 = 0;
    wk->vital = 0;
    pshl_tbl_set((s32) wk, 0);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], (s32) wk->strength);
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s1->pos_fx_x;
    wk->disp_on = 1;
    wk->hit_flag = HIT_NONE;
    wk->vital = 0xFF;
    wk->unk_146 = 0xFF;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
    type00_mov_002AC7A0(wk);
}

void type00_mov_002AC7A0(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_s1;

    temp_s0 = wk->link;
    temp_s1 = wk->owner;
    if (pshl_hit_stop_ck() == 0) {
        shell_char_move(wk);
        *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
        wk->pos_fx_x += temp_s0->vel_x;
        wk->pos_fx_y += temp_s0->vel_y;
        if ((temp_s0->routine_0 >= 2) || (temp_s0->routine_1 != 1)) {
            wk->routine_0 += 1;
            wk->disp_on = 0;
            wk->work_status = WORK_STATUS_HIT;
        }
        if (temp_s1->ground_y >= wk->pos_y) {
            wk->routine_0 += 1;
            wk->work_status = WORK_STATUS_HIT;
        }
    }
}

void type00_die_002AC890(PLW *wk) {
    pshl1e_die(wk);
}

extern void (*type01_jmp_tbl__83[])();
void type01_move_002AC8A0();
void type01_move_002AC8A0(PLW *wk) {
    type01_jmp_tbl__83[wk->routine_0]();
}

void type01_int_002AC8C0(PLW *wk);
void type01_int_002AC8C0(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_s1;
    u8 *temp_a0;
    u8 *temp_a1;

    temp_s0 = wk->owner;
    temp_s1 = wk->link;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = 0;
    wk->shl_kaesi_ok = 0;
    wk->shl_golf_ok = 0;
    wk->unk_146 = 0;
    wk->vital = 0;
    pshl_tbl_set((s32) wk, 0);
    temp_a0 = temp_s0->cd->anim;
    temp_a1 = &temp_a0[M2C_FIELD(temp_a0, s32 *, 8)];
    if ((u8) wk->unk_021 == 0) {
        shell_char_set(wk, temp_a1, 0xA);
    } else {
        shell_char_set(wk, temp_a1, 0xB);
    }
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s1->pos_fx_x;
    wk->disp_on = 1;
    wk->hit_flag = HIT_NONE;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
    type01_mov_002ACA00(wk);
}

void type01_mov_002ACA00(void *arg0) {
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 0x14);
    if (pshl_hit_stop_ck() == 0) {
        if (M2C_FIELD(temp_s0, s8 *, 5) != 3) {
            M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
            M2C_FIELD(arg0, s8 *, 2) = 0;
            M2C_FIELD(arg0, s8 *, 0) = 2;
        } else {
            shell_char_move(arg0);
        }
        { struct vec3 { f32 x, y, z; }; *(struct vec3 *)((char *)arg0 + 0x3C) = *(struct vec3 *)((char *)temp_s0 + 0x3C); }
    }
}

void type01_die_002ACA90(PLW *wk) {
    pshl1e_die(wk);
}

extern void (*type02_jmp_tbl__109[])();
void type02_move_002ACAA0();
void type02_move_002ACAA0(PLW *wk) {
    type02_jmp_tbl__109[wk->routine_0]();
}

void type02_int_002ACAC0(PLW *wk);
void type02_mov_002ACC00(PLW *wk);
void type02_int_002ACAC0(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_s1;
    s16 temp_v0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    temp_s1 = wk->link;
    wk->routine_0 += 1;
    wk->routine_1 = 0;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    wk->unk_154[0] = 0;
    wk->shl_kaesi_ok = 0;
    wk->shl_golf_ok = 0;
    temp_v0 = wk->strength + 2;
    wk->unk_146 = temp_v0;
    wk->vital = temp_v0;
    pshl_tbl_set((s32) wk, (wk->strength + 3) & 0xFF);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], wk->strength + 4);
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s1->pos_fx_x;
    wk->disp_on = 1;
    wk->hit_flag = HIT_NONE;
    wk->hitstop = 0;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
    type02_mov_002ACC00(wk);
}

void type02_mov_002ACC00(PLW *wk) {
    PLW *temp_s0;
    s8 temp_v1;
    s32 temp_v1_2;

    temp_s0 = wk->link;
    if (wk->unk_022 == 0) {
        if (wk->hitstop == 0) {
            if ((wk->hitstop2 != 0) || (wk->hit_flag == HIT_PARRIED)) {
                goto block_5;
            }
        } else {
block_5:
            temp_s0->unk_08F = 4;
            wk->unk_022 = 1;
        }
    }
    if (pshl_hit_stop_ck(wk) == 0) {
        if (temp_s0->routine_1 != 5) {
            wk->routine_0 += 1;
            wk->disp_on = 0;
            wk->work_status = WORK_STATUS_HIT;
            wk->hitstop = 0;
            return;
        }
        *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
        if ((s32)*(u8 *)&temp_s0->unk_08F <= 0) {
            wk->pos_fx_x += temp_s0->vel_x;
        }
        if (wk->routine_1 != 0) {
            temp_v1 = wk->routine_2;
            if (temp_v1 == 0) {
                wk->routine_2 = temp_v1 + 1;
                *(u8 *)&wk->unk_08F = 2;
                shell_char_move(wk);
                wk->hitstop = 0;
                wk->hit_flag = HIT_NONE;
                wk->unk_022 = 0;
            } else {
                temp_v1_2 = *(volatile u8 *)&wk->unk_08F - 1;
                *(u8 *)&wk->unk_08F = temp_v1_2;
                if ((u8)temp_v1_2 == 0) {
                    wk->work_status = WORK_STATUS_ACTIVE;
                    wk->routine_0 = ROUTINE_0_MOVE;
                    wk->routine_1 = 0;
                    wk->routine_2 = 0;
                    wk->step = 0;
                    pshl_tbl_set((s32) wk, (wk->strength + 3) & 0xFF);
                }
            }
            return;
        }
        shell_char_move(wk);
    }
}

void type02_die_002ACD80(PLW *wk);
void type02_die_002ACD80(PLW *wk) {
    PLW *temp_a1;
    PLW *temp_v0;
    s8 temp_v1;
    u8 *temp_v1_2;

    temp_v0 = wk->link;
    temp_a1 = wk->owner;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_v0->pos_fx_x;
    temp_v1 = wk->routine_1;
    if (temp_v1 == 0) {
        if (wk->hit_flag != HIT_NONE) {
            wk->routine_1 = temp_v1 + 1;
            temp_v1_2 = temp_a1->cd->anim;
            shell_char_set(wk, &temp_v1_2[M2C_FIELD(temp_v1_2, s32 *, 8)], wk->strength + 7);
            return;
        }
        pshl1e_die(wk);
        return;
    }
    shell_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pshl1e_die(wk);
    }
}

extern void (*type03_jmp_tbl__154[])();
void type03_move_002ACE30();
void type03_move_002ACE30(PLW *wk) {
    type03_jmp_tbl__154[wk->routine_0]();
}

void type03_mov_002ACFA0();
void type03_int_002ACE50(PLW *wk);
void type03_int_002ACE50(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_a0;
    u8 *temp_a1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->routine_1 = 0;
    M2C_FIELD(temp_s0, PLW **, 0x3D4) = wk;
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = -1;
    wk->shl_kaesi_ok = 0;
    wk->shl_golf_ok = 0;
    wk->unk_146 = 0;
    wk->vital = 0;
    pshl_tbl_set((s32) wk, 0);
    temp_a0 = temp_s0->cd->anim;
    temp_a1 = &temp_a0[M2C_FIELD(temp_a0, s32 *, 8)];
    if ((u8) wk->unk_021 != 0) {
        shell_char_set(wk, temp_a1, 0xF);
    } else {
        shell_char_set(wk, temp_a1, wk->strength + 0xC);
    }
    wk->disp_flags = temp_s0->disp_flags;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s0 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    type03_pos_set_002AD060(wk, temp_s0);
    wk->disp_on = 1;
    wk->hit_flag = HIT_NONE;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
    wk->timer = 9;
    type03_mov_002ACFA0(wk);
}

void type03_mov_002ACFA0(PLW *wk) {
    PLW *temp_a1;
    s16 temp_v1;

    temp_a1 = wk->owner;
    if (temp_a1->hitstop2 == 0) {
        if (((u8) temp_a1->unk_190[2] != 0) || (temp_v1 = wk->timer - 1, wk->timer = temp_v1, ((s16) temp_v1 == 0))) {
            wk->routine_0 += 1;
            wk->routine_1 = 0;
            wk->disp_on = 0;
            return;
        }
        type03_pos_set_002AD060(wk, temp_a1);
        shell_char_move(wk);
    }
}

void type03_die_002AD020();
void type03_die_002AD020(PLW *wk) {
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_a1_3AC;
    struct { s8 p[0x3d4]; s32 v; } *fa_temp_a1_3D4;
    PLW *temp_a1;

    temp_a1 = wk->owner;

    fa_temp_a1_3D4 = (void *)temp_a1;

    fa_temp_a1_3AC = (void *)temp_a1;
    wk->routine_0 += 1;
    if (temp_a1->shell == wk) {
        fa_temp_a1_3AC->v = 0;
    }
    fa_temp_a1_3D4->v = 0;
    temp_a1->shell_cnt -= 1;
}

static void type03_pos_set_002AD060(PLW *wk, PLW *mk) {
    s32 base;

    if (wk->dir == 1) {
        base = mk->pos_x;
        wk->pos_x = base + (s32)(80.0f * mk->scale_x);
    } else {
        base = mk->pos_x;
        wk->pos_x = base - (s32)(80.0f * mk->scale_x);
    }
    base = mk->pos_y;
    wk->pos_y = base + (s32)(52.0f * mk->scale_y);
}

extern void (*type04_jmp_tbl__189[])();
void type04_move_002AD110();
void type04_move_002AD110(PLW *wk) {
    type04_jmp_tbl__189[wk->routine_0]();
}

void type04_mov_002AD270(PLW *wk);
void type04_int_002AD130(PLW *wk);
void type04_int_002AD130(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_s1;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    temp_s1 = wk->link;
    wk->routine_0 += 1;
    wk->disp_on = 1;
    wk->unk_022 = 0;
    wk->hit_flag = HIT_NONE;
    wk->hitstop = 0;
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = 0;
    wk->shl_kaesi_ok = 0;
    wk->shl_golf_ok = 0;
    wk->vital = (wk->strength == 2) ? 6 : 2;
    wk->unk_146 = (s16) wk->vital;
    pshl_tbl_set((s32) wk, (s32) wk->strength);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], 0);
    wk->disp_flags = temp_s0->disp_flags;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s1->pos_fx_x;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
    type04_mov_002AD270(wk);
}

void type04_mov_002AD270(PLW *wk) {
    PLW *temp_s0;
    s8 temp_v0;
    u8 temp_v0_2;

    temp_s0 = wk->link;
    if (wk->unk_022 == 0) {
        if (wk->hitstop == 0) {
            if ((wk->hitstop2 != 0) || (wk->hit_flag == HIT_PARRIED)) {
                goto block_5;
            }
        } else {
block_5:
            temp_s0->unk_08F = 4;
            wk->unk_022 = 1;
        }
    }
    if (pshl_hit_stop_ck(wk) == 0) {
        if ((temp_s0->routine_0 >= 2) || (temp_s0->routine_1 != 0xB)) {
            wk->routine_0 += 1;
            wk->disp_on = 0;
            wk->work_status = WORK_STATUS_HIT;
            return;
        }
        *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
        if ((s32) (u8) temp_s0->unk_08F <= 0) {
            wk->pos_fx_x += temp_s0->vel_x;
            wk->pos_fx_y += temp_s0->vel_y;
        }
        if (wk->routine_1 != 0) {
            temp_v0 = wk->routine_2;
            if (temp_v0 == 0) {
                wk->routine_2 = temp_v0 + 1;
                wk->unk_08F = 2;
                wk->hitstop = 0;
                wk->hit_flag = HIT_NONE;
                wk->unk_022 = 0;
            } else {
                temp_v0_2 = M2C_FIELD(wk, u8 *, 0x8F); temp_v0_2 -= 1; wk->unk_08F = temp_v0_2;
                if (!(temp_v0_2 & 0xFF)) {
                    wk->work_status = WORK_STATUS_ACTIVE;
                    wk->routine_0 = ROUTINE_0_MOVE;
                    wk->routine_1 = 0;
                    wk->routine_2 = 0;
                    wk->step = 0;
                    pshl_tbl_set((s32) wk, (s32) wk->strength);
                }
            }
        }
        shell_char_move(wk);
    }
}

void type04_die(PLW *wk) {
    pshl1e_die(wk);
}

static void pshl1e_die(PLW *wk) {
    PLW *temp_a1;

    temp_a1 = wk->owner;
    temp_a1->shell_cnt -= 1;
    wk->routine_0 += 1;
    wk->disp_on = 0;
}

void pshl1e_ers(PLW *wk) {
    wk->disp_on = 0;
    Push_hitck();
}
