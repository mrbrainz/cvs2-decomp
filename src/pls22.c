#include "common.h"
#include "plw.h"
#include "m2c.h"
void type04_mov_00286830(PLW *wk);
static void pls22_init_comn(void *arg0, void *arg1);
typedef struct { f32 a, b, c, d; } V4f;
typedef struct { f32 x, y, z; } V3f;
s32 Push_work();
void pls22_ers();

static void pls22_move();
s32 pls22_set();
s32 pls22_set(PLW *arg0, s32 arg1, s32 arg2) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        temp_v0->work_status = WORK_STATUS_ACTIVE;
        temp_v0->move = (void (*)(PLW *))pls22_move;
        temp_v0->unk_020 = (s8) arg1;
        temp_v0->unk_021 = (s8) arg2;
        temp_v0->owner = arg0;
        temp_v0->char_id = (s8) arg0->char_id;
        temp_v0->pl_slot = (s8) arg0->slot;
        temp_v0->is_square = 0;
        temp_v0->obj_prio = (s8) arg0->obj_prio;
        temp_v0->sort_prio = (s8) (arg0->sort_prio - 1);
    }
    return (s32) temp_v0;
}

void pls22_set2(void *arg0, s8 arg1);
void pls22_set2(void *arg0, s8 arg1) {
    void *temp_a0;
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, void (**)(), 0x10) = pls22_move;
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg1;
        temp_a0 = M2C_FIELD(arg0, void **, 0x18);
        M2C_FIELD(temp_v0, void **, 0x18) = temp_a0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(temp_a0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(temp_a0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, void **, 0x14) = arg0;
        M2C_FIELD(temp_v0, s8 *, 0x24) = (s8) M2C_FIELD(temp_a0, s8 *, 0x24);
        M2C_FIELD(temp_v0, s8 *, 0x8B) = (s8) (M2C_FIELD(temp_a0, s8 *, 0x8B) - 1);
    }
}

static void pls22_move2(PLW *wk);
s32 pls22_cyc_set();
s32 pls22_cyc_set(PLW *arg0, s32 arg1) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        temp_v0->work_status = WORK_STATUS_ACTIVE;
        temp_v0->move = (void (*)(PLW *))pls22_move2;
        temp_v0->unk_020 = (s8) arg1;
        temp_v0->owner = arg0;
        temp_v0->char_id = (s8) arg0->char_id;
        temp_v0->pl_slot = (s8) arg0->slot;
        temp_v0->is_square = 0;
        temp_v0->obj_prio = (s8) arg0->obj_prio;
        temp_v0->sort_prio = (s8) (arg0->sort_prio - 1);
    }
    return (s32) temp_v0;
}

s32 special_req_ck();
extern void (*pls22_jmp_tbl__56[])();
static void pls22_move();
static void pls22_move(PLW *wk) {
    if (wk->char_id != wk->owner->char_id) {
        Push_work();
        return;
    }
    if (special_req_ck() == 0) {
        pls22_jmp_tbl__56[wk->unk_020](wk);
    }
}

extern void (*type00_jmp_tbl__66[])();
void type00_move_00285EB0(PLW *wk);
void type00_move_00285EB0(PLW *wk) {
    PLW *temp_a3;

    temp_a3 = wk->owner;
    wk->disp_flags = temp_a3->disp_flags;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_a3 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_a3 + 0x48);
    wk->obj_prio = 2;
    wk->sort_prio = -1;
    type00_jmp_tbl__66[wk->routine_0](wk);
}

static void pls22_char_set();
void type00_int_00285F30(void *arg0);
void type00_int_00285F30(void *arg0) {
    s32 temp_s0;
    void *temp_s1;

    temp_s0 = M2C_FIELD(arg0, s32 *, 0x18);
    temp_s1 = M2C_FIELD(arg0, void **, 0x14);
    M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
    pls22_init_comn(arg0, (void *)temp_s0);
    pls22_char_set(arg0, 6);
    M2C_FIELD(arg0, s8 *, 0xA4) = (s8) M2C_FIELD(temp_s0, s8 *, 0xA4);
    { struct vec3 { f32 x, y, z; }; *(struct vec3 *)((char *)arg0 + 0x3C) = *(struct vec3 *)((char *)temp_s1 + 0x3C); }
    M2C_FIELD(arg0, s16 *, 0x1C) = 0xA;
    M2C_FIELD(arg0, s16 *, 0x1E) = 0xA;
}

