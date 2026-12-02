#include "common.h"
#include "plw.h"
#include "m2c.h"
void free_set_00180AE0();
void efct_set_00180B50();
void efct_ers_00180F90();
void efct_die_00180F80();

void efct11_set();
void efct11_set(PLW *arg0) {
    free_set_00180AE0(arg0);
    efct_set_00180B50(arg0);
}

void *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);
static void free_move_00180BC0(void *a0);
void free_set_00180AE0(void *arg0) {
    void *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)free_move_00180BC0;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
    }
}

void *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);
static void efct_move_00180C90(void *a0);
void efct_set_00180B50(void *arg0) {
    void *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)efct_move_00180C90;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
    }
}

extern int special_req_ck(void *);
extern void (*free_jmp_tbl__54[])(void *);
static void free_move_00180BC0(void *a0)
{
    struct vec3 { f32 v[3]; };
    struct vec4 { f32 v[4]; };
    char *s = (char *)a0;
    char *v1 = *(char **)(s + 0x18);
    float two = 2.0f;
    float f3, f2, f1, f0;

    *(signed char *)(s + 0x24) = *(signed char *)(v1 + 0x24);
    *(signed char *)(s + 0x8B) = (signed char)(*(signed char *)(v1 + 0x8B) - 1);
    *(int *)(s + 0x28) = *(int *)(v1 + 0x28);

    *(struct vec4 *)((u8 *)s + 0x60) = *(struct vec4 *)((u8 *)v1 + 0x60);
    *(struct vec3 *)((u8 *)s + 0x48) = *(struct vec3 *)((u8 *)v1 + 0x48);

    *(float *)(s + 0x48) = *(float *)(s + 0x48) * two;
    *(float *)(s + 0x4C) = *(float *)(s + 0x4C) * two;

    if (special_req_ck(a0) == 0) {
        free_jmp_tbl__54[(signed char)s[0x4]](a0);
    }
}

extern void (*efct_jmp_tbl__63[])(void *);
static void efct_move_00180C90(void *a0)
{
    struct vec3 { f32 v[3]; };
    struct vec4 { f32 v[4]; };
    char *s = (char *)a0;
    char *v1 = *(char **)(s + 0x18);
    float two = 2.0f;
    float f3, f2, f1, f0;

    *(signed char *)(s + 0x24) = *(signed char *)(v1 + 0x24);
    *(signed char *)(s + 0x8B) = (signed char)(*(signed char *)(v1 + 0x8B) + 1);
    *(int *)(s + 0x28) = *(int *)(v1 + 0x28);

    *(struct vec4 *)((u8 *)s + 0x60) = *(struct vec4 *)((u8 *)v1 + 0x60);
    *(struct vec3 *)((u8 *)s + 0x48) = *(struct vec3 *)((u8 *)v1 + 0x48);

    *(float *)(s + 0x48) = *(float *)(s + 0x48) * two;
    *(float *)(s + 0x4C) = *(float *)(s + 0x4C) * two;

    if (special_req_ck(a0) == 0) {
        efct_jmp_tbl__63[(signed char)s[0x4]](a0);
    }
}

static void free_char_set_00180FA0(PLW *wk);
void free_int_00180D60(PLW *wk);
void free_int_00180D60(PLW *wk) {
    typedef struct { float x, y, z; } EffectPosition;
    PLW *temp_s0;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    free_char_set_00180FA0(wk);
    *(EffectPosition *)((char *)wk + 0x3C) = *(EffectPosition *)((char *)temp_s0 + 0x3C);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

static void efct_char_set_00181030(PLW *wk);
void efct_int_00180E00(PLW *wk);
void efct_int_00180E00(PLW *wk) {
    typedef struct { float x, y, z; } EffectPosition;
    PLW *temp_s0;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    efct_char_set_00181030(wk);
    *(EffectPosition *)((char *)wk + 0x3C) = *(EffectPosition *)((char *)temp_s0 + 0x3C);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void free_mov_00180EA0(PLW *wk);
void free_mov_00180EA0(PLW *wk) {
    typedef struct { float x, y, z; } EffectPosition;
    PLW *temp_s0;

    temp_s0 = wk->owner;
    if (wk->char_id != temp_s0->char_id) {
        Push_work();
        return;
    }
    free_char_set_00180FA0(wk);
    wk->dir = temp_s0->dir;
    *(EffectPosition *)((char *)wk + 0x3C) = *(EffectPosition *)((char *)temp_s0 + 0x3C);
}

void efct_mov_00180F10(PLW *wk);
void efct_mov_00180F10(PLW *wk) {
    typedef struct { float x, y, z; } EffectPosition;
    PLW *temp_s0;

    temp_s0 = wk->owner;
    if (wk->char_id != temp_s0->char_id) {
        Push_work();
        return;
    }
    efct_char_set_00181030(wk);
    wk->dir = temp_s0->dir;
    *(EffectPosition *)((char *)wk + 0x3C) = *(EffectPosition *)((char *)temp_s0 + 0x3C);
}

void efct_die_00180F80(PLW *wk) {
    wk->routine_0 += 1;
    efct_ers_00180F90(wk);
}

void efct_ers_00180F90(PLW *wk) {
    Push_work();
}

static void free_char_set_00180FA0(PLW *wk) {
    PLW *temp_a3;
    u8 *temp_a1;
    u8 *temp_a2;
    u8 temp_v1;

    temp_a3 = wk->owner;
    temp_a2 = temp_a3->cd->anim;
    temp_a1 = &temp_a2[M2C_FIELD(temp_a2, s32 *, 0xC)];
    if (temp_a3->frame->eff_no != 0) {
        wk->disp_on = 1;
        if (wk->unk_022 == (temp_v1 = temp_a3->frame->eff_no)) {
            if (temp_a3->hitstop2 == 0) {
                ef_char_move();
            }
        } else {
            wk->unk_022 = (s8) temp_v1;
            ef_char_set(wk, temp_a1, (s32) temp_a3->frame->eff_no);
        }
    } else {
        wk->disp_on = 0;
        wk->unk_022 = 0;
    }
}

static void efct_char_set_00181030(PLW *wk) {
    PLW *temp_a3;
    u8 *temp_a1;
    u8 *temp_a2;
    u8 temp_v1;

    temp_a3 = wk->owner;
    temp_a2 = temp_a3->cd->anim;
    temp_a1 = &temp_a2[M2C_FIELD(temp_a2, s32 *, 0xC)];
    if (temp_a3->frame->unk_13 != 0) {
        wk->disp_on = 1;
        if (wk->unk_022 == (temp_v1 = temp_a3->frame->unk_13)) {
            if (temp_a3->hitstop2 == 0) {
                ef_char_move();
            }
        } else {
            wk->unk_022 = (s8) temp_v1;
            ef_char_set(wk, temp_a1, (s32) temp_a3->frame->unk_13);
        }
    } else {
        wk->disp_on = 0;
        wk->unk_022 = 0;
    }
}
