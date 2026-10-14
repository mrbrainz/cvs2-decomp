#include "common.h"
#include "plw.h"
extern void (*em_read_tbl__1649[])();
void em_move();
void em_move_exit();
void em_yoke_set();
void em_eye_set();
void param3_read();
void param2_read();
void param1_read();
void no_read();
void if_reada2();
void em_reset0();
void em_reada3();
void em_reada2();
void em_reada19();
void em_reada18();
void em_read93();
void em_read92();
void em_read6_dm();
void em_read627();
void em_read619();
void em_read618();
void em_move05();
extern s16 a0_cnt;
extern s16 a0_cnt2;
extern s16 a0_rem;
void a0_work_clear();

INCLUDE_ASM("asm/nonmatchings/em_184520", enemy_read);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_taiki);

INCLUDE_ASM("asm/nonmatchings/em_184520", taiki_reset);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_atack);

INCLUDE_ASM("asm/nonmatchings/em_184520", atck_reset);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_yoke);

INCLUDE_ASM("asm/nonmatchings/em_184520", yoke_reset);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_eye);

INCLUDE_ASM("asm/nonmatchings/em_184520", eye_reset);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_eye_ck);

INCLUDE_ASM("asm/nonmatchings/em_184520", eye_dist_ck);

INCLUDE_ASM("asm/nonmatchings/em_184520", eye_routine_ck);

INCLUDE_ASM("asm/nonmatchings/em_184520", eye_mekuri_ck);

void em_eye_set(PLW *wk) {
    wk->unk_3C2[0xD2] = 3;
    wk->unk_3C2[0xCE] = 0;
    wk->unk_3C2[0xCF] = 0;
    wk->unk_3C2[0xD0] = 0;
    wk->unk_3C2[0xD1] = 0;
    enemy_read(wk);
}

INCLUDE_ASM("asm/nonmatchings/em_184520", a0_read);

INCLUDE_ASM("asm/nonmatchings/em_184520", a0_adrs_ret);

INCLUDE_ASM("asm/nonmatchings/em_184520", a0_work_calc);

void a0_work_clear(PLW *wk) {
    a0_rem = 0;
    a0_cnt2 = 0;
    a0_cnt = 0;
}

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read);

INCLUDE_ASM("asm/nonmatchings/em_184520", next_read);

extern void (*next_read_tbl__303[])();
void next_read_sub();
void next_read_sub(PLW *wk) {
    next_read_tbl__303[(u8) wk->unk_3C2[0xD6]]();
}

INCLUDE_ASM("asm/nonmatchings/em_184520", next_read0);

INCLUDE_ASM("asm/nonmatchings/em_184520", next_read1);

INCLUDE_ASM("asm/nonmatchings/em_184520", next_read2);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read_sub);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read0);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read0_sub);

INCLUDE_ASM("asm/nonmatchings/em_184520", read00);

INCLUDE_ASM("asm/nonmatchings/em_184520", read01);

INCLUDE_ASM("asm/nonmatchings/em_184520", read02);

INCLUDE_ASM("asm/nonmatchings/em_184520", read03);

INCLUDE_ASM("asm/nonmatchings/em_184520", read04);

INCLUDE_ASM("asm/nonmatchings/em_184520", read05);

INCLUDE_ASM("asm/nonmatchings/em_184520", read06);

INCLUDE_ASM("asm/nonmatchings/em_184520", read07);

INCLUDE_ASM("asm/nonmatchings/em_184520", read08);

INCLUDE_ASM("asm/nonmatchings/em_184520", read09);

INCLUDE_ASM("asm/nonmatchings/em_184520", read0a);

INCLUDE_ASM("asm/nonmatchings/em_184520", read0b);

INCLUDE_ASM("asm/nonmatchings/em_184520", read0c);

INCLUDE_ASM("asm/nonmatchings/em_184520", read0d);

INCLUDE_ASM("asm/nonmatchings/em_184520", read0e);

INCLUDE_ASM("asm/nonmatchings/em_184520", read0f);

INCLUDE_ASM("asm/nonmatchings/em_184520", read010);

INCLUDE_ASM("asm/nonmatchings/em_184520", read011);

INCLUDE_ASM("asm/nonmatchings/em_184520", read012);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read1);

INCLUDE_ASM("asm/nonmatchings/em_184520", read10);

INCLUDE_ASM("asm/nonmatchings/em_184520", read11);

INCLUDE_ASM("asm/nonmatchings/em_184520", read12);

INCLUDE_ASM("asm/nonmatchings/em_184520", read13);

INCLUDE_ASM("asm/nonmatchings/em_184520", read14);

INCLUDE_ASM("asm/nonmatchings/em_184520", read15);

INCLUDE_ASM("asm/nonmatchings/em_184520", read16);

