/* P192: one format string through the module's C library (musl) and through newlib 1.9.0's own vfprintf
   (third_party/newlib), same wasm32 va_list. Built and run under node by tools/native_trace.py. stdin, a case a line:
   the format, then the arguments, in hex, space separated ("i" + u32 or "s" + bytes; a bare "s" is ""). stdout, a line
   each: "musl newlib" outputs and return values, in hex. */
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

extern int nl_vsprintf(char *, const char *, va_list);

/* what newlib's vfprintf needs around it; C locale (the game never calls setlocale) */
void *_impure_ptr;
static char reent[4096];
int __mb_cur_max = 1;
int _mbtowc_r(void *r, wchar_t *pwc, const char *s, size_t n, int *state) {
    (void)r; (void)n; (void)state;
    *pwc = (unsigned char)*s;
    return *s != 0;
}
void __sinit(void *r) { (void)r; }
int __swsetup(void *f) { (void)f; abort(); }
#undef isinf
#undef isnan
int isinf(double x) { return __builtin_isinf(x); }
int isnan(double x) { return __builtin_isnan(x); }
void *_calloc_r(void *r, size_t a, size_t b) { (void)r; return calloc(a, b); }

static size_t unhex(const char *h, char *out) {
    size_t n = 0;
    unsigned v;
    while (sscanf(h + 2 * n, "%2x", &v) == 1) out[n++] = (char)v;
    out[n] = 0;
    return n;
}
static void hex(const char *s, int n, const char *end) {
    const unsigned char *p = (const unsigned char *)s;
    while (*p) printf("%02x", *p++);
    printf(":%d%s", n, end);
}

int main(void) {
    static char line[65536], pool[65536], fmt[4096], a[8192], b[8192];
    _impure_ptr = reent;
    *(int *)&reent[0] = 0;
    while (fgets(line, sizeof line, stdin)) {
        unsigned args[32] = { 0 }, n = 0;
        char *at = pool, *t = strtok(line, " \n");
        int ra, rb;
        if (!t) continue;
        unhex(t, fmt);
        while ((t = strtok(NULL, " \n")) && n < 32) {
            if (*t == 'i') args[n++] = (unsigned)strtoul(t + 1, NULL, 16);
            else { args[n++] = (unsigned)at; at += unhex(t + 1, at) + 1; }
        }
        /* a wasm32 va_list is a pointer to the arguments */
        ra = vsprintf(a, fmt, (va_list)(void *)args);
        rb = nl_vsprintf(b, fmt, (va_list)(void *)args);
        hex(a, ra, " ");
        hex(b, rb, "\n");
    }
    return 0;
}
