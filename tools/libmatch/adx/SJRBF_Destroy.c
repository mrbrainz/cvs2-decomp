/* sjrbf/SJRBF_Destroy */
typedef int s32;
typedef s32 M2C_UNK;
#define M2C_FIELD(p, type, off) (*(type)((char *)(p) + (off)))
#define NULL 0

M2C_UNK SJCRS_Lock();                               /* extern */
M2C_UNK SJCRS_Unlock();                             /* extern */
M2C_UNK memset(void *, M2C_UNK, M2C_UNK);           /* extern */

void SJRBF_Destroy(void *arg0) {
    SJCRS_Lock();
    if (arg0 != NULL) {
        memset(arg0, 0, 0x30);
        M2C_FIELD(arg0, s32 *, 4) = 0;
    }
    SJCRS_Unlock();
}
