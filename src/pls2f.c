#include "common.h"
#include "plw.h"
#include "m2c.h"
static void ef2f_fire_sub_ini(PLW *wk);
typedef struct { f32 a, b, c, d; } V4f;
typedef struct { f32 x, y, z; } V3f;
static void pls2f_char_set();
static void type03_mv00();
void pls2f_mv_com00();
extern void (*ef2f_fire_jmp_tbl__416[])();
static void ef2f_fire_move();
void type04_mov_002924E0();
s32 ef_char_move();
static void type03_mv01();
s32 Push_work();
void pls2f_die();
void efct_die_00293360();
void ef2f_fire_die();

static void pls2f_move(PLW *arg0);
void * Pull_work();
extern void (*pls2f_jmp_tbl__58[])();
extern void (*type00_move_jmp_tbl__68[])();
extern void (*type00_mv_jmp__85[2])();
extern void (*type01_move_jmp_tbl__99[])();
extern void (*type02_move_jmp_tbl__114[])();
extern void (*type02_mv_jmp__128[])();
extern void (*type03_move_jmp_tbl__153[])();
extern void (*type04_move_jmp_tbl__180[])();
extern void (*type05_move_jmp_tbl__193[])();
extern void (*type05_mv_jmp__209[])();
extern void (*type06_move_jmp_tbl__260[])();
extern void (*type06_mv_jmp__274[])();
extern void (*type07_move_jmp_tbl__308[])();
void * Pull_work();
extern void (*free_jmp_tbl__369[])(void *);
void *pl2f_wire_efct(void *arg0, s8 arg1);
void *pl2f_wire_efct(void *arg0, s8 arg1) {
    extern void pls2f_move(PLW *);
    s64 temp_s0;
    void *temp_v0;
    s8 *p = (s8 *)arg0 + 0x3C0;
    s8 *q = p + 0x20;

    temp_s0 = arg1;
    p[0x20] = (s8) (p[0x20] + 1);
    if (temp_s0 == 0) {
        if (*q & 7) {
            return 0;
        }
        goto block_4;
    }
block_4:
    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, void (**)(PLW *), 0x10) = pls2f_move;
        M2C_FIELD(temp_v0, s8 *, 0x20) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x22) = (s8) ((temp_s0 == 0) ? 0x4E : 0x4B);
        M2C_FIELD(temp_v0, s32 *, 0x3C) = (s32) (M2C_FIELD(arg0, s32 *, 0x3C) + M2C_FIELD(arg0, s32 *, 0x3D0));
        M2C_FIELD(temp_v0, s16 *, 0x42) = (s16) M2C_FIELD(arg0, s16 *, 0x20E);
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x24) = 5;
        M2C_FIELD(temp_v0, s8 *, 0x8B) = (s8) (M2C_FIELD(arg0, s8 *, 0x8B) + 1);
    }
    return temp_v0;
}

s32 pls2f_set();
s32 pls2f_set(PLW *arg0, s32 arg1, s32 arg2) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, void (**)(PLW *), 0x10) = pls2f_move;
        M2C_FIELD(temp_v0, s8 *, 0x20) = (s8) arg1;
        M2C_FIELD(temp_v0, s8 *, 0x21) = (s8) arg2;
        M2C_FIELD(temp_v0, PLW **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) arg0->char_id;
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) arg0->slot;
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x24) = 2;
        M2C_FIELD(temp_v0, s8 *, 0x8B) = (s8) (arg0->sort_prio - 1);
    }
    return (s32) temp_v0;
}

static void pls2f_move(PLW *arg0) {
    s8 temp_a1;
    void *temp_a2;
    void *temp_v1;

    temp_v1 = M2C_FIELD(arg0, void **, 0x18);
    temp_a1 = arg0->char_id;
    temp_a2 = M2C_FIELD(temp_v1, void **, 0x3B0);
    if (temp_a1 != M2C_FIELD(temp_v1, s8 *, 1)) {
        Push_work(arg0, temp_a1, temp_a2);
        return;
    }
    if (M2C_FIELD(temp_a2, u8 *, 0x1A4) == 0) {
        pls2f_jmp_tbl__58[arg0->unk_020](arg0, temp_a1, temp_a2);
    }
}

void type00_move_00291BE0(PLW *wk);
void type00_move_00291BE0(PLW *wk) {
    PLW *temp_a2;
    s32 temp_a1;

    temp_a2 = wk->owner;
    temp_a1 = temp_a2->disp_flags;
    wk->disp_flags = temp_a1;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_a2 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_a2 + 0x48);
    wk->obj_prio = 2;
    wk->sort_prio = temp_a2->sort_prio + 1;
    type00_move_jmp_tbl__68[wk->routine_0](wk);
}

