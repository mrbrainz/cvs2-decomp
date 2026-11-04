#include "common.h"
#include "plw.h"
#include "m2c.h"
void efct23_char_set(PLW *wk);
typedef struct { f32 x, y, z; } V3f;
void efct23_ers();
void efct23_die();

void *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);
extern u8 efct23_move[];
s32 efct23_set();
s32 efct23_set(void *arg0) {
    PLW *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        temp_v0->unk_000 = 1;
        temp_v0->move = (void (*)(PLW *))efct23_move;
        temp_v0->owner = arg0;
        temp_v0->unk_001 = (s8) M2C_FIELD(arg0, s8 *, 1);
        temp_v0->unk_08C = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        temp_v0->unk_08E = 0;
    }
    return (s32) temp_v0;
}

INCLUDE_ASM("asm/nonmatchings/efct23", efct23_move);

void efct23_int(PLW *wk);
void efct23_int(PLW *wk) {
    PLW *temp_s0;
    s8 var_a3;

    temp_s0 = wk->owner;
    wk->unk_004 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    efct23_char_set(wk);
    var_a3 = 1;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->unk_026 = 4;
    if (wk->unk_022 >= 7) {
        var_a3 = 5;
    }
    wk->unk_027 = var_a3;
}

void efct23_mov(PLW *wk);
void efct23_mov(PLW *wk) {
    typedef struct { float x, y, z; } EffectPosition;
    PLW *temp_s0;

    temp_s0 = wk->owner;
    if (wk->unk_001 != temp_s0->unk_001) {
        Push_work();
        return;
    }
    efct23_char_set(wk);
    wk->dir = temp_s0->dir;
    *(EffectPosition *)((char *)wk + 0x3C) = *(EffectPosition *)((char *)temp_s0 + 0x3C);
}

void efct23_die(PLW *wk) {
    wk->unk_004 += 1;
    efct23_ers(wk);
}

void efct23_ers(PLW *wk) {
    Push_work();
}

void efct23_char_set(PLW *wk) {
    PLW *temp_a3;
    s8 var_v1;
    u8 *temp_a1;
    u8 *temp_a2;

    temp_a3 = wk->owner;
    temp_a2 = temp_a3->cd->anim;
    temp_a1 = &temp_a2[M2C_FIELD(temp_a2, s32 *, 0xC)];
    if (temp_a3->frame->eff_no != 0) {
        wk->unk_002 = 1;
        if (wk->unk_022 == temp_a3->frame->eff_no) {
            if (temp_a3->unk_14E == 0) {
                ef_char_move();
            }
        } else {
            wk->unk_022 = (s8) temp_a3->frame->eff_no;
            ef_char_set(wk, temp_a1, (s32) temp_a3->frame->eff_no);
            if (wk->unk_022 >= 7) {
                var_v1 = 5;
            } else {
                var_v1 = 1;
            }
            *((s8 *) wk + 0x27) = var_v1;
        }
    } else {
        wk->unk_002 = 0;
        wk->unk_022 = 0;
    }
}
