/* lsc_2FC6A0/LSC_UnlockCrs */
typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK SJCRS_Unlock();                             /* extern */

void LSC_UnlockCrs(void) {
    SJCRS_Unlock();
}