static void pls2f_init_comn(s32 arg0, s32 arg1);
static void pls2f_init_comn(s32 arg0, s32 arg1);
static void pls2f_init_comn(s32 arg0, s32 arg1);
static void pls2f_init_comn(s32 arg0, s32 arg1);
extern s16 scroll_work[];
void type00_int_00291C60(PLW *wk);
void type00_int_00291C60(PLW *wk) {
    PLW *owner;
    s16 *sw;
    s16 x;
    s16 limit;

    owner = wk->owner;
    sw = scroll_work;
    pls2f_init_comn((s32) wk, (s32) owner);
    wk->unk_022 = 0;
    pls2f_char_set(wk, 0x56);
    if (owner->dir == 0) {
        x = owner->pos_x - 0x40;
        limit = sw[0x1A] - 0xA0;
        if (x <= limit) {
            x = limit;
        }
    } else {
        x = owner->pos_x + 0x40;
        limit = sw[0x1B] + 0xA0;
        if (x >= limit) {
            x = limit;
        }
    }
    wk->pos_x = x;
    wk->pos_y = owner->ground_y + 0xF0;
}

void type00_mov_00291D40();
void type00_mov_00291D40(PLW *wk) {
    if (screen_lr_ck(wk) == 0) {
        wk->routine_0 += 1;
        wk->work_status = WORK_STATUS_HIT;
        return;
    }
    type00_mv_jmp__85[wk->routine_1](wk);
}

void type00_mv00();
void type00_mv00(void *a0) {
    if (M2C_FIELD(M2C_FIELD(a0, void **, 0x18), u8 *, 0x3DC) == 1) {
        M2C_FIELD(a0, s8 *, 5) = (s8) (M2C_FIELD(a0, s8 *, 5) + 1);
        pls2f_char_set(a0, (void *)0x57);
        return;
    }
    ef_char_move();
}

void type01_move_00291DF0(PLW *wk);
void type01_move_00291DF0(PLW *wk) {
    PLW *temp_a2;
    s32 temp_a1;

    temp_a2 = wk->owner;
    temp_a1 = temp_a2->disp_flags;
    wk->disp_flags = temp_a1;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_a2 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_a2 + 0x48);
    wk->obj_prio = 5;
    wk->sort_prio = temp_a2->sort_prio + 1;
    type01_move_jmp_tbl__99[wk->routine_0](wk, temp_a1, temp_a2);
}

void type01_int_00291E70(PLW *wk);
void type01_int_00291E70(PLW *wk) {
    pls2f_init_comn((s32) wk, (s32) wk->owner);
    pls2f_char_set(wk, wk->unk_022);
}

s32 screen_lr_ck();
void type01_mov_00291EB0();
void type01_mov_00291EB0(PLW *wk) {
    if (screen_lr_ck() == 0) {
        wk->routine_0 += 1;
        wk->work_status = WORK_STATUS_HIT;
        return;
    }
    pls2f_mv_com00(wk);
}

void type02_move_00291F00(PLW *wk);
void type02_move_00291F00(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    wk->disp_flags = temp_s0->disp_flags;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s0 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->obj_prio = 2;
    wk->sort_prio = temp_s0->sort_prio - 1;
    type02_move_jmp_tbl__114[wk->routine_0](wk);
    wk->disp_prio = temp_s0->disp_prio;
    if ((u8) temp_s0->unk_3D7[0xB] == 1) {
        wk->disp_prio += 2;
    }
}

void type02_int_00291FD0();
void type02_int_00291FD0(void *arg0) {
    s32 temp_a2;
    s32 temp_a3;
    void *temp_s0;
    void *temp_s1;

    temp_s0 = M2C_FIELD(arg0, void **, 0x18);
    temp_s1 = M2C_FIELD(temp_s0, void **, 0x3B0);
    pls2f_init_comn((s32) arg0, (s32) temp_s0);
    M2C_FIELD(arg0, s8 *, 0x22) = 0;
    if (M2C_FIELD(temp_s0, s8 *, 0xA4) == 0) {
        M2C_FIELD(arg0, s16 *, 0x3E) = M2C_FIELD(temp_s0, s16 *, 0x3E) - 0x33;
    } else {
        M2C_FIELD(arg0, s16 *, 0x3E) = M2C_FIELD(temp_s0, s16 *, 0x3E) + 0x33;
    }
    M2C_FIELD(arg0, s16 *, 0x42) = (s16) (M2C_FIELD(temp_s0, s16 *, 0x20E) + 0x3B);
    temp_a3 = M2C_FIELD(temp_s1, s32 *, 0x3C);
    temp_a2 = (s32) (temp_a3 - M2C_FIELD(temp_s0, s32 *, 0x3C)) >> 6;
    M2C_FIELD(arg0, s32 *, 0x90) = temp_a2;
    M2C_FIELD(arg0, s32 *, 0x98) = 0;
    M2C_FIELD(arg0, s32 *, 0x94) = 0x30000;
    M2C_FIELD(arg0, s32 *, 0x9C) = 0xFFFF6000;
    pls2f_char_set((s32) arg0, 0x4F, temp_a2, temp_a3);
}

