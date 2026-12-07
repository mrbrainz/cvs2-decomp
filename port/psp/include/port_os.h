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
#include "psp_platform.h"

#define port_mkdir(p) psp_mkdir_shim(p)
#define port_fseek64(f, o, w) fseeko((f), (off_t)(o), (w))
#define port_ftell64(f) ((int64_t)ftello(f))
#define port_localtime(t, tm) (localtime_r((t), (tm)) != 0)

extern int port_psp_fast_boot;
extern int port_gpu_active(void);

static inline void port_sleep_ns(int64_t ns) {
    if (port_psp_fast_boot || ns <= 0 || port_gpu_active()) return;
    /* Live GPU mode paces via psp_plat_wait_vblank() in port_gpu_flip(). */
}

static inline int64_t port_now_ns(void) {
    uint64_t us = 0;
    psp_plat_system_time_us(&us);
    return (int64_t)us * 1000LL;
}
#endif
