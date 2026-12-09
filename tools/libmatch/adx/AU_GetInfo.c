/* adxb_2EB1C8/AU_GetInfo ee-gcc2.9-991111 -O2 -G0 */
typedef int s32; typedef unsigned int u32; typedef unsigned char u8;
#define GET32(p) ((p)[0] | ((p)[1] << 8) | ((p)[2] << 16) | ((p)[3] << 24))
#define SWAP32(x) (((((x) >> 24) & 0xFF) | (((x) << 8) & 0xFF0000)) | (((x) << 24) | (((x) >> 8) & 0xFF00)))

u8 *AU_GetInfo(u8 *buf, s32 len, s32 *sfreq, s32 *nch, s32 *bps, s32 *nsmpl, s32 *outfmt) {
    u8 *p = buf;
    u32 magic;
    u32 ofst;
    u32 size;
    u32 enc;
    s32 val;

    magic = GET32(p);
    p += 4;
    if (magic != 0x0064732E && magic != 0x646E732E) {
        return 0;
    }
    ofst = GET32(p);
    ofst = SWAP32(ofst);
    p += 4;
    if (len < (s32)ofst) {
        return 0;
    }
        size = GET32(p);
        size = SWAP32(size);
        p += 4;
        enc = GET32(p);
        enc = SWAP32(enc);
        p += 4;
        switch (enc) {
        case 1:
            *outfmt = 2;
            *bps = 8;
            break;
        case 2:
            *outfmt = 1;
            *bps = 8;
            break;
        case 3:
            *outfmt = 0;
            *bps = 16;
            break;
        default:
            return 0;
        }
    *sfreq = GET32(p);
    *sfreq = SWAP32(*sfreq);
    p += 4;
    *nch = GET32(p);
    *nch = SWAP32(*nch);
    if (*outfmt == 2) {
        *nsmpl = size / *nch;
    } else if (*outfmt == 1) {
        *nsmpl = size / *nch;
    } else if (*outfmt == 0) {
        *nsmpl = size / 2 / *nch;
    } else {
        *nsmpl = 0x7FFF0000;
    }
    return buf + ofst;
}
