/* adxb_2ECBA0/ADXB_CheckWav ee-gcc2.9-991111 -O2 -G0 */
typedef int s32;
extern const char D_003F1900[]; /* "RIFF" */
extern const char D_003F1908[]; /* "WAVE" */
int memcmp(const void *s1, const void *s2, unsigned int n);

s32 ADXB_CheckWav(char *buf) {
    if (memcmp(buf, D_003F1900, 4) == 0 && memcmp(buf + 8, D_003F1908, 4) == 0) {
        return 1;
    }
    return 0;
}
