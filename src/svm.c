#include "common.h"
#include "plw.h"
extern void (*dc13_jmp_tbl__338[])();
static void dc13_mv();
#include "m2c.h"
void dc13_mv00();

INCLUDE_ASM("asm/nonmatchings/svm", SVM_Lock);

INCLUDE_ASM("asm/nonmatchings/svm", SVM_Unlock);

INCLUDE_ASM("asm/nonmatchings/svm", SVM_CallErr);

INCLUDE_ASM("asm/nonmatchings/svm", SVM_CallErr1);

INCLUDE_ASM("asm/nonmatchings/svm", SVM_CallErr2);

INCLUDE_ASM("asm/nonmatchings/svm", SVM_ItoA);

INCLUDE_ASM("asm/nonmatchings/svm", SVM_ItoA2);

INCLUDE_ASM("asm/nonmatchings/svm", SVM_SetCbSvr);

INCLUDE_ASM("asm/nonmatchings/svm", SVM_DelCbSvr);

INCLUDE_ASM("asm/nonmatchings/svm", SVM_SetCbSvrId);

INCLUDE_ASM("asm/nonmatchings/svm", SVM_SetCbBdr);

INCLUDE_ASM("asm/nonmatchings/svm", SVM_GotoSvrBorder);

INCLUDE_ASM("asm/nonmatchings/svm", SVM_SetCbErr);

INCLUDE_ASM("asm/nonmatchings/svm", SVM_SetCbLock);

INCLUDE_ASM("asm/nonmatchings/svm", SVM_SetCbUnlock);

INCLUDE_ASM("asm/nonmatchings/svm", SVM_ExecSvrFunc);

INCLUDE_ASM("asm/nonmatchings/svm", SVM_ExecSvrFuncId);

INCLUDE_ASM("asm/nonmatchings/svm", SVM_ExecSvrVint);

INCLUDE_ASM("asm/nonmatchings/svm", SVM_ExecSvrUsrVsync);

INCLUDE_ASM("asm/nonmatchings/svm", SVM_ExecSvrVsync);

INCLUDE_ASM("asm/nonmatchings/svm", SVM_ExecSvrVsync0);

INCLUDE_ASM("asm/nonmatchings/svm", SVM_ExecSvrVsync1);

INCLUDE_ASM("asm/nonmatchings/svm", SVM_ExecSvrUhigh);

M2C_UNK SVM_ExecSvrFunc(M2C_UNK);
asm void SVM_ExecSvrMain(void);
asm void SVM_ExecSvrMain(void) {
    addiu sp, sp, -0x10
    sd ra, 0x0(sp)
    jal SVM_ExecSvrFunc
    addiu a0, zero, 0x4
    ld ra, 0x0(sp)
    jr ra
    addiu sp, sp, 0x10
    nop
}

asm void SVM_ExecSvrMwIdle(void);
asm void SVM_ExecSvrMwIdle(void) {
    addiu sp, sp, -0x10
    sd ra, 0x0(sp)
    jal SVM_ExecSvrFunc
    addiu a0, zero, 0x5
    ld ra, 0x0(sp)
    jr ra
    addiu sp, sp, 0x10
    nop
}

asm void SVM_ExecSvrUsrIdle(void);
asm void SVM_ExecSvrUsrIdle(void) {
    addiu sp, sp, -0x10
    sd ra, 0x0(sp)
    jal SVM_ExecSvrFunc
    addiu a0, zero, 0x6
    ld ra, 0x0(sp)
    jr ra
    addiu sp, sp, 0x10
    nop
}

INCLUDE_ASM("asm/nonmatchings/svm", SVM_GetExecCount);

INCLUDE_ASM("asm/nonmatchings/svm", SVM_Init);

INCLUDE_ASM("asm/nonmatchings/svm", SVM_Finish);

INCLUDE_ASM("asm/nonmatchings/svm", SurvivalDemoMain);

INCLUDE_ASM("asm/nonmatchings/svm", SurvivalClearDemo);

INCLUDE_ASM("asm/nonmatchings/svm", suv_stage_set);

INCLUDE_ASM("asm/nonmatchings/svm", Dc13_model_set);

INCLUDE_ASM("asm/nonmatchings/svm", Dc13_result_set);

static void dc13_mv(void *arg0) {
    dc13_jmp_tbl__338[M2C_FIELD(arg0, s8 *, 0x23)]();
}

void dc13_mv00(void) {

}

INCLUDE_ASM("asm/nonmatchings/svm", dc13_mv01);

INCLUDE_ASM("asm/nonmatchings/svm", dc13_mv02);

INCLUDE_ASM("asm/nonmatchings/svm", dc13_mv03);

INCLUDE_ASM("asm/nonmatchings/svm", dc13_mv04);

INCLUDE_ASM("asm/nonmatchings/svm", dc13_mv08_mdl);

INCLUDE_ASM("asm/nonmatchings/svm", dc13_mv08);

INCLUDE_ASM("asm/nonmatchings/svm", dc13_mv09);

INCLUDE_ASM("asm/nonmatchings/svm", dc13_mv0a);

INCLUDE_ASM("asm/nonmatchings/svm", dc13_mv0b);

typedef struct {
    f32 x, y, z;
} Vec3f_dc13;
extern Vec3f_dc13 dc13_pos00[];

void dc13_mv0c(PLW *arg0);
void dc13_mv0c(PLW *arg0) {
    if (arg0->unk_004 == 0) {
        arg0->unk_004 += 1;
        arg0->disp_flags |= 1;
        *(Vec3f_dc13 *)&arg0->unk_030 = dc13_pos00[M2C_FIELD(arg0, s32 *, 0x90)];
    }
}

extern s8 req_flag;
void dc13_mv0d();
void dc13_mv0d(void *arg0) {
    struct { s8 p[0x28]; s32 v; } *fa_arg0_28;
    struct { s8 p[0x38]; s32 v; } *fa_arg0_38;
    struct { s8 p[0x60]; s32 v; } *fa_arg0_60;
    struct { s8 p[0x64]; s32 v; } *fa_arg0_64;
    struct { s8 p[0x68]; s32 v; } *fa_arg0_68;
    struct { s8 p[0x6c]; s32 v; } *fa_arg0_6C;
    struct { s8 p[0x2]; s8 v; } *fa_arg0_2;
    struct { s8 p[0x4]; s8 v; } *fa_arg0_4;
    fa_arg0_4 = (void *)arg0;
    fa_arg0_2 = (void *)arg0;
    fa_arg0_6C = (void *)arg0;
    fa_arg0_68 = (void *)arg0;
    fa_arg0_64 = (void *)arg0;
    fa_arg0_60 = (void *)arg0;
    fa_arg0_38 = (void *)arg0;
    fa_arg0_28 = (void *)arg0;
    if (fa_arg0_4->v == 0) {
        fa_arg0_2->v = 0;
        if (req_flag != 0) {
            fa_arg0_4->v = (s8) (fa_arg0_4->v + 1);
            fa_arg0_2->v = 1;
            fa_arg0_28->v = 0x40421;
            fa_arg0_38->v = 0xC10E6666;
            fa_arg0_60->v = 0x3F000000;
            fa_arg0_64->v = 0;
            fa_arg0_68->v = 0;
            fa_arg0_6C->v = 0;
        }
    }
}
