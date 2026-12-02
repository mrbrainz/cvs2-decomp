#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef struct { f32 a, b, c, d; } V4f;
typedef struct { f32 x, y, z; } V3f;
extern void (*pls2e_jmp_tbl__100[])();
void pls2e_move00();
s32 Push_work();
void pls2e_ers();
void pls2e_die();

void free_set2_00290560(PLW *, s32);
void free_set_002904D0(s32, s32);
void pls2e_set();
void pls2e_set(PLW *arg0, s32 arg1) {
    u32 temp_v1;

    temp_v1 = arg1 & 0xFF;
    switch (temp_v1) {
    case 0:
        free_set2_00290560(arg0, 0);
        return;
    case 1:
        free_set_002904D0((s32) arg0, 1);
        return;
    case 2:
        free_set_002904D0((s32) arg0, 2);
        return;
    case 3:
        free_set_002904D0((s32) arg0, 3);
        return;
    case 4:
        free_set_002904D0((s32) arg0, 4);
        return;
    case 5:
        free_set_002904D0((s32) arg0, 5);
        return;
    case 6:
        free_set_002904D0((s32) arg0, 6);
        /* fallthrough */
    default:
        return;
    }
}

static void pls2e_move(PLW *wk);
void free_set_002904D0(s32 arg0, s32 arg1) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))pls2e_move;
        temp_v0->owner = (void *) (arg0);
        temp_v0->char_id = M2C_FIELD(arg0, s8 *, 1);
        temp_v0->pl_slot = M2C_FIELD(arg0, s8 *, 0x548);
        temp_v0->unk_020 = (s8) arg1;
        temp_v0->work_status = WORK_STATUS_ACTIVE;
        temp_v0->is_square = 0;
        temp_v0->obj_prio = 2;
    }
    pls2e_move(temp_v0);
}

static void pls2e_fr4_move(PLW *wk);
void free_set2_00290560(PLW *arg0, s32 arg1) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 2, 0));
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))pls2e_fr4_move;
        temp_v0->owner = arg0;
        temp_v0->char_id = (s8) arg0->char_id;
        temp_v0->pl_slot = (s8) arg0->slot;
        temp_v0->is_square = 0;
        temp_v0->unk_020 = (s8) arg1;
        temp_v0->work_status = WORK_STATUS_ACTIVE;
    }
}

extern s16 scroll_work[];
extern void (*pls2e_fr4_jmp_tbl__63[])();
static void pls2e_fr4_move(PLW *wk) {
    s32 temp_a1_2;
    PLW *temp_a1;

    temp_a1 = wk->owner;
    if (wk->char_id != temp_a1->char_id) {
        Push_work(wk);
        return;
    }
    wk->obj_prio = 7;
    wk->sort_prio = (s8) (temp_a1->sort_prio - 1);
    wk->disp_flags = (s32) temp_a1->disp_flags;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_a1 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_a1 + 0x48);
    wk->pos_x = (s16) scroll_work[0x3];
    temp_a1_2 = temp_a1->ground_y + 0x51;
    wk->pos_y = temp_a1_2 + scroll_work[0x2a] / 2;
    pls2e_fr4_jmp_tbl__63[wk->routine_0](wk, temp_a1_2);
}

void pls2e_fr4_int();
void pls2e_fr4_int(PLW *wk) {
    PLW *temp_s1;
    u8 *temp_v1;

    temp_s1 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s1->cd;
    wk->dir = 0;
    temp_v1 = temp_s1->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0);
    wk->unk_054_bits = 0;
    wk->unk_058_bits = 0;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = (s16) temp_s1->disp_prio;
    wk->disp_on = 1;
    wk->timer = 0xA;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_INVSRCALPHA;
}

void pls2e_fr4_mov();
void pls2e_fr4_mov(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    s16 temp_v1;

    fa_wk_1C = (void *)wk;
    temp_v1 = fa_wk_1C->v;
    if (temp_v1 == 0) {
        if (M2C_FIELD(Sys, s16 *, 0x11C) == 0) {
            wk->routine_0 += 1;
            wk->disp_on = 0;
        }
    } else {
        fa_wk_1C->v = (s16) (temp_v1 - 1);
    }
}

extern void (*pls2e_mvjmp_tbl__87[])();
static void pls2e_move(PLW *wk) {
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
        pls2e_mvjmp_tbl__87[wk->unk_020](wk);
    }
}

void pls2e_move00(PLW *wk) {
    pls2e_jmp_tbl__100[wk->routine_0]();
}

extern void (*pls2e_jmp_tbl1__105[])();
void pls2e_move01();
void pls2e_move01(PLW *wk) {
    pls2e_jmp_tbl1__105[wk->routine_0]();
}

extern void (*pls2e_jmp_tbl2__110[])();
void pls2e_move02();
void pls2e_move02(PLW *wk) {
    pls2e_jmp_tbl2__110[wk->routine_0]();
}

extern void (*pls2e_jmp_tbl3__115[])();
void pls2e_move03();
void pls2e_move03(PLW *wk) {
    pls2e_jmp_tbl3__115[wk->routine_0]();
}

extern void (*pls2e_jmp_tbl4__120[])();
void pls2e_move04();
void pls2e_move04(PLW *wk) {
    pls2e_jmp_tbl4__120[wk->routine_0]();
}

extern void (*pls2e_jmp_tbl5__125[])();
void pls2e_move05();
void pls2e_move05(PLW *wk) {
    pls2e_jmp_tbl5__125[wk->routine_0]();
}