void type02_mov_00292080();
void type02_mov_00292080(PLW *wk) {
    if (screen_lr_ck(wk) == 0) {
        wk->routine_0 += 1;
        wk->work_status = WORK_STATUS_HIT;
        return;
    }
    type02_mv_jmp__128[wk->routine_1](wk);
}

static void pls2f_rate_sub();
void type02_mv00();
void type02_mv00(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_s1;

    temp_s0 = wk->owner;
    temp_s1 = temp_s0->opp;
    pls2f_rate_sub();
    if (wk->pos_y < temp_s0->ground_y) {
        wk->routine_1 += 1;
        wk->pos_y = temp_s0->ground_y;
        wk->pos_y_frac = 0;
        wk->vel_x = (s32) (temp_s1->pos_fx_x - temp_s0->pos_fx_x) >> 6;
        wk->vel_y = 0x40000;
        wk->acc_y = -0x8000;
    }
    ef_char_move(wk);
}

void type02_mv01();
void type02_mv01(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_s1;

    temp_s0 = wk->owner;
    temp_s1 = temp_s0->opp;
    pls2f_rate_sub();
    if (wk->pos_y < temp_s0->ground_y) {
        wk->routine_1 += 1;
        wk->pos_y = temp_s0->ground_y;
        wk->pos_y_frac = 0;
        wk->vel_x = (s32) (temp_s1->pos_fx_x - temp_s0->pos_fx_x) >> 7;
        wk->vel_y = 0x20000;
        wk->acc_y = -0x4000;
    }
    ef_char_move(wk);
}

M2C_UNK pshl2f1_exp0_pull(PLW *);
M2C_UNK pshl2f1_exp1_pull(PLW *);
static void pls2f_rate_sub();
void type02_mv02();
void type02_mv02(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    pls2f_rate_sub();
    if (wk->pos_y < temp_s0->ground_y) {
        wk->routine_0 += 1;
        wk->pos_y = temp_s0->ground_y;
        wk->pos_y_frac = 0;
        pshl2f1_exp0_pull(wk);
        pshl2f1_exp1_pull(wk);
        pshl2f1_exp1_pull(wk);
    }
    ef_char_move(wk);
}

void type03_move_002922B0(PLW *wk);
void type03_move_002922B0(PLW *wk) {
    PLW *temp_a2;
    s32 temp_a1;

    temp_a2 = wk->owner;
    temp_a1 = temp_a2->disp_flags;
    wk->disp_flags = temp_a1;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_a2 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_a2 + 0x48);
    wk->obj_prio = 2;
    wk->sort_prio = temp_a2->sort_prio - 1;
    type03_move_jmp_tbl__153[wk->routine_0](wk, temp_a1, temp_a2);
}

void type03_int_00292330(PLW *wk);
void type03_int_00292330(PLW *wk) {
    pls2f_init_comn((s32) wk, (s32) wk->owner);
    pls2f_char_set(wk, wk->unk_022);
}

void type03_mov_00292370();
void type03_mov_00292370(PLW *wk) {
    if (wk->routine_1 == 0) {
        type03_mv00(wk);
        return;
    }
    type03_mv01();
}

static void type03_mv00(s32 a0) {
    if (M2C_FIELD(M2C_FIELD(a0, void **, 0x18), s8 *, 0xB3) < 0) {
        M2C_FIELD(a0, s8 *, 5) = (s8) (M2C_FIELD(a0, s8 *, 5) + 1);
        M2C_FIELD(a0, s8 *, 0x22) = (s8) (M2C_FIELD(a0, s8 *, 0x22) + 2);
        pls2f_char_set(a0, (s32) M2C_FIELD(a0, s8 *, 0x22));
        return;
    }
    ef_char_move();
}

static void type03_mv01(PLW *wk) {
    ef_char_move();
}

void type04_move_00292420(PLW *wk);
void type04_move_00292420(PLW *wk) {
    PLW *temp_a2;
    s32 temp_a1;

    temp_a2 = wk->owner;
    temp_a1 = temp_a2->disp_flags;
    wk->disp_flags = temp_a1;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_a2 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_a2 + 0x48);
    wk->obj_prio = 2;
    wk->sort_prio = temp_a2->sort_prio - 1;
    type04_move_jmp_tbl__180[wk->routine_0](wk, temp_a1, temp_a2);
}

