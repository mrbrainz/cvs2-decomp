#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef struct { f32 x, y, z; } V3f;
void pls17_ers();
void pls17_die();

void efct_set_0027DE20(void *arg0, s8 arg1);
static void efct_set2(void *arg0, s8 arg1);
void free_set2_0027E340(void *arg0, s8 arg1);
static void free_set3(void *arg0, u8 arg1);
static void efct_set3(void *arg0, s8 arg1);
static void free_set4(void *arg0, s8 arg1);
void pls17_set(PLW *arg0, s32 arg1);
void pls17_set(PLW *arg0, s32 arg1) {
    u32 temp_v1;

    temp_v1 = arg1 & 0xFF;
    switch (temp_v1) {
    case 0:
        free_set2_0027E340(arg0, 0x11);
        efct_set3(arg0, 0x12);
        return;
    case 1:
        efct_set_0027DE20(arg0, 0x12);
        return;
    case 2:
        free_set2_0027E340(arg0, 0x13);
        return;
    case 3:
        efct_set2(arg0, 0x1C);
        return;
    case 4:
        free_set3(arg0, (arg0->strength + 0x32) & 0xFF);
        return;
    case 5:
        free_set4(arg0, 0x30);
        /* fallthrough */
    default:
        return;
    }
}

static void pls17_move(void *a0);
void efct_set_0027DE20(void *arg0, s8 arg1) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)pls17_move;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg1;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x21) = 1;
    }
}

extern void (*pls17_jmp_tbl__56[])(void);
static void pls17_move(void *a0)
{
    struct pos3 { f32 x, y, z; };
    void *a2 = *(void **)((u8 *)a0 + 0x18);
    void *a3 = *(void **)((u8 *)a2 + 0x3B0);
    s32 a1 = *(s8 *)((u8 *)a0 + 0x1);

    if (a1 != *(s8 *)((u8 *)a2 + 0x1)) {
        Push_work(a0, a1, a2, a3);
        return;
    }

    *(float *)((u8 *)a0 + 0x60) = *(float *)((u8 *)a2 + 0x60);
    *(u32 *)((u8 *)a0 + 0x28) = *(u32 *)((u8 *)a2 + 0x28);
    *(u32 *)((u8 *)a0 + 0x28) = *(u32 *)((u8 *)a0 + 0x28) | 0x20;
    *(struct pos3 *)((u8 *)a0 + 0x48) = *(struct pos3 *)((u8 *)a2 + 0x48);
    *(s8 *)((u8 *)a0 + 0x24) = *(s8 *)((u8 *)a2 + 0x24);

    if (*(u8 *)((u8 *)a0 + 0x21) == 0) {
        *(s8 *)((u8 *)a0 + 0x8B) = *(s8 *)((u8 *)a2 + 0x8B) - 1;
    } else {
        *(s8 *)((u8 *)a0 + 0x8B) = *(s8 *)((u8 *)a2 + 0x8B) + 1;
    }

    if (*(u8 *)((u8 *)a3 + 0x1A4) == 0) {
        pls17_jmp_tbl__56[*(s8 *)((u8 *)a0 + 0x4)]();
    }
}

void pls17_int(PLW *wk);
void pls17_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], (s32) wk->unk_020);
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->unk_046 = (s16) (wk->unk_046 - 4);
    wk->alpha = 1.0f;
    wk->disp_flags = temp_s0->disp_flags;
    wk->disp_flags |= 0x20;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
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

void pls17_mov();
void pls17_mov(PLW *wk) {
    PLW *temp_s0;
    s8 temp_a1;

    temp_s0 = wk->owner;
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
    } else if ((temp_s0->routine_0 != ROUTINE_0_MOVE) || (temp_s0->routine_1 != 0) || (temp_a1 = temp_s0->routine_2, (temp_a1 != 7))) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
    } else {
        ef_char_move(wk);
        wk->pos_x = temp_s0->pos_x;
    }
    wk->disp_flags = temp_s0->disp_flags;
}

static void pls17_move2(void *self);
static void efct_set2(void *arg0, s8 arg1) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)pls17_move2;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg1;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x8D) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x21) = 1;
    }
}

