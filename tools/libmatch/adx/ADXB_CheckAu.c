/* adxb_2EB1C8/ADXB_CheckAu ee-gcc2.9-991111 -O2 -G0 */
typedef int s32;
extern const char D_003F18C8[]; /* ".snd" */
extern const char D_003F18D0[]; /* ".sd" */
int memcmp(const void *s1, const void *s2, unsigned int n);

s32 ADXB_CheckAu(char *buf) {
    if (memcmp(buf, D_003F18C8, 4) == 0 || memcmp(buf, D_003F18D0, 4) == 0) {
        return 1;
    }
    return 0;
}
