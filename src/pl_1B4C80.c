#include "common.h"
#include "plw.h"
#include "m2c.h"
void tex_sel_sub_wait();
void pl_sel_sub_wait();

extern void (*sel_main_jmp__38[])();
void SelectMainMove();
void SelectMainMove(PLW *wk) {
    sel_main_jmp__38[Sys->unk_000[3]]();
}

INCLUDE_ASM("asm/nonmatchings/pl_1B4C80", sel_init);

INCLUDE_ASM("asm/nonmatchings/pl_1B4C80", sel_main);

INCLUDE_ASM("asm/nonmatchings/pl_1B4C80", gr_sel_init);

INCLUDE_ASM("asm/nonmatchings/pl_1B4C80", gr_sel_demo);

INCLUDE_ASM("asm/nonmatchings/pl_1B4C80", gr_sel_main);

INCLUDE_ASM("asm/nonmatchings/pl_1B4C80", gr_sel_wait);

INCLUDE_ASM("asm/nonmatchings/pl_1B4C80", pl_sel_init1);

INCLUDE_ASM("asm/nonmatchings/pl_1B4C80", pl_sel_init2);

INCLUDE_ASM("asm/nonmatchings/pl_1B4C80", pl_sel_demo);

INCLUDE_ASM("asm/nonmatchings/pl_1B4C80", pl_sel_main);

INCLUDE_ASM("asm/nonmatchings/pl_1B4C80", pl_sel_wait);

INCLUDE_ASM("asm/nonmatchings/pl_1B4C80", rs_sel_init);

typedef struct { u8 b0; u8 p1[9]; u16 h0A; s16 h0C; u8 p2[0xA]; s8 b18; } SelW;
extern u8 draw_dm00[];
void rs_sel_main(PLW *wk);
void rs_sel_main(PLW *wk) {
    extern SelW SelectWork;
    if (SelectWork.b18 != 0x30) {
        ratio_select();
    } else {
        SelectWork.b0 += 1;
        SelectWork.h0C = 0x28;
        Sys->unk_000[0x2E] = 1;
    }
    Work_move(5);
    SelectWork.h0A += 1;
    GameTransSet((s32 *)draw_dm00);
}

INCLUDE_ASM("asm/nonmatchings/pl_1B4C80", rs_sel_end);

INCLUDE_ASM("asm/nonmatchings/pl_1B4C80", sel_exit);

extern u8 SelectWork[];
extern void (*pl_sel_grv_sub_jmp__471[])(PLW *);
void pl_select_grv_sub(PLW *wk);
void pl_select_grv_sub(PLW *wk) {
    pl_sel_grv_sub_jmp__471[(SelectWork + 4)[wk->unk_548]](wk);
}

INCLUDE_ASM("asm/nonmatchings/pl_1B4C80", pl_sel_sub_grv_ck);

INCLUDE_ASM("asm/nonmatchings/pl_1B4C80", pl_sel_sub_grb);

void pl_sel_sub_grv_end(PLW *wk);
void pl_sel_sub_grv_end(PLW *wk) {
    SelectWork[8] |= (u8)(1 << wk->unk_548);
    SelectWork[4 + wk->unk_548] = 3;
}

extern void (*pl_sel_grv_sub_jmp__523[])(PLW *);
void pl_select_pl_sub(PLW *wk);
void pl_select_pl_sub(PLW *wk) {
    pl_sel_grv_sub_jmp__523[(SelectWork + 4)[wk->unk_548]](wk);
}

INCLUDE_ASM("asm/nonmatchings/pl_1B4C80", pl_sel_sub_ck);

INCLUDE_ASM("asm/nonmatchings/pl_1B4C80", pl_sel_sub_pl);

INCLUDE_ASM("asm/nonmatchings/pl_1B4C80", pl_sel_sub_end);

void pl_sel_sub_wait1(PLW *wk);
void pl_sel_sub_wait1(PLW *wk) {
    s16 temp_v1;

    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16)temp_v1 < 0) {
        SelectWork[wk->unk_548 + 4]++;
        SelectWork[wk->unk_548 + 0x14] = 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/pl_1B4C80", sel_next_player_set);

INCLUDE_ASM("asm/nonmatchings/pl_1B4C80", pl_sel_sub_end_ck);

void pl_sel_sub_wait(PLW *wk) {

}

INCLUDE_ASM("asm/nonmatchings/pl_1B4C80", pl_sel_sub_time_over);

INCLUDE_ASM("asm/nonmatchings/pl_1B4C80", cursor_ck2);

INCLUDE_ASM("asm/nonmatchings/pl_1B4C80", sel_color_set);

INCLUDE_ASM("asm/nonmatchings/pl_1B4C80", pl_color_ck_001B7FF0);

INCLUDE_ASM("asm/nonmatchings/pl_1B4C80", TextSelect);

extern void (*tex_sel_sub_jmp__960[])();
void tex_select_sub(PLW *wk);
void tex_select_sub(PLW *wk) {
    s8 temp_a1;

    temp_a1 = wk->unk_548;
    tex_sel_sub_jmp__960[(SelectWork + 4)[temp_a1]](wk);
}

extern u8 SelectWork[];
void tex_sel_sub_ck(PLW *wk);
void tex_sel_sub_ck(PLW *wk) {
    (SelectWork + 4)[wk->unk_548] += 1;
}

INCLUDE_ASM("asm/nonmatchings/pl_1B4C80", tex_sel_sub_grb);

INCLUDE_ASM("asm/nonmatchings/pl_1B4C80", tex_sel_sub_pl);

INCLUDE_ASM("asm/nonmatchings/pl_1B4C80", tex_sel_sub_col);

extern u8 SelectWork[];
void tex_sel_sub_end();
void tex_sel_sub_end(PLW *wk) {
    (SelectWork + 4)[wk->unk_548] = 0xE;
    (SelectWork + 0x12)[wk->unk_548] = 0;
}

void tex_sel_sub_check(PLW *wk);
void tex_sel_sub_check(PLW *wk) {
    (SelectWork + 4)[wk->unk_548] += 1;
}

void tex_sel_sub_end_ck(PLW *wk);
void tex_sel_sub_end_ck(PLW *wk) {
    u8 v;
    SelectWork[8] |= (u8)(1 << wk->unk_548);
    SelectWork[4 + wk->unk_548] += 1;
    if (Sys->unk_03B[0xC9] & wk->unk_4B3[0x25]) {
        v = SelectWork[6 + wk->unk_548];
        if (v == 0) {
            wk->unk_518[0x15] = 1;
            return;
        }
        wk->unk_518[0x15] = v;
    }
}

void tex_sel_sub_wait(PLW *wk) {

}

INCLUDE_ASM("asm/nonmatchings/pl_1B4C80", pl_sel_disp);

INCLUDE_ASM("asm/nonmatchings/pl_1B4C80", sel_stage);

INCLUDE_ASM("asm/nonmatchings/pl_1B4C80", point2id);

INCLUDE_ASM("asm/nonmatchings/pl_1B4C80", point_hosei);

INCLUDE_ASM("asm/nonmatchings/pl_1B4C80", point_lever_ck);

INCLUDE_ASM("asm/nonmatchings/pl_1B4C80", cursor_sub);

INCLUDE_ASM("asm/nonmatchings/pl_1B4C80", same_char_ck);

INCLUDE_ASM("asm/nonmatchings/pl_1B4C80", cursor_sub2);
