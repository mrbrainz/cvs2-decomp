/* svm/SVM_CallErr ee-gcc2.9-991111 -O2 */
typedef int s32;
typedef unsigned int u32;
typedef struct {
    s32 (*func)(void *obj);
    void *obj;
} SVM_CB;
extern SVM_CB D_005524E0[][4];
extern void SVM_Lock(void);
extern void SVM_Unlock(void);
extern void SVM_CallErr1(const char *msg);
extern void *memset(void *d, int c, u32 n);
extern u32 strlen(const char *s);
extern char *strncat(char *d, const char *s, u32 n);
/* va-mips.h (EABI, single float) */
typedef char *va_list;
#define va_start(ap, last) \
    (ap = ((va_list)__builtin_next_arg(last) \
           - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8)))
#define va_end(ap) ((void)0)
extern int vsprintf(char *s, const char *fmt, va_list ap);
extern char svmerr_msg[256];
void (*D_003F2668)(void *, const char *);
void *volatile D_003F266C;
void SVM_CallErr(const char *fmt, ...)
{
    va_list ap;

    memset(svmerr_msg, 0, sizeof(svmerr_msg));
    va_start(ap, fmt);
    vsprintf(svmerr_msg, fmt, ap);
    va_end(ap);
    if (D_003F2668 != 0) D_003F2668(D_003F266C, svmerr_msg);
}