void type00_mov_00285FC0(PLW *wk);
void type00_mov_00285FC0(PLW *wk) {
    struct pos3 { f32 x, y, z; };
    u8 *link;
    f32 fx;
    f32 fy;
    f32 fz;

    link = *(u8 **)((u8 *)wk + 0x14);
    *(struct pos3 *)((u8 *)wk + 0x3C) = *(struct pos3 *)((u8 *)link + 0x3C);
    ef_char_move();
    if (*(s8 *)(link + 0x4) >= 2) {
        *(s8 *)((u8 *)wk + 0x4) += 1;
    }
}

extern void (*type01_jmp_tbl__81[])();
void type01_move_00286030(PLW *wk);
void type01_move_00286030(PLW *wk) {
    PLW *temp_a1;
    PLW *temp_a2;

    temp_a1 = wk->owner;
    temp_a2 = wk->link;
    wk->disp_flags = temp_a1->disp_flags;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_a1 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_a1 + 0x48);
    wk->obj_prio = temp_a2->obj_prio;
    wk->sort_prio = temp_a2->sort_prio;
    type01_jmp_tbl__81[wk->routine_0](wk);
}

void type01_mov_00286140(s32 a0, s32 a1);
void type01_int_002860B0(void *arg0);
void type01_int_002860B0(void *arg0) {
    s32 temp_s0;
    s8 temp_a1;
    void *temp_s1;

    temp_s0 = M2C_FIELD(arg0, s32 *, 0x18);
    temp_s1 = M2C_FIELD(arg0, void **, 0x14);
    M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
    pls22_init_comn(arg0, (void *)temp_s0);
    pls22_char_set(arg0, 7);
    temp_a1 = M2C_FIELD(temp_s0, s8 *, 0xA4);
    M2C_FIELD(arg0, s8 *, 0xA4) = temp_a1;
    { struct vec3 { f32 x, y, z; }; *(struct vec3 *)((char *)arg0 + 0x3C) = *(struct vec3 *)((char *)temp_s1 + 0x3C); }
    M2C_FIELD(arg0, s16 *, 0x1C) = 0x3C;
    M2C_FIELD(arg0, s16 *, 0x1E) = -1;
    type01_mov_00286140((s32) arg0, (s32) temp_a1);
}

void type01_mov_00286140(s32 a0, s32 a1) {
    PLW *wk = (PLW *)a0;
    s16 temp_v1;
    PLW *temp_s1;

    temp_s1 = wk->link;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s1->pos_fx_x;
    if (temp_s1->hitstop2 == 0) {
        ef_char_move();
        temp_v1 = wk->timer;
        if (temp_v1 > 0) {
            wk->timer = temp_v1 - 1;
        }
        if (temp_s1->routine_0 >= 2) {
            if ((temp_s1->hit_flag != HIT_LANDED) && (wk->timer > 0x14)) {
                wk->timer = 0x14;
            }
            wk->routine_0 += 1;
        }
    }
}

void type01_die(PLW *wk);
void type01_die(PLW *wk) {
    s16 temp_a1;
    s16 temp_v0;
    s16 temp_v1;

    temp_a1 = wk->timer2;
    if (temp_a1 == -1) {
        temp_v1 = wk->timer - 1;
        wk->timer = temp_v1;
        if (temp_v1 <= 0) {
            wk->timer = 0x10;
            wk->timer2 = 0x10;
            return;
        }
        ef_char_move(wk);
        return;
    }
    temp_v0 = wk->timer - 1;
    wk->timer = temp_v0;
    if (temp_v0 <= 0) {
        Push_work(wk);
        return;
    }
    ef_char_move(wk);
    wk->disp_flags |= 0x20;
    {
        f32 r = 1.0f / (f32)wk->timer2;
        wk->alpha = (f32)wk->timer * r;
    }
}

extern void (*type02_jmp_tbl__116[])();
void type02_move_002862D0(PLW *wk);
void type02_move_002862D0(PLW *wk) {
    PLW *temp_a3;
    s32 temp_a2;

    temp_a3 = wk->owner;
    temp_a2 = temp_a3->disp_flags;
    wk->disp_flags = temp_a2;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_a3 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_a3 + 0x48);
    wk->obj_prio = 2;
    wk->sort_prio = -1;
    type02_jmp_tbl__116[wk->routine_0](wk, 2, temp_a2, temp_a3);
}

