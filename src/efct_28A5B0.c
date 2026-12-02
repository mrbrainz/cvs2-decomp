#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef struct { f32 a, b, c, d; } V4f;
typedef struct { f32 x, y, z; } V3f;
static void efct_char_set_0028AAF0(PLW *wk);
void free_set_0028A5E0();
void efct_set_0028A650();
extern void (*type00_jmp_tbl__138[])();
void type00_move_0028ACA0();
void efct_ers_0028AA60();
void pls28_die();
s32 Push_work();
void pls28_ers();
void efct_die_0028AA50();

void efct28_set();
void efct28_set(PLW *arg0) {
    free_set_0028A5E0(arg0);
    efct_set_0028A650(arg0);
}

void *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);
static void free_move_0028A6C0(PLW *wk);
void free_set_0028A5E0(void *arg0) {
    void *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)free_move_0028A6C0;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x8C);
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x8D) = 0;
    }
}

void *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);
static void efct_move_0028A750(PLW *wk);
void efct_set_0028A650(void *arg0) {
    void *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)efct_move_0028A750;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x8C);
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x8D) = 0;
    }
}

extern void (*free_jmp_tbl__54_00393870[])();
static void free_move_0028A6C0(PLW *wk) {
    PLW *temp_v1;

    temp_v1 = wk->owner;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_v1 + 0x60);
    wk->disp_flags = temp_v1->disp_flags;
    wk->scale_x = temp_v1->scale_x;
    wk->scale_y = temp_v1->scale_y;
    wk->scale_z = (f32) temp_v1->scale_z;
    if (special_req_ck() == 0) {
        free_jmp_tbl__54_00393870[wk->routine_0](wk);
    }
}

extern void (*efct_jmp_tbl__61_00393880[])();
static void efct_move_0028A750(PLW *wk) {
    PLW *temp_v1;

    temp_v1 = wk->owner;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_v1 + 0x60);
    wk->disp_flags = temp_v1->disp_flags;
    wk->scale_x = temp_v1->scale_x;
    wk->scale_y = temp_v1->scale_y;
    wk->scale_z = (f32) temp_v1->scale_z;
    if (special_req_ck() == 0) {
        efct_jmp_tbl__61_00393880[wk->routine_0](wk);
    }
}

