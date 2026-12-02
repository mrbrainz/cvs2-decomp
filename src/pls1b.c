#include "common.h"
#include "plw.h"
void pls1b_mov7_04();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
void pls1b_mov7_01();
void pls1b_die();
#include "m2c.h"
static void pls1b_mov7_sub(PLW *wk, PLW *a1, PLW *a2);
static void raijin_pos(PLW *wk);
extern struct { s16 x; s16 y; } pls1b_pos_tbl[];
static void pls1b_pos_set(PLW *wk);
static void daimon_pos_set(PLW *wk);
static void daimon_pos_init(PLW *wk);
static void daimon_char_set(PLW *wk);
typedef struct { f32 x, y, z; } V3f;
typedef struct { f32 a, b, c, d; } V4f;
static void s_daimon_char_set(PLW *wk);
s32 Push_work();
void pls1b_ers();

void free_set_00280B50(void *arg0, s8 arg1, s32 arg2, s8 arg3);
static void * efct_set_k(void *arg0, s8 arg1, s32 arg2, s8 arg3);
void pls1b_set(PLW *arg0, s32 arg1);
void pls1b_set(PLW *arg0, s32 arg1) {
    s32 temp_a0;
    u32 temp_v1;

    temp_v1 = arg1 & 0xFF;
    switch (temp_v1) {                              /* switch 1 */
    case 0:                                         /* switch 1 */
        free_set_00280B50(arg0, 0xA, 3, 0);
        return;
    case 1:                                         /* switch 1 */
        free_set_00280B50(arg0, 0xB, 0, 1);
        return;
    case 2:                                         /* switch 1 */
        free_set_00280B50(arg0, 0x14, 0, 7);
        free_set_00280B50(arg0, 0xC, 0, 2);
        return;
    case 3:                                         /* switch 1 */
        temp_a0 = Rnd() & 3;
        switch (temp_a0) {                          /* switch 2; irregular */
        case 0:                                     /* switch 2 */
            free_set_00280B50(arg0, 0xD, 2, 4);
            goto done;
        case 1:                                     /* switch 2 */
            free_set_00280B50(arg0, 0xE, 2, 4);
            goto done;
        case 2:                                     /* switch 2 */
            free_set_00280B50(arg0, 0xF, 2, 4);
            goto done;
        case 3:                                     /* switch 2 */
            free_set_00280B50(arg0, 0xE, 2, 4);
            goto done;
        }
        goto done;
    case 4:                                         /* switch 1 */
        free_set_00280B50(arg0, 1, 4, 5);
        return;
    case 5:                                         /* switch 1 */
        free_set_00280B50(arg0, 9, 5, 0xA);
        return;
    case 6:                                         /* switch 1 */
        free_set_00280B50(arg0, 2, 2, 6);
        return;
    case 7:                                         /* switch 1 */
        efct_set_k(arg0, 0x15, 1, 8);
        return;
    case 8:                                         /* switch 1 */
        free_set_00280B50(arg0, 3, 6, 9);
        return;
    case 9:                                         /* switch 1 */
        free_set_00280B50(arg0, 0x36, 7, 0);
        return;
    case 10:                                        /* switch 1 */
        free_set_00280B50(arg0, 0x36, 7, 3);
        return;
    case 11:                                        /* switch 1 */
        free_set_00280B50(arg0, 0x37, 7, 6);
        return;
    case 12:                                        /* switch 1 */
        free_set_00280B50(arg0, 0x37, 7, 6);
        return;
    case 13:                                        /* switch 1 */
        free_set_00280B50(arg0, 0x38, 8, 6);
        /* fallthrough */
    default:                                        /* switch 1 */
    done:
        return;
    }
}

extern u8 free_mv_tbl__63[];
void free_set_00280B50(void *arg0, s8 arg1, s32 arg2, s8 arg3) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, s32 *, 0x10) = (s32) (((s32 *)free_mv_tbl__63)[(arg2 & 0xFF)]);
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg1;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x21) = arg3;
    }
}

