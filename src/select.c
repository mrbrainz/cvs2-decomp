#include "common.h"
#include "plw.h"
#include "m2c.h"
extern struct { s32 f0; s32 f1; s32 f2; s32 f3; s32 f4; s32 f5; s32 f6; } hchar[];

s32 current_makedisp();
s32 first_makedisp(s32 arg0, s32 arg1, s32 arg2);
extern s32 cur_pos;
extern s32 cur_len;
s32 bunsetu_len(s32);
M2C_UNK change_kind(M2C_UNK *, s32, M2C_UNK);
extern u8 meanbuf[];
s32 disp_select(void);
s32 disp_select(void) {
    M2C_UNK *var_s0;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_s1;
    s32 var_s2;
    s32 var_s3;
    s32 var_s4;

    var_s0 = (void *)meanbuf;
    var_s3 = 0;
    var_s2 = 0;
    temp_v0 = bunsetu_len(0);
    var_s4 = temp_v0;
    if (temp_v0 != 0) {
        do {
            if (var_s3 == cur_pos) {
                var_s1 = current_makedisp(var_s3, var_s4, var_s0);
                cur_len = var_s4;
                change_kind(var_s0, var_s1, 7);
            } else {
                var_s1 = first_makedisp(var_s3, var_s4, (s32) var_s0);
                change_kind(var_s0, var_s1, 6);
            }
            var_s3 += var_s4;
            var_s0 = (M2C_UNK *)((u8 *)var_s0 + var_s1 * 2);
            var_s2 += var_s1;
            temp_v0_2 = bunsetu_len(var_s3);
            var_s4 = temp_v0_2;
        } while (temp_v0_2 != 0);
    }
    return var_s2;
}

extern s32 top_kh;
extern s32 gun_nkh;
M2C_UNK kouho_makedisp(s32, M2C_UNK, s32, M2C_UNK);
extern s32 func_mode;
extern s32 sel_job;
s32 current_makedisp(s32 arg0, M2C_UNK arg1, M2C_UNK arg2) {
    s32 var_v0;

    if ((sel_job == 1) || (func_mode >= 3)) {
        var_v0 = take_kouho(top_kh, gun_nkh);
    } else {
        var_v0 = take_kouho(hchar[arg0].f3, 0);
    }
    return kouho_makedisp(arg0, arg1, var_v0, arg2);
}

s32 first_makedisp(s32 arg0, s32 arg1, s32 arg2) {
    return kouho_makedisp(arg0, arg1, hchar[arg0].f3, arg2);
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
