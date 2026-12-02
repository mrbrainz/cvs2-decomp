#include "common.h"
#include "plw.h"
#include "m2c.h"
static void pls11_fr_1_pos_set(PLW *wk);
static void pls11_prio_set(PLW *wk);
static void pls11_fr_3_pos_set(PLW *wk);
typedef struct { f32 x, y, z; } V3f;
typedef struct { f32 a, b, c, d; } V4f;
void pls11_ers();
void pls11_die();

void free_set_0027B5C0(void *arg0, s8 arg1, s32 arg2);
static void efct_set_0027B660(s32 arg0, s32 arg1, s32 arg2);
void pls11_set();
void pls11_set(s32 arg0, s32 arg1) {
    s32 temp_v1;

    temp_v1 = arg1 & 0xFF;
    switch (temp_v1) {                              /* irregular */
    case 0:
        free_set_0027B5C0((void *)(arg0), 1, 0);
        efct_set_0027B660(arg0, 2, 0);
        break;
    case 1:
        free_set_0027B5C0((void *)(arg0), 5, 1);
        break;
    case 2:
        free_set_0027B5C0((void *)(arg0), 4, 2);
        break;
    case 3:
        free_set_0027B5C0((void *)(arg0), 6, 3);
        break;
    }
}

void exp_fr_set_0027B6F0(s32, s32, s32);
void exp_bk_set_0027B790(s32, s32, s32);
void exp11_set();
void exp11_set(PLW *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 temp_a1;

    temp_a1 = arg1 & 0xFF;
    switch (temp_a1) {                              /* irregular */
    case 0:
        exp_fr_set_0027B6F0((s32) arg0, arg2, arg3);
        break;
    case 1:
        exp_bk_set_0027B790((s32) arg0, arg2, arg3);
        break;
    }
}

extern void (*pls11_jmp_tbl__86[])();
extern void (*pls11_fr_1_jmp_tbl__99[])();
extern void (*pls11_fr_2_jmp_tbl__110[])();
extern void (*pls11_fr_3_jmp_tbl__121[])();
extern void (*yami_kasu11_jmp_tbl__132[])();
static void yami_kasu11_move(PLW *wk);
extern void (*pls11_jmp_tbl__141[])(PLW *);
struct sample_vec3 { f32 x,y,z; };
s32 yami_kasu11_set(void *arg0);
s32 yami_kasu11_set(void *arg0) {
    extern void yami_kasu11_move();
    void *temp_s0;
    void *temp_v0;

    temp_s0 = M2C_FIELD(arg0, void **, 0x18);
    temp_v0 = (void *)Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(PLW *), 0x10) = yami_kasu11_move;
        M2C_FIELD(temp_v0, void **, 0x18) = temp_s0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8)M2C_FIELD(temp_s0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8)M2C_FIELD(temp_s0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        *(struct sample_vec3 *)((u8 *)temp_v0 + 0x3C) = *(struct sample_vec3 *)((u8 *)arg0 + 0x3C);
        M2C_FIELD(temp_v0, s8 *, 0xA4) = (s8)M2C_FIELD(arg0, s8 *, 0xA4);
        M2C_FIELD(temp_v0, s8 *, 0x20) = 0;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x8F) = 0;
    }
    return (s32)temp_v0;
}


extern u8 free_mv_tbl__60[];

void free_set_0027B5C0(void *arg0, s8 arg1, s32 arg2) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, s32 *, 0x10) = (s32) (((s32 *)free_mv_tbl__60)[(arg2 & 0xFF)]);
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg1;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x8F) = 0;
    }
}

extern M2C_UNK efct_mv_tbl__67;
static void efct_set_0027B660(s32 arg0, s32 arg1, s32 arg2) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, s32 *, 0x10) = (s32) *(&efct_mv_tbl__67 + (arg2 & 0xFF));
        M2C_FIELD(temp_v0, void **, 0x18) = ((void *) arg0);
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(((void *) arg0), s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(((void *) arg0), s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x20) = ((s8) arg1);
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x8F) = 1;
    }
}


