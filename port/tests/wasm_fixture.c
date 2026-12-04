/* P188: fixture for test_host_wasm.c. Built twice: natively (linked into the test) and as a wasm side module
 * (tools/rules_module.py), and every export must give the same result both ways. Imports: host_mix (a host
 * function), host_reenter (calls back into the module), host_fn (a host function pointer, called indirectly),
 * host_data (host data). Exports are prefixed fx_. */
#include <stdint.h>

extern int host_mix(int a, int b);
extern int host_reenter(int x);
extern int host_data[8];
typedef int (*IntFn)(int);
extern IntFn host_fn;

static const char *const words[] = { "zero", "one", "two", "three" };   /* relocated pointers */
static int counter = 7;
static long long big = 0x123456789ALL;

static int twice(int x) { return x * 2; }
static int thrice(int x) { return x * 3; }
static IntFn mine[] = { twice, thrice };

int fx_arith(int a) {
    unsigned u = (unsigned)a * 2654435761u;
    int r = (a / 7) ^ (a % 5) ^ (int)(u >> 13) ^ (a << 3) ^ (a >> 2);
    r += __builtin_popcount(u) + __builtin_clz(u | 1) + __builtin_ctz(u | 0x10000);
    return r;
}

int fx_i64(int a) {
    long long x = (long long)a * 1000003LL + big;
    unsigned long long y = (unsigned long long)x * 6364136223846793005ULL + 1442695040888963407ULL;
    return (int)(y >> 33) ^ (int)(x / 977) ^ (int)(x % 1013) ^ (int)((long long)y >> 47);
}

int fx_float(int a) {
    float f = (float)a / 3.0f, g = f * f - 1.5f;
    double d = (double)a * 0.125 + 1e-3;
    float h = g < f ? g : f;
    return (int)(h * 100.0f) + (int)(d * 1000.0) + (int)(f > 2.0f) + (int)(unsigned)(d > 0 ? d : -d);
}

int fx_switch(int a) {
    int s = 0, i;
    for (i = 0; i < (a & 1023); i++) {
        switch ((i + a) % 9) {
        case 0: s += 3; break;
        case 1: s ^= i; break;
        case 2: s -= 2; continue;
        case 3: s += i * i; break;
        case 4: if (s > 100) goto out; s += 1; break;
        case 5: s *= 3; break;
        case 7: s = s / 2 + 5; break;
        default: s += 11;
        }
        s &= 0xFFFFF;
    }
out:
    return s;
}

static int fib(int n) { return n < 2 ? n : fib(n - 1) + fib(n - 2); }
int fx_recurse(int a) { return fib(a % 18); }

int fx_stack(int a) {
    volatile int buf[64];
    int i, s = 0;
    for (i = 0; i < 64; i++) buf[i] = a * i + counter;
    for (i = 0; i < 64; i += 3) s += buf[i];
    return s;
}

int fx_data(int a) {
    const char *w = words[a & 3];
    int s = 0;
    while (*w) s = s * 31 + *w++;
    counter += a;
    return s ^ counter;
}

int fx_host(int a) {
    host_data[a & 7] += a;
    return host_mix(a, host_data[(a + 1) & 7]) + host_fn(a) + host_data[a & 7];
}

int fx_indirect(int a) { return mine[a & 1](a) + mine[(a >> 1) & 1](a + 1); }

int fx_reenter(int a) { return a > 0 ? host_reenter(a - 1) + a : 1; }

int fx_select(int a) {
    signed char c = (signed char)a;
    short h = (short)(a * 77);
    unsigned char uc = (unsigned char)a;
    return (c < 0 ? -c : c) + h + uc + (a > 50 ? a : -a);
}

/* traps (not run natively): division by zero and a load outside memory */
int fx_div(int a) { return 1000 / a; }
int fx_peek(int a) { return *(volatile int *)(long)a; }