extern u8 efct_mv_tbl__70_00393258[];
void *efct_set_00280BF0(void *arg0, s8 arg1, s32 arg2, s8 arg3);
void *efct_set_00280BF0(void *arg0, s8 arg1, s32 arg2, s8 arg3) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 1, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, s32 *, 0x10) = (s32) (((s32 *)efct_mv_tbl__70_00393258)[(arg2 & 0xFF)]);
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg1;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x21) = arg3;
        M2C_FIELD(temp_v0, s8 *, 0x24) = (s8) M2C_FIELD(arg0, s8 *, 0x24);
        M2C_FIELD(temp_v0, s8 *, 0x8B) = 1;
    }
}

extern u8 efct_mv_tbl__77[];

static void *efct_set_k(void *arg0, s8 arg1, s32 arg2, s8 arg3) {
    void *temp_v0;
    void *temp_v0_2;

    if ((temp_v0 = (void *) (Pull_work(0, 1, 0))) != 0) {
        M2C_FIELD(temp_v0, s32 *, 0x10) = (s32) (((s32 *)efct_mv_tbl__77)[(arg2 & 0xFF)]);
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg1;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x21) = arg3;
        temp_v0_2 = efct_set_00280BF0(arg0, 0x15, 2, 8);
        if (temp_v0_2 != 0) {
            M2C_FIELD(temp_v0_2, void **, 0x14) = temp_v0;
        }
        M2C_FIELD(temp_v0, void **, 0x14) = temp_v0_2;
        M2C_FIELD(temp_v0, s8 *, 0x24) = (s8) M2C_FIELD(arg0, s8 *, 0x24);
        M2C_FIELD(temp_v0, s8 *, 0x8B) = 1;
    }
    return temp_v0;
}


extern void (*pls1b_jmp_tbl__86[])();
void pls1b_move(PLW *wk);
void pls1b_move(PLW *wk) {
    PLW *temp_a2;
    PLW *temp_a3;
    s8 temp_a1;
    s32 temp_a1_2;

    temp_a2 = wk->owner;
    temp_a1 = wk->char_id;
    temp_a3 = temp_a2->opp;
    if (temp_a1 != temp_a2->char_id) {
        Push_work(wk, temp_a1, temp_a2, temp_a3);
        return;
    }
    wk->alpha = temp_a2->alpha;
    wk->disp_flags = temp_a2->disp_flags;
    wk->disp_flags |= 0x20;
    if ((u8) wk->unk_021 == 2) {
        wk->scale_x = 1.375f * temp_a2->scale_x;
        wk->scale_y = 0.75f * temp_a2->scale_y;
    } else {
        wk->scale_x = temp_a2->scale_x;
        wk->scale_y = temp_a2->scale_y;
    }
    wk->scale_z = (f32) temp_a2->scale_z;
    temp_a1_2 = temp_a2->obj_prio;
    wk->obj_prio = temp_a1_2;
    wk->sort_prio = -1;
    if ((u8) temp_a3->unk_1A3[1] == 0) {
        pls1b_jmp_tbl__86[wk->routine_0](wk, temp_a1_2, temp_a2, temp_a3);
    }
}

void pls1b_int();
void pls1b_int(PLW *wk) {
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
    pls1b_pos_set(wk);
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
    wk->timer = (s16) M2C_FIELD(temp_s0, s16 *, 0x23C);
}

void pls1b_mov();
void pls1b_mov(PLW *wk) {
    PLW *temp_a1;
    s8 temp_a0;

    temp_a1 = wk->owner;
    if ((wk->timer != temp_a1->anim_no) || ((u16) temp_a1->anim_kind != 2)) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
        return;
    }
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
        return;
    }
    if ((temp_a1->routine_0 == ROUTINE_0_MOVE) && (temp_a1->routine_1 == 0) && ((temp_a0 = temp_a1->routine_2, (temp_a0 == 7)) || (temp_a0 == 8))) {
        pls1b_pos_set(wk);
        ef_char_move(wk);
        return;
    }
    wk->routine_0 += 1;
block_11:
    wk->disp_on = 0;
}

