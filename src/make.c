#include "common.h"
#include "plw.h"
#include "m2c.h"

typedef struct BSA { s16 a; u8 b; u8 c; } BSA;
typedef struct BSN { s16 a; u8 b; u8 c; BSA *src; s16 s8; s16 sA; struct BSN *next; } BSN;
typedef struct PWN { s16 a; s16 p; u8 b; u8 c; struct PWN *next; } PWN;
M2C_UNK free_pwmemlist(void *);
s32 not_bhead(u8);
void *pword_list(s32, s32, u8, u8);
s32 setu_end(u8, u8);
extern u8 kana_ustr[];
void *make_bsmem(s32 arg0, s32 arg1, BSA *arg2);
void *make_bsmem(s32 arg0, s32 arg1, BSA *arg2) {
    s32 temp_s0;
    s32 temp_s1;
    PWN *var_s2;
    void *temp_s3;
    BSN *var_s4;
    BSN *var_s5;
    BSN *temp_v0;
    BSN *temp_v0_2;

    temp_s1 = arg2->a;
    var_s4 = 0;
    var_s5 = 0;
    temp_s0 = arg0 + temp_s1;
    var_s2 = pword_list(temp_s0, arg1, arg2->b, arg2->c);
    if (var_s2 == (void *)-1) {
        return (void *)-1;
    }
    temp_s3 = var_s2;
    if (var_s2 != 0) {
        do {
        temp_v0 = (BSN *) (alloc_mem());
        if (temp_v0 == 0) {
            break;
        }
            if (var_s4 == 0) {
                var_s4 = temp_v0;
            }
            temp_v0->a = temp_s1 + var_s2->a;
            temp_v0->b = var_s2->b;
            temp_v0->c = var_s2->c;
            temp_v0->src = arg2;
            temp_v0->s8 = 0;
            temp_v0->sA = 0;
            temp_v0->next = 0;
            if (var_s5 != 0) {
                var_s5->next = temp_v0;
            }
            var_s2 = var_s2->next;
            var_s5 = temp_v0;
        } while (var_s2 != 0);
    }
    free_pwmemlist(temp_s3);
    if (temp_s1 > 0) {
        if ((setu_end(arg2->b, arg2->c) != 0) && ((temp_s0 >= arg1) || (not_bhead(*(kana_ustr + temp_s0)) == 0))) {
            temp_v0_2 = (BSN *) (alloc_mem());
            if (temp_v0_2 != 0) {
                if (var_s4 == 0) {
                    var_s4 = temp_v0_2;
                }
                temp_v0_2->a = temp_s1;
                temp_v0_2->b = arg2->b;
                temp_v0_2->c = arg2->c;
                temp_v0_2->src = arg2;
                temp_v0_2->s8 = 0;
                temp_v0_2->sA = 0;
                temp_v0_2->next = 0;
                if (var_s5 != 0) {
                    var_s5->next = temp_v0_2;
                }
            }
        }
    }
    return var_s4;
}

static void *ins_bsmem(void *arg0, void *arg1) {
    void *var_v1;
    void *var_a2;
    s32 temp_a3;

    temp_a3 = M2C_FIELD(arg1, s16 *, 0);
    if ((arg0 == 0) || (M2C_FIELD(arg0, s16 *, 0) < temp_a3)) {
        M2C_FIELD(arg1, void **, 0xC) = arg0;
        return arg1;
    }
    var_a2 = arg0;
    var_v1 = M2C_FIELD(arg0, void **, 0xC);
    while (var_v1 != 0) {
        if (M2C_FIELD(var_v1, s16 *, 0) < temp_a3) {
            break;
        }
        var_a2 = var_v1;
        var_v1 = M2C_FIELD(var_v1, void **, 0xC);
    }
    M2C_FIELD(var_a2, void **, 0xC) = arg1;
    M2C_FIELD(arg1, void **, 0xC) = var_v1;
    return arg0;
}


extern struct { s32 f0; s32 f1; s32 f2; s32 f3; s32 f4; s32 f5; s32 f6; } hchar[];
void hchar_addbsmem(s32 arg0, void *arg1);
void hchar_addbsmem(s32 arg0, void *arg1) {
    void *temp_t0;
    void **temp_t1;
    void *var_a0;
    void *var_a1;

    var_a1 = arg1;
    temp_t1 = (void **)((u8 *)&hchar[0].f2 + arg0 * sizeof(hchar[0]));
    var_a0 = *temp_t1;
    if (var_a1 != 0) {
        do {
            temp_t0 = M2C_FIELD(var_a1, void **, 0xC);
            var_a0 = ins_bsmem(var_a0, var_a1);
            var_a1 = temp_t0;
        } while (temp_t0 != 0);
    }
    *temp_t1 = var_a0;
}
