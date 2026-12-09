/* lsc_2FC6C8/LSC_CallErrFunc ee-gcc2.9-991111 -O2 */
/* va-mips.h (EABI, single float) */
typedef char *va_list;
#define va_start(ap, last) \
    (ap = ((va_list)__builtin_next_arg(last) \
           - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8)))
#define va_end(ap) ((void)0)
extern int vsprintf(char *s, const char *fmt, va_list ap);
extern char lsc_err_msg[256];
void (*lsc_err_func)(void *, const char *);
void *lsc_err_obj;

void LSC_CallErrFunc(const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    vsprintf(lsc_err_msg, fmt, ap);
    va_end(ap);
    if (lsc_err_func != 0) {
        lsc_err_func(lsc_err_obj, lsc_err_msg);
    }
}