void type04_int_002924A0(PLW *wk);
void type04_int_002924A0(PLW *wk) {
    pls2f_init_comn((s32) wk, (s32) wk->owner);
    pls2f_char_set(wk, wk->unk_022);
}

void type04_mov_002924E0(PLW *wk) {
    ef_char_move();
}

void type05_move_002924F0(PLW *wk);
void type05_move_002924F0(PLW *wk) {
    PLW *temp_s0;
    s32 temp_a1;

    temp_s0 = wk->owner;
    temp_a1 = temp_s0->disp_flags;
    wk->disp_flags = temp_a1;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s0 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->obj_prio = 2;
    wk->sort_prio = temp_s0->sort_prio - 1;
    type05_move_jmp_tbl__193[wk->routine_0](wk);
    wk->disp_prio = temp_s0->disp_prio;
    if ((u8) temp_s0->unk_3D7[0xB] == 1) {
        wk->disp_prio += 2;
    }
}

extern s8 type05_char_tbl__201[8];
extern u32 type05_ofs_tbl__200[];
void type05_int_002925C0(PLW *wk);
void type05_int_002925C0(PLW *wk) {
    PLW *temp_a1;
    PLW *temp_s0;
    s8 temp_a2;

    temp_a1 = wk->owner;
    temp_s0 = temp_a1->opp;
    pls2f_init_comn((s32) wk, (s32) temp_a1);
    wk->disp_on = 0;
    temp_a2 = temp_s0->dir;
    wk->pos_x = temp_s0->pos_x + ((temp_a2 != 0) ? -8 : 8);
    wk->pos_y = temp_s0->pos_y + 0x4F;
    wk->unk_022 = type05_char_tbl__201[(u8) wk->unk_021];
    pls2f_char_set((s32) wk, wk->unk_022);
    wk->vel_x = type05_ofs_tbl__200[(u8) wk->unk_021 * 2];
    wk->vel_y = type05_ofs_tbl__200[(u8) wk->unk_021 * 2 + 1];
    wk->acc_x = 0;
    wk->acc_y = 0;
    wk->timer = 0x28;
}

void type05_mov_00292690();
void type05_mov_00292690(PLW *wk) {
    if (screen_lr_ck(wk) == 0) {
        wk->routine_0 += 1;
        return;
    }
    wk->disp_on = 1;
    type05_mv_jmp__209[wk->routine_1](wk);
}

static void type05_pos_set(PLW *wk);
static void type05_rate_set(void *arg0);
void type05_mv00(PLW *wk);
void type05_mv00(PLW *wk) {
    PLW *temp_a1;
    PLW *temp_s0;
    s32 x;
    u32 Rnd();

    temp_a1 = wk->owner;
    temp_s0 = temp_a1->opp;
    if (--wk->timer < 0) {
        wk->routine_1 += 1;
        if (temp_s0->down_flag == 0) {
            wk->routine_1 += 1;
            wk->timer = 0x18;
            type05_rate_set(wk);
            return;
        }
        wk->routine_0 += 1;
        wk->disp_on = 0;
        x = (s16)((Rnd() & 0x3F) - 0x20);
        ef_bomb_set(wk, x, (s16)((Rnd() & 0x3F) - 0x20));
        if ((u8)wk->unk_021 == 0) {
            pl_explose_sd(temp_s0);
        }
    } else {
        if (temp_a1->routine_1 == 3) {
            wk->routine_1 = 2;
            wk->timer = 0x18;
            type05_rate_set(wk);
            return;
        }
        type05_pos_set(wk);
        ef_char_move(wk);
    }
}

void type05_mv01();
void type05_mv01(PLW *wk) {
    if ((s8) wk->frm_flags >= 0) {
        ef_char_move();
        return;
    }
    wk->routine_0 += 1;
}

void type05_mv02();
void type05_mv02(PLW *wk) {
    s16 temp_v1;

    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 >= 0) {
        pls2f_rate_sub();
        ef_char_move(wk);
        return;
    }
    wk->routine_0 += 1;
}

static void type05_pos_set(PLW *wk) {
    PLW *own;
    PLW *opp;
    u8 *hit;
    s16 *box;
    s16 x;

    own = wk->owner;
    opp = own->opp;
    hit = own->cd->hit;
    box = (s16 *)(hit + *(s32 *)(hit + *(s32 *)(hit + 0x10) + opp->char_id * 4));
    box += own->frame->unk_0F[1] * 4;
    wk->dir = opp->dir;
    x = box[0] + (s16)(wk->vel_x >> 16);
    if (wk->dir != 0) {
        x = -x;
    }
    wk->pos_x = opp->pos_x + x;
    wk->pos_y = (s16)(wk->vel_y >> 16) + (opp->pos_y + box[1]);
}

