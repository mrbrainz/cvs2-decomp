/* adxamp/ADXAMP_Destroy */
typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK ADXCRS_Lock();                              /* extern */
M2C_UNK ADXCRS_Unlock();                            /* extern */
M2C_UNK memset(s32, M2C_UNK, M2C_UNK);              /* extern */

void ADXAMP_Destroy(s32 arg0) {
    if (arg0 != 0) {
        ADXCRS_Lock();
        memset(arg0, 0, 0x30);
        ADXCRS_Unlock();
    }
}
