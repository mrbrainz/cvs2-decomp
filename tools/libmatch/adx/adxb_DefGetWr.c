/* adxb_2EBC28/adxb_DefGetWr ee-gcc2.9-991111 -O2 -G0 */
typedef int s32;
typedef short s16;
typedef struct {
    char pad00[0x18];
    s32 total_nsmpl;
    char pad1C[0x3C - 0x1C];
    s16 *pcmbuf;
    s32 bufsize;
    char pad44[0x98 - 0x44];
    s32 dec_nsmpl;
    s32 wpos;
} ADXB_OBJ;

s16 *adxb_DefGetWr(ADXB_OBJ *adxb, s32 *wpos, s32 *nroom, s32 *lnsmpl) {
    s16 *buf;

    *wpos = adxb->wpos;
    *nroom = adxb->bufsize - adxb->wpos;
    *lnsmpl = adxb->total_nsmpl - adxb->dec_nsmpl;
    buf = adxb->pcmbuf;
    return buf;
}
