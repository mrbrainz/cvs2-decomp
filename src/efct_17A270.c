#include "common.h"
#include "plw.h"
void efct_ers();
void efct_die();

void efct01_set();
void efct01_set(PLW *arg0) {
    free_set(arg0);
    efct_set(arg0);
}

void efct0f_set();
void efct0f_set(PLW *arg0) {
    free_set(arg0);
    efct_set(arg0);
}

void efct1e_set();
void efct1e_set(PLW *wk) {
    free_set(wk);
    efct_set(wk);
}

void efct22_set();
void efct22_set(PLW *arg0) {
    free_set(arg0);
    efct_set(arg0);
}

void efct25_set();
void efct25_set(PLW *arg0) {
    free_set(arg0);
    efct_set(arg0);
}

void efct26_set();
void efct26_set(PLW *arg0) {
    free_set(arg0);
    efct_set(arg0);
}

void efct29_set();
void efct29_set(PLW *arg0) {
    free_set(arg0);
    efct_set(arg0);
}

void efct2b_set();
void efct2b_set(PLW *arg0) {
    free_set(arg0);
    efct_set(arg0);
}

void efct2c_set();
void efct2c_set(PLW *wk) {
    free_set(wk);
    efct_set(wk);
}

INCLUDE_ASM("asm/nonmatchings/efct_17A270", free_set);

INCLUDE_ASM("asm/nonmatchings/efct_17A270", efct_set);

INCLUDE_ASM("asm/nonmatchings/efct_17A270", free_move);

INCLUDE_ASM("asm/nonmatchings/efct_17A270", efct_move);

INCLUDE_ASM("asm/nonmatchings/efct_17A270", free_int);

INCLUDE_ASM("asm/nonmatchings/efct_17A270", efct_int);

INCLUDE_ASM("asm/nonmatchings/efct_17A270", free_mov);

INCLUDE_ASM("asm/nonmatchings/efct_17A270", efct_mov);

void efct_die(PLW *wk) {
    wk->unk_004 += 1;
    efct_ers(wk);
}

void efct_ers(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/efct_17A270", free_char_set);

INCLUDE_ASM("asm/nonmatchings/efct_17A270", efct_char_set);
