/* adxt_2F36B0/ADXT_IsEndcode — ee-gcc2.9-991111 -O2 -G0 */
typedef unsigned short u16;
typedef int s32;

s32 ADXT_IsEndcode(u16 *ibuf, s32 len, s32 *endlen) {
    u16 code;

    if (len < 2) {
        return 0;
    }
    code = *ibuf;
    if ((u16)((code << 8) | (code >> 8)) != 0x8001) {
        return 0;
    }
    *endlen = len;
    return 1;
}
