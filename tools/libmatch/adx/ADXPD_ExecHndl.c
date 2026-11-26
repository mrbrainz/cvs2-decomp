/* adxpd/ADXPD_ExecHndl — ee-gcc2.9-991111 -O2 -G0 */
typedef short s16;
typedef int s32;

typedef struct {
    s32 used;
    s32 pad4;
    s32 pad8;
    s32 stat;
    s32 ndec;
    s32 nch;
    void *ibuf;
    s32 nblk;
    void *obuf_l;
    void *obuf_r;
    s32 dly_l;
    s32 dly_r;
    s16 k0;
    s16 k1;
} ADXPD_OBJ;

s32 ADX_DecodeMonoFloat(void *ibuf, s32 nblk, void *obuf, s32 *dly, s32 k0, s32 k1);
s32 ADX_DecodeSteFloat(void *ibuf, s32 nblk, void *obuf_l, s32 *dly_l, void *obuf_r, s32 *dly_r, s32 k0, s32 k1);
void adxpd_error(void);

void ADXPD_ExecHndl(ADXPD_OBJ *adxpd) {
    if (adxpd->stat == 1) {
        adxpd->stat = 2;
    }
    if (adxpd->stat == 2) {
        if (adxpd->nch == 1) {
            adxpd->ndec = ADX_DecodeMonoFloat(adxpd->ibuf, adxpd->nblk, adxpd->obuf_l, &adxpd->dly_l, adxpd->k0, adxpd->k1);
        } else {
            adxpd->ndec = ADX_DecodeSteFloat(adxpd->ibuf, adxpd->nblk, adxpd->obuf_l, &adxpd->dly_l, adxpd->obuf_r, &adxpd->dly_r, adxpd->k0, adxpd->k1);
            if (adxpd->ndec % 2 == 1) {
                adxpd_error();
            }
        }
        adxpd->stat = 3;
    }
}