extern s32 type05_rate_tbl__254[];
static void type05_rate_set(void *arg0) {
    s8 idx;
    s32 off;

    idx = Rnd() & 3;
    off = idx * 4;
    M2C_FIELD(arg0, s32 *, 0x90) = type05_rate_tbl__254[off];
    M2C_FIELD(arg0, s32 *, 0x98) = type05_rate_tbl__254[off + 1];
    M2C_FIELD(arg0, s32 *, 0x94) = type05_rate_tbl__254[off + 2];
    M2C_FIELD(arg0, s32 *, 0x9C) = type05_rate_tbl__254[off + 3];
}

void type06_move_00292A10(PLW *wk);
void type06_move_00292A10(PLW *wk) {
    PLW *temp_a2;
    s32 temp_a1;

    temp_a2 = wk->owner;
    temp_a1 = temp_a2->disp_flags;
    wk->disp_flags = temp_a1;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_a2 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_a2 + 0x48);
    wk->obj_prio = 2;
    wk->sort_prio = temp_a2->sort_prio - 1;
    if (M2C_FIELD(Sys, s16 *, 0x11C) == -1) {
        Push_work(wk);
        return;
    }
    type06_move_jmp_tbl__260[wk->routine_0](wk);
}

void type06_int_00292AC0();
void type06_int_00292AC0(void *arg0) {
    void *temp_s0;
    void *temp_s2;

    temp_s0 = M2C_FIELD(arg0, void **, 0x18);
    temp_s2 = M2C_FIELD(temp_s0, void **, 0x3B0);
    pls2f_init_comn((s32) arg0, (s32) temp_s0);
    M2C_FIELD(arg0, s8 *, 0x22) = 0;
    pls2f_char_set((s32) arg0, 0x4F);
    M2C_FIELD(arg0, s32 *, 0x90) = (s32) ((s32) (M2C_FIELD(temp_s2, s32 *, 0x3C) - M2C_FIELD(temp_s0, s32 *, 0x3C)) >> 7);
    M2C_FIELD(arg0, s32 *, 0x98) = 0;
    M2C_FIELD(arg0, s32 *, 0x94) = 0x30000;
    M2C_FIELD(arg0, s32 *, 0x9C) = 0xFFFF6000;
    if (M2C_FIELD(temp_s0, s8 *, 0xA4) == 0) {
        M2C_FIELD(arg0, s16 *, 0x3E) = M2C_FIELD(temp_s0, s16 *, 0x3E) - 0x33;
    } else {
        M2C_FIELD(arg0, s16 *, 0x3E) = M2C_FIELD(temp_s0, s16 *, 0x3E) + 0x33;
    }
    M2C_FIELD(arg0, s16 *, 0x42) = (s16) (M2C_FIELD(temp_s0, s16 *, 0x20E) + 0x3B);
}

void type06_mov_00292B70();
void type06_mov_00292B70(PLW *wk) {
    if (screen_lr_ck(wk) == 0) {
        wk->routine_0 += 1;
        wk->work_status = WORK_STATUS_HIT;
        return;
    }
    if (special_req_ck() == 0) {
        type06_mv_jmp__274[wk->routine_1](wk);
    }
}

void type06_mv00();
void type06_mv00(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_s1;

    temp_s0 = wk->owner;
    temp_s1 = temp_s0->opp;
    pls2f_rate_sub();
    if (wk->pos_y < temp_s0->ground_y) {
        wk->routine_1 += 1;
        wk->pos_y = temp_s0->ground_y;
        wk->pos_y_frac = 0;
        wk->vel_x = (s32) (temp_s1->pos_fx_x - temp_s0->pos_fx_x) >> 7;
        wk->vel_y = 0x40000;
        wk->acc_y = -0x8000;
    }
    ef_char_move(wk);
}

void type06_mv01();
void type06_mv01(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_s1;

    temp_s0 = wk->owner;
    temp_s1 = temp_s0->opp;
    pls2f_rate_sub();
    if (wk->pos_y < temp_s0->ground_y) {
        wk->routine_1 += 1;
        wk->pos_y = temp_s0->ground_y;
        wk->pos_y_frac = 0;
        wk->vel_x = (s32) (temp_s1->pos_fx_x - temp_s0->pos_fx_x) >> 8;
        wk->vel_y = 0x20000;
        wk->acc_y = -0x4000;
    }
    ef_char_move(wk);
}

void type06_mv02();
void type06_mv02(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    pls2f_rate_sub();
    if (wk->pos_y < temp_s0->ground_y) {
        wk->routine_1 += 1;
        wk->pos_y = temp_s0->ground_y;
        wk->pos_y_frac = 0;
        CpSnd_cw_vo_Req(wk, 0x51);
        wk->timer = 8;
        ef_bomb_set(wk, 0, 0);
        return;
    }
    ef_char_move(wk);
}

