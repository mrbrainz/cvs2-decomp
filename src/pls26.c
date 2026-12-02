#include "common.h"
#include "plw.h"
#include "m2c.h"
static void ty01_ofst_sub(PLW *wk);
typedef struct { f32 x, y, z; } V3f;
typedef struct { f32 a, b, c, d; } V4f;
extern void (*type00_mov_tbl__66[])();
void type00_mov_002880B0();
void pls26_ers();
void pls26_die();

extern void (*pls26_jmp_tbl__44[])();
static void pls26_move(PLW *wk);
extern void (*pls26_ty00_tbl__54[])();
extern void (*pls26_ty01_tbl__89[])();
extern void (*pls26_ty02_tbl__118[])();
extern void (*type02_mov_tbl__130[2])();
extern void (*pls26_ty03_tbl__146[])();
extern void (*pls26_ty04_tbl__164[])();
extern void (*pls26_ty05_tbl__181[])();
extern void (*pls26_ty06_tbl__199[])();
extern void (*pls26_ty07_tbl__227[])();
extern void (*pls26_ty08_tbl__246[])();
extern void (*pls26_ty09_tbl__262[])();
extern void (*pls26_ty0A_tbl__273[])();
extern void (*pls26_ty0B_tbl__292[])();
extern void (*pls26_ty0C_tbl__308[])();
/* type0C_int reads s16 {x, y} pairs at %lo(pls26_ty0C_tbl__308 + 0xC) + i*4: that is type0C_tbl__313 - 4
 * (0x3937CC is the pls26_ers entry of the function table), i.e. type0C_tbl__313[i - 1] (D28). */
extern s16 type0C_tbl__313[][2];
extern void (*pls26_ty0D_tbl__328[])();
s32 pls26_set(PLW *arg0, s32 arg1, s32 arg2);
s32 pls26_set(PLW *arg0, s32 arg1, s32 arg2) {
    extern void pls26_move();
    PLW *temp_v0;
    struct Vec { f32 x, y, z; };

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(PLW *), 0x10) = pls26_move;
        temp_v0->owner = arg0;
        temp_v0->char_id = (s8) arg0->char_id;
        temp_v0->pl_slot = (s8) arg0->slot;
        temp_v0->is_square = 0;
        temp_v0->unk_020 = (s8) arg1;
        temp_v0->unk_021 = (s8) arg2;
        temp_v0->work_status = WORK_STATUS_ACTIVE;
        *(struct Vec *)&temp_v0->pos_fx_x = *(struct Vec *)&arg0->pos_fx_x;
    }
    return (s32) temp_v0;
}

static void pls26_move(PLW *wk) {
    PLW *temp_a2;
    PLW *temp_a3;
    s8 temp_a1;

    temp_a2 = wk->owner;
    temp_a1 = wk->char_id;
    temp_a3 = temp_a2->opp;
    if ((temp_a1 != temp_a2->char_id) || ((u8) temp_a2->unk_190[2] != 0)) {
        Push_work(wk);
        return;
    }
    if ((u8) temp_a3->unk_1A3[1] == 0) {
        pls26_jmp_tbl__44[wk->unk_020](wk);
    }
}

void type00_move_00287F40();
void type00_move_00287F40(PLW *wk) {
    if ((u16) wk->owner->sp_id != SP_ATH_NEW_PSYCHO_REFLECTOR) {
        Push_work();
        return;
    }
    pls26_ty00_tbl__54[wk->routine_0]();
}

void type00_int_00287FA0(PLW *wk);
void type00_int_00287FA0(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0x16);
    wk->scale_x = temp_s0->scale_x;
    wk->scale_y = temp_s0->scale_y;
    wk->scale_z = (f32) temp_s0->scale_z;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s0 + 0x60);
    wk->disp_flags = temp_s0->disp_flags;
    wk->obj_prio = 2;
    wk->sort_prio = -3;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_on = 1;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void type00_mov_002880B0(PLW *wk) {
    type00_mov_tbl__66[wk->routine_1]();
}

void ty00_m00_002880D0();
void ty00_m00_002880D0(PLW *wk) {
    u8 *temp_v1;
    PLW *hp_owner = wk->owner;

    wk->routine_1 += 1;
    wk->timer = 0x12;
    temp_v1 = hp_owner->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0x16);
}

