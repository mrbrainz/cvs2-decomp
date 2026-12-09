/* adxb_2EBC28/ADXB_DecodeHeaderAdx ee-gcc2.9-991111 -O2 -G0 */
typedef signed char s8;
typedef int s32;
typedef short s16;
typedef struct {
    void *ibuf;
    s32 nibuf;
    s32 nch;
    s32 blklen;
    s32 blksmpl;
    s16 *obuf;
    s32 obufsize;
    s32 obufdist;
    s32 wpos;
    s32 nroom;
    s32 lnsmpl;
    s16 x2C;
    s16 x2E;
    void *x30;
} ADXB_SUB;
typedef struct {
    s16 used;
    s16 x02;
    s32 stat;
    void *adxpd;
    s8 enc;
    s8 bps;
    s8 nch;
    s8 blklen;
    s32 blksmpl;
    s32 sfreq;
    s32 total_nsmpl;
    s16 cof;
    s32 lp_ins_nsmpl;
    s16 nloop;
    s16 lp_type;
    s32 lp_start_pos;
    s32 lp_start_ofst;
    s32 lp_end_pos;
    s32 lp_end_ofst;
    void *x38;
    s16 *pcmbuf;
    s32 bufsize;
    s32 bufdist;
    s16 x48;
    s16 x4A;
    s16 x4C[2];
    ADXB_SUB sub;
    s32 x84;
    char pad88[0x9C - 0x88];
    s32 wpos;
    s32 xA0;
    s32 xA4;
    s16 format;
    void *ahx;
} ADXB_OBJ;
extern const char D_003D73E0[];
extern const char D_003D7400[];
void ADXERR_CallErrFunc2(const char *msg1, const char *msg2);
void ADXPD_SetCoef(void *adxpd, s32 sfreq, s16 cof);
s32 ADX_DecodeInfo(void *ibuf, s32 ibuflen, s16 *hdrlen, s8 *enc, s8 *bps, s8 *blklen, s8 *nch, s32 *sfreq, s32 *total_nsmpl, s32 *blksmpl);
s32 ADX_DecodeInfoExADPCM2(void *ibuf, s32 ibuflen, s16 *cof);
s32 ADX_DecodeInfoExLoop(void *ibuf, s32 ibuflen, s32 *ins, s16 *nloop, s16 *type, s32 *spos, s32 *sofst, s32 *epos, s32 *eofst);
void *memset(void *dst, int c, unsigned int n);

s32 ADXB_DecodeHeaderAdx(ADXB_OBJ *adxb, void *ibuf, s32 ibuflen) {
    s16 hdrlen;

    adxb->x02 = 1;
    if (ADX_DecodeInfo(ibuf, ibuflen, &hdrlen, &adxb->enc, &adxb->bps, &adxb->blklen, &adxb->nch, &adxb->sfreq,
                       &adxb->total_nsmpl, &adxb->blksmpl) < 0) {
        return 0;
    }
    if (adxb->enc >= 5) {
        if (adxb->ahx == 0) {
            ADXERR_CallErrFunc2(D_003D73E0, D_003D7400);
            return 0;
        }
        adxb->bps = 8;
        adxb->blklen = adxb->nch * 0xC0;
        adxb->blksmpl = 0x60;
        adxb->format = 10;
    } else {
        if (ADX_DecodeInfoExADPCM2(ibuf, ibuflen, &adxb->cof) < 0) {
            return 0;
        }
        ADXPD_SetCoef(adxb->adxpd, adxb->sfreq, adxb->cof);
        ADX_DecodeInfoExLoop(ibuf, ibuflen, &adxb->lp_ins_nsmpl, &adxb->nloop, &adxb->lp_type, &adxb->lp_start_pos,
                             &adxb->lp_start_ofst, &adxb->lp_end_pos, &adxb->lp_end_ofst);
        adxb->format = 0;
    }
    adxb->sub.nch = adxb->nch;
    adxb->sub.blklen = adxb->blklen;
    adxb->sub.blksmpl = adxb->blksmpl;
    adxb->sub.obuf = adxb->pcmbuf;
    adxb->sub.obufsize = adxb->bufsize;
    adxb->sub.obufdist = adxb->bufdist;
    adxb->sub.x2C = adxb->x48;
    adxb->sub.x2E = adxb->x4A;
    adxb->sub.x30 = adxb->x4C;
    adxb->wpos = 0;
    memset(adxb->x4C, 0, sizeof(adxb->x4C));
    return hdrlen;
}
