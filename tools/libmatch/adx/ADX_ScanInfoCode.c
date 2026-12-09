/* adx_2ED4A0/ADX_ScanInfoCode ee-gcc2.9-991111 -O2 -G0 */
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
s32 ADX_ScanInfoCode(u8 *data, s32 len, s16 *ofst) {
    s32 i;
    s32 pos = 0x7FFFFFFF;
    s16 code = 0x80;

    for (i = 0; i < len - 1; i += 2) {
        if (*(s16 *)(data + i) == code) {
            if (i < pos) pos = i;
            break;
        }
    }
    if (pos != 0x7FFFFFFF) {
        *ofst = pos;
        return 0;
    }
    *ofst = 0;
    return -1;
}
