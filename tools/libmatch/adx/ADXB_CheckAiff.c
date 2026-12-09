/* adxb_2EA8A0/ADXB_CheckAiff ee-gcc2.9-991111 -O2 -G0 */
typedef int s32;
extern const char D_003F18B8[]; /* "RIFF" */
extern const char D_003F18C0[]; /* "WAVE" */
int memcmp(const void *s1, const void *s2, unsigned int n);

s32 ADXB_CheckAiff(char *buf) {
    if (memcmp(buf, D_003F18B8, 4) == 0 && memcmp(buf + 8, D_003F18C0, 4) == 0) {
        return 1;
    }
    return 0;
}