extern void (*pls1b_jmp_tbl1__122[])();
void pls1b_move1(PLW *wk);
void pls1b_move1(PLW *wk) {
    PLW *temp_a2;
    PLW *temp_a3;
    s8 temp_a1;
    s32 temp_a1_2;

    temp_a2 = wk->owner;
    temp_a1 = wk->char_id;
    temp_a3 = temp_a2->opp;
    if (temp_a1 != temp_a2->char_id) {
        Push_work(wk);
        return;
    }
    wk->alpha = temp_a2->alpha;
    wk->disp_flags = temp_a2->disp_flags;
    wk->disp_flags |= 0x20;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_a2 + 0x48);
    temp_a1_2 = temp_a2->obj_prio;
    wk->obj_prio = temp_a1_2;
    wk->sort_prio = -1;
    if ((u8) temp_a3->unk_1A3[1] == 0) {
        pls1b_jmp_tbl1__122[wk->routine_0](wk, temp_a1_2, temp_a2, temp_a3);
    }
}

void pls1b_int1();
void pls1b_int1(PLW *wk) {
    pls1b_int(wk);
    wk->ang_z = 0xB4;
    wk->dir ^= 1;
}

extern void (*pls1b_jmp_tbl2__135[])();
void pls1b_move2(PLW *wk);
void pls1b_move2(PLW *wk) {
    PLW *temp_a2;
    PLW *temp_a3;
    s8 temp_a1;
    s32 temp_a1_2;

    temp_a2 = wk->owner;
    temp_a1 = wk->char_id;
    temp_a3 = temp_a2->opp;
    if (temp_a1 != temp_a2->char_id) {
        pls1b_ers();
        return;
    }
    wk->alpha = temp_a2->alpha;
    wk->disp_flags = temp_a2->disp_flags;
    wk->disp_flags |= 0x20;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_a2 + 0x48);
    temp_a1_2 = temp_a2->obj_prio;
    wk->obj_prio = temp_a1_2;
    wk->sort_prio = -1;
    if ((temp_a2->hitstop2 == 0) && ((u8) temp_a3->unk_1A3[1] == 0)) {
        pls1b_jmp_tbl2__135[wk->routine_0]();
    }
}

void pls1b_mov2();
void pls1b_mov2(PLW *wk) {
    PLW *temp_a2;
    s8 temp_a1;

    temp_a2 = wk->owner;
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
        return;
    }
    if ((temp_a2->routine_0 == ROUTINE_0_MOVE) && (temp_a2->routine_1 == 0) && ((temp_a1 = temp_a2->routine_2, (temp_a1 == 7)) || (temp_a1 == 8))) {
        ef_char_move();
        return;
    }
    wk->routine_0 += 1;
block_8:
    wk->disp_on = 0;
}

extern void (*pls1b_jmp_tbla__160[])();
void pls1b_movea(PLW *wk);
void pls1b_movea(PLW *wk) {
    PLW *temp_a3;
    s32 temp_a2;
    s8 temp_a1;
    PLW *hp_opp;

    temp_a3 = wk->owner;
    temp_a1 = wk->char_id;
    hp_opp = temp_a3->opp;
    if (temp_a1 != temp_a3->char_id) {
        pls1b_ers();
        return;
    }
    wk->alpha = temp_a3->alpha;
    wk->disp_flags = temp_a3->disp_flags;
    temp_a2 = wk->disp_flags | 0x20;
    wk->disp_flags = temp_a2;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_a3 + 0x48);
    wk->obj_prio = 2;
    wk->sort_prio = -1;
    if ((u8) hp_opp->unk_1A3[1] == 0) {
        pls1b_jmp_tbla__160[wk->routine_0](wk);
    }
}

void pls1b_mova();
void pls1b_mova(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_v1;

    temp_v1 = wk->owner;
    temp_s0 = temp_v1->opp;
    if (temp_v1->catch_state != 0) {
        ef_char_move();
    } else {
        wk->routine_0 += 1;
        wk->disp_on = 0;
    }
    wk->pos_x = temp_s0->pos_x;
}

