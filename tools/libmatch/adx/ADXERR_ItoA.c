/* adxerr/ADXERR_ItoA ee-gcc2.9-991111 -O2 -G0 */
typedef int s32;
extern unsigned int strlen(const char *s);
extern char D_0054D968[32];

void ADXERR_ItoA(s32 val, char *buf, s32 len) {
    s32 i, n;

    for (i = 0; i < 32; i++) {
        buf[i] = val % 10;
        val /= 10;
        if (val == 0) {
            buf[i] = 0;
            break;
        }
    }
    n = strlen(D_0054D968);
    n = (n < len - 1) ? n : len - 1;
    for (i = 0; i < n; i++) buf[i] = D_0054D968[n - 1 - i];
    buf[i] = 0;
}
