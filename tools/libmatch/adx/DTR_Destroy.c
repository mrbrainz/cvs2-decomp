/* dtr/DTR_Destroy */
typedef signed char s8;
typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK SJCRS_Lock();                               /* extern */
M2C_UNK SJCRS_Unlock();                             /* extern */

void DTR_Destroy(s8 *arg0) {
    SJCRS_Lock();
    *arg0 = 0;
    SJCRS_Unlock();
}