extern void (*pls1b_jmp_tbl3__176[])();
void pls1b_move3(PLW *wk);
void pls1b_move3(PLW *wk) {
    PLW *temp_a2;
    PLW *temp_a3;
    s8 temp_a1;
    s32 temp_a1_2;

    temp_a2 = wk->owner;
    temp_a1 = wk->char_id;
    temp_a3 = temp_a2->opp;
    if (temp_a1 != temp_a2->char_id) {
        Push_work(wk);
        return;
    }
    wk->alpha = temp_a2->alpha;
    wk->disp_flags = temp_a2->disp_flags;
    wk->disp_flags |= 0x20;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_a2 + 0x48);
    temp_a1_2 = temp_a2->obj_prio;
    wk->obj_prio = temp_a1_2;
    wk->sort_prio = -1;
    if ((u8) temp_a3->unk_1A3[1] == 0) {
        pls1b_jmp_tbl3__176[wk->routine_0](wk, temp_a1_2, temp_a2, temp_a3);
    }
}

extern void (*pls1b_mov3_tbl__185[2])();
void pls1b_mov3();
void pls1b_mov3(PLW *wk) {
    pls1b_mov3_tbl__185[wk->routine_1]();
}

void pls1b_mov3_00();
void pls1b_mov3_00(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    ef_char_move();
    if (temp_s0->frm_02 != 0) {
        wk->routine_1 += 1;
    }
}

void pls1b_mov3_01();
void pls1b_mov3_01(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    ef_char_move();
    if (temp_s0->frm_02 == 0) {
        wk->routine_0 += 1;
    }
}

extern void (*pls1b_jmp_tbl4__202[])();
void pls1b_move4(PLW *wk);
void pls1b_move4(PLW *wk) {
    PLW *temp_a2;
    PLW *temp_a3;
    s8 temp_a1;
    s32 temp_a1_2;

    temp_a2 = wk->owner;
    temp_a1 = wk->char_id;
    temp_a3 = temp_a2->opp;
    if (temp_a1 != temp_a2->char_id) {
        Push_work(wk);
        return;
    }
    wk->alpha = temp_a2->alpha;
    wk->disp_flags = temp_a2->disp_flags;
    wk->disp_flags |= 0x20;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_a2 + 0x48);
    temp_a1_2 = temp_a2->obj_prio;
    wk->obj_prio = temp_a1_2;
    wk->sort_prio = -1;
    if ((u8) temp_a3->unk_1A3[1] == 0) {
        pls1b_jmp_tbl4__202[wk->routine_0](wk, temp_a1_2, temp_a2, temp_a3);
    }
}

void pls1b_int4(PLW *wk);
void pls1b_int4(PLW *wk) {
#pragma divbyzerocheck on
    PLW *own;
    s32 v;

    own = wk->owner;
    pls1b_int(wk);
    wk->timer2 = 0x14;
    if (own->dir != 0) {
        v = ((own->pos_fx_x - 0x130000 - wk->pos_fx_x) / wk->timer2) << 16;
    } else {
        v = ((own->pos_fx_x + 0x130000 - wk->pos_fx_x) / wk->timer2) << 16;
    }
    wk->vel_x = v;
    wk->acc_x = 0;
    wk->vel_y = ((own->pos_fx_y + 0x860000 - wk->pos_fx_y) / wk->timer2) << 16;
    wk->acc_y = 0;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_INVSRCALPHA;
}
#pragma divbyzerocheck off

void pls1b_mov4();
void pls1b_mov4(PLW *wk) {
    s16 temp_v1;

    ef_char_move();
    pl_rate_add(wk);
    temp_v1 = wk->timer2 - 1;
    wk->timer2 = temp_v1;
    if ((s16) temp_v1 <= 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
    }
}

extern void (*pls1b_jmp_tbl5__228[])();
void pls1b_move5(PLW *wk);
void pls1b_move5(PLW *wk) {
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
    wk->alpha = temp_a2->alpha;
    wk->disp_flags = temp_a2->disp_flags;
    wk->disp_flags |= 0x20;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_a2 + 0x48);
    wk->obj_prio = temp_a2->obj_prio;
    if ((u8) temp_a3->unk_1A3[1] == 0) {
        pls1b_jmp_tbl5__228[wk->routine_0](wk, temp_a1, temp_a2, temp_a3);
    }
}

void pls1b_int5(PLW *wk);
void pls1b_int5(PLW *wk) {
    PLW *ow;
    s16 dx;
    s16 dy;
    u32 i;
    s32 t;

    pls1b_int(wk);
    i = (u8)wk->unk_021;
    ow = wk->owner;
    dx = ow->scale_x * pls1b_pos_tbl[i].x;
    dy = ow->scale_y * pls1b_pos_tbl[i].y;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&ow->pos_fx_x;
    if (ow->dir != 0) {
        t = -dx;
    } else {
        t = dx;
    }
    wk->pos_x += (s16)t;
    wk->pos_y += dy;
    wk->sort_prio = -1;
}

