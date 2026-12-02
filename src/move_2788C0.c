#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef struct { f32 a, b, c, d; } V4f;
typedef struct { f32 x, y, z; } V3f;
extern void (*eff_move_tbl__57[])();
void pl0e_eff_move();
void pl0e_eff_die();
s32 Push_work();
void pl0e_eff_erase();

void pl0e_eff_main(PLW *wk);
s32 pl0e_eff_set();
s32 pl0e_eff_set(PLW *arg0, s32 arg1, s32 arg2) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))pl0e_eff_main;
        temp_v0->owner = arg0;
        temp_v0->char_id = (s8) arg0->char_id;
        temp_v0->pl_slot = (s8) arg0->slot;
        temp_v0->is_square = 0;
        temp_v0->unk_020 = (s8) arg1;
        temp_v0->unk_021 = (s8) arg2;
        temp_v0->side = (s8) arg0->side;
        temp_v0->work_status = 1;
    }
    return (s32) temp_v0;
}

extern void (*eff_jmp_tbl__44_00392E60[])();
void pl0e_eff_main(PLW *wk) {
    s8 temp_a1;
    void *temp_a2;
    void *temp_a3;

    temp_a2 = M2C_FIELD(wk, void **, 0x18);
    temp_a1 = wk->char_id;
    temp_a3 = M2C_FIELD(temp_a2, void **, 0x3B0);
    if (temp_a1 != M2C_FIELD(temp_a2, s8 *, 1)) {
        Push_work(wk);
        return;
    }
    wk->disp_flags = (s32) M2C_FIELD(temp_a2, s32 *, 0x28);
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_a2 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_a2 + 0x48);
    if (M2C_FIELD(temp_a3, u8 *, 0x1A4) == 0) {
        eff_jmp_tbl__44_00392E60[wk->routine_0](wk);
    }
}

void pl0e_eff_init();
void pl0e_eff_init(PLW *wk) {
    PLW *temp_a2;

    wk->routine_0 += 1;
    temp_a2 = wk->owner;
    wk->cd = temp_a2->cd;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_a2->disp_prio;
    wk->dir = 0;
    wk->disp_on = 1;
    wk->blend_src = 4;
    wk->blend_dst = 1;
    pl0e_eff_move();
}

void pl0e_eff_move(PLW *wk) {
    eff_move_tbl__57[wk->unk_020]();
}

extern void (*type_0000_jp__62[])();
void type_0000_00278A60(PLW *wk);
void type_0000_00278A60(PLW *wk) {
    PLW *temp_a1;

    temp_a1 = wk->owner;
    wk->obj_prio = temp_a1->obj_prio;
    wk->sort_prio = temp_a1->sort_prio + 1;
    type_0000_jp__62[wk->step](wk);
}

s32 fptosi(f32);
extern s32 pos_00_tbl[];
static void pos_set_00(PLW *wk);
static void pos_set_00(PLW *wk) {
    struct vec3 { f32 x, y, z; };
    PLW *temp_s0;
    s32 temp_a0;
    s32 var_s1;
    s32 *p;

    temp_s0 = wk->owner;
    p = (s32 *)((u8 *)wk + 0xC0);
    var_s1 = fptosi(wk->scale_x * (f32)pos_00_tbl[wk->unk_020]);
    *(struct vec3 *)((u8 *)wk + 0x3C) = *(struct vec3 *)((u8 *)temp_s0 + 0x3C);
    wk->pos_fx_y += fptosi(327680.0f * wk->scale_y);
    if (temp_s0->dir != 0) {
        var_s1 = -var_s1;
    }
    wk->pos_fx_x += var_s1;
    p[1] = var_s1;
    if (*(u8 *)&wk->unk_021 != 0) {
        wk->dir ^= 1;
        temp_a0 = temp_s0->opp->pos_fx_x;
        wk->pos_fx_x = temp_a0 + (temp_a0 - wk->pos_fx_x);
    }
}

void move_0000();
void move_0000(PLW *wk) {
    PLW *temp_s1;
    u8 *temp_v1;

    temp_s1 = wk->owner;
    wk->step += 1;
    temp_v1 = temp_s1->cd->anim;
    M2C_FIELD(wk, u8 **, 0xC0) = &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)];
    ef_char_set(wk, M2C_FIELD(wk, u8 **, 0xC0), 5);
    wk->dir = temp_s1->dir ^ 1;
    pos_set_00(wk);
}

void move_0001(PLW *wk);
void move_0001(PLW *wk) {
    PLW *temp_a3;
    s16 temp_a2;
    s16 temp_s1;
    s32 *p;

    temp_a3 = wk->owner;
    p = (s32 *)((u8 *)wk + 0xC0);
    wk->dir = temp_a3->dir ^ 1;
    if ((u8) wk->unk_021 == 0) {
        if ((u8) temp_a3->unk_190[2] != 0) {
            wk->step += 1;
            return;
        }
        if ((temp_a3->routine_2 != 8) || ((u16) temp_a3->sp_id != SP_MOR_VALKYRIE_TURN)) {
            wk->step += 1;
            return;
        }
    }
    if (temp_a3->unk_022 != 0) {
        wk->step += 1;
        return;
    }
    wk->pos_fx_x = temp_a3->pos_fx_x + p[1];
    if ((u8) wk->unk_021 != 0) {
        temp_a2 = temp_a3->opp->pos_x;
        wk->pos_x = temp_a2 + (s16)(temp_a2 - wk->pos_x);
        temp_s1 = temp_a3->pos_y;
        wk->pos_y = temp_s1 + (s32)(5.0f * wk->scale_x);
    }
}

