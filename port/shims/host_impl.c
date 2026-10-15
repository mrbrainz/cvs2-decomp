/* Hand-written host implementations for shims where a real body is trivial. */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/time.h>
#include "port_log.h"

void port_stub_hit(const char *name, int *seen) {
    static int trace = -1;
    if (trace < 0) { const char *e = getenv("PORT_TRACE_STUBS"); trace = e && *e == '1'; }
    if (trace && !*seen) fprintf(stderr, "[stub] %s\n", name);
    *seen = 1;
}

/* flib math (PS2 originals are thin wrappers over VU0/libm) */
float flSin(float x) { return sinf(x); }
float flCos(float x) { return cosf(x); }
float flTan(float x) { return tanf(x); }
float flArcTan(float y, float x) { return atan2f(y, x); }
float flSqrt(float x) { return sqrtf(x); }
float flPow(float x, float y) { return powf(x, y); }
float flRoundOff(float x) { return roundf(x); }
void *flMemcpy(void *d, const void *s, int n) { return memcpy(d, s, n); }
void *flMemset(void *d, int c, int n) { return memset(d, c, n); }
void *flAllocMemory(int size) { return calloc(1, size); }

/* timing */
int flMISCGetMicroSecond(void) {
    struct timeval tv; gettimeofday(&tv, 0);
    return (int)(tv.tv_sec * 1000000LL + tv.tv_usec);
}
int flMISCGetTimeOfDay(void) {
    struct timeval tv; gettimeofday(&tv, 0);
    return (int)tv.tv_sec;
}

/* kernel */
int CreateSema(void *param) { static int next = 1; (void)param; return next++; }

/* libc extras missing from host libc */
char *strupr(char *s) { char *p; for (p = s; *p; p++) *p = toupper((unsigned char)*p); return s; }
void __assert(const char *file, int line, const char *expr) {
    fprintf(stderr, "assert: %s:%d: %s\n", file, line, expr); abort();
}

/* libgcc softfloat helpers (MIPS EE has no double FPU; game asm calls these by name) */
int fptosi(float a) { return (int)a; }
unsigned fptoui(float a) { return (unsigned)a; }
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
