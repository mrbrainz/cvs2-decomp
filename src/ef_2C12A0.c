#include "common.h"
#include "plw.h"
#include "m2c.h"
void ef_gr_set();

 ef_gr_hit_public();

void ef_gr_hit_set(void *arg0, M2C_UNK arg1, M2C_UNK arg2) {
    Vib_req((s32) M2C_FIELD(arg0, s8 *, 0x548), 4);
    ef_gr_hit_public(arg0, arg1, arg2, 0);
}

 ef_gr_hit_public();

void ef_sp_gr_hit_set(void *arg0, M2C_UNK arg1, M2C_UNK arg2) {
    Vib_req((s32) M2C_FIELD(arg0, s8 *, 0x548), 4);
    ef_gr_hit_public(arg0, arg1, arg2, 1);
    ef_gr_hit_public(arg0, arg1, arg2, 0);
}

void ef_gr_set(void *a0, void *a1, void *a2) {
    ef_gr_hit_public((void *)((void *)(a0)), a1, a2, (void *)2);
}

void ef_sp_wall_hit_set();
void ef_sp_wall_hit_set(void *arg0, M2C_UNK arg1, M2C_UNK arg2) {
    Vib_req((s32) M2C_FIELD(arg0, s8 *, 0x548), 4);
    ef_gr_hit_public(arg0, arg1, arg2, 3);
}

M2C_UNK ef_explosion_set(void *, M2C_UNK, M2C_UNK);
void ef_bomb_set();
void ef_bomb_set(PLW *arg0, M2C_UNK arg1, M2C_UNK arg2) {
    Vib_req((s32) arg0->unk_08C, 4);
    ef_explosion_set(arg0, arg1, arg2);
}

INCLUDE_ASM("asm/nonmatchings/ef_2C12A0", ef_gr_hit_public);

extern u8 model_work[];
extern s16 scroll_work[];
static void ef_gr_hit_move(PLW *wk);
static void ef_gr_hit_move(PLW *wk) {
#pragma divbyzerocheck on
    if (wk->timer >= wk->unk_022 * wk->timer2) {
        wk->unk_002 = 0;
        Push_work();
        return;
    }
    wk->unk_002 = 1;
    wk->unk_088 = wk->unk_023 + wk->timer / wk->timer2;
    wk->unk_02C = model_work + 0x20;
    if (wk->unk_020 == 3) {
        wk->pos_x = scroll_work[3] + (wk->dir != 0 ? 0xC0 : -0xC0);
    }
    wk->timer += 1;
}
#pragma divbyzerocheck off
