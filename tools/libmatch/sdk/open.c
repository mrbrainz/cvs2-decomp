typedef int s32;

s32 *__errno();                                     /* extern */

s32 open(void) {
    *__errno() = 5;
    return -1;
}
