#include "common.h"
#include "plw.h"
#include "m2c.h"
extern struct { s32 f0; s32 f1; s32 f2; s32 f3; s32 f4; s32 f5; s32 f6; } hchar[];

INCLUDE_ASM("asm/nonmatchings/select", disp_select);

extern s32 top_kh;
extern s32 gun_nkh;
M2C_UNK kouho_makedisp(s32, M2C_UNK, s32, M2C_UNK);
extern s32 func_mode;
extern s32 sel_job;
void current_makedisp();
void current_makedisp(s32 arg0, M2C_UNK arg1, M2C_UNK arg2) {
    s32 var_v0;

    if ((sel_job == 1) || (func_mode >= 3)) {
        var_v0 = take_kouho(top_kh, gun_nkh);
    } else {
        var_v0 = take_kouho(hchar[arg0].f3, 0);
    }
    kouho_makedisp(arg0, arg1, var_v0, arg2);
}

void first_makedisp(s32 arg0, s32 arg1, s32 arg2);
void first_makedisp(s32 arg0, s32 arg1, s32 arg2) {
    kouho_makedisp(arg0, arg1, hchar[arg0].f3, arg2);
}

INCLUDE_ASM("asm/nonmatchings/select", unify_khmem);

INCLUDE_ASM("asm/nonmatchings/select", select_tostr);

INCLUDE_ASM("asm/nonmatchings/select", select_subtostr);

INCLUDE_ASM("asm/nonmatchings/select", kh_learn);

INCLUDE_ASM("asm/nonmatchings/select", prev_learn);

INCLUDE_ASM("asm/nonmatchings/select", wd_learn);

extern s8 prev_yomi[];
void clear_prevwd();
void clear_prevwd(void) {
    prev_yomi[0] = 0;
}

INCLUDE_ASM("asm/nonmatchings/select", add_prevwd);

INCLUDE_ASM("asm/nonmatchings/select", raw_newwd);
