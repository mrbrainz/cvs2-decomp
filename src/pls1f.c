#include "common.h"
#include "plw.h"
#include "m2c.h"
static void pls1f_fr_1_pos_set(PLW *wk);
static void pls1f_fr_3_pos_set(PLW *wk);
typedef struct { f32 a, b, c, d; } V4f;
typedef struct { f32 x, y, z; } V3f;
void pls1f_ers();
void pls1f_die();

void free_set_00284270(void *arg0, s8 arg1, s32 arg2);
static void efct_set_00284310(s32 arg0, s32 arg1, s32 arg2);
void pls1f_set();
void pls1f_set(s32 arg0, s32 arg1) {
    s32 temp_v1;

    temp_v1 = arg1 & 0xFF;
    switch (temp_v1) {                              /* irregular */
    case 0:
        free_set_00284270((void *)(arg0), 1, 0);
        efct_set_00284310(arg0, 2, 0);
        break;
    case 1:
        free_set_00284270((void *)(arg0), 5, 1);
        break;
    case 2:
        free_set_00284270((void *)(arg0), 4, 2);
        break;
    case 3:
        free_set_00284270((void *)(arg0), 6, 3);
        break;
    case 4:
        free_set_00284270((void *)(arg0), 1, 4);
        efct_set_00284310(arg0, 2, 1);
        break;
    }
}


extern u8 free_mv_tbl__61_00393470[];

void free_set_00284270(void *arg0, s8 arg1, s32 arg2) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, s32 *, 0x10) = (s32) (((s32 *)free_mv_tbl__61_00393470)[(arg2 & 0xFF)]);
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg1;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x24) = (s8) M2C_FIELD(arg0, s8 *, 0x24);
        M2C_FIELD(temp_v0, s8 *, 0x8B) = -1;
    }
}

extern M2C_UNK free_mv_tbl__68;
static void efct_set_00284310(s32 arg0, s32 arg1, s32 arg2) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, s32 *, 0x10) = (s32) *(&free_mv_tbl__68 + (arg2 & 0xFF));
        M2C_FIELD(temp_v0, s32 *, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x20) = (s8) arg1;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x24) = (s8) M2C_FIELD(arg0, s8 *, 0x24);
        M2C_FIELD(temp_v0, s8 *, 0x8B) = 1;
    }
}

extern void (*pls1f_jmp_tbl__87[])();
void pls1f_move(PLW *wk);
void pls1f_move(PLW *wk) {
    PLW *temp_a2;
    PLW *temp_a3;
    s8 temp_a1;

    temp_a2 = wk->owner;
    temp_a1 = wk->char_id;
    temp_a3 = temp_a2->opp;
    if (temp_a1 != temp_a2->char_id) {
        Push_work(wk);
        return;
    }
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_a2 + 0x60);
    wk->disp_flags = temp_a2->disp_flags;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_a2 + 0x48);
    wk->scale_x *= 2.0f;
    wk->scale_y *= 2.0f;
    wk->obj_prio = temp_a2->obj_prio;
    if ((temp_a2->hitstop2 == 0) && ((u8) temp_a3->unk_1A3[1] == 0)) {
        pls1f_jmp_tbl__87[wk->routine_0](wk, temp_a1, temp_a2, temp_a3);
    }
}

extern void (*pls1f_fr_1_jmp_tbl__100[])();
void pls1f_fr_1_move(PLW *wk);
void pls1f_fr_1_move(PLW *wk) {
    PLW *temp_a2;
    PLW *temp_a3;
    s8 temp_a1;

    temp_a2 = wk->owner;
    temp_a1 = wk->char_id;
    temp_a3 = temp_a2->opp;
    if (temp_a1 != temp_a2->char_id) {
        Push_work(wk);
        return;
    }
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_a2 + 0x60);
    wk->disp_flags = temp_a2->disp_flags;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_a2 + 0x48);
    wk->scale_x *= 2.0f;
    wk->scale_y *= 2.0f;
    wk->obj_prio = temp_a2->obj_prio;
    if ((u8) temp_a3->unk_1A3[1] == 0) {
        pls1f_fr_1_jmp_tbl__100[wk->routine_0](wk, temp_a1, temp_a2, temp_a3);
    }
}

extern void (*pls1f_fr_2_jmp_tbl__111[])();
void pls1f_fr_2_move(PLW *wk);
void pls1f_fr_2_move(PLW *wk) {
    PLW *temp_a2;
    PLW *temp_a3;
    s8 temp_a1;

    temp_a2 = wk->owner;
    temp_a1 = wk->char_id;
    temp_a3 = temp_a2->opp;
    if (temp_a1 != temp_a2->char_id) {
        Push_work(wk);
        return;
    }
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_a2 + 0x60);
    wk->disp_flags = temp_a2->disp_flags;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_a2 + 0x48);
    wk->scale_x *= 2.0f;
    wk->scale_y *= 2.0f;
    wk->obj_prio = temp_a2->obj_prio;
    if ((u8) temp_a3->unk_1A3[1] == 0) {
        pls1f_fr_2_jmp_tbl__111[wk->routine_0](wk, temp_a1, temp_a2, temp_a3);
    }
}

