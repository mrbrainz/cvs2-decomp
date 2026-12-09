/* adxb_2EB1C8/ADXB_ExecOneAu16 ee-gcc2.9-991111 -O2 -G0 */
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
    void (*getwr)(void *obj, s32 *wpos, s32 *nroom, s32 *lnsmpl);
    void *getwr_obj;
    void (*addwr)(void *obj, s32 dtlen, s32 nsmpl);
    void *addwr_obj;
    s32 dec_nsmpl;
    s32 wpos;
    s32 xA0;
    s32 xA4;
    s16 format;
    s16 outfmt;
    void *ahx;
} ADXB_OBJ;
typedef unsigned short u16;
#define SWAP16(x) ((((((x) >> 8)) & 0xFF) | ((x) << 8)))
s32 ADXPD_GetStat(void *adxpd);

void ADXB_ExecOneAu16(ADXB_OBJ *adxb) {
    ADXB_SUB *sub = &adxb->sub;
    short *src = adxb->sub.ibuf;
    s16 *dst_l;
    s16 *dst_r;
    s32 n;
    s32 i;
    s32 blklen;

    if (adxb->stat == 1) {
        if (ADXPD_GetStat(adxb->adxpd) == 0) {
            adxb->getwr(adxb->getwr_obj, &adxb->sub.wpos, &adxb->sub.nroom, &adxb->sub.lnsmpl);
            dst_l = sub->obuf + sub->wpos;
            n = sub->obufsize - sub->wpos;
            if (sub->nroom < n) {
                n = sub->nroom;
            }
            if (sub->nibuf < n) {
                n = sub->nibuf;
            }
            if (adxb->nch == 2) {
                dst_r = sub->obuf + (sub->obufdist + sub->wpos);
                for (i = 0; i < n; i++) {
                    dst_l[i] = SWAP16(src[i * 2]);
                    dst_r[i] = SWAP16(src[i * 2 + 1]);
                }
            } else {
                for (i = 0; i < n; i++) {
                    dst_l[i] = SWAP16(src[i]);
                }
            }
            adxb->xA0 = n;
            blklen = adxb->nch * 2;
            adxb->xA4 = n * blklen;
            adxb->stat = 2;
        }
    }
    if (adxb->stat == 2) {
        adxb->addwr(adxb->addwr_obj, adxb->xA4, adxb->xA0);
        adxb->stat = 3;
    }
}