s32 fptosi(f32);
void type02_mov_00286430(PLW *wk);
void type02_int_00286350(PLW *wk);
void type02_int_00286350(PLW *wk) {
    PLW *temp_s1;
    PLW *temp_s2;

    temp_s1 = wk->owner;
    temp_s2 = wk->link;
    wk->routine_0 += 1;
    pls22_init_comn(wk, temp_s1);
    pls22_char_set(wk, 8);
    wk->dir = temp_s1->dir;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s2->pos_fx_x;
    if (wk->dir == 0) {
        wk->pos_x = wk->pos_x + fptosi(8.0f * wk->scale_x);
    } else {
        wk->pos_x = wk->pos_x - fptosi(8.0f * wk->scale_x);
    }
    wk->timer = 0xA;
    wk->timer2 = 0xA;
    type02_mov_00286430(wk);
}

void type02_mov_00286430(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->link;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    if (wk->dir == 0) {
        wk->pos_x = wk->pos_x + fptosi(8.0f * wk->scale_x);
    } else {
        wk->pos_x = wk->pos_x - fptosi(8.0f * wk->scale_x);
    }
    ef_char_move(wk);
    if (temp_s0->routine_0 >= 2) {
        wk->routine_0 += 1;
    }
}

extern void (*type03_jmp_tbl__137[])();
void type03_move_002864F0(PLW *wk);
void type03_move_002864F0(PLW *wk) {
    PLW *temp_a3;
    s32 temp_a2;

    temp_a3 = wk->owner;
    temp_a2 = temp_a3->disp_flags;
    wk->disp_flags = temp_a2;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_a3 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_a3 + 0x48);
    wk->obj_prio = 2;
    wk->sort_prio = -1;
    type03_jmp_tbl__137[wk->routine_0](wk, 2, temp_a2, temp_a3);
}

void type03_mov_002866C0();
void type03_int_00286570(PLW *wk);
void type03_int_00286570(PLW *wk) {
    PLW *temp_s0;
    s16 var_v1_2;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    pls22_init_comn(wk, temp_s0);
    pls22_char_set(wk, (((u8)wk->unk_021 & 1) == 0) ? 6 : 8);
    wk->dir = temp_s0->dir;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    if (!((u8) wk->unk_021 & 1)) {
        var_v1_2 = fptosi(64.0f * temp_s0->scale_x);
    } else {
        var_v1_2 = fptosi(56.0f * wk->scale_x);
    }
    if (wk->dir == 0) {
        var_v1_2 = -var_v1_2;
    }
    wk->pos_x += var_v1_2;
    if (!((u8) wk->unk_021 & 0x80)) {
        wk->vel_x = (wk->dir == 0) ? -0x30000 : 0x30000;
        wk->timer = 0x10;
    } else {
        wk->vel_x = (wk->dir == 0) ? -0x30000 : 0x30000;
        wk->timer = 0x1C;
    }
    wk->timer2 = 0xA;
    type03_mov_002866C0(wk);
}

void type03_mov_002866C0(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    struct { s8 p[0x3c]; s32 v; } *fa_wk_3C;
    s16 temp_v1;

    fa_wk_3C = (void *)wk;
    fa_wk_1C = (void *)wk;
    ef_char_move();
    fa_wk_3C->v = (s32) (fa_wk_3C->v + wk->vel_x);
    temp_v1 = fa_wk_1C->v - 1;
    fa_wk_1C->v = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->routine_0 += 1;
        fa_wk_1C->v = (s16) M2C_FIELD(wk, s16 *, 0x1E);
    }
}

extern void (*type04_jmp_tbl__169[])();
void type04_move_00286730(PLW *wk);
void type04_move_00286730(PLW *wk) {
    struct { s8 p[0x4c]; s64 v; } *fa_wk_4C;
    struct { s8 p[0x60]; s64 v; } *fa_wk_60;
    struct { s8 p[0x68]; s64 v; } *fa_wk_68;
    PLW *temp_a1;

    fa_wk_68 = (void *)wk;
    fa_wk_60 = (void *)wk;
    fa_wk_4C = (void *)wk;
    temp_a1 = wk->owner;
    wk->disp_flags = temp_a1->disp_flags;
    { struct vec4 { f32 x,y,z,w; }; *(struct vec4 *)((u8 *)wk + 0x60) = *(struct vec4 *)((u8 *)temp_a1 + 0x60); }
    { struct vec3 { f32 x,y,z; }; *(struct vec3 *)((u8 *)wk + 0x48) = *(struct vec3 *)((u8 *)temp_a1 + 0x48); }
    wk->obj_prio = temp_a1->obj_prio;
    wk->sort_prio = temp_a1->sort_prio - 1;
    type04_jmp_tbl__169[wk->routine_0](wk, temp_a1);
}

