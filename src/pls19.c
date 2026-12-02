#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef struct { f32 x, y, z; } V3f;
extern void (*pls19_jmp_tbl__70[])();
void pls19_move00();
s32 Push_work();
void pls19_ers();
void pls19_die();

void free_set_0027EB90(s32, s32);
void pls19_set();
void pls19_set(PLW *arg0, s32 arg1) {
    u32 temp_v1;

    temp_v1 = arg1 & 0xFF;
    switch (temp_v1) {
    case 0:
        free_set_0027EB90((s32) arg0, 0);
        return;
    case 1:
        free_set_0027EB90((s32) arg0, 1);
        return;
    case 2:
        free_set_0027EB90((s32) arg0, 2);
        return;
    case 3:
        free_set_0027EB90((s32) arg0, 3);
        return;
    case 4:
        free_set_0027EB90((s32) arg0, 4);
        return;
    case 5:
        free_set_0027EB90((s32) arg0, 5);
        return;
    case 6:
        free_set_0027EB90((s32) arg0, 6);
        /* fallthrough */
    default:
        return;
    }
}

static void pls19_move(PLW *wk);
void free_set_0027EB90(s32 arg0, s32 arg1) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))pls19_move;
        temp_v0->owner = (void *) (arg0);
        temp_v0->char_id = M2C_FIELD(arg0, s8 *, 1);
        temp_v0->pl_slot = M2C_FIELD(arg0, s8 *, 0x548);
        temp_v0->unk_020 = (s8) arg1;
        temp_v0->work_status = WORK_STATUS_ACTIVE;
        temp_v0->is_square = 0;
        temp_v0->obj_prio = 2;
    }
    pls19_move(temp_v0);
}

extern void (*pls19_mvjmp_tbl__57[])();
static void pls19_move(PLW *wk) {
    s8 temp_a1;
    s32 temp_a1_2;
    void *temp_a2;
    void *temp_a3;

    temp_a2 = M2C_FIELD(wk, void **, 0x18);
    temp_a1 = wk->char_id;
    temp_a3 = M2C_FIELD(temp_a2, void **, 0x3B0);
    if (temp_a1 != M2C_FIELD(temp_a2, s8 *, 1)) {
        Push_work();
        return;
    }
    wk->disp_flags = (s32) ((PLW *)temp_a2)->disp_flags;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_a2 + 0x48);
    temp_a1_2 = wk->unk_020;
    if ((temp_a1_2 != 5) || (temp_a1_2 != 6)) {
        wk->disp_flags = wk->disp_flags | 0x20;
        wk->alpha = (f32) M2C_FIELD(temp_a2, f32 *, 0x60);
    }
    if (M2C_FIELD(temp_a3, u8 *, 0x1A4) == 0) {
        pls19_mvjmp_tbl__57[wk->unk_020](wk);
    }
}

void pls19_move00(PLW *wk) {
    pls19_jmp_tbl__70[wk->routine_0]();
}

extern void (*pls19_jmp_tbl1__75[])();
void pls19_move01();
void pls19_move01(PLW *wk) {
    pls19_jmp_tbl1__75[wk->routine_0]();
}

extern void (*pls19_jmp_tbl2__80[])();
void pls19_move02();
void pls19_move02(PLW *wk) {
    pls19_jmp_tbl2__80[wk->routine_0]();
}

extern void (*pls19_jmp_tbl3__85[])();
void pls19_move03();
void pls19_move03(PLW *wk) {
    pls19_jmp_tbl3__85[wk->routine_0]();
}

extern void (*pls19_jmp_tbl4__90[])();
void pls19_move04();
void pls19_move04(PLW *wk) {
    pls19_jmp_tbl4__90[wk->routine_0]();
}

extern void (*pls19_jmp_tbl5__95[])();
void pls19_move05();
void pls19_move05(PLW *wk) {
    pls19_jmp_tbl5__95[wk->routine_0]();
}

extern void (*pls19_jmp_tbl6__100[])();
void pls19_move06();
void pls19_move06(PLW *wk) {
    pls19_jmp_tbl6__100[wk->routine_0]();
}