void type06_mv03();
void type06_mv03(PLW *wk) {
    s16 temp_v1;

    wk->disp_on = 0;
    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 <= 0) {
        wk->routine_0 += 1;
        wk->routine_1 = 0;
    }
}

void type07_move_00292E10(PLW *wk);
void type07_move_00292E10(PLW *wk) {
    PLW *temp_s0;
    s32 temp_a1;

    temp_s0 = wk->owner;
    temp_a1 = temp_s0->disp_flags;
    wk->disp_flags = temp_a1;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s0 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->obj_prio = 2;
    wk->sort_prio = temp_s0->sort_prio - 1;
    type07_move_jmp_tbl__308[wk->routine_0](wk);
    wk->disp_prio = temp_s0->disp_prio;
    if ((u8) temp_s0->unk_3D7[0xB] == 1) {
        wk->disp_prio += 2;
    }
}

void type07_int_00292EE0();
void type07_int_00292EE0(void *arg0) {
    s32 temp_s0;

    temp_s0 = M2C_FIELD(arg0, s32 *, 0x18);
    pls2f_init_comn((s32) arg0, temp_s0);
    M2C_FIELD(arg0, s8 *, 0x22) = 0;
    pls2f_char_set((s32) arg0, 0x4F);
    M2C_FIELD(arg0, s32 *, 0x90) = 0;
    M2C_FIELD(arg0, s32 *, 0x98) = 0;
    M2C_FIELD(arg0, s32 *, 0x94) = 0x60000;
    M2C_FIELD(arg0, s32 *, 0x9C) = 0xFFFF6000;
    if (M2C_FIELD(temp_s0, s8 *, 0xA4) == 0) {
        M2C_FIELD(arg0, s16 *, 0x3E) = M2C_FIELD(temp_s0, s16 *, 0x3E) - 0x33;
    } else {
        M2C_FIELD(arg0, s16 *, 0x3E) = M2C_FIELD(temp_s0, s16 *, 0x3E) + 0x33;
    }
    M2C_FIELD(arg0, s16 *, 0x42) = (s16) (M2C_FIELD(temp_s0, s16 *, 0x20E) + 0x3B);
}

void type07_mov_00292F80();
void type07_mov_00292F80(PLW *wk) {
    PLW *temp_s1;

    temp_s1 = wk->owner;
    if (screen_lr_ck(wk) == 0) {
        wk->routine_0 += 1;
        wk->work_status = WORK_STATUS_HIT;
        return;
    }
    pls2f_rate_sub(wk);
    if (wk->pos_y < temp_s1->ground_y) {
        wk->routine_0 += 1;
        wk->pos_y = temp_s1->ground_y;
        wk->pos_y_frac = 0;
        pshl2f1_exp0_pull(wk);
        pshl2f1_exp1_pull(wk);
        pshl2f1_exp1_pull(wk);
    }
    ef_char_move(wk);
}

void pls2f_die(PLW *wk) {
    Push_work();
}

void pls2f_ers(PLW *wk) {
    Push_work();
}

static void pls2f_char_set(PLW *arg0, s32 arg1) {
    u8 *temp_v1;

    temp_v1 = arg0->owner->cd->anim;
    ef_char_set(arg0, temp_v1 + M2C_FIELD(temp_v1, s32 *, 0xC), arg1);
}

