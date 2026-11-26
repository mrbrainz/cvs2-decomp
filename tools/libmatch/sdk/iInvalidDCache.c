/* scesdc/iInvalidDCache */
typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK _sceIDC(s32, s32);                          /* extern */

void iInvalidDCache(s32 arg0, s32 arg1) {
    _sceIDC(arg0 & 0xFFFFFFC0, arg1 & 0xFFFFFFC0);
}
