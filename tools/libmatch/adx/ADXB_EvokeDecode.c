/* adxb_2EBC28/ADXB_EvokeDecode ee-gcc2.9-991111 -O2 -G0 */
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
    char pad00[0x50];
    ADXB_SUB sub;
} ADXB_OBJ;
void ADXB_EvokeExpandSte(ADXB_OBJ *adxb, s32 nblk);
void ADXB_EvokeExpandMono(ADXB_OBJ *adxb, s32 nblk);

void ADXB_EvokeDecode(ADXB_OBJ *adxb) {
    ADXB_SUB *sub = &adxb->sub;
    s32 nch = sub->nch;
    s32 nblk = sub->nibuf / nch;
    s32 blksmpl = sub->blksmpl;
    s32 obufsize = sub->obufsize;
    s32 wpos = sub->wpos;
    s32 nroom = sub->nroom;
    s32 lnsmpl = sub->lnsmpl;
    s32 lblk = (lnsmpl + blksmpl - 1) / blksmpl;
    s32 last = (lnsmpl + blksmpl - 1) % blksmpl + 1;
    s32 ext = blksmpl - last;
    s32 rblk;
    s32 bsmpl;
    s32 bblk = (obufsize - wpos + blksmpl - 1) / blksmpl;

    bsmpl = bblk * blksmpl;
    if (lblk < bblk) {
        if (wpos + bsmpl - ext < obufsize) {
            bblk++;
        }
    }
    if (lnsmpl < nroom) {
        nroom += ext;
    }
    rblk = nroom / blksmpl;
    if (rblk < nblk) {
        nblk = rblk;
    }
    if (lblk < nblk) {
        nblk = lblk;
    }
    if (bblk < nblk) {
        nblk = bblk;
    }
    if (nch == 2) {
        ADXB_EvokeExpandSte(adxb, nblk);
    } else {
        ADXB_EvokeExpandMono(adxb, nblk);
    }
}