INCLUDE_ASM("asm/nonmatchings/em_184520", read17);

INCLUDE_ASM("asm/nonmatchings/em_184520", read18);

INCLUDE_ASM("asm/nonmatchings/em_184520", read19);

INCLUDE_ASM("asm/nonmatchings/em_184520", read1a);

INCLUDE_ASM("asm/nonmatchings/em_184520", read1b);

INCLUDE_ASM("asm/nonmatchings/em_184520", read1c);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read2);

INCLUDE_ASM("asm/nonmatchings/em_184520", read20);

INCLUDE_ASM("asm/nonmatchings/em_184520", read22);

INCLUDE_ASM("asm/nonmatchings/em_184520", read23);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read3);

INCLUDE_ASM("asm/nonmatchings/em_184520", read30);

INCLUDE_ASM("asm/nonmatchings/em_184520", read31);

INCLUDE_ASM("asm/nonmatchings/em_184520", read32);

INCLUDE_ASM("asm/nonmatchings/em_184520", read33);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read4);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read5);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read50);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read51);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read6);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read60);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read600);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read601);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read602);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read603);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read604);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read605);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read606);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read607);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read608);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read609);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read60a);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read60b);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read60c);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read60d);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read60e);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read60f);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read610);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read611);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read612);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read613);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read614);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read615);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read616);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read617);

void em_read618(PLW *wk) {
    em_read61(wk);
}

void em_read619(PLW *wk) {
    em_read61(wk);
}

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read61a);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read61b);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read61c);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read61d);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read61e);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read626);

void em_read627(PLW *wk) {
    em_read61(wk);
}

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read628);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read629);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read62a);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read62b);

void em_read6_dm(PLW *wk) {
    em_read61(wk);
}

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read61);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read62);

INCLUDE_ASM("asm/nonmatchings/em_184520", if_read_sub);

INCLUDE_ASM("asm/nonmatchings/em_184520", if_read0);

INCLUDE_ASM("asm/nonmatchings/em_184520", if_read1);

INCLUDE_ASM("asm/nonmatchings/em_184520", if_read2);

INCLUDE_ASM("asm/nonmatchings/em_184520", if_read3);

INCLUDE_ASM("asm/nonmatchings/em_184520", if_read6);

INCLUDE_ASM("asm/nonmatchings/em_184520", if_read60);

INCLUDE_ASM("asm/nonmatchings/em_184520", if_read61);

INCLUDE_ASM("asm/nonmatchings/em_184520", if_read62);

INCLUDE_ASM("asm/nonmatchings/em_184520", if_read7);

INCLUDE_ASM("asm/nonmatchings/em_184520", if_read9);

INCLUDE_ASM("asm/nonmatchings/em_184520", if_reada);

INCLUDE_ASM("asm/nonmatchings/em_184520", if_reada0);

void if_reada2(PLW *wk) {
    if_read_sub(wk);
}

INCLUDE_ASM("asm/nonmatchings/em_184520", if_readc);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read7);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read70);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read71);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read8);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read9);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read90);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_read91);

void em_read92(PLW *wk) {
    wk->unk_3C2[0xEF] = 0;
    next_read(wk);
}

void em_read93(PLW *wk) {
    wk->unk_3C2[0xEF] = 1;
    next_read(wk);
}

INCLUDE_ASM("asm/nonmatchings/em_184520", em_reada);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_reada0);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_reada1);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_reada00);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_reada01);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_reada02);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_reada03);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_reada04);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_reada05);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_reada06);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_reada07);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_reada08);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_reada09);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_reada0a);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_reada0b);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_reada0c);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_reada0d);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_reada0e);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_reada0f);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_reada10);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_reada11);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_reada12);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_reada13);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_reada14);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_reada15);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_reada16);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_reada17);

void em_reada18(PLW *wk) {
    sw_case_seek(wk);
}

void em_reada19(PLW *wk) {
    sw_case_seek(wk);
}

INCLUDE_ASM("asm/nonmatchings/em_184520", em_reada1a);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_reada1b);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_reada1c);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_reada1d);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_reada1e);

void em_reada2(PLW *wk) {
    next_read(wk);
}

void em_reada3(PLW *wk) {
    sw_end_seek(wk);
}

INCLUDE_ASM("asm/nonmatchings/em_184520", em_reada4);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_readb);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_readc);

INCLUDE_ASM("asm/nonmatchings/em_184520", sw_case_seek);

INCLUDE_ASM("asm/nonmatchings/em_184520", sw_end_seek);

INCLUDE_ASM("asm/nonmatchings/em_184520", sw_read_sub);

INCLUDE_ASM("asm/nonmatchings/em_184520", sw_read0);

INCLUDE_ASM("asm/nonmatchings/em_184520", sw_read1);

