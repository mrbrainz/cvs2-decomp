/* adxb_2EA8A0/ADX_DecodeInfoAiff ee-gcc2.9-991111 -O2 -G0 */
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
u8 *AIFF_GetInfo(u8 *buf, s32 *sfreq, s32 *nch, s32 *bps, s32 *nsmpl);

s32 ADX_DecodeInfoAiff(u8 *buf, s32 len, s16 *hdrlen, s8 *enc, s8 *bps, s8 *blklen, s8 *nch, s32 *sfreq,
                       s32 *total_nsmpl, s32 *blksmpl) {
    s32 freq, chan, bits, nsmpl;
    u8 *data;

    if (len < 0x1000) {
        *hdrlen = 0;
        return -1;
    }
    data = AIFF_GetInfo(buf, &freq, &chan, &bits, &nsmpl);
    if (data == 0) {
        return -1;
    }
    *hdrlen = data - buf;
    if (*hdrlen <= 0) {
        return -1;
    }
    *sfreq = freq;
    *nch = chan;
    *bps = bits;
    *total_nsmpl = nsmpl;
    *enc = -1;
    *blklen = *nch * *bps / 8;
    *blksmpl = 1;
    return 0;
}
