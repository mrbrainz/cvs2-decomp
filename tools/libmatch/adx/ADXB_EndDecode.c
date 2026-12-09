/* adxb_2EBC28/ADXB_EndDecode ee-gcc2.9-991111 -O2 -G0 */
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
} ADXB_SUB;
typedef struct {
    char pad00[8];
    void *adxpd;
    char pad0C[0x40 - 0xC];
    s32 bufsize;
    s32 bufdist;
    char pad48[0x50 - 0x48];
    ADXB_SUB sub;
    char pad7C[0xA0 - 0x7C];
    s32 dec_nsmpl;
    s32 dec_dtlen;
} ADXB_OBJ;
s32 ADXPD_GetNumBlk(void *adxpd);
void ADXB_CopyExtraBufSte(s16 *buf, s32 offset, s32 dist, s32 len);
void ADXB_CopyExtraBufMono(s16 *buf, s32 offset, s32 dist, s32 len);

void ADXB_EndDecode(ADXB_OBJ *adxb) {
    ADXB_SUB *sub = &adxb->sub;
    s16 *obuf = sub->obuf;
    s32 bufsize = adxb->bufsize;
    s32 bufdist = adxb->bufdist;
    s32 blklen = sub->blklen;
    s32 blksmpl = sub->blksmpl;
    s32 wpos = sub->wpos;
    s32 lblk = (sub->lnsmpl + blksmpl - 1) / blksmpl;
    s32 last = (sub->lnsmpl + blksmpl - 1) % blksmpl + 1;
    s32 ext = blksmpl - last;
    s32 nblk = ADXPD_GetNumBlk(adxb->adxpd);
    s32 nsmpl = nblk * blksmpl / sub->nch;

    if (nblk >= lblk) {
        nsmpl -= ext;
    }
    adxb->dec_nsmpl = nsmpl;
    adxb->dec_dtlen = nblk * blklen;
    wpos += nsmpl;
    if (wpos >= bufsize) {
        wpos -= bufsize;
        if (sub->nch == 2) {
            ADXB_CopyExtraBufSte(obuf, bufsize, bufdist, wpos);
        } else {
            ADXB_CopyExtraBufMono(obuf, bufsize, bufdist, wpos);
        }
    }
}