s32 fptosi(f32);
void pls19_int0(PLW *wk);
void pls19_int0(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_054_bits = 0;
    wk->unk_058_bits = 0;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    if (temp_s0->dir == 0) {
        wk->pos_x = wk->pos_x - fptosi(96.0f * temp_s0->scale_x);
    } else {
        wk->pos_x = wk->pos_x + fptosi(96.0f * temp_s0->scale_x);
    }
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->dir = (wk->dir + 1) & 1;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0xB);
    wk->obj_prio = 7;
    wk->vel_x = 0x86;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_INVSRCALPHA;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x20;
    wk->unk_0A8[0] = 0x20;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
}

extern void (*pls19_mjmp_tbl0__115[2])();
void pls19_mov();
void pls19_mov(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        pls19_mjmp_tbl0__115[wk->routine_1]();
    }
}

void pls19_mov00();
void pls19_mov00(PLW *wk) {
    PLW *temp_s1;

    temp_s1 = wk->owner;
    if (screen_lr_ck(wk) == 0) {
        wk->routine_1 = wk->routine_1 + 1;
        goto block_8;
    }
    if (((temp_s1->routine_0 != ROUTINE_0_MOVE) && (temp_s1->routine_1 != 1)) || (wk->pos_y < temp_s1->ground_y)) {
        wk->routine_1 += 1;
    }
    if ((s8) wk->frm_flags < 0) {
        wk->routine_1 = wk->routine_1 + 1;
block_8:;
    }
    ef_char_move(wk);
}

s32 screen_lr_ck();
void pls19_mov01();
void pls19_mov01(PLW *wk) {
    if (screen_lr_ck() == 0) {
        wk->routine_0 += 1;
    }
}

void pls19_int1(PLW *wk);
void pls19_int1(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_054_bits = 0;
    wk->unk_058_bits = 0;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    if (temp_s0->dir == 0) {
        wk->pos_x = wk->pos_x - fptosi(32.0f * temp_s0->scale_x);
    } else {
        wk->pos_x = wk->pos_x + fptosi(32.0f * temp_s0->scale_x);
    }
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->dir = (wk->dir + 1) & 1;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0xC);
    wk->obj_prio = 5;
    wk->vel_x = 0x1E;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x20;
    wk->unk_0A8[0] = 0x20;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
}

extern void (*pls19_mjmp_tbl0__151[2])();
void pls19_mov1();
void pls19_mov1(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        pls19_mjmp_tbl0__151[wk->routine_1]();
    }
}

void pls19_mov10();
void pls19_mov10(PLW *wk) {

    if (screen_lr_ck(wk) == 0) {
        wk->routine_0 = wk->routine_0 + 1;
        goto block_4;
    }
    wk->vel_x -= 1;
    if (wk->vel_x == 0) {
        wk->routine_0 = wk->routine_0 + 1;
block_4:;
    }
    ef_char_move(wk);
}

void pls19_mov11();
void pls19_mov11(PLW *wk) {
    if (screen_lr_ck() == 0) {
        wk->routine_0 += 1;
    }
}

void pls19_int2(PLW *wk);
void pls19_int2(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_s2;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_054_bits = 0;
    wk->unk_058_bits = 0;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    temp_v1 = temp_s0->cd->anim;
    temp_s2 = &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)];
    if (Rnd() & 1) {
        ef_char_set(wk, temp_s2, 0xD);
    } else {
        ef_char_set(wk, temp_s2, 0x11);
    }
    wk->vel_x = 0x46;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_INVSRCALPHA;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x20;
    wk->unk_0A8[0] = 0x20;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    if (wk->dir != 0) {
        wk->pos_x = wk->pos_x - fptosi(32.0f * temp_s0->scale_x);
    } else {
        wk->pos_x = wk->pos_x + fptosi(32.0f * temp_s0->scale_x);
    }
        wk->timer = 0xB0;
    wk->obj_prio = temp_s0->obj_prio;
    wk->sort_prio = temp_s0->sort_prio - 1;
}

extern void (*pls19_mjmp_tbl2__186[])();
void pls19_mov2();
void pls19_mov2(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        pls19_mjmp_tbl2__186[wk->routine_1]();
    }
}