extern void (*pls1f_fr_3_jmp_tbl__122[])();
void pls1f_fr_3_move(PLW *wk);
void pls1f_fr_3_move(PLW *wk) {
    PLW *temp_a2;
    PLW *temp_a3;
    s8 temp_a1;

    temp_a2 = wk->owner;
    temp_a1 = wk->char_id;
    temp_a3 = temp_a2->opp;
    if (temp_a1 != temp_a2->char_id) {
        Push_work(wk);
        return;
    }
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_a2 + 0x60);
    wk->disp_flags = temp_a2->disp_flags;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_a2 + 0x48);
    wk->scale_x *= 2.0f;
    wk->scale_y *= 2.0f;
    wk->obj_prio = temp_a2->obj_prio;
    if ((u8) temp_a3->unk_1A3[1] == 0) {
        pls1f_fr_3_jmp_tbl__122[wk->routine_0](wk, temp_a1, temp_a2, temp_a3);
    }
}

extern void (*pls1f_fr_4_jmp_tbl__133[])();
void pls1f_fr_4_move(PLW *wk);
void pls1f_fr_4_move(PLW *wk) {
    PLW *temp_a2;
    PLW *temp_a3;
    s8 temp_a1;

    temp_a2 = wk->owner;
    temp_a1 = wk->char_id;
    temp_a3 = temp_a2->opp;
    if (temp_a1 != temp_a2->char_id) {
        Push_work(wk);
        return;
    }
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_a2 + 0x60);
    wk->disp_flags = temp_a2->disp_flags;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_a2 + 0x48);
    wk->scale_x *= 2.0f;
    wk->scale_y *= 2.0f;
    wk->obj_prio = temp_a2->obj_prio;
    if ((temp_a2->hitstop2 == 0) && ((u8) temp_a3->unk_1A3[1] == 0)) {
        pls1f_fr_4_jmp_tbl__133[wk->routine_0](wk, temp_a1, temp_a2, temp_a3);
    }
}

void pls1f_int(PLW *wk);
void pls1f_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], (s32) wk->unk_020);
    wk->unk_054_bits = 0;
    wk->unk_058_bits = 0;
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

void pls1f_fr_1_int();
void pls1f_fr_1_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = wk->unk_020;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], (s32) wk->unk_022);
    wk->unk_054_bits = 0;
    wk->unk_058_bits = 0;
    pls1f_fr_1_pos_set(wk);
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
void pls1f_fr_2_int(PLW *wk);
void pls1f_fr_2_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = wk->unk_020;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], (s32) wk->unk_022);
    wk->unk_054_bits = 0;
    wk->unk_058_bits = 0;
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

void pls1f_fr_3_int();
void pls1f_fr_3_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = wk->unk_020;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], (s32) wk->unk_022);
    wk->unk_054_bits = 0;
    wk->unk_058_bits = 0;
    pls1f_fr_3_pos_set(wk);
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

void pls1f_mov();
void pls1f_mov(PLW *wk) {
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

void pls1f_fr_1_mov();
void pls1f_fr_1_mov(PLW *wk) {
    if (wk->owner->frm_03 < 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
        return;
    }
    ef_char_move();
    pls1f_fr_1_pos_set(wk);
}

void pls1f_fr_2_mov();
void pls1f_fr_2_mov(PLW *wk) {
    if ((s8) wk->owner->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
        return;
    }
    ef_char_move();
}

void pls1f_fr_3_mov();
void pls1f_fr_3_mov(PLW *wk) {
    if (wk->owner->frm_02 == 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
        return;
    }
    pls1f_fr_3_pos_set(wk);
    ef_char_move(wk);
}

void pls1f_fr_4_mov();
void pls1f_fr_4_mov(PLW *wk) {
    PLW *temp_s1;
    s8 temp_a1;

    temp_s1 = wk->owner;
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
        return;
    }
    if ((temp_s1->routine_0 != ROUTINE_0_MOVE) || (temp_s1->routine_1 != 0) || (temp_a1 = temp_s1->routine_2, (temp_a1 != 8))) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
        return;
    }
    ef_char_move(wk);
    wk->pos_x = temp_s1->pos_x;
}

void pls1f_die(PLW *wk) {
    wk->routine_0 += 1;
    pls1f_ers(wk);
}

void pls1f_ers(PLW *wk) {
    Push_work();
}

extern s16 pls1f_fr_1_pos_tbl[];
static void pls1f_fr_1_pos_set(PLW *wk) {
    PLW *temp_s0;
    s32 temp_s2;
    s16 temp_s1;
    u8 *temp_a1;
    u8 *temp_a1_2;
    u8 temp_v0;

    temp_s0 = wk->owner;
    { struct vec3 { f32 x,y,z; }; *(struct vec3 *)((u8 *)wk + 0x3C) = *(struct vec3 *)((u8 *)temp_s0 + 0x3C); }
    temp_s2 = temp_s0->frm_03 * 2;
    temp_s1 = (s16) fptosi(temp_s0->scale_x * (f32) pls1f_fr_1_pos_tbl[temp_s2]);
    wk->pos_y = fptosi(temp_s0->scale_y * (f32) pls1f_fr_1_pos_tbl[temp_s2 + 1]);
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

static void pls1f_fr_3_pos_set(PLW *wk) {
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
