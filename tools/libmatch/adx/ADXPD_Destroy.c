/* adxpd/ADXPD_Destroy — ee-gcc2.9-991111 -O2 -G0 */
typedef short s16;
typedef int s32;

typedef struct {
    s32 used;
    char pad[0x30];
} ADXPD_OBJ;

void *memset(void *s, int c, unsigned int n);

void ADXPD_Destroy(ADXPD_OBJ *adxpd) {
    if (adxpd != 0) {
        adxpd->used = 0;
        memset(adxpd, 0, sizeof(ADXPD_OBJ));
    }
}