extern void (*pls1b_jmp_tbl6__249[])();
void pls1b_move6();
void pls1b_move6(PLW *wk) {
    PLW *temp_a3;
    s32 temp_a2;

    temp_a3 = wk->owner;
    if (wk->char_id != temp_a3->char_id) {
        Push_work();
        return;
    }
    wk->alpha = (f32) (0.4f * temp_a3->alpha);
    temp_a2 = temp_a3->disp_flags | 0x420;
    wk->disp_flags = temp_a2;
    wk->scale_x_bits = 0x3F3D70A4;
    wk->scale_y_bits = 0xBD75C28F;
    wk->scale_z = (f32) temp_a3->scale_z;
    wk->obj_prio = 7;
    wk->sort_prio = 1;
    if (special_req_ck(0xBD75C28F, 0x3F3D70A4, temp_a2, temp_a3) == 0) {
        pls1b_jmp_tbl6__249[wk->routine_0](wk);
    }
}

void pls1b_int6();
void pls1b_int6(PLW *wk) {
    PLW *temp_s1;
    u8 *temp_v1;

    temp_s1 = wk->owner;
    pls1b_int(wk);
    wk->dir = 0;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_INVSRCALPHA;
    wk->color_r_bits = 0;
    wk->color_g_bits = 0;
    wk->color_b_bits = 0;
    wk->step = 0x16;
    temp_v1 = temp_s1->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], (s32) wk->step);
    daimon_pos_init(wk);
    daimon_pos_set(wk);
    wk->disp_on = temp_s1->disp_on;
}

void pls1b_mov6(PLW *wk);
void pls1b_mov6(PLW *wk) {
    PLW *temp_a2;
    PLW *temp_s0;
    PLW *temp_v1;
    u8 *temp_v1_2;

    temp_s0 = wk->owner;
    temp_a2 = temp_s0->opp;
    if ((wk->char_id != temp_s0->char_id) || (temp_a2->char_id != CHAR_KYO)) {
        Push_work(wk);
        return;
    }
    temp_v1 = wk->link;
    if (temp_v1 != 0) {
        if (wk->step != temp_v1->step) {
            wk->step = temp_v1->step;
            temp_v1_2 = temp_s0->cd->anim;
            ef_char_set(wk, &temp_v1_2[M2C_FIELD(temp_v1_2, s32 *, 0xC)], (s32) wk->step);
        }
        wk->disp_on = temp_s0->disp_on;
        ef_char_move(wk);
        daimon_pos_set(wk);
        wk->disp_on = (M2C_FIELD(Sys, s16 *, 0x11C) != 0) ? 0 : 1;
    }
}

extern void (*pls1b_jmp_tbl7__281[])();

void pls1b_move7(PLW *wk) {
    PLW *temp_a1;
    PLW *opp;

    temp_a1 = wk->owner;
    opp = temp_a1->opp;
    if ((wk->char_id != temp_a1->char_id) || (opp->char_id != CHAR_KYO)) {
        Push_work(wk);
        return;
    }
    wk->alpha = temp_a1->alpha;
    wk->disp_flags = temp_a1->disp_flags;
    wk->disp_flags |= 0x20;
    wk->scale_x = 0.74f;
    wk->scale_y = 0.74f;
    wk->scale_z = temp_a1->scale_z;
    wk->disp_on = temp_a1->disp_on;
    wk->obj_prio = 7;
    wk->sort_prio = 0;
    if (special_req_ck() == 0) {
        pls1b_jmp_tbl7__281[wk->routine_0](wk);
    }
    wk->disp_on = (M2C_FIELD(Sys, s16 *, 0x11C) != 0) ? 0 : 1;
}

void pls1b_int7();
void pls1b_int7(PLW *wk) {
    pls1b_int(wk);
    wk->dir = 0;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_INVSRCALPHA;
    wk->routine_1 = 1;
    wk->unk_021 = 0;
    wk->unk_020 = 0;
    wk->timer = 0xB4;
    wk->timer2 = 1;
    daimon_char_set(wk);
    daimon_pos_init(wk);
    daimon_pos_set(wk);
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
}

