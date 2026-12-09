/* adx_2EDA88/ADX_DecodeMonoFloat ee-gcc2.9-991111-01 -O2 */
typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef float f32;
#define SWAP16(x) ((s16)((((x) >> 8) & 0xFF) | (((x) << 8) & 0xFF00)))
extern f32 AdxQtblFloat0[256]; extern f32 AdxQtblFloat1[256];

s32 ADX_DecodeMonoFloat(u8 *ibuf, s32 nblk, s16 *obuf, s16 *dly, s16 k0, s16 k1) {
    f32 fk0 = (f32)(k0 << 4) / 65536.0f;
    f32 fk1 = (f32)(k1 << 4) / 65536.0f;
    f32 d0 = (f32)(dly[0] << 16);
    f32 d1 = (f32)(dly[1] << 16);
    f32 scale, d, q;
    s32 i, j, idx;
    s16 hdr;

    for (i = 0; i < nblk; i++) {
        hdr = SWAP16(*(u16 *)ibuf);
        if (hdr & 0x8000) {
            return i;
        }
        ibuf += 2;
        scale = (f32)((hdr & 0x1FFF) + 1);
        for (j = 0; j < 32; j += 2) {
            idx = *ibuf++;
            q = AdxQtblFloat0[idx];
            d = fk0 * d0 + fk1 * d1 + q * scale;
            d1 = d0;
            d0 = d;
            *obuf++ = (s32)d0 >> 16;
            q = AdxQtblFloat1[idx];
            d = fk0 * d0 + fk1 * d1 + q * scale;
            d1 = d0;
            d0 = d;
            *obuf++ = (s32)d0 >> 16;
        }
    }
    dly[0] = (s32)d0 >> 16;
    dly[1] = (s32)d1 >> 16;
    return nblk;
}
