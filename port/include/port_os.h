/* Small OS shim: POSIX calls the shims use, mapped for Windows (mingw/clang) so shims stay portable.
 * Offsets are int64_t (long is 32-bit on Windows); host paths always use '/'. */
#ifndef PORT_OS_H
#define PORT_OS_H
#include <stdint.h>
#include <stdio.h>
#include <time.h>
#ifdef _WIN32
#include <direct.h>
#include <windows.h>
#include <sys/types.h>
#define strtok_r(s, d, sv) strtok_s((s), (d), (sv))
#define port_mkdir(p) _mkdir(p)
#define port_fseek64(f, o, w) _fseeki64((f), (__int64)(o), (w))
#define port_ftell64(f) ((int64_t)_ftelli64(f))
#define port_localtime(t, tm) (localtime_s((tm), (t)) == 0)
#define port_sleep_ns(ns) Sleep((DWORD)(((ns) + 999999) / 1000000))
#elif defined(__EMSCRIPTEN__)
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#define port_mkdir(p) mkdir((p), 0755)
#define port_fseek64(f, o, w) fseeko((f), (off_t)(o), (w))
#define port_ftell64(f) ((int64_t)ftello(f))
#define port_localtime(t, tm) (localtime_r((t), (tm)) != 0)
/* the module's own sleep would poll the clock: the host sleeps (tools/wasm_sleep.js under node,
   tools/wasm_host.c natively) */
void port_host_sleep(double ms);
static inline void port_sleep_ns(int64_t ns) { port_host_sleep((double)ns / 1e6); }
#else
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#define port_mkdir(p) mkdir((p), 0755)
#define port_fseek64(f, o, w) fseeko((f), (off_t)(o), (w))
#define port_ftell64(f) ((int64_t)ftello(f))
#define port_localtime(t, tm) (localtime_r((t), (tm)) != 0)
static inline void port_sleep_ns(int64_t ns) {
    struct timespec ts; ts.tv_sec = (time_t)(ns / 1000000000LL); ts.tv_nsec = (long)(ns % 1000000000LL);
    nanosleep(&ts, 0);
}
#endif
/* Monotonic nanoseconds. */
static inline int64_t port_now_ns(void) {
#ifdef _WIN32
    LARGE_INTEGER f, c; QueryPerformanceFrequency(&f); QueryPerformanceCounter(&c);
    return (int64_t)((double)c.QuadPart * 1e9 / (double)f.QuadPart);
#else
    struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts);
    return (int64_t)ts.tv_sec * 1000000000LL + ts.tv_nsec;
#endif
}
#endif