void type04_int_002867B0(PLW *wk);
void type04_int_002867B0(PLW *wk) {
    struct pos3 { f32 x, y, z; };
    PLW *temp_s0;
    f32 f2;
    f32 f1;
    f32 f0;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    pls22_init_comn(wk, temp_s0);
    pls22_char_set(wk, 9);
    wk->dir = temp_s0->dir;
    *(struct pos3 *)((u8 *)wk + 0x3C) = *(struct pos3 *)((u8 *)temp_s0 + 0x3C);
    type04_mov_00286830(wk);
}

void type04_mov_00286830(PLW *wk) {
    PLW *temp_a2;
    s8 temp_a1;

    temp_a2 = wk->owner;
    if (((s8) wk->frm_flags < 0) || (temp_a2->routine_0 != ROUTINE_0_MOVE) || (temp_a2->routine_1 != 0) || ((temp_a1 = temp_a2->routine_2, (temp_a1 != 7)) && (temp_a1 != 8))) {
        Push_work(wk);
        return;
    }
    if (temp_a2->hitstop2 == 0) {
        ef_char_move(wk);
    }
}

extern void (*type05_jmp_tbl__192[])();
void type05_move_002868B0(PLW *wk);
void type05_move_002868B0(PLW *wk) {
    struct { s8 p[0x4c]; s64 v; } *fa_wk_4C;
    struct { s8 p[0x60]; s64 v; } *fa_wk_60;
    struct { s8 p[0x68]; s64 v; } *fa_wk_68;
    PLW *temp_a1;

    fa_wk_68 = (void *)wk;
    fa_wk_60 = (void *)wk;
    fa_wk_4C = (void *)wk;
    temp_a1 = wk->owner;
    wk->disp_flags = temp_a1->disp_flags;
    { struct vec4 { f32 x,y,z,w; }; *(struct vec4 *)((u8 *)wk + 0x60) = *(struct vec4 *)((u8 *)temp_a1 + 0x60); }
    { struct vec3 { f32 x,y,z; }; *(struct vec3 *)((u8 *)wk + 0x48) = *(struct vec3 *)((u8 *)temp_a1 + 0x48); }
    type05_jmp_tbl__192[wk->routine_0](wk, temp_a1);
}

void type05_mov_00286A60();
typedef struct { f32 x, y, z; } V3f_22;
void type05_int_00286920(PLW *wk);
void type05_int_00286920(PLW *wk) {
    PLW *temp_s0;
    s16 var_a2;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    pls22_init_comn(wk, temp_s0);
    pls22_char_set(wk, 7);
    wk->dir = temp_s0->dir;
    if (wk->unk_020 == 5) {
        wk->dir = temp_s0->dir;
        var_a2 = fptosi(72.0f * temp_s0->scale_x);
        wk->obj_prio = 4;
        wk->sort_prio = temp_s0->sort_prio + 1;
    } else {
        wk->dir = temp_s0->dir ^ 1;
        var_a2 = -fptosi(48.0f * temp_s0->scale_x);
        wk->obj_prio = 2;
        wk->sort_prio = temp_s0->sort_prio - 1;
    }
    if (temp_s0->dir == 0) {
        var_a2 = -var_a2;
    }
    *(V3f_22 *)&wk->pos_fx_x = *(V3f_22 *)&temp_s0->pos_fx_x;
    wk->pos_x += var_a2;
    wk->timer = 0x3C;
    wk->timer2 = -1;
    type05_mov_00286A60(wk);
}

void type05_mov_00286A60(PLW *wk) {
    PLW *temp_s1;
    s16 temp_v1;

    temp_s1 = wk->link;
    if ((u8) wk->owner->unk_190[2] != 0) {
        wk->routine_0 += 1;
        wk->routine_1 = 0;
        wk->routine_2 = 0;
        wk->step = 0;
        wk->timer = 0;
        return;
    }
    if (temp_s1->hitstop2 == 0) {
        ef_char_move();
        temp_v1 = wk->timer;
        if (temp_v1 > 0) {
            wk->timer = temp_v1 - 1;
        }
        if (temp_s1->routine_0 >= 2) {
            wk->routine_0 += 1;
        }
    }
}

