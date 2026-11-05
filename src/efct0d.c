#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef struct { f32 x, y, z; } V3f;
void efct0d_ers();
void efct0d_die();

void *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);
void efct0d_move(PLW *wk);
s32 efct0d_set();
s32 efct0d_set(void *arg0) {
    PLW *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))efct0d_move;
        temp_v0->owner = arg0;
        temp_v0->unk_001 = (s8) M2C_FIELD(arg0, s8 *, 1);
        temp_v0->unk_08C = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        temp_v0->unk_08E = 0;
        temp_v0->unk_000 = 1;
    }
    return (s32) temp_v0;
}

typedef struct { f32 a, b, c, d; } V4f;
extern void (*efct0d_jmp_tbl__44[])();
void efct0d_move(PLW *wk) {
    PLW *temp_v1;

    temp_v1 = wk->owner;
    wk->unk_024 = temp_v1->unk_024;
    wk->unk_08B = temp_v1->unk_08B - 1;
    wk->disp_flags = temp_v1->disp_flags;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_v1 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_v1 + 0x48);
    if (special_req_ck() == 0) {
        efct0d_jmp_tbl__44[wk->unk_004](wk);
    }
}

void efct0d_char_set(PLW *wk);
void efct0d_int(PLW *wk);
void efct0d_int(PLW *wk) {
    PLW *temp_s1;

    temp_s1 = wk->owner;
    wk->unk_004 += 1;
    wk->cd = temp_s1->cd;
    efct0d_char_set(wk);
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s1->pos_fx_x;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s1->disp_prio;
    wk->dir = 0;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->unk_026 = 4;
    wk->unk_027 = 1;
}

INCLUDE_ASM("asm/nonmatchings/efct0d", efct0d_mov);

void efct0d_die(PLW *wk) {
    wk->unk_004 += 1;
    efct0d_ers(wk);
}

void efct0d_ers(PLW *wk) {
    Push_work();
}

void efct0d_char_set(PLW *wk) {
    PLW *temp_a2;
    u8 *temp_a3;
    u8 *temp_a1;

    temp_a2 = wk->owner;
    temp_a3 = temp_a2->cd->anim;
    temp_a1 = &temp_a3[*(s32 *)(temp_a3 + 0xC)];
    if (temp_a2->frame->eff_no != 0) {
        wk->unk_002 = 1;
        ef_char_set(wk, temp_a1, (s32) temp_a2->frame->eff_no);
        return;
    }
    wk->unk_002 = 0;
    wk->unk_022 = 0;
}