void ty00_m01_00288100();
void ty00_m01_00288100(PLW *wk) {
    PLW *temp_s0;
    s16 temp_v1;
    u8 *temp_v1_2;

    temp_s0 = wk->owner;
    ef_char_move();
    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->routine_1 += 1;
        wk->timer = 0x12;
        temp_v1_2 = temp_s0->cd->anim;
        ef_char_set(wk, &temp_v1_2[M2C_FIELD(temp_v1_2, s32 *, 0xC)], 0x17);
    }
}

void ty00_m02_00288180();
void ty00_m02_00288180(PLW *wk) {
    s16 temp_v1;

    ef_char_move();
    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
    }
}

void type01_move_002881D0();
void type01_move_002881D0(PLW *wk) {
    if ((u16) wk->owner->sp_id != SP_ATH_NEW_PSYCHO_REFLECTOR) {
        Push_work();
        return;
    }
    pls26_ty01_tbl__89[wk->routine_0]();
}

void type01_int_00288230(PLW *wk);
void type01_int_00288230(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0x19);
    wk->scale_x = 0.5f * temp_s0->scale_x;
    wk->scale_y = 0.5f * temp_s0->scale_y;
    wk->scale_z = (f32) (0.5f * temp_s0->scale_z);
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s0 + 0x60);
    wk->disp_flags = temp_s0->disp_flags;
    wk->obj_prio = 2;
    wk->sort_prio = -2;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_on = 1;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
    wk->timer = 0x12;
    ty01_ofst_sub(wk);
}

void type01_mov_00288360();
void type01_mov_00288360(PLW *wk) {
    s16 temp_v1;

    ef_char_move();
    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
        return;
    }
    ty01_ofst_sub(wk);
}

extern u8 ty01_pos_tbl__110[];
static void ty01_ofst_sub(PLW *wk) {
    PLW *temp_a3;

    temp_a3 = wk->owner;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_a3->pos_fx_x;
    if (wk->dir != 0) {
        wk->pos_x = wk->pos_x - (((s32 *)ty01_pos_tbl__110)[temp_a3->frm_02]);
    } else {
        wk->pos_x = wk->pos_x + (((s32 *)ty01_pos_tbl__110)[temp_a3->frm_02]);
    }
        wk->pos_y += ((s16 *)(ty01_pos_tbl__110 + 2))[temp_a3->frm_02 * 2];
}

void type02_move_00288460();
void type02_move_00288460(PLW *wk) {
    if ((u16) wk->owner->sp_id != SP_ATH_NEW_PSYCHO_REFLECTOR) {
        Push_work();
        return;
    }
    pls26_ty02_tbl__118[wk->routine_0]();
}

void type02_int_002884C0(PLW *wk);
void type02_int_002884C0(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0x15);
    wk->scale_x = temp_s0->scale_x;
    wk->scale_y = temp_s0->scale_y;
    wk->scale_z = (f32) temp_s0->scale_z;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s0 + 0x60);
    wk->disp_flags = temp_s0->disp_flags;
    wk->obj_prio = temp_s0->obj_prio;
    wk->sort_prio = -1;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_on = 1;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void type02_mov_002885D0();
void type02_mov_002885D0(PLW *wk) {
    type02_mov_tbl__130[wk->routine_1]();
}

void ty02_m00();
void ty02_m00(PLW *wk) {
    u8 *temp_v1;
    PLW *hp_owner = wk->owner;

    wk->routine_1 += 1;
    temp_v1 = hp_owner->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0x15);
}

void ty02_m01();
void ty02_m01(PLW *wk) {
    ef_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
    }
}

void type03_move_00288660();
void type03_move_00288660(PLW *wk) {
    pls26_ty03_tbl__146[wk->routine_0]();
}

void type03_int_00288680(PLW *wk);
void type03_int_00288680(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0x18);
    wk->scale_x = temp_s0->scale_x;
    wk->scale_y = temp_s0->scale_y;
    wk->scale_z = (f32) temp_s0->scale_z;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s0 + 0x60);
    wk->disp_flags = temp_s0->disp_flags;
    wk->obj_prio = temp_s0->obj_prio;
    wk->sort_prio = 1;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_on = 1;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_INVSRCALPHA;
}