static void exp11_move(PLW *wk);

void exp_fr_set_0027B6F0(s32 arg0, s32 arg1, s32 arg2) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)exp11_move;
        M2C_FIELD(temp_v0, void **, 0x18) = (void *)arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x20) = 3;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s32 *, 0x90) = (s16) arg1;
        M2C_FIELD(temp_v0, s32 *, 0x94) = (s16) arg2;
        M2C_FIELD(temp_v0, s8 *, 0x8F) = 0;
    }
}


static void exp11_move(PLW *wk);

void exp_bk_set_0027B790(s32 arg0, s32 arg1, s32 arg2) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)exp11_move;
        M2C_FIELD(temp_v0, void **, 0x18) = (void *)arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x20) = 3;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s32 *, 0x90) = (s16) arg1;
        M2C_FIELD(temp_v0, s32 *, 0x94) = (s16) arg2;
        M2C_FIELD(temp_v0, s8 *, 0x8F) = 1;
    }
}

void pls11_move(PLW *wk);
void pls11_move(PLW *wk) {
    PLW *temp_s1;
    PLW *temp_s2;

    temp_s1 = wk->owner;
    temp_s2 = temp_s1->opp;
    if (wk->char_id != temp_s1->char_id) {
        Push_work();
        return;
    }
    pls11_prio_set(wk);
    wk->disp_flags = temp_s1->disp_flags;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s1 + 0x60);
    wk->scale_x = 2.0f * temp_s1->scale_x;
    wk->scale_y = 2.0f * temp_s1->scale_y;
    wk->scale_z = (f32) temp_s1->scale_z;
    if ((temp_s1->hitstop2 == 0) && ((u8) temp_s2->unk_1A3[1] == 0)) {
        pls11_jmp_tbl__86[wk->routine_0](wk);
    }
}

void pls11_fr_1_move(PLW *wk);
void pls11_fr_1_move(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_s1;

    temp_s0 = wk->owner;
    temp_s1 = temp_s0->opp;
    if (wk->char_id != temp_s0->char_id) {
        Push_work();
        return;
    }
    pls11_prio_set(wk);
    wk->disp_flags = temp_s0->disp_flags;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s0 + 0x60);
    wk->scale_x = 2.0f * temp_s0->scale_x;
    wk->scale_y = 2.0f * temp_s0->scale_y;
    wk->scale_z = (f32) temp_s0->scale_z;
    if ((u8) temp_s1->unk_1A3[1] == 0) {
        pls11_fr_1_jmp_tbl__99[wk->routine_0](wk);
    }
}

void pls11_fr_2_move(PLW *wk);
void pls11_fr_2_move(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_s1;

    temp_s0 = wk->owner;
    temp_s1 = temp_s0->opp;
    if (wk->char_id != temp_s0->char_id) {
        Push_work();
        return;
    }
    pls11_prio_set(wk);
    wk->disp_flags = temp_s0->disp_flags;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s0 + 0x60);
    wk->scale_x = 2.0f * temp_s0->scale_x;
    wk->scale_y = 2.0f * temp_s0->scale_y;
    wk->scale_z = (f32) temp_s0->scale_z;
    if ((u8) temp_s1->unk_1A3[1] == 0) {
        pls11_fr_2_jmp_tbl__110[wk->routine_0](wk);
    }
}

void pls11_fr_3_move(PLW *wk);
void pls11_fr_3_move(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_s1;

    temp_s0 = wk->owner;
    temp_s1 = temp_s0->opp;
    if (wk->char_id != temp_s0->char_id) {
        Push_work();
        return;
    }
    pls11_prio_set(wk);
    wk->disp_flags = temp_s0->disp_flags;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s0 + 0x60);
    wk->scale_x = 2.0f * temp_s0->scale_x;
    wk->scale_y = 2.0f * temp_s0->scale_y;
    wk->scale_z = (f32) temp_s0->scale_z;
    if ((u8) temp_s1->unk_1A3[1] == 0) {
        pls11_fr_3_jmp_tbl__121[wk->routine_0](wk);
    }
}

