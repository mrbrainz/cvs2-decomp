/* PSP OS shim: overrides port/include/port_os.h when building for Allegrex (P13). */
#ifndef PORT_OS_H
#define PORT_OS_H
#include <stdint.h>
#include <stdio.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <sys/types.h>
#include <time.h>
#include <unistd.h>

#include "psp_entry.h"

#define port_mkdir(p) psp_mkdir_shim(p)
#define port_fseek64(f, o, w) fseeko((f), (off_t)(o), (w))
#define port_ftell64(f) ((int64_t)ftello(f))
#define port_localtime(t, tm) (localtime_r((t), (tm)) != 0)

extern int port_psp_fast_boot;

static inline void port_sleep_ns(int64_t ns) {
    struct timespec ts;
    if (port_psp_fast_boot || ns <= 0) return;
    ts.tv_sec = (time_t)(ns / 1000000000LL);
    ts.tv_nsec = (long)(ns % 1000000000LL);
    nanosleep(&ts, 0);
}

static inline int64_t port_now_ns(void) {
    struct timeval tv;
    gettimeofday(&tv, 0);
    return (int64_t)tv.tv_sec * 1000000000LL + (int64_t)tv.tv_usec * 1000LL;
}
#endif