s32 fptosi(f32);
void type03_mov_00288790();
void type03_mov_00288790(void *arg0) {
    struct { s8 p[0x27]; s8 v; } *fa_arg0_27;
    struct { s8 p[0x42]; s16 v; } *fa_arg0_42;
    struct { s8 p[0xb0]; s8 v; } *fa_arg0_B0;
    struct { s8 p[0x2]; s8 v; } *fa_arg0_2;
    struct { s8 p[0x4]; s8 v; } *fa_arg0_4;
    fa_arg0_4 = (void *)arg0;
    fa_arg0_2 = (void *)arg0;
    fa_arg0_B0 = (void *)arg0;
    fa_arg0_42 = (void *)arg0;
    fa_arg0_27 = (void *)arg0;
    ef_char_move();
    if (M2C_FIELD(arg0, s8 *, 0xB3) < 0) {
        fa_arg0_4->v = (s8) (fa_arg0_4->v + 1);
        fa_arg0_2->v = 0;
    }
    if (fa_arg0_B0->v != 0) {
        fa_arg0_B0->v = 0;
        fa_arg0_27->v = 1;
        fa_arg0_42->v = (s16) (fa_arg0_42->v + fptosi(64.0f * M2C_FIELD(arg0, f32 *, 0x4C)));
    }
}

void type04_move_00288810();
void type04_move_00288810(PLW *wk) {
    pls26_ty04_tbl__164[wk->routine_0]();
}

void type04_int_00288830(PLW *wk);
void type04_int_00288830(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0x1A);
    wk->scale_x = temp_s0->scale_x;
    wk->scale_y = temp_s0->scale_y;
    wk->scale_z = (f32) temp_s0->scale_z;
    wk->alpha = 0.5f;
    wk->disp_flags = temp_s0->disp_flags;
    wk->obj_prio = 2;
    wk->sort_prio = -1;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_on = 1;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->pos_y += (s16)(64.0f * wk->scale_y);
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void type04_mov_00288940(PLW *wk) {
    PLW *temp_s1;

    temp_s1 = wk->owner;
    ef_char_move();
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s1->pos_fx_x;
    wk->pos_y = wk->pos_y + fptosi(64.0f * wk->scale_y);
    if ((temp_s1->timer == 0) || ((u16)temp_s1->sp_id == SP_ATH_CRYSTAL_SHOOT)) {
        wk->routine_0++;
        wk->disp_on = 0;
    }
}

void type05_move_002889E0();
void type05_move_002889E0(PLW *wk) {
    pls26_ty05_tbl__181[wk->routine_0]();
}

void type05_int_00288A00(PLW *wk);
void type05_int_00288A00(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0x1F);
    wk->scale_x = temp_s0->scale_x;
    wk->scale_y = temp_s0->scale_y;
    M2C_FIELD(wk, f32 *, 0x50) = (f32) M2C_FIELD(temp_s0, f32 *, 0x50);
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s0 + 0x60);
    wk->disp_flags = temp_s0->disp_flags;
    wk->obj_prio = 2;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_on = 1;
    wk->pos_y += (s16)(40.0f * wk->scale_y);
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->timer = 0xA;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void type05_mov_00288B10();
void type05_mov_00288B10(PLW *wk) {
    s16 temp_v1;

    ef_char_move();
    wk->scale_x = (f32) (wk->scale_x - 0.1f);
    wk->scale_y = (f32) (wk->scale_y - 0.1f);
    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
    }
}

void type06_move();
void type06_move(PLW *wk) {
    pls26_ty06_tbl__199[wk->routine_0]();
}

void type06_int(PLW *wk);
void type06_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;
    s32 t;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], (u8) wk->unk_021 + 0x1E);
    wk->scale_x = temp_s0->scale_x;
    wk->scale_y = temp_s0->scale_y;
    wk->scale_z = temp_s0->scale_z;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s0 + 0x60);
    wk->disp_flags = temp_s0->disp_flags | 0x20;
    wk->obj_prio = temp_s0->obj_prio;
    wk->sort_prio = -1;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_on = 1;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    if (wk->dir != 0) {
        t = (s32)(9.0f * wk->scale_x);
        wk->pos_x = wk->pos_x - t;
    } else {
        t = (s32)(9.0f * wk->scale_x);
        wk->pos_x = wk->pos_x + t;
    }
    wk->pos_y += (s16)(40.0f * wk->scale_y);
    wk->disp_on = temp_s0->frm_02;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_INVSRCALPHA;
    if ((u8) wk->unk_021 != 0) {
        wk->alpha = 0.35f;
    } else {
        wk->alpha = 1.0f;
    }
}