static void yami_kasu11_move(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_s1;

    temp_s0 = wk->owner;
    temp_s1 = temp_s0->opp;
    if (wk->char_id != temp_s0->char_id) {
        Push_work();
        return;
    }
    pls11_prio_set(wk);
    wk->disp_flags = temp_s0->disp_flags;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s0 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    if ((u8) temp_s1->unk_1A3[1] == 0) {
        yami_kasu11_jmp_tbl__132[wk->routine_0](wk);
    }
}

typedef struct {
    f32 x, y, z, w;
} V4f_local;
static void exp11_move(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_s1;

    temp_s0 = wk->owner;
    temp_s1 = temp_s0->opp;
    if (wk->char_id != temp_s0->char_id) {
        Push_work();
        return;
    }
    pls11_prio_set(wk);
    wk->disp_flags = temp_s0->disp_flags;
    *(V4f_local *)((u8 *)wk + 0x60) = *(V4f_local *)((u8 *)temp_s0 + 0x60);
    wk->scale_x = 2.0f * temp_s0->scale_x;
    wk->scale_y = 2.0f * temp_s0->scale_y;
    *(f32 *)((u8 *)wk + 0x50) = *(f32 *)((u8 *)temp_s0 + 0x50);
    if ((u8)temp_s1->unk_1A3[1] == 0) {
        pls11_jmp_tbl__141[wk->routine_0](wk);
    }
}

void pls11_int(PLW *wk);
void pls11_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], (s32) wk->unk_020);
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void pls11_fr_1_int();
void pls11_fr_1_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = wk->unk_020;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], (s32) wk->unk_022);
    pls11_fr_1_pos_set(wk);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = (s16) temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

s32 fptosi(f32);
void pls11_fr_2_int(PLW *wk);
void pls11_fr_2_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = wk->unk_020;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], (s32) wk->unk_022);
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    if (temp_s0->dir == 0) {
        wk->pos_x = wk->pos_x + fptosi(14.0f * temp_s0->scale_x);
    } else {
        wk->pos_x = wk->pos_x - fptosi(14.0f * temp_s0->scale_x);
    }
        wk->pos_y = wk->pos_y + fptosi(97.0f * temp_s0->scale_y);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void pls11_fr_3_int();
void pls11_fr_3_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = wk->unk_020;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], (s32) wk->unk_022);
    pls11_fr_3_pos_set(wk);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = (s16) temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void exp11_int(PLW *wk);
void exp11_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], (s32) wk->unk_020);
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    if (temp_s0->dir == 0) {
        wk->pos_x = wk->pos_x + fptosi((f32) wk->vel_x * temp_s0->scale_x);
    } else {
        wk->pos_x = wk->pos_x - fptosi((f32) wk->vel_x * temp_s0->scale_x);
    }
        wk->pos_y = wk->pos_y + fptosi((f32) wk->vel_y * temp_s0->scale_y);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void yami_kasu11_int();
void yami_kasu11_int(PLW *wk) {
    PLW *temp_s1;
    u8 *temp_v1;

    temp_s1 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s1->cd;
    temp_v1 = temp_s1->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0);
    wk->vel_x = 0;
    wk->acc_x = 0;
    wk->vel_y = 0;
    wk->acc_y = 0;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = (s16) temp_s1->disp_prio;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void pls11_mov();
