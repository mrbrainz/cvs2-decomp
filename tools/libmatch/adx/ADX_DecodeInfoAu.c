/* adxb_2EB1C8/ADX_DecodeInfoAu ee-gcc2.9-991111 -O2 -G0 */
typedef signed char s8; typedef short s16; typedef int s32; typedef unsigned char u8;
u8 *AU_GetInfo(u8 *buf, s32 len, s32 *sfreq, s32 *nch, s32 *bps, s32 *nsmpl, s32 *outfmt);

s32 ADX_DecodeInfoAu(u8 *buf, s32 len, s16 *hdrlen, s8 *enc, s8 *bps, s8 *blklen, s8 *nch, s32 *sfreq, s32 *total_nsmpl,
                     s32 *blksmpl, s32 *outfmt) {
    s32 au_sfreq;
    s32 au_nch;
    s32 au_bps;
    s32 au_nsmpl;
    u8 *data;

    if (len < 8) {
        *hdrlen = 0;
        return -1;
    }
    data = AU_GetInfo(buf, len, &au_sfreq, &au_nch, &au_bps, &au_nsmpl, outfmt);
    if (data == 0) {
        return -1;
    }
    *hdrlen = data - buf;
    if (*hdrlen <= 0) {
        return -1;
    }
    *sfreq = au_sfreq;
    *nch = au_nch;
    *bps = au_bps;
    *total_nsmpl = au_nsmpl;
    *enc = -1;
    *blklen = *nch * *bps / 8;
    *blksmpl = 1;
    return 0;
}