void pls19_mov20();
void pls19_mov20(PLW *wk) {
    PLW *temp_a1;
    u8 *temp_v1;

    temp_a1 = wk->owner;
    if ((temp_a1->routine_0 != ROUTINE_0_MOVE) && (temp_a1->routine_1 != 1)) {
        wk->routine_1 += 1;
    } else {
        wk->timer = (s16) (wk->timer - 1);
        if (wk->timer == 0) {
            wk->routine_1 += 1;
            temp_v1 = temp_a1->cd->anim;
            ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0xE);
        }
    }
    ef_char_move(wk);
}

void pls19_mov21();
void pls19_mov21(PLW *wk) {
    u8 *temp_v1;
    PLW *hp_owner = wk->owner;

    if ((s8) wk->frm_flags < 0) {
        wk->routine_1 += 1;
        temp_v1 = hp_owner->cd->anim;
        ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0xF);
    }
    ef_char_move(wk);
}

void pls19_mov22();
void pls19_mov22(PLW *wk) {
    PLW *temp_s1;

    temp_s1 = wk->owner;
    if (screen_lr_ck(wk) == 0) {
        wk->routine_0 += 1;
        return;
    }
    if (wk->dir != 0) {
        wk->pos_x = wk->pos_x - fptosi(3.0f * temp_s1->scale_x);
    } else {
        wk->pos_x = wk->pos_x + fptosi(3.0f * temp_s1->scale_x);
    }
    ef_char_move(wk);
}

void pls19_int3(PLW *wk);
void pls19_int3(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_054_bits = 0;
    wk->unk_058_bits = 0;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0x2F);
    wk->vel_x = 0x46;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_INVSRCALPHA;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x20;
    wk->unk_0A8[0] = 0x20;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    if (wk->dir != 0) {
        wk->pos_x = wk->pos_x - fptosi(32.0f * temp_s0->scale_x);
    } else {
        wk->pos_x = wk->pos_x + fptosi(32.0f * temp_s0->scale_x);
    }
        wk->timer = 0xB0;
    wk->obj_prio = 3;
}

extern void (*pls19_mjmp_tbl0__231[])();
void pls19_mov3();
void pls19_mov3(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        pls19_mjmp_tbl0__231[wk->routine_1]();
    }
}

void pls19_mov30();
void pls19_mov30(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    if ((temp_s0->routine_0 != ROUTINE_0_MOVE) && (temp_s0->routine_1 != 1)) {
        wk->routine_1 += 1;
    } else {
        wk->timer = (s16) (wk->timer - 1);
        if (wk->timer == 0) {
            wk->routine_1 += 1;
            temp_v1 = temp_s0->cd->anim;
            ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0x10);
        }
    }
    ef_char_move(wk);
    if (wk->frm_03 == 2) {
        wk->frm_03 = 0;
        CpSnd_pl_vo_Req(temp_s0, 0x27);
    }
}

void pls19_mov31();
void pls19_mov31(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    if ((s8) wk->frm_flags < 0) {
        wk->routine_1 += 1;
        temp_v1 = temp_s0->cd->anim;
        ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0xF);
    }
    ef_char_move(wk);
    if (wk->frm_03 == 2) {
        wk->frm_03 = 0;
        CpSnd_pl_vo_Req(temp_s0, 0x27);
    }
}

void pls19_mov32();
void pls19_mov32(PLW *wk) {
    PLW *temp_s1;

    temp_s1 = wk->owner;
    if (screen_lr_ck(wk) == 0) {
        wk->routine_0 += 1;
        return;
    }
    if (wk->dir != 0) {
        wk->pos_x = wk->pos_x - fptosi(3.0f * temp_s1->scale_x);
    } else {
        wk->pos_x = wk->pos_x + fptosi(3.0f * temp_s1->scale_x);
    }
    ef_char_move(wk);
}

void pls19_int4(PLW *wk);
void pls19_int4(PLW *wk) {
    PLW *temp_a1;
    u8 *temp_v1;

    temp_a1 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_a1->cd;
    wk->unk_054_bits = 0;
    wk->unk_058_bits = 0;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_a1->pos_fx_x;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_a1->disp_prio;
    wk->dir = temp_a1->dir;
    temp_v1 = temp_a1->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0x2C);
    wk->obj_prio = 7;
    wk->vel_x = 0x86;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x20;
    wk->unk_0A8[0] = 0x20;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
}

