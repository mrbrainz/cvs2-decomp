#include "common.h"
#include "plw.h"

INCLUDE_ASM("asm/nonmatchings/cvfscallusrerrfn", cvFsCallUsrErrFn);

INCLUDE_ASM("asm/nonmatchings/cvfscallusrerrfn", cvFsError);

INCLUDE_ASM("asm/nonmatchings/cvfscallusrerrfn", cvFsInit);

INCLUDE_ASM("asm/nonmatchings/cvfscallusrerrfn", cvFsFinish);

INCLUDE_ASM("asm/nonmatchings/cvfscallusrerrfn", cvFsAddDev);

INCLUDE_ASM("asm/nonmatchings/cvfscallusrerrfn", addDevice);

INCLUDE_ASM("asm/nonmatchings/cvfscallusrerrfn", getDevice);

INCLUDE_ASM("asm/nonmatchings/cvfscallusrerrfn", toUpperStr);

INCLUDE_ASM("asm/nonmatchings/cvfscallusrerrfn", cvFsDelDev);

INCLUDE_ASM("asm/nonmatchings/cvfscallusrerrfn", cvFsSetDefDev);

INCLUDE_ASM("asm/nonmatchings/cvfscallusrerrfn", isExistDev);

extern u8 D_0054FED0[];
u8 *cvFsGetDefDev(void);
u8 *cvFsGetDefDev(void)
{
    return D_0054FED0;
}

INCLUDE_ASM("asm/nonmatchings/cvfscallusrerrfn", variousProc);

INCLUDE_ASM("asm/nonmatchings/cvfscallusrerrfn", cvFsOpen);

INCLUDE_ASM("asm/nonmatchings/cvfscallusrerrfn", allocCvFsHn);

INCLUDE_ASM("asm/nonmatchings/cvfscallusrerrfn", releaseCvFsHn);

INCLUDE_ASM("asm/nonmatchings/cvfscallusrerrfn", getDevName);

INCLUDE_ASM("asm/nonmatchings/cvfscallusrerrfn", getDefDev);

INCLUDE_ASM("asm/nonmatchings/cvfscallusrerrfn", cvFsClose);

INCLUDE_ASM("asm/nonmatchings/cvfscallusrerrfn", cvFsTell);

INCLUDE_ASM("asm/nonmatchings/cvfscallusrerrfn", cvFsSeek);

INCLUDE_ASM("asm/nonmatchings/cvfscallusrerrfn", cvFsReqRd);

INCLUDE_ASM("asm/nonmatchings/cvfscallusrerrfn", cvFsReqWr);

INCLUDE_ASM("asm/nonmatchings/cvfscallusrerrfn", cvFsStopTr);

INCLUDE_ASM("asm/nonmatchings/cvfscallusrerrfn", cvFsExecServer);

INCLUDE_ASM("asm/nonmatchings/cvfscallusrerrfn", cvFsGetStat);

INCLUDE_ASM("asm/nonmatchings/cvfscallusrerrfn", cvFsGetFileSize);

INCLUDE_ASM("asm/nonmatchings/cvfscallusrerrfn", cvFsGetFileSizeEx);

INCLUDE_ASM("asm/nonmatchings/cvfscallusrerrfn", cvFsGetFreeSize);

INCLUDE_ASM("asm/nonmatchings/cvfscallusrerrfn", cvFsGetSctLen);

INCLUDE_ASM("asm/nonmatchings/cvfscallusrerrfn", cvFsSetSctLen);

INCLUDE_ASM("asm/nonmatchings/cvfscallusrerrfn", cvFsGetNumTr);

INCLUDE_ASM("asm/nonmatchings/cvfscallusrerrfn", cvFsChangeDir);

INCLUDE_ASM("asm/nonmatchings/cvfscallusrerrfn", cvFsIsExistFile);

INCLUDE_ASM("asm/nonmatchings/cvfscallusrerrfn", cvFsGetNumFiles);

INCLUDE_ASM("asm/nonmatchings/cvfscallusrerrfn", cvFsLoadDirInfo);

INCLUDE_ASM("asm/nonmatchings/cvfscallusrerrfn", cvFsGetMaxByteRate);

INCLUDE_ASM("asm/nonmatchings/cvfscallusrerrfn", cvFsMakeDir);

INCLUDE_ASM("asm/nonmatchings/cvfscallusrerrfn", cvFsRemoveDir);

INCLUDE_ASM("asm/nonmatchings/cvfscallusrerrfn", cvFsDeleteFile);

INCLUDE_ASM("asm/nonmatchings/cvfscallusrerrfn", cvFsGetDevName);

INCLUDE_ASM("asm/nonmatchings/cvfscallusrerrfn", cvFsEntryErrFunc);

INCLUDE_ASM("asm/nonmatchings/cvfscallusrerrfn", cvFsOptFn1);

INCLUDE_ASM("asm/nonmatchings/cvfscallusrerrfn", cvFsOptFn2);

INCLUDE_ASM("asm/nonmatchings/cvfscallusrerrfn", cvFsSetCurVolume);

INCLUDE_ASM("asm/nonmatchings/cvfscallusrerrfn", cvFsAddVolume);

INCLUDE_ASM("asm/nonmatchings/cvfscallusrerrfn", cvFsDelVolume);

INCLUDE_ASM("asm/nonmatchings/cvfscallusrerrfn", cvFsGetVolumeInfo);

INCLUDE_ASM("asm/nonmatchings/cvfscallusrerrfn", isNeedDevName);

INCLUDE_ASM("asm/nonmatchings/cvfscallusrerrfn", addDevName);

INCLUDE_ASM("asm/nonmatchings/cvfscallusrerrfn", cvFsIsExistDevice);