void type06_mov(PLW *wk);
void type06_mov(PLW *wk) {
    PLW *temp_s0;
    u16 temp_a0;

    temp_s0 = wk->owner;
    ef_char_move();
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->blend_dst = BLEND_ONE;
    wk->obj_prio = temp_s0->obj_prio;
    wk->sort_prio = -1;
    if (wk->dir != 0) {
        wk->pos_x = wk->pos_x - fptosi(9.0f * wk->scale_x);
    } else {
        wk->pos_x = wk->pos_x + fptosi(9.0f * wk->scale_x);
    }
        wk->pos_y = wk->pos_y + fptosi(38.0f * wk->scale_y);
    wk->disp_on = temp_s0->frm_02;
    if ((temp_s0->air_flag == AIR_GROUND) || ((temp_a0 = (u16) temp_s0->sp_id, (temp_a0 != 3)) && (temp_a0 != 8))) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
    }
}

void type07_move();
void type07_move(PLW *wk) {
    pls26_ty07_tbl__227[wk->routine_0]();
}

void type07_int(PLW *wk);
void type07_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;
    s32 t;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0x20);
    wk->scale_x = temp_s0->scale_x;
    wk->scale_y = temp_s0->scale_y;
    M2C_FIELD(wk, f32 *, 0x50) = (f32) M2C_FIELD(temp_s0, f32 *, 0x50);
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s0 + 0x60);
    t = temp_s0->disp_flags;
    wk->disp_flags = t;
    t = temp_s0->obj_prio;
    wk->obj_prio = t;
    wk->sort_prio = -1;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_on = 1;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    if (wk->dir == 0) {
        t = (s32)(24.0f * wk->scale_x); wk->pos_x = wk->pos_x - t;
    } else {
        t = (s32)(24.0f * wk->scale_x); wk->pos_x = wk->pos_x + t;
    }
    t = (s32)(116.0f * wk->scale_y);
    wk->pos_y = wk->pos_y + t;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void type07_mov();
void type07_mov(PLW *wk) {
    ef_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
    }
}

void type08_move();
void type08_move(PLW *wk) {
    pls26_ty08_tbl__246[wk->routine_0]();
}

void type08_int(PLW *wk);
void type08_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], (s32) (u8) wk->unk_021);
    wk->scale_x = temp_s0->scale_x;
    wk->scale_y = temp_s0->scale_y;
    wk->scale_z = (f32) temp_s0->scale_z;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s0 + 0x60);
    wk->disp_flags = temp_s0->disp_flags;
    wk->obj_prio = 2;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_on = 1;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void type08_mov(PLW *wk);
void type08_mov(PLW *wk) {
    typedef struct {
        f32 x;
        f32 y;
        f32 z;
    } Position;

    PLW *temp_v0;

    temp_v0 = wk->owner;
    *(Position *)((u8 *)wk + 0x3C) = *(Position *)((u8 *)temp_v0 + 0x3C);
    ef_char_move();
    if ((s8)wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
    }
}

void type09_move();
void type09_move(PLW *wk) {
    pls26_ty09_tbl__262[wk->routine_0]();
}

void type09_mov();
void type09_mov(PLW *wk) {
    ef_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
    }
}

void type0A_move();
void type0A_move(PLW *wk) {
    pls26_ty0A_tbl__273[wk->routine_0]();
}

void type0A_int(PLW *wk);
void type0A_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;
    s32 t;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], (u8) wk->unk_021);
    wk->scale_x = temp_s0->scale_x;
    wk->scale_y = temp_s0->scale_y;
    wk->scale_z = temp_s0->scale_z;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s0 + 0x60);
    wk->disp_flags = temp_s0->disp_flags | 0x20;
    wk->obj_prio = 2;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_on = 1;
    wk->vel_x = 0x20000;
    wk->vel_y = -0x10000;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    if (wk->dir != 0) {
        wk->vel_x = -wk->vel_x;
        t = (s32)(50.0f * wk->scale_x);
        wk->pos_x = wk->pos_x - t;
    } else {
        t = (s32)(50.0f * wk->scale_x);
        wk->pos_x = wk->pos_x + t;
    }
    wk->pos_y += (s16)(110.0f * wk->scale_y);
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->timer = 0xA;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_INVSRCALPHA;
}

