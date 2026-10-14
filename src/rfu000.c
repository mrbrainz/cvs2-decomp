#include "common.h"

INCLUDE_ASM("asm/nonmatchings/rfu000", RFU000_FullReset);

INCLUDE_ASM("asm/nonmatchings/rfu000", ResetEE);

INCLUDE_ASM("asm/nonmatchings/rfu000", SetGsCrt);

INCLUDE_ASM("asm/nonmatchings/rfu000", RFU003);

INCLUDE_ASM("asm/nonmatchings/rfu000", Exit);

INCLUDE_ASM("asm/nonmatchings/rfu000", RFU005);

INCLUDE_ASM("asm/nonmatchings/rfu000", LoadExecPS2);

INCLUDE_ASM("asm/nonmatchings/rfu000", ExecPS2);

INCLUDE_ASM("asm/nonmatchings/rfu000", RFU008);

INCLUDE_ASM("asm/nonmatchings/rfu000", RFU009);

INCLUDE_ASM("asm/nonmatchings/rfu000", AddSbusIntcHandler);

INCLUDE_ASM("asm/nonmatchings/rfu000", RemoveSbusIntcHandler);

INCLUDE_ASM("asm/nonmatchings/rfu000", Interrupt2Iop);

INCLUDE_ASM("asm/nonmatchings/rfu000", SetVTLBRefillHandler);

INCLUDE_ASM("asm/nonmatchings/rfu000", SetVCommonHandler);

INCLUDE_ASM("asm/nonmatchings/rfu000", SetVInterruptHandler);

INCLUDE_ASM("asm/nonmatchings/rfu000", AddIntcHandler);

INCLUDE_ASM("asm/nonmatchings/rfu000", AddIntcHandler2);

INCLUDE_ASM("asm/nonmatchings/rfu000", RemoveIntcHandler);

INCLUDE_ASM("asm/nonmatchings/rfu000", AddDmacHandler);

INCLUDE_ASM("asm/nonmatchings/rfu000", AddDmacHandler2);

INCLUDE_ASM("asm/nonmatchings/rfu000", RemoveDmacHandler);

INCLUDE_ASM("asm/nonmatchings/rfu000", _EnableIntc);

INCLUDE_ASM("asm/nonmatchings/rfu000", _DisableIntc);

INCLUDE_ASM("asm/nonmatchings/rfu000", _EnableDmac);

INCLUDE_ASM("asm/nonmatchings/rfu000", _DisableDmac);

INCLUDE_ASM("asm/nonmatchings/rfu000", SetAlarm);

INCLUDE_ASM("asm/nonmatchings/rfu000", ReleaseAlarm);

INCLUDE_ASM("asm/nonmatchings/rfu000", _iEnableIntc);

INCLUDE_ASM("asm/nonmatchings/rfu000", _iDisableIntc);

INCLUDE_ASM("asm/nonmatchings/rfu000", _iEnableDmac);

INCLUDE_ASM("asm/nonmatchings/rfu000", _iDisableDmac);

INCLUDE_ASM("asm/nonmatchings/rfu000", iSetAlarm);

INCLUDE_ASM("asm/nonmatchings/rfu000", iReleaseAlarm);

INCLUDE_ASM("asm/nonmatchings/rfu000", CreateThread);

INCLUDE_ASM("asm/nonmatchings/rfu000", DeleteThread);

INCLUDE_ASM("asm/nonmatchings/rfu000", StartThread);

INCLUDE_ASM("asm/nonmatchings/rfu000", ExitThread);

INCLUDE_ASM("asm/nonmatchings/rfu000", ExitDeleteThread);

INCLUDE_ASM("asm/nonmatchings/rfu000", TerminateThread);

INCLUDE_ASM("asm/nonmatchings/rfu000", iTerminateThread);

INCLUDE_ASM("asm/nonmatchings/rfu000", DisableDispatchThread);

INCLUDE_ASM("asm/nonmatchings/rfu000", EnableDispatchThread);

INCLUDE_ASM("asm/nonmatchings/rfu000", ChangeThreadPriority);

INCLUDE_ASM("asm/nonmatchings/rfu000", iChangeThreadPriority);

