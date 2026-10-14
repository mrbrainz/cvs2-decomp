#include "common.h"
#include "plw.h"
void pl27_win3();
void pl27_sit_p01();
void pl27_sit_k01();
void pl27_nml_p01();
s32 pl_atck_move();
void pl27_nml_k01();
void em27_special();

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_init);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_win);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_win0);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_win1);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_win2);

void pl27_win3(PLW *wk) {
    score_wait_wait(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_appear);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_appear0);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_appear1);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_appear2);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_appear3);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_appear4);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_appear5);

INCLUDE_ASM("asm/nonmatchings/pl27", vs15_appear0);

INCLUDE_ASM("asm/nonmatchings/pl27", vs15_appear1);

INCLUDE_ASM("asm/nonmatchings/pl27", vs15_appear2);

INCLUDE_ASM("asm/nonmatchings/pl27", vs23_appear0);

INCLUDE_ASM("asm/nonmatchings/pl27", vs23_appear1);

INCLUDE_ASM("asm/nonmatchings/pl27", vs23_appear2);

INCLUDE_ASM("asm/nonmatchings/pl27", vs23_appear3);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_atck);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_nml_p00);

void pl27_nml_p01(PLW *wk) {
    pl_atck_move();
}

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_nml_p02);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_nml_k00);

void pl27_nml_k01(PLW *wk) {
    pl_atck_move();
}

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_nml_k02);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sit_p00);

void pl27_sit_p01(PLW *wk) {
    pl_atck_move();
}

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sit_p02);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sit_k00);

void pl27_sit_k01(PLW *wk) {
    pl_atck_move();
}

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_jatck_set);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_special_ck);

INCLUDE_ASM("asm/nonmatchings/pl27", cmd_sp_sinku_ck);

INCLUDE_ASM("asm/nonmatchings/pl27", cmd_sp_bousou_ck);

INCLUDE_ASM("asm/nonmatchings/pl27", cmd_kaiten_ck_00247CE0);

INCLUDE_ASM("asm/nonmatchings/pl27", cmd_funsai_ck);

INCLUDE_ASM("asm/nonmatchings/pl27", cmd_hakai_ck);

INCLUDE_ASM("asm/nonmatchings/pl27", cmd_sippu_ck_00247E90);

INCLUDE_ASM("asm/nonmatchings/pl27", cmd_hisyo_ck_00247F40);

INCLUDE_ASM("asm/nonmatchings/pl27", cmd_kuretu_ck);

INCLUDE_ASM("asm/nonmatchings/pl27", cmd_provoke_ck_00248090);

INCLUDE_ASM("asm/nonmatchings/pl27", cmd_gc27_ck);

INCLUDE_ASM("asm/nonmatchings/pl27", em27_special_ck);

void em27_special(PLW *wk) {
    pl27_special(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_special);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp0);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp00);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp01);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp02);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp1);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp10);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp11);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp2);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp20);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp21);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp22);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp23);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp3);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp30);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp4);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp40);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp5);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp50);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp6);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp60);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp61);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp62);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp63);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp64);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp65);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp66);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp67);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp68);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp69);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp6a);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp6b);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp6c);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp7);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp70);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp71);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp72);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp73);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp8);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp80);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp9);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp90);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_sp91);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_nage);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_nage0);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_nage1);

INCLUDE_ASM("asm/nonmatchings/pl27", pl27_nage2);
