#include "common.h"
#include "plw.h"
extern void (*dc13_jmp_tbl__338[])();
void dc13_mv();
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

INCLUDE_ASM("asm/nonmatchings/svm", SVM_ExecSvrMain);

INCLUDE_ASM("asm/nonmatchings/svm", SVM_ExecSvrMwIdle);

INCLUDE_ASM("asm/nonmatchings/svm", SVM_ExecSvrUsrIdle);

INCLUDE_ASM("asm/nonmatchings/svm", SVM_GetExecCount);

INCLUDE_ASM("asm/nonmatchings/svm", SVM_Init);

INCLUDE_ASM("asm/nonmatchings/svm", SVM_Finish);

INCLUDE_ASM("asm/nonmatchings/svm", SurvivalDemoMain);

INCLUDE_ASM("asm/nonmatchings/svm", SurvivalClearDemo);

INCLUDE_ASM("asm/nonmatchings/svm", suv_stage_set);

INCLUDE_ASM("asm/nonmatchings/svm", Dc13_model_set);

INCLUDE_ASM("asm/nonmatchings/svm", Dc13_result_set);

void dc13_mv(void *arg0) {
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

INCLUDE_ASM("asm/nonmatchings/svm", dc13_mv0c);

INCLUDE_ASM("asm/nonmatchings/svm", dc13_mv0d);
