/* adxb_2EA8A0/AIFF_GetInfo ee-gcc2.9-991111 -O2 -G0 */
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
#define LE16(p) ((p)[0] | ((p)[1] << 8))
#define LE32(p) ((p)[0] | ((p)[1] << 8) | ((p)[2] << 16) | ((p)[3] << 24))
#define SWAP16(x) ((((x) >> 8) & 0xFF) | (((x) << 8) & 0xFF00))
#define SWAP32(x) ((((x) >> 24) & 0xFF) | (((x) >> 8) & 0xFF00) | (((x) << 8) & 0xFF0000) | ((x) << 24))

u8 *AIFF_GetInfo(u8 *p, s32 *sfreq, s32 *nch, s32 *bps, s32 *nsmpl) {
    s32 id, size, type;
    s32 comm = 0;
    s32 ssnd = 0;
    u32 ofst;
    u16 s;
    u16 man;
    s32 shift;
    u8 *data = 0;
    u8 *end;

    id = LE32(p);
    p += 4;
    size = LE32(p);
    p += 4;
    size = SWAP32(size);
    type = LE32(p);
    p += 4;
    if (id != 0x4D524F46) {
        return 0;
    }
    if (type != 0x46464941) {
        return 0;
    }
    end = p + size - 4;
    while (p < end) {
        id = LE32(p);
        p += 4;
        size = LE32(p);
        p += 4;
        size = SWAP32(size);
        switch (id) {
        case 0x4D4D4F43:
            if (comm) {
                break;
            }
            if (size < 0x12) {
                return 0;
            }
            comm = 1;
            s = LE16(p);
            p += 2;
            *nch = SWAP16(s);
            *nsmpl = SWAP32(LE32(p));
            p += 4;
            s = LE16(p);
            p += 2;
            *bps = SWAP16(s);
            s = LE16(p);
            p += 2;
            shift = 0x400E - (u16)SWAP16(s);
            s = LE16(p);
            man = SWAP16(s);
            p += 8;
            *sfreq = man >> shift;
            if (ssnd) {
                return data;
            }
            break;
        case 0x444E5353:
            if (ssnd) {
                break;
            }
            ssnd = 1;
            ofst = LE32(p);
            ofst = SWAP32(ofst);
            p += 4;
            data = p + ofst;
            if (comm) {
                return data;
            }
            break;
        default:
            p += (size + 1) & ~1;
            break;
        }
    }
    return data;
}
