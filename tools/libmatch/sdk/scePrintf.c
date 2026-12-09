/* kputchar/scePrintf ee-gcc2.9-991111 -O2 -G0 */
/* va-mips.h (EABI, single float) */
typedef char *va_list;
#define va_start(ap, last) \
    (ap = ((va_list)__builtin_next_arg(last) \
           - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8)))
#define va_end(ap) ((void)0)
#define va_arg(ap, type) (ap += 8, *(type *)(ap - 8))
extern int (*_putchar)(int);
int deci2Putchar(int);
void _printf(const char *, va_list);
void scePrintf(const char *fmt, ...) {
    va_list ap;
    int (*old)(int);

    old = _putchar;
    _putchar = deci2Putchar;
    va_start(ap, fmt);
    _printf(fmt, ap);
    va_end(ap);
    _putchar = old;
}
