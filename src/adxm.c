#include "common.h"

INCLUDE_ASM("asm/nonmatchings/adxm", adxm_lock_002F06D0);

INCLUDE_ASM("asm/nonmatchings/adxm", adxm_unlock_002F0750);

INCLUDE_ASM("asm/nonmatchings/adxm", adxm_goto_svr_border);

INCLUDE_ASM("asm/nonmatchings/adxm", adxm_goto_mwidle_border);

INCLUDE_ASM("asm/nonmatchings/adxm", adxm_goto_usridle_border);

void adxm_safe_trap(void) {
}

INCLUDE_ASM("asm/nonmatchings/adxm", adxm_safe_proc);

INCLUDE_ASM("asm/nonmatchings/adxm", adxm_usrvsync_proc);

INCLUDE_ASM("asm/nonmatchings/adxm", adxm_vsync_proc);

INCLUDE_ASM("asm/nonmatchings/adxm", adxm_mwidle_proc);

INCLUDE_ASM("asm/nonmatchings/adxm", adxm_usridle_proc);

INCLUDE_ASM("asm/nonmatchings/adxm", adxm_iWakeupThread);

INCLUDE_ASM("asm/nonmatchings/adxm", adxm_WakeupThread);

INCLUDE_ASM("asm/nonmatchings/adxm", adxm_SleepThread);

INCLUDE_ASM("asm/nonmatchings/adxm", adxm_ResumeThread);

INCLUDE_ASM("asm/nonmatchings/adxm", adxm_SuspendThread);

INCLUDE_ASM("asm/nonmatchings/adxm", adxm_SetupSafeThrd);

INCLUDE_ASM("asm/nonmatchings/adxm", adxm_SetupUsrVsyncThrd);

INCLUDE_ASM("asm/nonmatchings/adxm", adxm_SetupVsyncThrd);

INCLUDE_ASM("asm/nonmatchings/adxm", adxm_SetupMwIdleThrd);

INCLUDE_ASM("asm/nonmatchings/adxm", adxm_SetupUsrIdleThrd);

INCLUDE_ASM("asm/nonmatchings/adxm", adxm_IsSetupThrdEx);

INCLUDE_ASM("asm/nonmatchings/adxm", ADXM_ExecSvrUsrVsync);

INCLUDE_ASM("asm/nonmatchings/adxm", ADXM_ExecSvrVsync);

INCLUDE_ASM("asm/nonmatchings/adxm", ADXM_ExecSvrMain);

INCLUDE_ASM("asm/nonmatchings/adxm", ADXM_ExecSvrMwIdle);

INCLUDE_ASM("asm/nonmatchings/adxm", ADXM_ExecSvrUsrIdle);

INCLUDE_ASM("asm/nonmatchings/adxm", ADXM_ExecSvrAll);

INCLUDE_ASM("asm/nonmatchings/adxm", ADXM_IsSetupThrd);

INCLUDE_ASM("asm/nonmatchings/adxm", ADXM_SetCbErr);

INCLUDE_ASM("asm/nonmatchings/adxm", ADXM_SetupThrd);

INCLUDE_ASM("asm/nonmatchings/adxm", ADXM_ShutdownThrd);

INCLUDE_ASM("asm/nonmatchings/adxm", adxm_ShutdownUsrIdleThrd);

INCLUDE_ASM("asm/nonmatchings/adxm", adxm_ShutdownMwIdleThrd);

INCLUDE_ASM("asm/nonmatchings/adxm", adxm_ShutdownVsyncThrd);

INCLUDE_ASM("asm/nonmatchings/adxm", adxm_ShutdownUsrVsyncThrd);

INCLUDE_ASM("asm/nonmatchings/adxm", adxm_ShutdownSafeThrd);

INCLUDE_ASM("asm/nonmatchings/adxm", ADXM_Lock);

INCLUDE_ASM("asm/nonmatchings/adxm", ADXM_Unlock);

INCLUDE_ASM("asm/nonmatchings/adxm", ADXPS2_ExecVint);

INCLUDE_ASM("asm/nonmatchings/adxm", ADXM_ExecVint);

INCLUDE_ASM("asm/nonmatchings/adxm", ADXPS2_ResumeIdleThrd);

INCLUDE_ASM("asm/nonmatchings/adxm", ADXPS2_SleepMainThrd);

INCLUDE_ASM("asm/nonmatchings/adxm", ADXM_WaitVsync);

INCLUDE_ASM("asm/nonmatchings/adxm", ADXPS2_WaitVsync);

INCLUDE_ASM("asm/nonmatchings/adxm", ADXPS2_ExecServerEx);

INCLUDE_ASM("asm/nonmatchings/adxm", ADXPS2_SetupThrd);

INCLUDE_ASM("asm/nonmatchings/adxm", ADXPS2_ShutdownThrd);

INCLUDE_ASM("asm/nonmatchings/adxm", ADXPS2_ExecServer);

INCLUDE_ASM("asm/nonmatchings/adxm", ADXPS2_Lock);

INCLUDE_ASM("asm/nonmatchings/adxm", ADXPS2_Unlock);

INCLUDE_ASM("asm/nonmatchings/adxm", ADXM_SetupThrdEx);

INCLUDE_ASM("asm/nonmatchings/adxm", ADXM_ShutdownThrdEx);

INCLUDE_ASM("asm/nonmatchings/adxm", ADXM_SetCbUsrVsync);

INCLUDE_ASM("asm/nonmatchings/adxm", ADXM_SetCbUsrIdle);
