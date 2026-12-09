/* adx_2ED4A0/ADX_DecodeInfo ee-gcc2.9-991111 -O2 -G0 */
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
s32 ADX_DecodeInfo(u8 *data, s32 len, s16 *ofst, s8 *code, s8 *bps, s8 *blklen, s8 *nch, s32 *sfreq, s32 *nsmpl, s32 *blksmpl) {
    if (len < 0x10) return -1;
    if ((data[1] | (data[0] << 8)) != 0x8000) return -2;
    *ofst = ((data[2] << 8) | data[3]) + 4;
    *code = data[4];
    *blklen = data[5];
    *bps = data[6];
    *nch = data[7];
    *sfreq = (data[8] << 24) | (data[9] << 16) | (data[10] << 8) | data[11];
    *nsmpl = (data[12] << 24) | (data[13] << 16) | (data[14] << 8) | data[15];
    if (*bps == 0) {
        *blksmpl = 0;
    } else {
        *blksmpl = (*blklen - 2) * 8 / *bps;
    }
    return 0;
}
