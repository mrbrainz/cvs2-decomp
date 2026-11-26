typedef int s32;
typedef s32 M2C_UNK;

s32 sbrk(M2C_UNK);                                  /* extern */
extern s32 errno;

s32 _sbrk_r(s32 *arg0, M2C_UNK arg1) {
    s32 temp_v0;

    errno = 0;
    temp_v0 = sbrk(arg1);
    if (temp_v0 == 0xFFFFFFFF) {
        if (errno != 0) {
            *arg0 = errno;
        }
    }
    return temp_v0;
}