void pls11_mov(PLW *wk) {
    PLW *temp_s1;
    s8 temp_a1;

    temp_s1 = wk->owner;
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
        return;
    }
    if ((temp_s1->routine_0 != ROUTINE_0_MOVE) || (temp_s1->routine_1 != 0) || (temp_a1 = temp_s1->routine_2, (temp_a1 != 7))) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
        return;
    }
    ef_char_move(wk);
    wk->pos_x = temp_s1->pos_x;
}

void pls11_fr_1_mov();
void pls11_fr_1_mov(PLW *wk) {
    if (wk->owner->frm_03 < 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
        return;
    }
    ef_char_move();
    pls11_fr_1_pos_set(wk);
}

void pls11_fr_2_mov();
void pls11_fr_2_mov(PLW *wk) {
    if ((s8) wk->owner->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
        return;
    }
    ef_char_move();
}

void pls11_fr_3_mov();
void pls11_fr_3_mov(PLW *wk) {
    if (wk->owner->frm_02 == 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
        return;
    }
    pls11_fr_3_pos_set(wk);
    ef_char_move(wk);
}

void exp11_mov();
void exp11_mov(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
        return;
    }
    ef_char_move();
}

void pls11_die(PLW *wk) {
    wk->routine_0 += 1;
    pls11_ers(wk);
}

void pls11_ers(PLW *wk) {
    Push_work();
}

extern s16 pls11_fr_1_pos_tbl[];
static void pls11_fr_1_pos_set(PLW *wk) {
    PLW *temp_s0;
    s32 temp_s2;
    s16 temp_s1;
    u8 *temp_a1;
    u8 *temp_a1_2;
    u8 temp_v0;

    temp_s0 = wk->owner;
    { struct vec3 { f32 x,y,z; }; *(struct vec3 *)((u8 *)wk + 0x3C) = *(struct vec3 *)((u8 *)temp_s0 + 0x3C); }
    temp_s2 = temp_s0->frm_03 * 2;
    temp_s1 = (s16) fptosi(temp_s0->scale_x * (f32) pls11_fr_1_pos_tbl[temp_s2]);
    wk->pos_y = fptosi(temp_s0->scale_y * (f32) pls11_fr_1_pos_tbl[temp_s2 + 1]);
    if (temp_s0->dir == 0) {
        wk->pos_x = wk->pos_x + temp_s1;
    } else {
        wk->pos_x = wk->pos_x - temp_s1;
    }
    temp_a1 = temp_s0->cd->anim;
    temp_a1_2 = &temp_a1[M2C_FIELD(temp_a1, s32 *, 0xC)];
    if (temp_s0->frame->unk_03 >= 0) {
        wk->disp_on = 1;
        if (wk->unk_022 == temp_s0->frame->unk_0B[1]) {
            ef_char_move(wk, temp_a1_2);
            return;
        }
        wk->unk_022 = (s8) temp_s0->frame->unk_0B[1];
        ef_char_set(wk, temp_a1_2, (s32) temp_s0->frame->unk_0B[1]);
        return;
    }
    wk->disp_on = 0;
    wk->unk_022 = 0;
}

static void pls11_fr_3_pos_set(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    if (temp_s0->dir == 0) {
        wk->pos_x = wk->pos_x + fptosi(25.0f * temp_s0->scale_x);
    } else {
        wk->pos_x = wk->pos_x - fptosi(25.0f * temp_s0->scale_x);
    }
        wk->pos_y = wk->pos_y + fptosi(83.0f * temp_s0->scale_y);
}

static void pls11_prio_set(PLW *wk) {
    PLW *temp_a2;
    u8 temp_a1;

    temp_a1 = *((u8 *)wk + 0x8F);
    temp_a2 = wk->owner;
    switch (temp_a1) {
    case 0:
        wk->obj_prio = temp_a2->obj_prio;
        wk->sort_prio = temp_a2->sort_prio - 1;
        break;
    case 1:
        wk->obj_prio = temp_a2->obj_prio;
        wk->sort_prio = temp_a2->sort_prio + 1;
        break;
    case 2:
        break;
    }
}
