/* adxb_2ECBA0/ADX_DecodeInfoWav ee-gcc2.9-991111 -O2 */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
#define LE32(p) ((p)[0] | ((p)[1] << 8) | ((p)[2] << 16) | ((p)[3] << 24))
int memcmp(const void *s1, const void *s2, unsigned int n);
char *fmt_id_3;
char *data_id_4;

s32 ADX_DecodeInfoWav(u8 *buf, s32 len, s16 *hdrlen, s8 *enc, s8 *bps, s8 *blklen, s8 *nch, s32 *sfreq, s32 *total_nsmpl,
                      s32 *blksmpl, s16 *outfmt) {
    s32 i;
    u8 *fmt;
    u8 *p;
    s32 size;

    for (i = 0; i < len; i++) {
        if (memcmp(buf + i, fmt_id_3, 4) == 0) {
            break;
        }
    }
    if (i == len) {
        return -1;
    }
    if (i % 4 != 0) {
        return -1;
    }
    fmt = buf + (i + 8);
    if (*(u16 *)fmt >= 2) {
        return -1;
    }
    for (i = 0; i < len; i++) {
        if (memcmp(buf + i, data_id_4, 4) == 0) {
            break;
        }
    }
    if (i == len) {
        return -1;
    }
    p = buf + (i + 4);
    size = LE32(p);
    *hdrlen = i + 8;
    *enc = -1;
    p = fmt + 4;
    *sfreq = LE32(p);
    *nch = fmt[2];
    *bps = fmt[14];
    *blklen = fmt[12];
    *total_nsmpl = size / *blklen;
    *blksmpl = 1;
    if (*bps == 16) {
        *outfmt = 0;
    } else if (*bps == 8) {
        *outfmt = 1;
    } else if (*bps == 4) {
        *blklen = *nch * 2;
        *blksmpl = 4;
        *total_nsmpl = (u32)size / 2 / *nch;
        *bps = 16;
        *outfmt = 2;
    }
    if (*bps == 0) {
        return -1;
    }
    if (*blklen == 0) {
        return -1;
    }
    if (*nch != 1 && *nch != 2) {
        return -1;
    }
    if (*sfreq == 0) {
        return -1;
    }
    return 0;
}
