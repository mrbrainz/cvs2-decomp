/* adxpd/ADXPD_Create — ee-gcc2.9-991111 -O2 -G0 */
typedef short s16;
typedef int s32;

typedef struct {
    s32 used;
    s32 no;
    s32 mode;
    s32 stat;
    s32 pad[6];
    s16 dly[4];
    s16 coef[2];
} ADXPD_OBJ;

extern ADXPD_OBJ adxpd_obj[8];

void *memset(void *s, int c, unsigned int n);
void ADX_GetCoefficient(s32 cof, s32 sfreq, s16 *k0, s16 *k1);

ADXPD_OBJ *ADXPD_Create(void) {
    s32 no;
    ADXPD_OBJ *adxpd;

    for (no = 0; no < 8; no++) {
        if (adxpd_obj[no].used == 0) {
            break;
        }
    }
    if (no == 8) {
        return 0;
    }
    adxpd = &adxpd_obj[no];
    memset(adxpd, 0, sizeof(ADXPD_OBJ));
    adxpd->used = 1;
    adxpd->no = no;
    adxpd->mode = 0;
    adxpd->stat = 0;
    ADX_GetCoefficient(500, 44100, &adxpd->coef[0], &adxpd->coef[1]);
    memset(adxpd->dly, 0, 8);
    return adxpd;
}
