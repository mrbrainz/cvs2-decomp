#include "common.h"
#include "plw.h"
#include "m2c.h"
static void efct09_char_set(PLW *wk);
typedef struct { f32 x, y, z; } V3f;
void efct09_ers();
void efct09_die();

void *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);
static void efct09_move(PLW *wk);
s32 efct09_set();
s32 efct09_set(void *arg0) {
    PLW *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))efct09_move;
        temp_v0->owner = arg0;
        temp_v0->char_id = (s8) M2C_FIELD(arg0, s8 *, 1);
        temp_v0->unk_08C = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        temp_v0->unk_08E = 0;
        temp_v0->unk_000 = 1;
    }
    return (s32) temp_v0;
}

typedef struct { f32 a, b, c, d; } V4f;
extern void (*efct09_jmp_tbl__44[])();
static void efct09_move(PLW *wk) {
    PLW *temp_v1;

    temp_v1 = wk->owner;
    wk->unk_024 = temp_v1->unk_024;
    wk->unk_08B = temp_v1->unk_08B - 1;
    wk->disp_flags = temp_v1->disp_flags;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_v1 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_v1 + 0x48);
    if (special_req_ck() == 0) {
        efct09_jmp_tbl__44[wk->unk_004](wk);
    }
}

void efct09_int(PLW *wk);
void efct09_int(PLW *wk) {
    PLW *temp_s1;

    temp_s1 = wk->owner;
    wk->unk_004 += 1;
    wk->cd = temp_s1->cd;
    wk->unk_022 = 0;
    efct09_char_set(wk);
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s1->pos_fx_x;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s1->disp_prio;
    wk->dir = 0;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->unk_026 = 4;
    wk->unk_027 = 5;
}

void efct09_mov(PLW *wk);
void efct09_mov(PLW *wk) {
    typedef struct { float x, y, z; } EffectPosition;
    PLW *temp_s0;

    temp_s0 = wk->owner;
    if (wk->char_id != temp_s0->char_id) {
        Push_work();
        return;
    }
    efct09_char_set(wk);
    wk->dir = temp_s0->dir;
    *(EffectPosition *)((char *)wk + 0x3C) = *(EffectPosition *)((char *)temp_s0 + 0x3C);
}

void efct09_die(PLW *wk) {
    wk->unk_004 += 1;
    efct09_ers(wk);
}

void efct09_ers(PLW *wk) {
    Push_work();
}

extern void ef_char_move(PLW *);
extern void ef_char_set(PLW *, u8 *, s32);
static void efct09_char_set(PLW *wk) {
    PLW *temp_t0;
    u8 *temp_a1;
    u8 *temp_a2;

    temp_t0 = wk->owner;
    temp_a2 = temp_t0->cd->anim;
    temp_a1 = &temp_a2[M2C_FIELD(temp_a2, s32 *, 0xC)];
    if (temp_t0->frame->eff_no != 0) {
        wk->unk_002 = 1;
        if (temp_t0->frame->eff_no != 0x11) {
            ((u8 *) wk)[0x27] = 1;
        } else {
            ((u8 *) wk)[0x27] = 5;
        }
        if (wk->unk_022 == temp_t0->frame->eff_no) {
            if (temp_t0->unk_14E == 0) {
                ef_char_move(wk);
            }
        } else {
            wk->unk_022 = temp_t0->frame->eff_no;
            ef_char_set(wk, temp_a1, temp_t0->frame->eff_no);
        }
    } else {
        wk->unk_002 = 0;
        wk->unk_022 = 0;
    }
}
