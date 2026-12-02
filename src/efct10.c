#include "common.h"
#include "plw.h"
#include "m2c.h"
static void efct10_char_set(PLW *wk);
void efct10_ers();
void efct10_die();

void *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);
static void efct10_move(void *a0);
s32 efct10_set();
s32 efct10_set(void *arg0) {
    PLW *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))efct10_move;
        temp_v0->owner = arg0;
        temp_v0->char_id = (s8) M2C_FIELD(arg0, s8 *, 1);
        temp_v0->pl_slot = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        temp_v0->is_square = 0;
        temp_v0->work_status = WORK_STATUS_ACTIVE;
    }
    return (s32) temp_v0;
}

extern int special_req_ck(void *a0);
extern void (*efct10_jmp_tbl__44[])(void *a0);
static void efct10_move(void *a0)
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
        efct10_jmp_tbl__44[(signed char)s[0x4]](a0);
    }
}

void efct10_int(PLW *wk);
void efct10_int(PLW *wk) {
    typedef struct { float x, y, z; } EffectPosition;
    PLW *temp_s0;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    efct10_char_set(wk);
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

void efct10_mov(PLW *wk);
void efct10_mov(PLW *wk) {
    typedef struct { float x, y, z; } EffectPosition;
    PLW *temp_s0;

    temp_s0 = wk->owner;
    if (wk->char_id != temp_s0->char_id) {
        Push_work();
        return;
    }
    efct10_char_set(wk);
    wk->dir = temp_s0->dir;
    *(EffectPosition *)((char *)wk + 0x3C) =
        *(EffectPosition *)((char *)temp_s0 + 0x3C);
}

void efct10_die(PLW *wk) {
    wk->routine_0 += 1;
    efct10_ers(wk);
}

void efct10_ers(PLW *wk) {
    Push_work();
}

static void efct10_char_set(PLW *wk) {
    PLW *temp_a3;
    s8 temp_a0;
    u8 temp_v1;
    s8 temp_a2_2;
    u8 *temp_a1;
    u8 *temp_a2;

    temp_a3 = wk->owner;
    temp_a2 = temp_a3->cd->anim;
    temp_a1 = &temp_a2[M2C_FIELD(temp_a2, s32 *, 0xC)];
    if (temp_a3->frame->eff_no != 0) {
        wk->disp_on = 1;
        temp_a2_2 = wk->unk_022;
        temp_v1 = temp_a3->frame->eff_no;
        if (temp_a2_2 == temp_v1) {
            if (temp_a3->hitstop2 == 0) {
                ef_char_move(wk);
            }
        } else {
            wk->unk_022 = temp_a3->frame->eff_no;
            ef_char_set(wk, temp_a1, (s32) temp_a3->frame->eff_no);
        }
        temp_a0 = wk->unk_022;
        if ((temp_a0 == 0xD) || (temp_a0 == 0xE)) {
            wk->obj_prio = 0;
            return;
        }
        wk->sort_prio = -1;
        return;
    }
    wk->disp_on = 0;
    wk->unk_022 = 0;
}