extern void (*pls1b_mov7_tbl__300[])();
void pls1b_mov7();
void pls1b_mov7(PLW *wk) {
    daimon_pos_set(wk);
    pls1b_mov7_tbl__300[wk->routine_1](wk);
}

void pls1b_mov7_00();
void pls1b_mov7_00(PLW *wk) {
    s8 temp_v0;
    u8 *temp_v1;
    PLW *hp_owner = wk->owner;

    if ((s8) wk->frm_flags < 0) {
        temp_v0 = wk->unk_020 + 1;
        wk->unk_020 = temp_v0;
        if ((s8) temp_v0 > 0x2E) {
            wk->unk_020 = 0x15;
        }
        temp_v1 = hp_owner->cd->anim;
        ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], (s32) wk->unk_020);
    }
    ef_char_move(wk);
}

void pls1b_mov7_01(void *a0) {
    void *temp_a1;

    temp_a1 = M2C_FIELD(a0, void **, 0x18);
    pls1b_mov7_sub(a0, temp_a1, M2C_FIELD(temp_a1, void **, 0x3B0));
}

void pls1b_mov7_02();
void pls1b_mov7_02(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_020 = 0;
        if (wk->routine_1 == 2) {
            daimon_char_set(wk);
        } else {
            s_daimon_char_set(wk);
        }
        wk->routine_1 -= 1;
    }
    ef_char_move(wk);
}

void pls1b_mov7_03();
void pls1b_mov7_03(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->routine_1 = 4;
        wk->routine_2 = 0;
        wk->unk_020 = 0;
        s_daimon_char_set(wk);
    }
    ef_char_move(wk);
}

void pls1b_mov7_04(void *a0) {
    void *temp_a2;

    temp_a2 = M2C_FIELD(a0, void **, 0x18);
    pls1b_mov7_sub(a0, M2C_FIELD(temp_a2, void **, 0x3B0), temp_a2);
}

void pls1b_mov7_05();
void pls1b_mov7_05(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->routine_1 = 1;
        wk->routine_2 = 0;
        wk->unk_020 = 0;
        daimon_char_set(wk);
    }
    ef_char_move(wk);
}

static s32 daimon_rl_set(PLW *wk);
extern s16 pls1b_mov7_01_tbl__343[];
static void pls1b_mov7_sub(PLW *wk, PLW *a1, PLW *a2) {
    s8 t;

    if (a1->routine_2 == 0) {
        wk->routine_2 = 0;
    }
    t = a1->routine_1;
    if (t == 1 && wk->routine_2 != t) {
        wk->routine_2 = t;
        wk->unk_020 = 2;
        if (wk->routine_1 == 1) {
            daimon_char_set(wk);
        } else {
            s_daimon_char_set(wk);
        }
        wk->routine_1 += 1;
        goto end;
    }
    if (t == 0) {
        t = a1->routine_2;
        if (t == 7) {
            if (wk->routine_2 != t && a2->routine_1 == 1) {
                wk->routine_2 = t;
                wk->unk_020 = 1;
                if (wk->routine_1 == 1) {
                    daimon_char_set(wk);
                } else {
                    s_daimon_char_set(wk);
                }
                wk->routine_1 += 1;
                return;
            }
        }
        if (t == 3 && wk->routine_2 != t) {
            wk->routine_2 = t;
            wk->unk_020 = 3;
            if (wk->routine_1 == 1) {
                daimon_char_set(wk);
            } else {
                s_daimon_char_set(wk);
            }
            wk->routine_1 += 1;
            return;
        }
    }
    if (--wk->timer <= 0) {
        wk->timer = pls1b_mov7_01_tbl__343[Rnd() & 3];
        if (Rnd() & 1) {
            wk->unk_020 = 4;
            if (wk->routine_1 == 1) {
                daimon_char_set(wk);
            } else {
                s_daimon_char_set(wk);
            }
            wk->routine_1 += 2;
        }
        return;
    } else {
        if (--wk->timer2 <= 0) {
            wk->timer2 = 0xF;
            if (daimon_rl_set(wk) != 0) {
                wk->unk_020 = 0;
                if (wk->routine_1 == 1) {
                    daimon_char_set(wk);
                } else {
                    s_daimon_char_set(wk);
                }
            }
        }
        ef_char_move(wk);
    }
end:;
}

