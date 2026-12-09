/* kputchar/_printf ee-gcc2.9-991111 -O2 -G0 */
/* va-mips.h (EABI, single float) */
typedef char *va_list;
#define va_start(ap, last) \
    (ap = ((va_list)__builtin_next_arg(last) \
           - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8)))
#define va_end(ap) ((void)0)
#define va_arg(ap, type) (ap += 8, *(type *)(ap - 8))
extern void (*_putchar)(int);
void printfloat(double);
void _printf(const char *fmt, va_list ap) {
    char buf[32];
    char *p;
    char *prec;
    int mod;
    int i;
    int j;
    long n;
    char *s;
    char *end;
    unsigned long u;
    unsigned long digit;
    float f;

    while (*fmt != 0) {
        prec = 0;
        mod = 0;
        if (*fmt == '%') {
    next:
        fmt++;
        switch (*fmt) {
        case '0':
            i = fmt[1] - '0';
            j = fmt[2];
            if ((unsigned char)i < 10) {
                if ((unsigned int)(j - '0') < 10) {
                    i = i * 10 + (j - '0');
                    if (i > 31) {
                        i = 31;
                    }
                    fmt += 2;
                } else {
                    fmt++;
                }
                end = &buf[31];
                prec = end - i;
                while (i > 0) {
                    buf[31 - i] = '0';
                    i--;
                }
            }
            goto next;
        case 'l':
            mod = 'l';
            goto next;
        case 'h':
            mod = 'h';
            goto next;
        case 'o':
            if (mod == 'l') {
                u = va_arg(ap, unsigned long);
            } else if (mod == 'h') {
                u = va_arg(ap, unsigned short);
            } else {
                u = va_arg(ap, unsigned int);
            }
            p = &buf[31];
            *p = 0;
            if (u == 0) {
                *--p = '0';
            } else {
                while (u != 0) {
                    *--p = (u & 7) + '0';
                    u >>= 3;
                }
            }
            if (prec != 0 && p > prec) {
                p = prec;
            }
            while (*p != 0) {
                _putchar(*p++);
            }
            break;
        case 'x':
            if (mod == 'l') {
                u = va_arg(ap, unsigned long);
            } else if (mod == 'h') {
                u = va_arg(ap, unsigned short);
            } else {
                u = va_arg(ap, unsigned int);
            }
            p = &buf[31];
            *p = 0;
            if (u == 0) {
                *--p = '0';
            } else {
                while (u != 0) {
                    digit = u & 0xF;
                    if (digit >= 10) {
                        *--p = digit + 'a' - 10;
                    } else {
                        *--p = digit + '0';
                    }
                    u >>= 4;
                }
            }
            if (prec != 0 && p > prec) {
                p = prec;
            }
            while (*p != 0) {
                _putchar(*p++);
            }
            break;
        case 'd':
            if (mod == 'l') {
                n = va_arg(ap, long);
            } else if (mod == 'h') {
                n = va_arg(ap, short);
            } else {
                n = va_arg(ap, int);
            }
            p = &buf[31];
            *p = 0;
            if (n == 0) {
                *--p = '0';
            } else {
                if (n < 0) {
                    n = -n;
                    _putchar('-');
                }
                while (n != 0) {
                    *--p = n % 10 + '0';
                    n /= 10;
                }
            }
            if (prec != 0 && p > prec) {
                p = prec;
            }
            while (*p != 0) {
                _putchar(*p++);
            }
            break;
        case 'u':
            if (mod == 'l') {
                u = va_arg(ap, unsigned long);
            } else if (mod == 'h') {
                u = va_arg(ap, unsigned short);
            } else {
                u = va_arg(ap, unsigned int);
            }
            p = &buf[31];
            *p = 0;
            if (u == 0) {
                *--p = '0';
            } else {
                while (u != 0) {
                    *--p = u % 10 + '0';
                    u /= 10;
                }
            }
            if (prec != 0 && p > prec) {
                p = prec;
            }
            while (*p != 0) {
                _putchar(*p++);
            }
            break;
        case 'e':
        case 'f':
            f = va_arg(ap, float);
            if (f == 0.0f) {
                _putchar('0');
            } else {
                printfloat(f);
            }
            break;
        case 's':
            s = va_arg(ap, char *);
            if (*s == 0) {
                _putchar('(');
                _putchar('n');
                _putchar('u');
                _putchar('l');
                _putchar('l');
                _putchar(')');
            } else {
                for (p = s; *p != 0; p++) {
                    _putchar(*p);
                }
            }
            break;
        case 'c':
            n = va_arg(ap, char);
            _putchar(n);
            break;
        default:
            break;
        }
        } else {
            _putchar(*fmt);
        }
        fmt++;
    }
}
