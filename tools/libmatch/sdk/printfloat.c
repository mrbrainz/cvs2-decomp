/* kputchar/printfloat ee-gcc2.9-991111 -O2 -G0 */
extern int (*_putchar)(int);
int ftoi(unsigned long);
void kprintf(const char *, ...);
void printfloat(double d) {
    int e = 0;
    int i;

    if (d < 0.0) {
        d = 0.0 - d;
        _putchar('-');
    }
    if (d < 0.1) {
        while (d < 0.1) {
            d *= 10.0;
            e--;
        }
    } else if (d >= 1.0) {
        while (d >= 1.0) {
            d /= 10.0;
            e++;
        }
    }
    i = ftoi(d * 1000000.0);
    kprintf("0.%d", i);
    if (e >= 0) {
        kprintf("e+%d", e);
    } else {
        kprintf("e%d", e);
    }
}
