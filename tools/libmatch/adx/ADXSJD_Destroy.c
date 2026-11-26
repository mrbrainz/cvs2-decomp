/* adxsjd/ADXSJD_Destroy */
typedef int s32;
typedef s32 M2C_UNK;
#define M2C_FIELD(p, type, off) (*(type)((char *)(p) + (off)))
#define NULL 0

M2C_UNK ADXB_Destroy(s32);                          /* extern */
M2C_UNK ADXCRS_Lock();                              /* extern */
M2C_UNK ADXCRS_Unlock();                            /* extern */
M2C_UNK memset(void *, M2C_UNK, M2C_UNK);           /* extern */

void ADXSJD_Destroy(void *arg0) {
    s32 temp_a0;

    if (arg0 != NULL) {
        temp_a0 = M2C_FIELD(arg0, s32 *, 4);
        if (temp_a0 != 0) {
            ADXB_Destroy(temp_a0);
        }
        ADXCRS_Lock();
        memset(arg0, 0, 0x9C);
        ADXCRS_Unlock();
    }
}