INCLUDE_ASM("asm/nonmatchings/em_184520", sw_read2);

INCLUDE_ASM("asm/nonmatchings/em_184520", sw_read3);

INCLUDE_ASM("asm/nonmatchings/em_184520", sw_read6);

INCLUDE_ASM("asm/nonmatchings/em_184520", sw_read7);

INCLUDE_ASM("asm/nonmatchings/em_184520", sw_read9);

INCLUDE_ASM("asm/nonmatchings/em_184520", sw_reada);

INCLUDE_ASM("asm/nonmatchings/em_184520", es_read_sub);

INCLUDE_ASM("asm/nonmatchings/em_184520", es_read0);

INCLUDE_ASM("asm/nonmatchings/em_184520", es_read1);

INCLUDE_ASM("asm/nonmatchings/em_184520", es_read2);

INCLUDE_ASM("asm/nonmatchings/em_184520", es_read3);

INCLUDE_ASM("asm/nonmatchings/em_184520", es_read6);

INCLUDE_ASM("asm/nonmatchings/em_184520", es_read7);

INCLUDE_ASM("asm/nonmatchings/em_184520", es_read9);

INCLUDE_ASM("asm/nonmatchings/em_184520", es_reada);

void em_move(PLW *wk) {
    em_read_tbl__1649[(u8) wk->unk_3C2[0xD0]]();
}

extern void (*em_read_tbl__1654[])();
void em_move0();
void em_move0(PLW *wk) {
    em_read_tbl__1654[(u8) wk->unk_3C2[0xD1]]();
}

INCLUDE_ASM("asm/nonmatchings/em_184520", em_move00);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_move01);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_move02);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_move03);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_move04);

void em_move05(PLW *wk) {
    em_move_exit(wk);
}

INCLUDE_ASM("asm/nonmatchings/em_184520", em_move06);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_move07);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_move08);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_move09);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_move0a);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_move0b);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_move0c);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_move0d);

extern void (*em_move1_tbl__1790[])();
void em_move1();
void em_move1(PLW *wk) {
    em_move1_tbl__1790[(u8) wk->unk_3C2[0xD1]]();
}

INCLUDE_ASM("asm/nonmatchings/em_184520", walk_stop_check);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_move10);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_move11);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_move12);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_move13);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_move15);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_move16);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_move17);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_move18);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_move19);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_move1a);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_move2);

extern void (*em_move3_tbl__1975[])();
void em_move3();
void em_move3(PLW *wk) {
    em_move3_tbl__1975[(u8) wk->unk_3C2[0xD1]]();
}

INCLUDE_ASM("asm/nonmatchings/em_184520", em_move30);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_move31);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_move32);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_move33);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_move4);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_move5);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_move6);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_move7);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_supercom_ck);

void em_move_exit(PLW *wk) {
    wk->unk_3C2[0xCF] = 0;
    wk->unk_3C2[0xD0] = 0;
    wk->unk_3C2[0xD1] = 0;
}

INCLUDE_ASM("asm/nonmatchings/em_184520", em_yoke_ck);

void em_yoke_set(PLW *wk) {
    wk->unk_3C2[0xD2] = 2;
    wk->unk_3C2[0xCE] = 0;
    wk->unk_3C2[0xCF] = 0;
    wk->unk_3C2[0xD0] = 0;
    wk->unk_3C2[0xD1] = 0;
    enemy_read(wk);
}

INCLUDE_ASM("asm/nonmatchings/em_184520", kakuritu_sub);

INCLUDE_ASM("asm/nonmatchings/em_184520", atck_dist_calc);

INCLUDE_ASM("asm/nonmatchings/em_184520", hansya_set);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_catch_ck2);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_catch_ck);

extern void (*em_sp_ck_jmp[])();
void em_special_ck();
void em_special_ck(PLW *wk) {
    em_sp_ck_jmp[wk->unk_001]();
}

INCLUDE_ASM("asm/nonmatchings/em_184520", em_atck_read);

void param3_read(PLW *wk) {
    a0_work_calc((PLW *)6);
}

void param2_read(PLW *wk) {
    a0_work_calc((PLW *)4);
}

void param1_read(PLW *wk) {
    a0_work_calc((PLW *)2);
}

void no_read(PLW *wk) {

}

INCLUDE_ASM("asm/nonmatchings/em_184520", enemy_reset);

void em_reset0(PLW *wk) {
    em_move_exit(wk);
}

INCLUDE_ASM("asm/nonmatchings/em_184520", em_reset1);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_reset2);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_special_set);

INCLUDE_ASM("asm/nonmatchings/em_184520", em_init_yu);

INCLUDE_ASM("asm/nonmatchings/em_184520", error_to_taiki);
