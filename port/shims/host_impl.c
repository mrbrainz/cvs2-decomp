/* Hand-written host implementations for shims where a real body is trivial. */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/time.h>
#include "port_host.h"
#include "port_log.h"
#include "port_plugin.h"
#include "ee_float.h"

void port_stub_hit(const char *name, int *seen) {
    static int trace = -1;
    if (trace < 0) { const char *e = getenv("PORT_TRACE_STUBS"); trace = e && *e == '1'; }
    if (trace && !*seen) fprintf(stderr, "[stub] %s\n", name);
    *seen = 1;
}

void port_refused(const char *name, int *seen) {
    if (!*seen) fprintf(stderr, "[refused] %s\n", name);
    *seen = 1;
    if (getenv("PORT_BOOT_STRICT")) abort();
}

/* flib math: shims/host_math.c */
void *flMemcpy(void *d, const void *s, int n) { return memcpy(d, s, n); }
void *flMemset(void *d, int c, int n) { return memset(d, c, n); }
/* flAllocMemory: frame heap in host_mem.c */

/* timing */
int flMISCGetMicroSecond(void) {
    typedef int (*MicroSecFn)(void);
    MicroSecFn override_fn = (MicroSecFn)port_plugin_dispatch_hle_override("flMISCGetMicroSecond", 0x134B38);
    if (override_fn) return override_fn();

    unsigned usec;
    if (port_fixed_clock(&usec)) return (int)usec;                /* P194 test aid (host_time.c) */
    struct timeval tv; gettimeofday(&tv, 0);
    return (int)(tv.tv_sec * 1000000LL + tv.tv_usec);
}
/* 0x34CAC0: acr_timer, the word flMISCGetMicroSecond returns, into both words of the argument; returns 0 (P223). */
int flMISCGetTimeOfDay(int *tv) {
    tv[0] = tv[1] = flMISCGetMicroSecond();
    return 0;
}

/* kernel */
int CreateSema(void *param) { static int next = 1; (void)param; return next++; }

/* libc extras missing from host libc */
char *strupr(char *s) { char *p; for (p = s; *p; p++) *p = toupper((unsigned char)*p); return s; }
void __assert(const char *file, int line, const char *expr) {
    fprintf(stderr, "assert: %s:%d: %s\n", file, line, expr); abort();
}

/* libgcc softfloat helpers (MIPS EE has no double FPU; game asm calls these by name) */
int fptosi(float a) { return eef_fptosi(a); }
unsigned fptoui(float a) { return eef_fptoui(a); }
double fptodp(float a) { return a; }
float dptofp(double a) { return (float)a; }
double dpmul(double a, double b) { return a * b; }
double dpdiv(double a, double b) { return a / b; }
double dpsub(double a, double b) { return a - b; }
double dpadd(double a, double b) { return a + b; }
double litodp(long long a) { return (double)a; }
long long dptoli(double a) { return (long long)a; }
double _d_utod(unsigned a) { return a; }
int _dpfle(double a, double b) { return a <= b ? 0 : 1; }  /* libgcc *le2 convention: <=0 iff a<=b */
int _dpflt(double a, double b) { return a < b ? -1 : 0; }
int _dpfge(double a, double b) { return a >= b ? 0 : -1; }
