/* adxb_2EBC28/ADXB_EntryData ee-gcc2.9-991111 -O2 -G0 */
typedef signed char s8;
typedef int s32;
typedef short s16;
typedef struct {
    char pad00[0xD];
    s8 bps;
    s8 nch;
    s8 blklen;
    char pad10[0x50 - 0x10];
    void *ibuf;
    s32 nblk;
    char pad58[0x84 - 0x58];
    s32 x84;
    char pad88[0xA0 - 0x88];
    s32 xA0;
    s32 xA4;
    s16 format;
} ADXB_OBJ;

void ADXB_EntryData(ADXB_OBJ *adxb, void *ibuf, s32 ibuflen) {
    if (adxb->format == 0) {
        adxb->ibuf = ibuf;
        adxb->nblk = ibuflen / adxb->blklen;
        adxb->x84 = 0;
        adxb->xA0 = 0;
        adxb->xA4 = 0;
    } else {
        adxb->ibuf = ibuf;
        adxb->nblk = ibuflen / (adxb->bps / 8 * adxb->nch);
        adxb->x84 = 0;
        adxb->xA0 = 0;
        adxb->xA4 = 0;
    }
}
