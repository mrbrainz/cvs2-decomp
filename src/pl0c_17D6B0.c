#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/pl0c_17D6B0", pl0c_eff_set);

INCLUDE_ASM("asm/nonmatchings/pl0c_17D6B0", pl0c_eff_main);

void pl0c_eff_move();
void pl0c_eff_init();
void pl0c_eff_init(PLW *wk) {
    PLW *temp_a3;
    s16 temp_a1;
    u8 *temp_a2;
    u8 *temp_t0;

    wk->unk_004 += 1;
    temp_a3 = wk->owner;
    wk->cd = temp_a3->cd;
    temp_t0 = temp_a3->cd->anim;
    temp_a2 = &temp_t0[M2C_FIELD(temp_t0, s32 *, 0xC)];
    M2C_FIELD(wk, u8 **, 0xC0) = temp_a2;
    wk->unk_0A5[0] = 1;
    temp_a1 = temp_a3->disp_prio;
    wk->disp_prio = temp_a1;
    wk->unk_002 = 0;
    wk->unk_025[1] = 4;
    wk->unk_025[2] = 5;
    pl0c_eff_move();
}

extern void (*eff_move_tbl__58[2])();
void pl0c_eff_move();
void pl0c_eff_move(PLW *wk) {
    eff_move_tbl__58[wk->unk_020]();
}