struct effect_vec3 { f32 x,y,z; };
struct effect_vec4 { f32 x,y,z,w; };
static void pls2f_init_comn(s32 arg0, s32 arg1) {
    struct { s8 p[0x26]; s8 v; } *fa_arg0_26;
    struct { s8 p[0x27]; s8 v; } *fa_arg0_27;
    struct { s8 p[0x28]; s32 v; } *fa_arg0_28;
    struct { s8 p[0xa0]; s32 v; } *fa_arg0_A0;
    struct { s8 p[0xa4]; s8 v; } *fa_arg0_A4;
    struct { s8 p[0xa5]; s8 v; } *fa_arg0_A5;
    struct { s8 p[0xa6]; s16 v; } *fa_arg0_A6;
    struct { s8 p[0xa8]; s8 v; } *fa_arg0_A8;
    struct { s8 p[0xa9]; s8 v; } *fa_arg0_A9;
    struct { s8 p[0xaa]; s8 v; } *fa_arg0_AA;
    struct { s8 p[0xab]; s8 v; } *fa_arg0_AB;
    struct { s8 p[0x2]; s8 v; } *fa_arg0_2;
    struct { s8 p[0x4]; s8 v; } *fa_arg0_4;
    fa_arg0_4 = (void *)arg0;
    fa_arg0_2 = (void *)arg0;
    fa_arg0_AB = (void *)arg0;
    fa_arg0_AA = (void *)arg0;
    fa_arg0_A9 = (void *)arg0;
    fa_arg0_A8 = (void *)arg0;
    fa_arg0_A6 = (void *)arg0;
    fa_arg0_A5 = (void *)arg0;
    fa_arg0_A4 = (void *)arg0;
    fa_arg0_A0 = (void *)arg0;
    fa_arg0_28 = (void *)arg0;
    fa_arg0_27 = (void *)arg0;
    fa_arg0_26 = (void *)arg0;
    fa_arg0_4->v = (s8) (fa_arg0_4->v + 1);
    fa_arg0_2->v = 1;
    fa_arg0_A0->v = (s32) M2C_FIELD(arg1, s32 *, 0xA0);
    fa_arg0_A5->v = 1;
    fa_arg0_A6->v = (s16) M2C_FIELD(arg1, s16 *, 0xA6);
    fa_arg0_A4->v = (s8) M2C_FIELD(arg1, s8 *, 0xA4);
    fa_arg0_28->v = (s32) M2C_FIELD(arg1, s32 *, 0x28);
    *(struct effect_vec4 *)((u8 *)arg0 + 0x60) = *(struct effect_vec4 *)((u8 *)arg1 + 0x60);
    *(struct effect_vec3 *)((u8 *)arg0 + 0x48) = *(struct effect_vec3 *)((u8 *)arg1 + 0x48);
    fa_arg0_26->v = 4;
    fa_arg0_27->v = 5;
    fa_arg0_A9->v = 0x10;
    fa_arg0_A8->v = 0x10;
    fa_arg0_AB->v = 0x20;
    fa_arg0_AA->v = 0x20;
}

void pls2f_mv_com00(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
    }
    ef_char_move();
}

static void pls2f_rate_sub();
static void pls2f_rate_sub(PLW *wk) {
    wk->pos_fx_x = (s32) (wk->pos_fx_x + wk->vel_x);
    wk->vel_x += wk->acc_x;
    wk->pos_fx_y = (s32) (wk->pos_fx_y + wk->vel_y);
    wk->vel_y += wk->acc_y;
}

void *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);
static void free_move_002931F0(void *arg0);
s32 efct2f_set();
s32 efct2f_set(void *arg0) {
    PLW *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))free_move_002931F0;
        temp_v0->owner = arg0;
        temp_v0->char_id = (s8) M2C_FIELD(arg0, s8 *, 1);
        temp_v0->pl_slot = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        temp_v0->is_square = 1;
        temp_v0->work_status = WORK_STATUS_ACTIVE;
    }
    return (s32) temp_v0;
}

typedef struct {
    f32 values[4];
} FreeMoveVec4;
typedef struct {
    f32 values[3];
} FreeMoveVec3;
static void free_move_002931F0(void *arg0) {
    u8 *a0 = (u8 *)arg0;
    u8 *a1 = *(u8 **)(a0 + 0x18);
    u8 *a2 = *(u8 **)(a1 + 0x3B0);

    *(s8 *)(a0 + 0x24) = *(s8 *)(a1 + 0x24);
    *(s8 *)(a0 + 0x8B) = *(s8 *)(a1 + 0x8B) - 1;
    *(s32 *)(a0 + 0x28) = *(s32 *)(a1 + 0x28);

    *(FreeMoveVec4 *)(a0 + 0x60) = *(FreeMoveVec4 *)(a1 + 0x60);
    *(FreeMoveVec3 *)(a0 + 0x48) = *(FreeMoveVec3 *)(a1 + 0x48);

    if (*(u8 *)(a2 + 0x1A4) == 0) {
        free_jmp_tbl__369[*(s8 *)(a0 + 0x4)](arg0);
    }
}

static void free_char_set_00293370(PLW *wk);
void free_int_00293290(void *arg0);
void free_int_00293290(void *arg0) {
    s32 temp_s0;
    void free_char_set_00293370();

    temp_s0 = M2C_FIELD(arg0, s32 *, 0x18);
    pls2f_init_comn((s32) arg0, temp_s0);
    free_char_set_00293370();
    *(V3f *)((u8 *)arg0 + 0x3C) = *(V3f *)(temp_s0 + 0x3C);
}

void free_mov_002932F0(PLW *wk);
void free_mov_002932F0(PLW *wk) {
    typedef struct { float x, y, z; } EffectPosition;
    PLW *temp_s0;

    temp_s0 = wk->owner;
    if (wk->char_id != temp_s0->char_id) {
        Push_work();
        return;
    }
    free_char_set_00293370(wk);
    wk->dir = temp_s0->dir;
    *(EffectPosition *)((char *)wk + 0x3C) = *(EffectPosition *)((char *)temp_s0 + 0x3C);
}