extern void (*pls2e_jmp_tbl6__130[])();
void pls2e_move06();
void pls2e_move06(PLW *wk) {
    pls2e_jmp_tbl6__130[wk->routine_0]();
}

s32 fptosi(f32);
void pls2e_int(PLW *wk);
void pls2e_int(PLW *wk) {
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
    wk->blend_dst = BLEND_ONE;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x20;
    wk->unk_0A8[0] = 0x20;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
}

extern void (*pls2e_mjmp_tbl0__145[2])();
void pls2e_mov();
void pls2e_mov(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        pls2e_mjmp_tbl0__145[wk->routine_1]();
    }
}

void pls2e_mov00();
void pls2e_mov00(PLW *wk) {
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
void pls2e_mov01();
void pls2e_mov01(PLW *wk) {
    if (screen_lr_ck() == 0) {
        wk->routine_0 += 1;
    }
}

void pls2e_int1(PLW *wk);
void pls2e_int1(PLW *wk) {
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

extern void (*pls2e_mjmp_tbl0__181[2])();
void pls2e_mov1();
void pls2e_mov1(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        pls2e_mjmp_tbl0__181[wk->routine_1]();
    }
}

void pls2e_mov10();
void pls2e_mov10(PLW *wk) {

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

void pls2e_mov11();
void pls2e_mov11(PLW *wk) {
    if (screen_lr_ck() == 0) {
        wk->routine_0 += 1;
    }
}

void pls2e_int2(PLW *wk);
void pls2e_int2(PLW *wk) {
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
    wk->obj_prio = 3;
}

extern void (*pls2e_mjmp_tbl2__216[])();
void pls2e_mov2();
void pls2e_mov2(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        pls2e_mjmp_tbl2__216[wk->routine_1]();
    }
}

void pls2e_mov20();
void pls2e_mov20(PLW *wk) {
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

void pls2e_mov21();
void pls2e_mov21(PLW *wk) {
    u8 *temp_v1;
    PLW *hp_owner = wk->owner;

    if ((s8) wk->frm_flags < 0) {
        wk->routine_1 += 1;
        temp_v1 = hp_owner->cd->anim;
        ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0xF);
    }
    ef_char_move(wk);
}

void pls2e_mov22();
void pls2e_mov22(PLW *wk) {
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

void pls2e_int3(PLW *wk);
void pls2e_int3(PLW *wk) {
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

extern void (*pls2e_mjmp_tbl0__261[])();
void pls2e_mov3();
void pls2e_mov3(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        pls2e_mjmp_tbl0__261[wk->routine_1]();
    }
}

void pls2e_mov30();
void pls2e_mov30(PLW *wk) {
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

void pls2e_mov31();
void pls2e_mov31(PLW *wk) {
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

void pls2e_mov32();
void pls2e_mov32(PLW *wk) {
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

void pls2e_int4(PLW *wk);
void pls2e_int4(PLW *wk) {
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

extern void (*pls2e_mjmp_tbl4__307[2])();
void pls2e_mov4();
void pls2e_mov4(PLW *wk) {
    pls2e_mjmp_tbl4__307[wk->routine_1]();
}

void pls2e_mov40(PLW *wk);
void pls2e_mov40(PLW *wk) {
    struct pos3 { f32 x, y, z; };
    PLW *temp_s1;

    temp_s1 = wk->owner;
    *(struct pos3 *)((u8 *)wk + 0x3C) = *(struct pos3 *)((u8 *)temp_s1 + 0x3C);
    if (screen_lr_ck(wk) == 0) {
        wk->routine_0 += 1;
    } else {
        if (!((temp_s1->routine_0 == ROUTINE_0_MOVE || temp_s1->routine_1 == 1) &&
              *(s8 *)((u8 *)temp_s1 + 0xB1) != 1)) {
            wk->routine_0 += 1;
        }
    }
    ef_char_move(wk);
}

void pls2e_int5(PLW *wk);
void pls2e_int5(PLW *wk) {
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

extern void (*pls2e_mjmp_tbl5__330[2])();
void pls2e_mov5();
void pls2e_mov5(PLW *wk) {
    pls2e_mjmp_tbl5__330[wk->routine_1]();
}

void pls2e_mov50(PLW *wk);
void pls2e_mov50(PLW *wk) {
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
        *(s32 *)&wk->alpha = 0x3F000000;
    } else {
        *(s32 *)&wk->alpha = 0x3F400000;
    }
    if (wk->frm_03 != 2) {
        *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    }
}

void pls2e_int6(PLW *wk);
void pls2e_int6(PLW *wk) {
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

extern void (*pls2e_mjmp_tbl6__358[2])();
void pls2e_mov6();
void pls2e_mov6(PLW *wk) {
    pls2e_mjmp_tbl6__358[wk->routine_1]();
}

void pls2e_mov60(PLW *wk);
void pls2e_mov60(PLW *wk) {
    struct pos3 { f32 x, y, z; };
    PLW *temp_s1;

    temp_s1 = wk->owner;
    *(struct pos3 *)((u8 *)wk + 0x3C) = *(struct pos3 *)((u8 *)temp_s1 + 0x3C);
    if (screen_lr_ck(wk) == 0) {
        wk->routine_0 = wk->routine_0 + 1;
    } else if (((temp_s1->routine_0 != ROUTINE_0_MOVE) && (temp_s1->routine_1 != 1)) || ((s8) M2C_FIELD(wk, s8 *, 0xB3) < 0)) {
        wk->routine_0 = wk->routine_0 + 1;
    }
    ef_char_move(wk);
}

void pls2e_die(PLW *wk) {
    wk->routine_0 += 1;
}

void pls2e_ers(PLW *wk) {
    Push_work();
}
