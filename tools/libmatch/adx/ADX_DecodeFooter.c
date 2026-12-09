/* adx_2ED4A0/ADX_DecodeFooter ee-gcc2.9-991111 -O2 -G0 */
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
#define SWAP16(x) ((u16)((((x) >> 8) & 0xFF) | (((x) << 8) & 0xFF00)))
s32 ADX_DecodeFooter(s16 *data, s32 len, s16 *ofst) {
    if (len < 0x10) return -1;
    if ((u16)SWAP16(data[0]) != 0x8001) return -2;
    *ofst = SWAP16(data[1]) + 4;
    return 0;
}
