/* kputchar/kputchar ee-gcc2.9-991111+as2.96 -O2 -G0 */
int kputchar(int c) {
    while (*(volatile unsigned int *)0x1000F130 & 0x8000) {
    }
    *(volatile unsigned char *)0x1000F180 = c;
    return c;
}