INCLUDE_ASM("asm/nonmatchings/rfu000", RotateThreadReadyQueue);

INCLUDE_ASM("asm/nonmatchings/rfu000", _iRotateThreadReadyQueue);

INCLUDE_ASM("asm/nonmatchings/rfu000", ReleaseWaitThread);

INCLUDE_ASM("asm/nonmatchings/rfu000", iReleaseWaitThread);

INCLUDE_ASM("asm/nonmatchings/rfu000", GetThreadId);

INCLUDE_ASM("asm/nonmatchings/rfu000", ReferThreadStatus);

INCLUDE_ASM("asm/nonmatchings/rfu000", iReferThreadStatus);

INCLUDE_ASM("asm/nonmatchings/rfu000", SleepThread);

INCLUDE_ASM("asm/nonmatchings/rfu000", WakeupThread);

INCLUDE_ASM("asm/nonmatchings/rfu000", _iWakeupThread);

INCLUDE_ASM("asm/nonmatchings/rfu000", CancelWakeupThread);

INCLUDE_ASM("asm/nonmatchings/rfu000", iCancelWakeupThread);

INCLUDE_ASM("asm/nonmatchings/rfu000", SuspendThread);

INCLUDE_ASM("asm/nonmatchings/rfu000", _iSuspendThread);

INCLUDE_ASM("asm/nonmatchings/rfu000", ResumeThread);

INCLUDE_ASM("asm/nonmatchings/rfu000", iResumeThread);

INCLUDE_ASM("asm/nonmatchings/rfu000", JoinThread);

INCLUDE_ASM("asm/nonmatchings/rfu000", RFU060);

INCLUDE_ASM("asm/nonmatchings/rfu000", RFU061);

INCLUDE_ASM("asm/nonmatchings/rfu000", EndOfHeap);

INCLUDE_ASM("asm/nonmatchings/rfu000", RFU063);

INCLUDE_ASM("asm/nonmatchings/rfu000", CreateSema);

INCLUDE_ASM("asm/nonmatchings/rfu000", DeleteSema);

INCLUDE_ASM("asm/nonmatchings/rfu000", SignalSema);

INCLUDE_ASM("asm/nonmatchings/rfu000", iSignalSema);

INCLUDE_ASM("asm/nonmatchings/rfu000", WaitSema);

INCLUDE_ASM("asm/nonmatchings/rfu000", PollSema);

INCLUDE_ASM("asm/nonmatchings/rfu000", iPollSema);

INCLUDE_ASM("asm/nonmatchings/rfu000", ReferSemaStatus);

INCLUDE_ASM("asm/nonmatchings/rfu000", iReferSemaStatus);

INCLUDE_ASM("asm/nonmatchings/rfu000", RFU073);

INCLUDE_ASM("asm/nonmatchings/rfu000", SetOsdConfigParam);

INCLUDE_ASM("asm/nonmatchings/rfu000", GetOsdConfigParam);

INCLUDE_ASM("asm/nonmatchings/rfu000", GetGsHParam);

INCLUDE_ASM("asm/nonmatchings/rfu000", GetGsVParam);

INCLUDE_ASM("asm/nonmatchings/rfu000", SetGsHParam);

INCLUDE_ASM("asm/nonmatchings/rfu000", SetGsVParam);

INCLUDE_ASM("asm/nonmatchings/rfu000", RFU080_CreateEventFlag);

INCLUDE_ASM("asm/nonmatchings/rfu000", RFU081_DeleteEventFlag);

INCLUDE_ASM("asm/nonmatchings/rfu000", RFU082_SetEventFlag);

INCLUDE_ASM("asm/nonmatchings/rfu000", RFU083_iSetEventFlag);

INCLUDE_ASM("asm/nonmatchings/rfu000", RFU084_ClearEventFlag);

INCLUDE_ASM("asm/nonmatchings/rfu000", RFU085_iClearEventFlag);

INCLUDE_ASM("asm/nonmatchings/rfu000", RFU086_WaitEvnetFlag);

INCLUDE_ASM("asm/nonmatchings/rfu000", RFU087_PollEvnetFlag);

INCLUDE_ASM("asm/nonmatchings/rfu000", RFU088_iPollEvnetFlag);

