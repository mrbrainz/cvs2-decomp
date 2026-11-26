/* adxm/ADXPS2_WaitVsync */
typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK ADXM_WaitVsync();                           /* extern */

void ADXPS2_WaitVsync(void) {
    ADXM_WaitVsync();
}