static void free_char_set_0028AA70(PLW *wk);
void free_int_0028A7E0(PLW *wk);
void free_int_0028A7E0(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    free_char_set_0028AA70(wk);
    wk->unk_054_bits = 0;
    wk->unk_058_bits = 0;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->unk_046 = (s16) (wk->unk_046 - 4);
    wk->obj_prio = temp_s0->obj_prio;
    wk->sort_prio = 1;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = 0;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void efct_int_0028A8A0(PLW *wk);
void efct_int_0028A8A0(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    efct_char_set_0028AAF0(wk);
    wk->unk_054_bits = 0;
    wk->unk_058_bits = 0;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->unk_046 = (s16) (wk->unk_046 - 4);
    wk->obj_prio = temp_s0->obj_prio;
    wk->sort_prio = -1;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = 0;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->disp_flags |= 0x400;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void free_mov_0028A970(PLW *wk);
void free_mov_0028A970(PLW *wk) {
    typedef struct { float x, y, z; } EffectPosition;
    PLW *temp_s0;

    temp_s0 = wk->owner;
    if (wk->char_id != temp_s0->char_id) {
        Push_work();
        return;
    }
    free_char_set_0028AA70(wk);
    wk->dir = temp_s0->dir;
    *(EffectPosition *)((char *)wk + 0x3C) = *(EffectPosition *)((char *)temp_s0 + 0x3C);
}

void efct_mov_0028A9E0(PLW *wk);
void efct_mov_0028A9E0(PLW *wk) {
    typedef struct { float x, y, z; } EffectPosition;
    PLW *temp_s0;

    temp_s0 = wk->owner;
    if (wk->char_id != temp_s0->char_id) {
        Push_work();
        return;
    }
    efct_char_set_0028AAF0(wk);
    wk->dir = temp_s0->dir;
    *(EffectPosition *)((char *)wk + 0x3C) = *(EffectPosition *)((char *)temp_s0 + 0x3C);
}

void efct_die_0028AA50(PLW *wk) {
    wk->routine_0 += 1;
    efct_ers_0028AA60(wk);
}

void efct_ers_0028AA60(PLW *wk) {
    Push_work();
}

static void free_char_set_0028AA70(PLW *wk) {
    PLW *temp_a2;
    u8 *temp_a1;
    u8 *temp_a3;

    temp_a2 = wk->owner;
    temp_a3 = temp_a2->cd->anim;
    temp_a1 = &temp_a3[M2C_FIELD(temp_a3, s32 *, 0xC)];
    if (temp_a2->frame->eff_no != 0) {
        wk->disp_on = 1;
        if (wk->unk_022 == temp_a2->frame->eff_no) {
            ef_char_move();
            return;
        }
        wk->unk_022 = (s8) temp_a2->frame->eff_no;
        ef_char_set(wk, temp_a1, (s32) temp_a2->frame->eff_no);
        return;
    }
    wk->disp_on = 0;
    wk->unk_022 = 0;
}

static void efct_char_set_0028AAF0(PLW *wk) {
    PLW *temp_a2;
    u8 *temp_a1;
    u8 *temp_a3;

    temp_a2 = wk->owner;
    temp_a3 = temp_a2->cd->anim;
    temp_a1 = &temp_a3[M2C_FIELD(temp_a3, s32 *, 0xC)];
    if (temp_a2->frame->unk_13 != 0) {
        wk->disp_on = 1;
        if (wk->unk_022 == temp_a2->frame->unk_13) {
            ef_char_move();
            return;
        }
        wk->unk_022 = (s8) temp_a2->frame->unk_13;
        ef_char_set(wk, temp_a1, (s32) temp_a2->frame->unk_13);
        return;
    }
    wk->disp_on = 0;
    wk->unk_022 = 0;
}

static void pls28_move(void *arg0);
s32 pls28_set();
s32 pls28_set(PLW *arg0, s32 arg1) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        temp_v0->work_status = WORK_STATUS_ACTIVE;
        temp_v0->move = (void (*)(PLW *))pls28_move;
        temp_v0->owner = arg0;
        temp_v0->char_id = (s8) arg0->char_id;
        temp_v0->pl_slot = (s8) arg0->pl_slot;
        temp_v0->is_square = 0;
        temp_v0->obj_prio = 2;
        temp_v0->unk_020 = (s8) arg1;
    }
    return (s32) temp_v0;
}

extern void (*pls28_jmp_tbl__130[2])();
static void pls28_move(void *arg0) {
    struct vec3 { f32 v[3]; };
    struct vec4 { f32 v[4]; };
    void *temp_a1;

    temp_a1 = M2C_FIELD(arg0, void **, 0x18);
    if (M2C_FIELD(arg0, s8 *, 1) != M2C_FIELD(temp_a1, s8 *, 1)) {
        Push_work(arg0);
        return;
    }
    M2C_FIELD(arg0, s8 *, 0x24) = 2;
    M2C_FIELD(arg0, s8 *, 0x8B) = (s8) (M2C_FIELD(temp_a1, s8 *, 0x8B) - 1);
    M2C_FIELD(arg0, s32 *, 0x28) = M2C_FIELD(temp_a1, s32 *, 0x28);
    *(struct vec4 *)((u8 *)arg0 + 0x60) = *(struct vec4 *)((u8 *)temp_a1 + 0x60);
    *(struct vec3 *)((u8 *)arg0 + 0x48) = *(struct vec3 *)((u8 *)temp_a1 + 0x48);
    pls28_jmp_tbl__130[M2C_FIELD(arg0, s8 *, 0x20)](arg0);
}

void type00_move_0028ACA0(PLW *wk) {
    type00_jmp_tbl__138[wk->routine_0]();
}