INCLUDE_ASM("asm/nonmatchings/rfu000", RFU089_ReferEventFlagStatus);

INCLUDE_ASM("asm/nonmatchings/rfu000", RFU090_iReferEventFlagStatus);

INCLUDE_ASM("asm/nonmatchings/rfu000", RFU091);

INCLUDE_ASM("asm/nonmatchings/rfu000", EnableIntcHandler);

INCLUDE_ASM("asm/nonmatchings/rfu000", iEnableIntcHandler);

INCLUDE_ASM("asm/nonmatchings/rfu000", DisableIntcHandler);

INCLUDE_ASM("asm/nonmatchings/rfu000", iDisableIntcHandler);

INCLUDE_ASM("asm/nonmatchings/rfu000", EnableDmacHandler);

INCLUDE_ASM("asm/nonmatchings/rfu000", iEnableDmacHandler);

INCLUDE_ASM("asm/nonmatchings/rfu000", DisableDmacHandler);

INCLUDE_ASM("asm/nonmatchings/rfu000", iDisableDmacHandler);

INCLUDE_ASM("asm/nonmatchings/rfu000", KSeg0);

INCLUDE_ASM("asm/nonmatchings/rfu000", EnableCache);

INCLUDE_ASM("asm/nonmatchings/rfu000", DisableCache);

INCLUDE_ASM("asm/nonmatchings/rfu000", GetCop0);

INCLUDE_ASM("asm/nonmatchings/rfu000", FlushCache);

INCLUDE_ASM("asm/nonmatchings/rfu000", CpuConfig);

INCLUDE_ASM("asm/nonmatchings/rfu000", iGetCop0);

INCLUDE_ASM("asm/nonmatchings/rfu000", iFlushCache);

INCLUDE_ASM("asm/nonmatchings/rfu000", iCpuConfig);

INCLUDE_ASM("asm/nonmatchings/rfu000", sceSifStopDma);

INCLUDE_ASM("asm/nonmatchings/rfu000", SetCPUTimerHandler);

INCLUDE_ASM("asm/nonmatchings/rfu000", SetCPUTimer);

INCLUDE_ASM("asm/nonmatchings/rfu000", SetOsdConfigParam2);

INCLUDE_ASM("asm/nonmatchings/rfu000", GetOsdConfigParam2);

INCLUDE_ASM("asm/nonmatchings/rfu000", GsGetIMR);

INCLUDE_ASM("asm/nonmatchings/rfu000", iGsGetIMR);

INCLUDE_ASM("asm/nonmatchings/rfu000", GsPutIMR);

INCLUDE_ASM("asm/nonmatchings/rfu000", iGsPutIMR);

INCLUDE_ASM("asm/nonmatchings/rfu000", SetPgifHandler);

INCLUDE_ASM("asm/nonmatchings/rfu000", SetVSyncFlag);

INCLUDE_ASM("asm/nonmatchings/rfu000", RFU116);

INCLUDE_ASM("asm/nonmatchings/rfu000", _print);

INCLUDE_ASM("asm/nonmatchings/rfu000", sceSifDmaStat);

INCLUDE_ASM("asm/nonmatchings/rfu000", isceSifDmaStat);

INCLUDE_ASM("asm/nonmatchings/rfu000", sceSifSetDma);

INCLUDE_ASM("asm/nonmatchings/rfu000", isceSifSetDma);

INCLUDE_ASM("asm/nonmatchings/rfu000", sceSifSetDChain);

INCLUDE_ASM("asm/nonmatchings/rfu000", isceSifSetDChain);

INCLUDE_ASM("asm/nonmatchings/rfu000", sceSifSetReg);

INCLUDE_ASM("asm/nonmatchings/rfu000", sceSifGetReg);

INCLUDE_ASM("asm/nonmatchings/rfu000", ExecOSD);

INCLUDE_ASM("asm/nonmatchings/rfu000", Deci2Call);

INCLUDE_ASM("asm/nonmatchings/rfu000", PSMode);

INCLUDE_ASM("asm/nonmatchings/rfu000", MachineType);

INCLUDE_ASM("asm/nonmatchings/rfu000", GetMemorySize);