extern void (*pls17_jmp2_tbl__91[])(void *);
static void pls17_move2(void *self)
{
    struct pos3 { f32 x, y, z; };
    signed char *s = (signed char *)self;
    signed char *p = *(signed char **)(s + 0x18);
    void *a3 = *(void **)(p + 0x3B0);
    f32 f_48;
    f32 f_4c;
    f32 f_50;

    if (s[1] != p[1]) {
        Push_work(self, s[1], p, a3);
        return;
    }

    *(f32 *)(s + 0x60) = *(f32 *)(p + 0x60);
    *(u32 *)(s + 0x28) = *(u32 *)(p + 0x28);
    *(u32 *)(s + 0x28) |= 0x20;

    *(struct pos3 *)((u8 *)s + 0x48) = *(struct pos3 *)((u8 *)p + 0x48);
    s[0x24] = p[0x24];

    if (*(unsigned char *)(s + 0x21) == 0) {
        s[0x8B] = p[0x8B] - 1;
    } else {
        s[0x8B] = p[0x8B] + 1;
    }

    if (*(unsigned char *)((signed char *)a3 + 0x1A4) == 0) {
        pls17_jmp2_tbl__91[s[4]](self);
    }
}

void pls17_int2();
void pls17_int2(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    pls17_int(wk);
    wk->disp_flags = (s32) temp_s0->disp_flags;
}

void pls17_mov2();
void pls17_mov2(PLW *wk) {
    PLW *temp_s0;
    s8 temp_a1;

    temp_s0 = wk->owner;
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
    } else if ((temp_s0->routine_0 != ROUTINE_0_MOVE) || (temp_s0->routine_1 != 0) || (temp_a1 = temp_s0->routine_2, (temp_a1 != 7))) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
    } else {
        ef_char_move(wk);
        wk->pos_x = temp_s0->pos_x;
    }
    wk->disp_flags = temp_s0->disp_flags;
}

static void pls17_move5(void *a0);
void free_set2_0027E340(void *arg0, s8 arg1) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)pls17_move5;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg1;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x21) = 0;
    }
}

extern void (*pls17_jmp3_tbl__125[])(void);
static void pls17_move3(unsigned char *self);
static void pls17_move3(unsigned char *self)
{
    struct pos3 { f32 x, y, z; };
    unsigned char *other = *(unsigned char **)(self + 0x18);
    unsigned char *a3 = *(unsigned char **)(other + 0x3B0);
    f32 f2;
    f32 f1;
    f32 f0;

    if (*(s8 *)(self + 0x1) != *(s8 *)(other + 0x1)) {
        Push_work(self, *(s8 *)(self + 0x1), other, a3);
        return;
    }

    *(f32 *)(self + 0x60) = 0.7f * *(f32 *)(other + 0x60);
    *(u32 *)(self + 0x28) = *(u32 *)(other + 0x28);
    *(u32 *)(self + 0x28) |= 0x20;

    *(struct pos3 *)((u8 *)self + 0x48) = *(struct pos3 *)((u8 *)other + 0x48);
    *(s8 *)(self + 0x24) = *(s8 *)(other + 0x24);

    if (*(u8 *)(self + 0x21) == 0) {
        *(s8 *)(self + 0x8B) = *(s8 *)(other + 0x8B) - 1;
    } else {
        *(s8 *)(self + 0x8B) = *(s8 *)(other + 0x8B) + 1;
    }

    if (*(u8 *)(a3 + 0x1A4) == 0) {
        pls17_jmp3_tbl__125[*(s8 *)(self + 0x4)]();
    }
}

void pls17_int3();
void pls17_int3(PLW *wk) {
    pls17_int(wk);
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
    wk->alpha_bits = 0x3F333333;
    wk->disp_flags = (s32) (wk->disp_flags | 0x20);
}

static void free_set3(void *arg0, u8 arg1) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)pls17_move;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg1;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(arg0, s8 *, 0x21) = 0;
    }
}

static void pls17_move3(unsigned char *self);
static void efct_set3(void *arg0, s8 arg1) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)pls17_move3;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg1;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x21) = 1;
    }
}

static void pls17_move4(void* a0);
static void free_set4(void *arg0, s8 arg1) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)pls17_move4;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg1;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x21) = 0;
    }
}

extern void (*pls17_jmp4_tbl__159[])(void);
static void pls17_move4(void* a0) {
    struct pos3 { f32 x, y, z; };
    u8* self = (u8*)a0;
    u8* other = *(u8**)(self + 0x18);
    s32 a1 = *(s8*)(self + 1);
    void* a3 = *(void**)(other + 0x3B0);

    if (a1 != *(s8*)(other + 1)) {
        Push_work(a0, a1, other, a3);
        return;
    }

    *(f32*)(self + 0x60) = *(f32*)(other + 0x60);
    *(s32*)(self + 0x28) = *(s32*)(other + 0x28);
    *(struct pos3 *)((u8 *)self + 0x48) = *(struct pos3 *)((u8 *)other + 0x48);
    *(s8*)(self + 0x24) = *(s8*)(other + 0x24);

    if (*(u8*)(self + 0x21) == 0) {
        *(s8*)(self + 0x8B) = *(s8*)(other + 0x8B) - 0xA;
    } else {
        *(s8*)(self + 0x8B) = *(s8*)(other + 0x8B) + 0xA;
    }

    if (*(u8*)((u8*)a3 + 0x1A4) == 0) {
        s32 idx = *(s8*)(self + 4);
        pls17_jmp4_tbl__159[idx]();
    }
}

