/* adxm/ADXM_WaitVsync */
typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK ADXPS2_ResumeIdleThrd();                    /* extern */
M2C_UNK ADXPS2_SleepMainThrd();                     /* extern */

void ADXM_WaitVsync(void) {
    ADXPS2_ResumeIdleThrd();
    ADXPS2_SleepMainThrd();
}
