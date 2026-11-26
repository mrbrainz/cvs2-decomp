typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK Exit(M2C_UNK);                              /* extern */

s32 kill(s32 arg0, M2C_UNK arg1) {
    if (arg0 == 1) {
        Exit(arg1);
    }
    return 0;
}
