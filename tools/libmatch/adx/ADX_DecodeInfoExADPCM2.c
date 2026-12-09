/* adx_2ED4A0/ADX_DecodeInfoExADPCM2 ee-gcc2.9-991111 -O2 -G0 */
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
#define SWAP16(x) ((s16)((((x) >> 8) & 0xFF) | (((x) << 8) & 0xFF00)))
s32 ADX_DecodeInfoExADPCM2(s16 *data, s32 len, s16 *cof) {
    if (len < 0x12) return -1;
    if ((u16)SWAP16(data[0]) != 0x8000) return -2;
    if (SWAP16(data[1]) < 0xE) return -1;
    *cof = SWAP16(data[8]);
    return 0;
}