void efct_die_00293360(PLW *wk) {
    wk->routine_0 += 1;
    pls2f_ers(wk);
}

static void free_char_set_00293370(PLW *wk) {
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

s32 Rolent_fire_pull(PLW *arg0);
s32 Rolent_fire_pull(PLW *arg0) {
    s32 var_s0;
    void *temp_v0;

    var_s0 = 0;
loop_1:
    temp_v0 = (void *) (Pull_work(0, 3, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = ef2f_fire_move;
        M2C_FIELD(temp_v0, PLW **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) arg0->char_id;
        M2C_FIELD(temp_v0, s32 *, 0x28) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x23) = var_s0;
        M2C_FIELD(temp_v0, s8 *, 0x8D) = 0;
        M2C_FIELD(temp_v0, s16 *, 0x1C) = 0;
        M2C_FIELD(temp_v0, s16 *, 0x1E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x26) = 4;
        M2C_FIELD(temp_v0, s8 *, 0x27) = 1;
        var_s0 += 1;
        M2C_FIELD(temp_v0, s8 *, 0x24) = (s8) arg0->obj_prio;
        M2C_FIELD(temp_v0, s8 *, 0x8B) = -1;
        if (var_s0 >= 4) {
            arg0->unk_189[1] = 1;
        } else {
            goto loop_1;
        }
    }
    return (s32) temp_v0;
}

static void ef2f_fire_move(PLW *wk) {
    ef2f_fire_jmp_tbl__416[wk->routine_0]();
}

struct ef2f_fd { u8 *(*p)[2]; u32 col; u32 pad[2]; };
extern u8 model_work[];
extern struct ef2f_fd ef2f_fire_data;
void ef2f_fire_int(PLW *wk);
void ef2f_fire_int(PLW *wk) {
    f32 var_f0;
    f32 var_f1;
    f32 var_f1_2;
    s32 temp_v1;
    s32 temp_v1_2;

    wk->routine_0 += 1;
    wk->routine_1 = 0;
    wk->vel_y = *ef2f_fire_data.p[wk->unk_023][0];
    wk->acc_x = *ef2f_fire_data.p[wk->unk_023][1];
    wk->dir = 0;
    ef2f_fire_sub_ini(wk);
    wk->disp_flags |= 0x400;
    *(f32 *)&wk->color_r_bits = (f32)(u32)((ef2f_fire_data.col >> 16) & 0xff) / 255.0f;
    *(f32 *)&wk->color_g_bits = (f32)(u32)((ef2f_fire_data.col >> 8) & 0xff) / 255.0f;
    *(f32 *)&wk->color_b_bits = (f32)(u32)(u8)ef2f_fire_data.col / 255.0f;
    wk->disp_flags |= 0x10;
    wk->scale_x = 4.0f;
    wk->scale_y = 4.0f;
    wk->scale_z = 4.0f;
    wk->unk_021 = (s8) wk->vel_y;
    wk->model_id = (s16) (u8) wk->unk_021;
    wk->model = model_work + 0x20;
    wk->disp_on = 1;
}

extern u8 model_work[];
void ef2f_fire_mov(PLW *wk) {
    PLW *temp_v1;

    temp_v1 = wk->owner;
    if ((temp_v1->air_flag == AIR_GROUND) || ((u8) temp_v1->unk_189[1] == 0)) {
        temp_v1->unk_189[1] = 0;
        ef2f_fire_sub_ini(wk);
        wk->model_id = M2C_FIELD(wk, u8 *, 0x98) + wk->timer2;
        wk->model = model_work + 0x20;
        wk->timer2 += 1;
        if (wk->timer2 >= 8) {
            wk->disp_on = 0;
            wk->routine_0 += 1;
        }
    } else {
        wk->timer += 1;
        if (wk->timer >= 8) {
            wk->timer = 0;
        }
        ef2f_fire_sub_ini(wk);
        wk->model_id = M2C_FIELD(wk, u8 *, 0x94) + wk->timer;
        wk->model = model_work + 0x20;
        return;
    }
}


void ef2f_fire_die(PLW *wk) {
    wk->disp_on = 0;
    pls2f_ers(wk);
}

static void ef2f_fire_sub_ini(PLW *wk) {
    PLW *owner;
    u8 *hit;
    struct { s16 x, y; } *tbl;
    s8 dir;

    owner = wk->owner;
    hit = owner->cd->hit;
    hit += *(s32 *)(hit + 0x18);
    tbl = (void *)(hit + (((u8 *)owner->frame)[0x11] * 0x10));
    ((s8 *)wk)[0xA4] = 0;
    dir = (wk->dir == 0) ? 1 : -1;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&owner->pos_fx_x;
    wk->pos_x += dir * tbl[wk->unk_023].x;
    wk->pos_y += tbl[wk->unk_023].y;
}