void type0A_mov();
void type0A_mov(PLW *wk) {
    s16 temp_v1;

    wk->pos_fx_x = (s32) (wk->pos_fx_x + wk->vel_x);
    wk->pos_fx_y = (s32) (wk->pos_fx_y + wk->vel_y);
    wk->alpha = (f32) (wk->alpha - 0.1f);
    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
    }
}

void type0B_move();
void type0B_move(PLW *wk) {
    pls26_ty0B_tbl__292[wk->routine_0]();
}

void type0B_int(PLW *wk);
void type0B_int(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_s1;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    temp_s1 = temp_s0->shell;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0x3E);
    wk->scale_x = temp_s0->scale_x;
    wk->scale_y = temp_s0->scale_y;
    wk->scale_z = (f32) temp_s0->scale_z;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s0 + 0x60);
    wk->disp_flags = temp_s0->disp_flags | 0x20;
    wk->obj_prio = 2;
    wk->sort_prio = -1;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_on = 1;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s1->pos_fx_x;
    wk->link = temp_s1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void type0B_mov(void *arg0);
void type0B_mov(void *arg0) {
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 0x14);
    { struct vec3 { f32 x, y, z; }; *(struct vec3 *)((char *)arg0 + 0x3C) = *(struct vec3 *)((char *)temp_s0 + 0x3C); }
    M2C_FIELD(arg0, s8 *, 0xA4) = (s8) M2C_FIELD(temp_s0, s8 *, 0xA4);
    ef_char_move();
    if (M2C_FIELD(temp_s0, s8 *, 4) >= 2) {
        M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
        M2C_FIELD(arg0, s8 *, 2) = 0;
    }
}

void type0C_move();
void type0C_move(PLW *wk) {
    pls26_ty0C_tbl__308[wk->routine_0]();
}

void type0C_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0x3A);
    wk->scale_x = temp_s0->scale_x;
    wk->scale_y = temp_s0->scale_y;
    M2C_FIELD(wk, f32 *, 0x50) = (f32) M2C_FIELD(temp_s0, f32 *, 0x50);
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s0 + 0x60);
    wk->disp_flags = temp_s0->disp_flags | 0x20;
    wk->obj_prio = 2;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_on = 1;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    if (temp_s0->dir == 0) {
        wk->pos_x += type0C_tbl__313[temp_s0->frm_02 - 1][0];
    } else {
        wk->pos_x -= type0C_tbl__313[temp_s0->frm_02 - 1][0];
    }
    wk->pos_y += type0C_tbl__313[temp_s0->frm_02 - 1][1];
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void type0C_mov();
void type0C_mov(PLW *wk) {
    ef_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
    }
}

void type0D_move();
void type0D_move(PLW *wk) {
    pls26_ty0D_tbl__328[wk->routine_0]();
}

void type0D_int(PLW *wk);
void type0D_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], (s32) (u8) wk->unk_021);
    wk->scale_x = temp_s0->scale_x;
    wk->scale_y = temp_s0->scale_y;
    wk->scale_z = (f32) temp_s0->scale_z;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s0 + 0x60);
    wk->disp_flags = temp_s0->disp_flags;
    wk->obj_prio = 2;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_on = 1;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void type0D_mov(PLW *wk);
void type0D_mov(PLW *wk) {
    struct pos3 { f32 x, y, z; };
    PLW *temp_s0;

    temp_s0 = wk->owner;
    *(struct pos3 *)((u8 *)wk + 0x3C) = *(struct pos3 *)((u8 *)temp_s0 + 0x3C);
    ef_char_move();
    if (((s8) wk->frm_flags < 0) || (temp_s0->frm_02 == 0)) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
        pl_sd_stop(temp_s0);
    }
}

void pls26_die(PLW *wk) {
    wk->routine_0 += 1;
    pls26_ers(wk);
}

void pls26_ers(PLW *wk) {
    Push_work();
}
