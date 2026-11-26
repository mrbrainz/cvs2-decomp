/* lsc_2FC6A0/LSC_LockCrs — ee-gcc2.9-991111 -O2 -G0 */
typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK SJCRS_Lock();                               /* extern */

s32 LSC_LockCrs(void) {
    return SJCRS_Lock();
}
