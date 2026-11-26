/* kill/_getpid_r — ee-gcc2.9-991111 -O2 -G0 */
typedef int s32;
typedef s32 M2C_UNK;

M2C_UNK getpid();                                   /* extern */

s32 _getpid_r(void) {
    return getpid();
}