void pls17_int4(PLW *wk);
void pls17_int4(PLW *wk) {
    PLW *temp_s1;
    s16 var_a2;

    temp_s1 = wk->owner;
    pls17_int(wk);
    wk->routine_1 = 0;
    wk->vel_x = (temp_s1->dir != 0) ? 0x64000 : -0x64000;
    if (temp_s1->dir != 0) {
        var_a2 = (s32)(59.0f * temp_s1->scale_x);
    } else {
        var_a2 = (s32)(-59.0f * temp_s1->scale_x);
    }
    wk->pos_x += var_a2;
    ((u8 *)wk)[0x26] = 4;
    ((u8 *)wk)[0x27] = 5;
}

extern void (*pls17_jmp_mv4_tbl__181[])();
void pls17_mov4();
void pls17_mov4(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    if (wk->char_id != temp_s0->char_id) {
        Push_work();
        return;
    }
    pls17_jmp_mv4_tbl__181[wk->routine_1]();
    wk->disp_flags = (s32) temp_s0->disp_flags;
}

M2C_UNK CpSnd_wk_vo_Req(PLW *, M2C_UNK);
void pls17_mv40();
void pls17_mv40(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_s2;

    temp_s0 = wk->owner;
    temp_s2 = temp_s0->opp;
    if ((s8) wk->frm_flags < 0) {
        wk->routine_1 += 1;
    }
    ef_char_move(wk);
    if (wk->frm_02 != 0) {
        wk->frm_02 = 0;
        wk->pl_slot = temp_s2->slot;
        wk->char_id = temp_s2->char_id;
        CpSnd_wk_vo_Req(wk, 0x2C);
        wk->pl_slot = temp_s0->slot;
        wk->char_id = temp_s0->char_id;
    }
    if (wk->frm_03 != 0) {
        wk->pos_fx_x = (s32) (wk->pos_fx_x + wk->vel_x);
    }
}

M2C_UNK CpSnd_wk_vo_Req(PLW *, M2C_UNK);
void pls17_mv41();
void pls17_mv41(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_s1;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    temp_s1 = temp_s0->opp;
    if (temp_s1->frm_03 != 0) {
        wk->routine_1 += 1;
        temp_v1 = temp_s0->cd->anim;
        ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0x31);
        wk->pl_slot = temp_s1->slot;
        wk->char_id = temp_s1->char_id;
        CpSnd_wk_vo_Req(wk, 0x2C);
        wk->pl_slot = temp_s0->slot;
        wk->char_id = temp_s0->char_id;
    }
}

void pls17_mv42();
void pls17_mv42(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
    }
    ef_char_move();
}

extern void (*pls17_jmp5_tbl__211[])(void *);
static void pls17_move5(void *a0)
{
    struct pos3 { f32 x, y, z; };
    u8 *p = (u8 *)a0;
    u8 *q = *(u8 **)(p + 0x18);
    s32 a1 = (s8)p[0x1];
    void *a3 = *(void **)(q + 0x3B0);
    f32 x, y, z;

    if (a1 != (s8)q[0x1]) {
        Push_work(a0, a1, q, a3);
        return;
    }

    *(f32 *)(p + 0x60) = 0.7f * *(f32 *)(q + 0x60);
    *(u32 *)(p + 0x28) = *(u32 *)(q + 0x28);
    *(u32 *)(p + 0x28) = *(u32 *)(p + 0x28) | 0x20;

    *(struct pos3 *)((u8 *)p + 0x48) = *(struct pos3 *)((u8 *)q + 0x48);
    *(f32 *)(p + 0x4C) *= 1.5f;

    *(s8 *)(p + 0x24) = *(s8 *)(q + 0x24);

    if (p[0x21] == 0) {
        *(s8 *)(p + 0x8B) = *(s8 *)(q + 0x8B) - 1;
    } else {
        *(s8 *)(p + 0x8B) = *(s8 *)(q + 0x8B) + 1;
    }

    if (*(u8 *)((u8 *)a3 + 0x1A4) == 0) {
        pls17_jmp5_tbl__211[*(s8 *)(p + 0x4)](a0);
    }
}

void pls17_die(PLW *wk) {
    wk->routine_0 += 1;
    pls17_ers(wk);
}

void pls17_ers(PLW *wk) {
    Push_work();
}