static void pls28_char_set();
static void pls28_char_set();
s32 fptosi(f32);
void type00_int_0028ACC0(PLW *wk);
void type00_int_0028ACC0(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->routine_1 = 0;
    wk->disp_on = 1;
    wk->unk_022 = 0;
    wk->cd = temp_s0->cd;
    pls28_char_set(wk, temp_s0->frm_02);
    wk->dir = temp_s0->dir;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    if (wk->dir == 0) {
        wk->pos_x = wk->pos_x + fptosi(64.0f * temp_s0->scale_x);
    } else {
        wk->pos_x = wk->pos_x - fptosi(64.0f * temp_s0->scale_x);
    }
    wk->disp_prio = temp_s0->disp_prio;
    wk->unk_0A5[0] = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_INVSRCALPHA;
}

void type00_mov_0028ADC0(PLW *wk);
void type00_mov_0028ADC0(PLW *wk) {
    s16 temp_v1_2;
    s32 temp_v0;
    PLW *own;
    s8 temp_v1;

    own = wk->owner;
    temp_v1 = wk->routine_1;
    if (temp_v1 == 0) {
        temp_v0 = own->frm_02;
        if (temp_v0 != 0) {
            pls28_char_set(wk, (s8)temp_v0);
            return;
        }
        wk->routine_1 = temp_v1 + 1;
        wk->timer = 0x20;
        wk->vel_x = -0x40000;
        wk->acc_x = 0;
        wk->vel_y = 0x10000;
        wk->acc_y = -0x2000;
        pls28_char_set(wk, 0xD);
        pl_rate_dir(wk);
        CpSnd_cw_vo_Req(wk, 0x3F);
        return;
    }
    if ((screen_lr_ck(wk) == 0) || (temp_v1_2 = wk->timer - 1, wk->timer = temp_v1_2, ((s16) temp_v1_2 == 0))) {
        wk->routine_0 += 1;
        return;
    }
    pl_rate_dir(wk);
}

extern void (*type01_jmp_tbl__165[])();
void type01_move_0028AEB0();
void type01_move_0028AEB0(PLW *wk) {
    type01_jmp_tbl__165[wk->routine_0]();
}

void type01_int_0028AED0(PLW *wk);
void type01_int_0028AED0(PLW *wk) {
    PLW *temp_s0;
    extern union { s32 w[8]; struct { s32 a; s32 x; } v; } scroll_work;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->routine_1 = 0;
    wk->disp_on = 1;
    wk->unk_022 = 0;
    wk->cd = temp_s0->cd;
    pls28_char_set((s32) wk, 0xE);
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->pos_x_frac = 0;
    if (temp_s0->pos_fx_x > scroll_work.v.x) {
        wk->dir = 1;
        wk->pos_x = wk->pos_x - 0x1D8;
    } else {
        wk->dir = 0;
        wk->pos_x = wk->pos_x + 0x1D8;
    }
    wk->vel_x = (wk->dir != 0) ? 0x40000 : -0x40000;
    wk->timer = 0x60;
    wk->disp_prio = temp_s0->disp_prio;
    wk->unk_0A5[0] = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_INVSRCALPHA;
}

void type01_mov_0028AFE0();
void type01_mov_0028AFE0(PLW *wk) {
    s16 temp_v1;

    ef_char_move();
    if (wk->routine_1 == 0) {
        wk->pos_fx_x = (s32) (wk->pos_fx_x + wk->vel_x);
        temp_v1 = wk->timer - 1;
        wk->timer = temp_v1;
        if ((s16) temp_v1 == 0) {
            wk->routine_1 += 1;
            pls28_char_set(wk, 0xF);
        }
    }
}

void pls28_die(PLW *wk) {
    wk->routine_0 += 1;
    wk->disp_on = 0;
}

void pls28_ers(PLW *wk) {
    Push_work();
}

static void pls28_char_set(PLW *arg0, s32 arg1) {
    u8 *temp_v1;

    temp_v1 = arg0->owner->cd->anim;
    ef_char_set(arg0, temp_v1 + M2C_FIELD(temp_v1, s32 *, 0xC), arg1);
}
