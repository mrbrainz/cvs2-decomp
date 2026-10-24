#include "common.h"
#include "plw.h"
#include "m2c.h"
extern void (*eff_move_tbl__58_003934F0[])();
void pl20_eff_move();
void pl20_eff_die();
s32 Push_work();
void pl20_eff_erase();

INCLUDE_ASM("asm/nonmatchings/move_284F70", pl20_eff_set);

INCLUDE_ASM("asm/nonmatchings/move_284F70", pl20_eff_main);

void pl20_eff_init();
void pl20_eff_init(PLW *wk) {
    PLW *temp_a3;
    s16 temp_a2;

    temp_a3 = wk->owner;
    wk->unk_004 += 1;
    wk->cd = temp_a3->cd;
    temp_a2 = temp_a3->disp_prio;
    wk->disp_prio = temp_a2;
    wk->dir = 0;
    wk->unk_002 = 1;
    wk->unk_025[1] = 4;
    wk->unk_025[2] = 5;
    pl20_eff_move();
}

void pl20_eff_move(PLW *wk) {
    eff_move_tbl__58_003934F0[wk->unk_020]();
}

extern void (*type_0000_jp__63[])();
void type_0000_00285130();
void type_0000_00285130(PLW *wk) {
    type_0000_jp__63[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/move_284F70", move_0000_00285150);

INCLUDE_ASM("asm/nonmatchings/move_284F70", move_0001_00285240);

extern void (*type_1000_jp__86[])();
void type_1000();
void type_1000(PLW *wk) {
    type_1000_jp__86[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/move_284F70", move_1000);

extern void (*type_2000_jp__98[])();
void type_2000();
void type_2000(PLW *wk) {
    type_2000_jp__98[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/move_284F70", move_2000);

INCLUDE_ASM("asm/nonmatchings/move_284F70", move_2001);

extern void (*type_3000_jp__125[])();
void type_3000();
void type_3000(PLW *wk) {
    type_3000_jp__125[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/move_284F70", move_3000);

INCLUDE_ASM("asm/nonmatchings/move_284F70", move_3001);

extern void (*type_4000_jp__153[])();
void type_4000();
void type_4000(PLW *wk) {
    type_4000_jp__153[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/move_284F70", move_4000);

M2C_UNK pl_rate_add_y();
void move_4001();
void move_4001(PLW *wk) {
    pl_rate_add_y();
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        return;
    }
    ef_char_move(wk);
}

extern void (*type_5000_jp__172[])();
void type_5000();
void type_5000(PLW *wk) {
    PLW *temp_s1;
    s8 var_v1;

    temp_s1 = wk->owner;
    type_5000_jp__172[wk->unk_005](wk);
    wk->unk_024 = temp_s1->unk_024;
    if (wk->unk_0BC[4] != 4) {
        var_v1 = -1;
        wk->unk_08B = var_v1;
    } else {
        var_v1 = 1;
        wk->unk_08B = var_v1;
    }
}

INCLUDE_ASM("asm/nonmatchings/move_284F70", move_5000);

INCLUDE_ASM("asm/nonmatchings/move_284F70", move_5001);

extern void (*type_7000_jp__200[])();
void type_7000();
void type_7000(PLW *wk) {
    type_7000_jp__200[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/move_284F70", move_7000);

INCLUDE_ASM("asm/nonmatchings/move_284F70", move_7001);

void pl20_eff_die(PLW *wk) {
    wk->unk_004 += 1;
    wk->unk_002 = 0;
}

void pl20_eff_erase(PLW *wk) {
    Push_work();
}
