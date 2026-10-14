#include "common.h"

INCLUDE_ASM("asm/nonmatchings/adxstm", ADXT_SetupRtimeNumStm);

INCLUDE_ASM("asm/nonmatchings/adxstm", ADXT_SetupNrmlNumStm);

INCLUDE_ASM("asm/nonmatchings/adxstm", ADXSTM_Init);

void ADXSTM_Reset(void) {
}

INCLUDE_ASM("asm/nonmatchings/adxstm", ADXSTM_Finish);

INCLUDE_ASM("asm/nonmatchings/adxstm", ADXSTMF_SetupHandleMember);

INCLUDE_ASM("asm/nonmatchings/adxstm", ADXSTMF_CreateCvfsRt);

INCLUDE_ASM("asm/nonmatchings/adxstm", ADXSTMF_CreateCvfs);

INCLUDE_ASM("asm/nonmatchings/adxstm", ADXSTMF_Destroy);

INCLUDE_ASM("asm/nonmatchings/adxstm", ADXSTM_OpenFileRangeEx);

INCLUDE_ASM("asm/nonmatchings/adxstm", ADXSTM_OpenFileRangeExRt);

INCLUDE_ASM("asm/nonmatchings/adxstm", ADXSTM_OpenFnameEx);

INCLUDE_ASM("asm/nonmatchings/adxstm", ADXSTM_OpenFname);

INCLUDE_ASM("asm/nonmatchings/adxstm", ADXSTM_OpenFileRange);

INCLUDE_ASM("asm/nonmatchings/adxstm", ADXSTM_Close);

INCLUDE_ASM("asm/nonmatchings/adxstm", ADXSTM_GetStat);

INCLUDE_ASM("asm/nonmatchings/adxstm", ADXSTM_Seek);

INCLUDE_ASM("asm/nonmatchings/adxstm", ADXSTM_Tell);

INCLUDE_ASM("asm/nonmatchings/adxstm", ADXSTM_Start);

INCLUDE_ASM("asm/nonmatchings/adxstm", ADXSTM_Stop);

INCLUDE_ASM("asm/nonmatchings/adxstm", ADXSTM_EntryEosFunc);

INCLUDE_ASM("asm/nonmatchings/adxstm", ADXSTM_SetEos);

INCLUDE_ASM("asm/nonmatchings/adxstm", adxstm_sj_internal_error);

INCLUDE_ASM("asm/nonmatchings/adxstm", adxstmf_stat_exec);

INCLUDE_ASM("asm/nonmatchings/adxstm", ADXSTMF_ExecHndl);

INCLUDE_ASM("asm/nonmatchings/adxstm", ADXSTM_ExecServer);

INCLUDE_ASM("asm/nonmatchings/adxstm", ADXSTM_GetCurOfst);

INCLUDE_ASM("asm/nonmatchings/adxstm", ADXSTM_GetBufSize);

INCLUDE_ASM("asm/nonmatchings/adxstm", ADXSTM_GetSj);

INCLUDE_ASM("asm/nonmatchings/adxstm", ADXSTM_SetBufSize);

INCLUDE_ASM("asm/nonmatchings/adxstm", ADXSTM_SetReqRdSize);

void ADXSTM_EntryErrFunc(void) {
}

INCLUDE_ASM("asm/nonmatchings/adxstm", ADXSTM_GetFileLen);

INCLUDE_ASM("asm/nonmatchings/adxstm", ADXSTM_GetCvdfsStat);

INCLUDE_ASM("asm/nonmatchings/adxstm", ADXSTM_GetFad);

INCLUDE_ASM("asm/nonmatchings/adxstm", ADXSTM_GetFsizeSct);

INCLUDE_ASM("asm/nonmatchings/adxstm", ADXSTM_GetFsizeByte);

INCLUDE_ASM("asm/nonmatchings/adxstm", ADXSTM_SetSj);

INCLUDE_ASM("asm/nonmatchings/adxstm", ADXSTM_SetRdSct);

INCLUDE_ASM("asm/nonmatchings/adxstm", ADXSTM_SetOfst);

INCLUDE_ASM("asm/nonmatchings/adxstm", ADXT_SetNumRetry);