extern u8 daimon_tbl__393[];
static void daimon_char_set(PLW *wk) {
    u8 *temp_a1;
    u8 *p;

    temp_a1 = wk->owner->cd->anim;
    p = &temp_a1[M2C_FIELD(temp_a1, s32 *, 0xC)];
    wk->step = *(s8 *)(daimon_tbl__393 + wk->unk_020 * 0xC + (u8)wk->unk_021 * 4);
    ef_char_set(wk, p, (s32)wk->step);
}

extern u8 s_daimon_tbl__399[];
static void s_daimon_char_set(PLW *wk) {
    u8 *temp_a1;
    u8 *p;

    temp_a1 = wk->owner->cd->anim;
    p = &temp_a1[M2C_FIELD(temp_a1, s32 *, 0xC)];
    wk->step = *(s8 *)(s_daimon_tbl__399 + wk->unk_020 * 0xC + (u8)wk->unk_021 * 4);
    ef_char_set(wk, p, (s32)wk->step);
}

static s32 daimon_rl_set(PLW *wk) {
    s16 temp_a2;
    s16 var_v0_2;
    s16 temp_v1_3;
    PLW *temp_v1;
    PLW *temp_a1;

    temp_v1 = wk->owner;
    temp_a1 = temp_v1->opp;
    wk->unk_023 = *(u8 *)&wk->unk_021;
    temp_a2 = temp_v1->pos_x;
    var_v0_2 = (temp_a2 - temp_a1->pos_x) / 2;
    *(u8 *)&wk->unk_021 = 1;
    temp_v1_3 = temp_a2 - var_v0_2;
    temp_v1_3 -= wk->pos_x;
    if (temp_v1_3 < 0) {
        temp_v1_3 = -temp_v1_3;
        *(u8 *)&wk->unk_021 = 2;
    }
    if (temp_v1_3 < 0x400001) {
        *(u8 *)&wk->unk_021 = 0;
    }
    if (*(u8 *)&wk->unk_021 == wk->unk_023) {
        return 0;
    }
    return 1;
}

extern void (*pls1b_jmp8_tbl__420[])();
void pls1b_move8(PLW *wk);
void pls1b_move8(PLW *wk) {
    PLW *temp_a2;
    PLW *temp_a3;
    s8 temp_a1;

    temp_a2 = wk->owner;
    temp_a1 = wk->char_id;
    temp_a3 = temp_a2->opp;
    if (temp_a1 != temp_a2->char_id) {
        Push_work(wk, temp_a1, temp_a2, temp_a3);
        return;
    }
    wk->alpha = (f32) temp_a2->alpha;
    wk->disp_flags = temp_a2->disp_flags;
    wk->disp_flags |= 0x20;
    wk->scale_x = (f32) temp_a2->scale_x;
    wk->scale_y = (f32) temp_a2->scale_y;
    wk->scale_z = (f32) temp_a2->scale_z;
    wk->obj_prio = temp_a2->obj_prio;
    if ((u8) temp_a3->unk_1A3[1] == 0) {
        pls1b_jmp8_tbl__420[wk->routine_0](wk, temp_a1, temp_a2, temp_a3);
    }
}

void pls1b_int8();
void pls1b_int8(PLW *wk) {
    pls1b_int(wk);
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_INVSRCALPHA;
    wk->sort_prio = -0x14;
}

void pls1b_mov8();
void pls1b_mov8(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
    }
    pls1b_pos_set(wk);
    ef_char_move(wk);
}

extern void (*pls1b_jmp_tbl9__439[])();
void pls1b_move9(PLW *wk);
void pls1b_move9(PLW *wk) {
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
    wk->alpha = temp_a2->alpha;
    wk->disp_flags = temp_a2->disp_flags;
    wk->disp_flags |= 0x20;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_a2 + 0x48);
    wk->obj_prio = temp_a2->obj_prio;
    if ((u8) temp_a3->unk_1A3[1] == 0) {
        pls1b_jmp_tbl9__439[wk->routine_0](wk, temp_a1, temp_a2, temp_a3);
    }
}

