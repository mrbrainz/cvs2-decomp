/* adxerr/ADXERR_ItoA2 ee-gcc2.9-991111 -O2 -G0 */
typedef int s32;
typedef unsigned int u32;
extern u32 strlen(const char *s);
extern char *strncat(char *d, const char *s, u32 n);
extern void ADXERR_ItoA(s32 val, char *buf, s32 len);
extern const char D_003F1928[];

void ADXERR_ItoA2(s32 val1, s32 val2, char *buf, s32 len) {
    ADXERR_ItoA(val1, buf, len);
    strncat(buf, D_003F1928, len - strlen(buf) - 1);
    ADXERR_ItoA(val2, buf + strlen(buf), sizeof(buf) - strlen(buf));
}
