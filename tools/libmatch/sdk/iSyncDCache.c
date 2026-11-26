/* scesdc/iSyncDCache */
typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK _sceSDC(s32, s32);                          /* extern */

void iSyncDCache(s32 arg0, s32 arg1) {
    _sceSDC(arg0 & 0xFFFFFFC0, arg1 & 0xFFFFFFC0);
}