void type05_die(PLW *wk);
void type05_die(PLW *wk) {
    s16 temp_a1;
    s16 temp_v0;
    s16 temp_v1;

    temp_a1 = wk->timer2;
    if (temp_a1 == -1) {
        temp_v1 = wk->timer - 1;
        wk->timer = temp_v1;
        if (temp_v1 <= 0) {
            wk->timer = 0x10;
            wk->timer2 = 0x10;
            return;
        }
        ef_char_move(wk);
        return;
    }
    temp_v0 = wk->timer - 1;
    wk->timer = temp_v0;
    if (temp_v0 <= 0) {
        Push_work(wk);
        return;
    }
    ef_char_move(wk);
    wk->disp_flags |= 0x20;
    {
        f32 r = 1.0f / (f32)wk->timer2;
        wk->alpha = (f32)wk->timer * r;
    }
}

void pls22_die();
void pls22_die(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    struct { s8 p[0x28]; s32 v; } *fa_wk_28;
    struct { s8 p[0x60]; f32 v; } *fa_wk_60;
    s16 temp_v0;

    fa_wk_60 = (void *)wk;
    fa_wk_28 = (void *)wk;
    fa_wk_1C = (void *)wk;
    temp_v0 = fa_wk_1C->v - 1;
    fa_wk_1C->v = temp_v0;
    if ((s16) temp_v0 <= 0) {
        Push_work();
        return;
    }
    ef_char_move();
    fa_wk_28->v = (s32) (fa_wk_28->v | 0x20);
    fa_wk_60->v = (f32) ((f32) fa_wk_1C->v * (1.0f / (f32) M2C_FIELD(wk, s16 *, 0x1E)));
}

void pls22_ers(PLW *wk) {
    Push_work();
}

extern void (*pls222_jmp_tbl__242[])();
static void pls22_move2(PLW *wk) {
    PLW *o = wk->owner;

    wk->disp_flags = o->disp_flags;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)o + 0x60);
    *(V3f *)&wk->scale_x = *(V3f *)&o->scale_x;
    wk->obj_prio = o->obj_prio;
    wk->sort_prio = o->sort_prio - 1;
    if (wk->char_id != o->char_id) {
        Push_work(wk);
        return;
    }
    if (special_req_ck() == 0) {
        pls222_jmp_tbl__242[wk->routine_0](wk);
    }
}

void pls22_int2(void *arg0);
void pls22_int2(void *arg0) {
    s16 var_v1;
    s32 temp_s1;

    temp_s1 = M2C_FIELD(arg0, s32 *, 0x18);
    M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
    pls22_init_comn(arg0, (void *)temp_s1);
    pls22_char_set(arg0, 2);
    M2C_FIELD(arg0, s8 *, 0xA4) = (s8) (M2C_FIELD(temp_s1, s8 *, 0xA4) ^ 1);
    { struct vec3 { f32 x, y, z; }; *(struct vec3 *)((char *)arg0 + 0x3C) = *(struct vec3 *)((char *)temp_s1 + 0x3C); }
    if (M2C_FIELD(arg0, s8 *, 0xA4) == 0) {
        var_v1 = M2C_FIELD(arg0, s16 *, 0x3E) - fptosi(6.0f * M2C_FIELD(arg0, f32 *, 0x48));
        M2C_FIELD(arg0, s16 *, 0x3E) = var_v1;
    } else {
        var_v1 = M2C_FIELD(arg0, s16 *, 0x3E) + fptosi(6.0f * M2C_FIELD(arg0, f32 *, 0x48));
        M2C_FIELD(arg0, s16 *, 0x3E) = var_v1;
    }
}

void pls22_mov2();
void pls22_mov2(PLW *wk) {
    ef_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
    }
}

struct effect_vec3 { f32 x,y,z; };
struct effect_vec4 { f32 x,y,z,w; };
static void pls22_init_comn(void *arg0, void *arg1) {
    u8 *dst = (u8 *)arg0;
    u8 *src = (u8 *)arg1;

    dst[0x05] = 0;
    dst[0x02] = 1;
    dst[0x22] = 0;

    *(s32 *)(dst + 0xA0) = *(s32 *)(src + 0xA0);
    *(s32 *)(dst + 0x28) = *(s32 *)(src + 0x28);

    *(struct effect_vec4 *)(dst + 0x60) = *(struct effect_vec4 *)(src + 0x60);

    *(struct effect_vec3 *)(dst + 0x48) = *(struct effect_vec3 *)(src + 0x48);

    dst[0xA5] = 1;
    *(s16 *)(dst + 0xA6) = *(s16 *)(src + 0xA6);
    dst[0x26] = 4;
    dst[0x27] = 1;
}

static void pls22_char_set(PLW *arg0, s32 arg1) {
    u8 *temp_v1;

    temp_v1 = arg0->owner->cd->anim;
    ef_char_set(arg0, temp_v1 + M2C_FIELD(temp_v1, s32 *, 0xC), arg1);
}