void pls1b_int9();
void pls1b_int9(PLW *wk) {
    pls1b_int(wk);
    raijin_pos(wk);
}

void pls1b_mov9();
void pls1b_mov9(PLW *wk) {
    PLW *temp_a0;
    s8 temp_a0_2;

    temp_a0 = wk->owner;
    if ((temp_a0->routine_1 != 0) || ((temp_a0_2 = temp_a0->routine_2, (temp_a0_2 != 7)) && (temp_a0_2 != 8))) {
        wk->disp_on = 0;
        wk->routine_0 += 1;
        return;
    }
    raijin_pos(wk);
    ef_char_move(wk);
}

extern struct { s16 x; s16 y; } raijin_pos_tbl[];
static void raijin_pos(PLW *wk) {
    PLW *ow;
    s16 dx;
    s16 dy;
    u32 i;
    s32 t;
    u8 n;

    ow = wk->owner;
    n = ow->frame->unk_0B[1];
    if (n == 0xFF) {
        wk->routine_0 += 1;
        wk->timer = 8;
        return;
    }
    if (n == 0) {
        wk->disp_on = 0;
        return;
    }
    i = (u8)wk->unk_021 + (n - 1);
    dx = ow->scale_x * raijin_pos_tbl[i].x;
    dy = ow->scale_y * raijin_pos_tbl[i].y;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&ow->pos_fx_x;
    if (ow->dir != 0) {
        t = -dx;
    } else {
        t = dx;
    }
    wk->pos_x += (s16)t;
    wk->pos_y += dy;
    wk->sort_prio = -1;
    wk->disp_on = 1;
}

void pls1b_die(PLW *wk) {
    wk->routine_0 += 1;
    wk->rot_z_bits = 0;
    pls1b_ers();
}

void pls1b_ers(PLW *wk) {
    Push_work();
}

static void pls1b_pos_set(PLW *wk) {
    PLW *ow;
    s16 dx;
    u32 i;

    ow = wk->owner;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&ow->pos_fx_x;
    i = (u8)wk->unk_021;
    dx = ow->scale_x * pls1b_pos_tbl[i].x;
    wk->pos_y = wk->pos_y + (s32)(ow->scale_y * pls1b_pos_tbl[i].y);
    if (ow->dir == 0) {
        wk->pos_x += dx;
    } else {
        wk->pos_x -= dx;
    }
}

typedef struct { s16 x; s16 y; } DaimonPos;
extern s8 stage_type;
extern s16 pl_init_pos_tbl[];
extern DaimonPos daimon_pos_tbl__496[];
static void daimon_pos_init(PLW *wk) {
    s16 temp_a1;
    PLW *temp_a2;

    temp_a2 = wk->owner;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_a2->pos_fx_x;
    temp_a1 = daimon_pos_tbl__496[stage_type & 0xF].x;
    if ((temp_a2->slot == 0) || (stage_type == 2)) {
        wk->pos_x = pl_init_pos_tbl[1] - temp_a1;
    } else {
        wk->pos_x = pl_init_pos_tbl[7] + temp_a1;
    }
    wk->unk_054 = (f32)wk->pos_x;
    wk->pos_y += daimon_pos_tbl__496[stage_type & 0xF].y;
}

extern s16 scroll_work[];
static void daimon_pos_set(PLW *wk) {
    s16 *sw = scroll_work;
    PLW *own = wk->owner;

    if (stage_type == 1) {
        if (own->slot == 0) {
            wk->pos_x = (s32)(M2C_FIELD(wk, f32 *, 0x54) + (((f32) sw[3] - (f32) sw[0x34 / 2]) / 3.65f));
        } else {
            wk->pos_x = (s32)(M2C_FIELD(wk, f32 *, 0x54) + (((f32) sw[3] - (f32) sw[0x36 / 2]) / 3.65f));
        }
    } else {
        wk->pos_x = (s32)(M2C_FIELD(wk, f32 *, 0x54) + (((f32) sw[3] - (f32) sw[0x34 / 2]) / 5.81f));
    }
}
