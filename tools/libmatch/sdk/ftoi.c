/* kputchar/ftoi ee-gcc2.9-991111+as2.96 -O2 -G0 */
int ftoi(unsigned long d) {
    long e;

    e = (d << 1) >> 53;
    e -= 0x433;
    if (e < -53) {
        return 0;
    }
    if (e > 12) {
        return 9999;
    }
    d = (d << 12) >> 12;
    d |= 0x10000000000000L;
    if (e < 0) {
        e = -e;
        d >>= e - 2;
        if ((d & 3) == 3) {
            d = (d >> 2) + 1;
        } else {
            d >>= 2;
        }
    } else {
        d <<= e;
    }
    return d;
}
