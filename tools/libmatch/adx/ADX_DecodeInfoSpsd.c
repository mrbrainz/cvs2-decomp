/* adxb_2EC7F0/ADX_DecodeInfoSpsd ee-gcc2.9-991111 -O2 -G0 */
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef struct {
    u8 x00[7];
    u8 hdrsct;
    u8 codec;
    u8 flags;
    u8 x0A[2];
    s32 dtlen;
    u8 x10[0x1A];
    u16 sfreq;
} SPSD_HDR;

s32 ADX_DecodeInfoSpsd(SPSD_HDR *hdr, s32 ibuflen, s16 *hdrlen, s8 *enc, s8 *bps, s8 *blklen, s8 *nch, s32 *sfreq,
                       s32 *total_nsmpl, s32 *blksmpl, s16 *outfmt) {
    *hdrlen = hdr->hdrsct << 4;
    *nch = (hdr->flags & 3) + 1;
    *sfreq = hdr->sfreq;
    switch (hdr->codec) {
    case 0:
        *bps = 16;
        *blklen = *nch * 2;
        *blksmpl = 1;
        *outfmt = 0;
        *total_nsmpl = hdr->dtlen / 2;
        break;
    case 1:
        *bps = 8;
        *blklen = *nch;
        *blksmpl = 1;
        *outfmt = 1;
        *total_nsmpl = hdr->dtlen;
        break;
    case 2:
    case 3:
        *bps = 4;
        *blklen = *nch;
        *blksmpl = 2;
        *outfmt = 2;
        *total_nsmpl = hdr->dtlen * 2;
        break;
    }
    *blklen = 2;
    *blksmpl = 1;
    *total_nsmpl = hdr->dtlen / 2;
    *bps = 16;
    *enc = -1;
    return 0;
}