void move_0002();
void move_0002(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        return;
    }
    ef_char_move();
}

extern void (*type_0004_jp__105[])();
void type_0004(PLW *wk);
void type_0004(PLW *wk) {
    PLW *temp_a1;

    temp_a1 = wk->owner;
    wk->obj_prio = temp_a1->obj_prio;
    wk->sort_prio = temp_a1->sort_prio + 1;
    type_0004_jp__105[wk->step](wk);
}

void move_0400(PLW *wk);
void move_0400(PLW *wk) {
#pragma divbyzerocheck on
    PLW *temp_s0;
    s32 temp_v1;
    s16 temp_s0_2;
    u8 *temp_v1_2;
    f32 r;

    temp_s0 = wk->owner;
    wk->step += 1;
    wk->dir = temp_s0->dir;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    r = (s16) (Rnd() & 0xF) - 8;
    wk->pos_y += (s16)(r * wk->scale_y);
    wk->pos_y += (s16)(40.0f * wk->scale_y);
    wk->acc_y = 0;
    wk->vel_y = 0;
    wk->acc_x = 0;
    *(u8 *)&wk->unk_021 &= 0xF;
    temp_v1 = *(u8 *)&wk->unk_021 * 2;
    wk->vel_x = (s32) temp_s0->vel_x / temp_v1;
    if (wk->dir == 0) {
        wk->vel_x = -wk->vel_x;
    }
    temp_v1_2 = temp_s0->cd->anim;
    *(u8 **)&wk->unk_0BC[4] = &temp_v1_2[M2C_FIELD(temp_v1_2, s32 *, 0xC)];
    temp_s0_2 = (s16) ((Rnd() & 0x1F));
    if (temp_s0_2 > 0xF) {
        ef_char_set(wk, *(u8 **)&wk->unk_0BC[4], 2);
    } else {
        ef_char_set(wk, *(u8 **)&wk->unk_0BC[4], 3);
    }
    wk->timer = temp_s0_2;
}
#pragma divbyzerocheck off

void move_0401();
void move_0401(PLW *arg0) {
    arg0->timer = (s16) (arg0->timer - 1);
    if (arg0->timer <= 0) {
        arg0->step = (s8) (arg0->step + 1);
        ef_char_set(arg0, M2C_FIELD(arg0, void **, 0xC0), (void *)4);
    }
    pl_jump_sub(arg0);
    ef_char_move(arg0);
}

M2C_UNK pl_jump_sub();
void move_0402();
void move_0402(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        return;
    }
    pl_jump_sub();
    ef_char_move(wk);
}

void type_0005(PLW *wk);
void type_0005(PLW *wk) {
    PLW *temp_s0;
    u16 temp_a1;
    s8 temp_a2;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->obj_prio = temp_s0->obj_prio;
    wk->sort_prio = temp_s0->sort_prio + 1;
    temp_a2 = wk->routine_0;
    switch (temp_a2) {
    case 0:
        wk->routine_0 = temp_a2 + 1;
        *(V3f *)((u8 *)wk + 0x3C) = *(V3f *)((u8 *)temp_s0 + 0x3C);
        wk->pos_fx_x += (s32)(5242880.0f * wk->scale_x);
        temp_v1 = temp_s0->cd->anim;
        M2C_FIELD(wk, u8 **, 0xC0) = &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)];
        ef_char_set(wk, M2C_FIELD(wk, u8 **, 0xC0), (s32) (u8) wk->unk_021);
        return;
    case 1:
        temp_a1 = temp_s0->lever_trg;
        if (temp_a1 & 1) {
            *((u8 *)wk + 0x21) += 1;
            if ((s32) (u8) wk->unk_021 > 5) {
                wk->unk_021 = 0;
            }
            temp_v1 = temp_s0->cd->anim;
            M2C_FIELD(wk, u8 **, 0xC0) = &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)];
            ef_char_set(wk, M2C_FIELD(wk, u8 **, 0xC0), (s32) (u8) wk->unk_021);
            return;
        }
        if (temp_a1 & 2) {
            *((u8 *)wk + 0x21) -= 1;
            if (wk->unk_021 < 0) {
                wk->unk_021 = 4;
            }
            temp_v1 = temp_s0->cd->anim;
            M2C_FIELD(wk, u8 **, 0xC0) = &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)];
            ef_char_set(wk, M2C_FIELD(wk, u8 **, 0xC0), (s32) (u8) wk->unk_021);
            return;
        }
        if (temp_s0->lever & 0x100) {
            ef_char_move(wk);
        }
    }
}

