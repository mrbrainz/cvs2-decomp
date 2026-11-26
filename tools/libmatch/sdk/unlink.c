typedef int s32;

s32 *__errno();                                     /* extern */

s32 unlink(void) {
    *__errno() = 5;
    return -1;
}