extern void (*pls19_mjmp_tbl4__277[2])();
void pls19_mov4();
void pls19_mov4(PLW *wk) {
    pls19_mjmp_tbl4__277[wk->routine_1]();
}

void pls19_mov40(PLW *wk);
void pls19_mov40(PLW *wk) {
    struct pos3 { f32 x, y, z; };
    PLW *temp_s1;

    temp_s1 = wk->owner;
    *(struct pos3 *)((u8 *)wk + 0x3C) = *(struct pos3 *)((u8 *)temp_s1 + 0x3C);
    if (screen_lr_ck(wk) == 0) {
        wk->routine_0++;
    } else if (((temp_s1->routine_0 != ROUTINE_0_MOVE) && (temp_s1->routine_1 != 1)) || ((s8) wk->frm_flags < 0)) {
        wk->routine_0++;
    }
    ef_char_move(wk);
}

void pls19_int5(PLW *wk);
void pls19_int5(PLW *wk) {
    PLW *temp_a3;
    u8 *temp_v1;

    temp_a3 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_a3->cd;
    wk->unk_054_bits = 0;
    wk->unk_058_bits = 0;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_a3->pos_fx_x;
    wk->alpha = 0.75f;
    wk->disp_flags |= 0x20;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_a3->disp_prio;
    wk->dir = temp_a3->dir;
    temp_v1 = temp_a3->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0x2D);
    wk->obj_prio = 6;
    wk->vel_x = 0x86;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x20;
    wk->unk_0A8[0] = 0x20;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
}

extern void (*pls19_mjmp_tbl5__300[2])();
void pls19_mov5();
void pls19_mov5(PLW *wk) {
    pls19_mjmp_tbl5__300[wk->routine_1]();
}

void pls19_mov50(PLW *wk);
void pls19_mov50(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    if (screen_lr_ck(wk) == 0) {
        wk->routine_0 = wk->routine_0 + 1;
        goto block_6;
    }
    if (((temp_s0->routine_0 != ROUTINE_0_MOVE) && (temp_s0->routine_1 != 1)) || ((s8) wk->frm_flags < 0)) {
        wk->routine_0 = wk->routine_0 + 1;
block_6:;
    }
    ef_char_move(wk);
    if (wk->frm_03 == 1) {
        wk->alpha = 0.5f;
    } else {
        wk->alpha = 0.75f;
    }
    if (wk->frm_03 != 2) {
        *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    }
}

void pls19_int6(PLW *wk);
void pls19_int6(PLW *wk) {
    PLW *temp_a3;
    u8 *temp_v1;

    temp_a3 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_a3->cd;
    wk->unk_054_bits = 0;
    wk->unk_058_bits = 0;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_a3->pos_fx_x;
    wk->alpha = 0.5f;
    wk->disp_flags |= 0x20;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_a3->disp_prio;
    wk->dir = temp_a3->dir;
    temp_v1 = temp_a3->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0x2E);
    wk->obj_prio = 7;
    wk->vel_x = 0x86;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x20;
    wk->unk_0A8[0] = 0x20;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
}

extern void (*pls19_mjmp_tbl6__328[2])();
void pls19_mov6();
void pls19_mov6(PLW *wk) {
    pls19_mjmp_tbl6__328[wk->routine_1]();
}

void pls19_mov60(PLW *wk);
void pls19_mov60(PLW *wk) {
    struct pos3 { f32 x, y, z; };
    PLW *temp_s1;

    temp_s1 = wk->owner;
    *(struct pos3 *)((u8 *)wk + 0x3C) = *(struct pos3 *)((u8 *)temp_s1 + 0x3C);
    if (screen_lr_ck(wk) == 0) {
        wk->routine_0++;
    } else if (((temp_s1->routine_0 != ROUTINE_0_MOVE) && (temp_s1->routine_1 != 1)) || ((s8)wk->frm_flags < 0)) {
        wk->routine_0++;
    }
    ef_char_move(wk);
}

void pls19_die(PLW *wk) {
    wk->routine_0 += 1;
}

void pls19_ers(PLW *wk) {
    Push_work();
}