extern void (*type_0006_jp__159[2])();
void type_0006(PLW *wk);
void type_0006(PLW *wk) {
    PLW *temp_a1;

    temp_a1 = wk->owner;
    wk->obj_prio = temp_a1->obj_prio;
    wk->sort_prio = temp_a1->sort_prio + 1;
    type_0006_jp__159[wk->step](wk);
}

void move_0600(PLW *wk);
void move_0600(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->step += 1;
    wk->dir = temp_s0->dir;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    if (wk->dir != 0) {
        wk->pos_x = wk->pos_x + fptosi(-32.0f * wk->scale_x);
    } else {
        wk->pos_x = wk->pos_x + fptosi(32.0f * wk->scale_x);
    }
    temp_v1 = temp_s0->cd->anim;
    M2C_FIELD(wk, u8 **, 0xC0) = &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)];
    ef_char_set(wk, M2C_FIELD(wk, u8 **, 0xC0), 0);
}

void move_0601();
void move_0601(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        return;
    }
    ef_char_move();
}

extern void (*type_0007_jp__179[2])();
void type_0007(PLW *wk);
void type_0007(PLW *wk) {
    PLW *temp_a1;

    temp_a1 = wk->owner;
    wk->obj_prio = temp_a1->obj_prio;
    wk->sort_prio = temp_a1->sort_prio + 1;
    type_0007_jp__179[wk->step](wk);
}

struct vec3 { f32 x,y,z; };
extern u8 move_07_pos[];
void move_0700(PLW *wk);
void move_0700(PLW *wk) {
    PLW *temp_s0;
    s32 var_v0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->step += 1;
    wk->dir = temp_s0->dir;
    *(struct vec3 *)((u8 *)wk + 0x30) = *(struct vec3 *)((u8 *)temp_s0 + 0x30);
    if (wk->dir != 0) {
        var_v0 = wk->pos_fx_x + fptosi(wk->scale_x * (f32)*(s32 *)((u8 *)move_07_pos + ((u8) wk->unk_021 * 8)));
        wk->pos_fx_x = var_v0;
    } else {
        var_v0 = wk->pos_fx_x - fptosi(wk->scale_x * (f32)*(s32 *)((u8 *)move_07_pos + ((u8) wk->unk_021 * 8)));
        wk->pos_fx_x = var_v0;
    }
    wk->pos_fx_y += fptosi(wk->scale_x * (f32)*((s32 *)&move_07_pos[4] + (u8) wk->unk_021 * 2));
    temp_v1 = temp_s0->cd->anim;
    M2C_FIELD(wk, u8 **, 0xC0) = &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)];
    ef_char_set(wk, M2C_FIELD(wk, u8 **, 0xC0), 0);
}

extern void (*type_0008_jp__192[2])();
void type_0008();
void type_0008(PLW *wk) {
    type_0008_jp__192[wk->step]();
}

void move_0800(PLW *wk);
void move_0800(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;
    s32 t;

    temp_s0 = wk->owner;
    wk->step += 1;
    wk->blend_dst = 5;
    wk->dir = temp_s0->dir;
    *(V3f *)((u8 *)wk + 0x30) = *(V3f *)((u8 *)temp_s0 + 0x30);
    wk->obj_prio = 1;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    if (wk->dir != 0) {
        t = (s32)(106.0f * wk->scale_x);
        wk->pos_x = wk->pos_x + t;
    } else {
        t = (s32)(106.0f * wk->scale_x);
        wk->pos_x = wk->pos_x - t;
    }
    t = (s32)(69.0f * wk->scale_y);
    wk->pos_y = wk->pos_y + t;
    temp_v1 = temp_s0->cd->anim;
    M2C_FIELD(wk, u8 **, 0xC0) = &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)];
    ef_char_set(wk, M2C_FIELD(wk, u8 **, 0xC0), 7);
}

void move_0801(PLW *wk);
void move_0801(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_v1;
    s32 temp_s0_2;
    s32 temp_s2;
    s32 temp_s2_2;

    temp_s0 = wk->owner;
    temp_v1 = temp_s0->opp;
    if ((temp_s0->catch_state != 0) || (temp_v1->catch_state != 0)) {
        if (temp_s0->step >= 2) {
            if (wk->dir != 0) {
                temp_s2 = temp_v1->pos_x;
                wk->pos_x = temp_s2 + (s32)(34.0f * wk->scale_x);
            } else {
                temp_s2_2 = temp_v1->pos_x;
                wk->pos_x = temp_s2_2 - (s32)(34.0f * wk->scale_x);
            }
            temp_s0_2 = temp_s0->pos_y;
            wk->pos_y = temp_s0_2 + (s32)(69.0f * wk->scale_y);
        }
    } else {
        wk->routine_0 += 1;
    }
    ef_char_move(wk);
}

void pl0e_eff_die(PLW *wk) {
    wk->routine_0 += 1;
    wk->disp_on = 0;
}

void pl0e_eff_erase(PLW *wk) {
    Push_work();
}
