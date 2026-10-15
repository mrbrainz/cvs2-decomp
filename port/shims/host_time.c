/* Timing: 60 Hz vsync pacing (sceGsSyncV, ADXM_WaitVsync), RTC (sceCdReadClock, flMISCGetDate). */
#include <stdint.h>
#include <string.h>
#include <time.h>
#include "port_host.h"

#define NS_PER_FRAME 16683333LL /* NTSC 59.94 Hz */

static int64_t now_ns(void) {
    struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts);
    return (int64_t)ts.tv_sec * 1000000000LL + ts.tv_nsec;
}

static int64_t next_vsync;
static unsigned vsync_count;
static int (*vsync_cb)(int);

/* Sleep until the next 60 Hz tick; returns the field (0/1) like sceGsSyncV. Drops frames if late. */
int port_wait_vsync(void) {
    int64_t t = now_ns();
    if (!next_vsync || t - next_vsync > 4 * NS_PER_FRAME) next_vsync = t;
    if (next_vsync > t) {
        struct timespec ts = { (time_t)((next_vsync - t) / 1000000000LL), (long)((next_vsync - t) % 1000000000LL) };
        nanosleep(&ts, 0);
    }
    next_vsync += NS_PER_FRAME;
    vsync_count++;
    port_pad_poll();
    if (vsync_cb) vsync_cb(0);
    return vsync_count & 1;
}
unsigned port_vsync_count(void) { return vsync_count; }

int sceGsSyncV(int mode) { (void)mode; return port_wait_vsync(); }
void *sceGsSyncVCallback(int (*cb)(int)) { void *old = (void *)vsync_cb; vsync_cb = cb; return old; }
int ADXM_WaitVsync(void) { port_wait_vsync(); return 0; }

static unsigned char bcd(int v) { return (unsigned char)(((v / 10) << 4) | (v % 10)); }

/* sceCdCLOCK: stat, second, minute, hour, pad, day, month, year (BCD, year - 2000). */
int sceCdReadClock(unsigned char *clk) {
    time_t t = time(0); struct tm tm; localtime_r(&t, &tm);
    clk[0] = 0; clk[1] = bcd(tm.tm_sec); clk[2] = bcd(tm.tm_min); clk[3] = bcd(tm.tm_hour);
    clk[4] = 0; clk[5] = bcd(tm.tm_mday); clk[6] = bcd(tm.tm_mon + 1); clk[7] = bcd(tm.tm_year % 100);
    return 1;
}

/* flMISCGetDate (vib.s): memset(d, 0, 8); u16 year @0, month @2, day @3, hour @4, min @5, sec @6. */
int flMISCGetDate(unsigned char *d) {
    time_t t = time(0); struct tm tm; localtime_r(&t, &tm);
    uint16_t y = (uint16_t)(2000 + tm.tm_year % 100);
    memset(d, 0, 8); memcpy(d, &y, 2);
    d[2] = tm.tm_mon + 1; d[3] = tm.tm_mday; d[4] = tm.tm_hour; d[5] = tm.tm_min; d[6] = tm.tm_sec;
    return 1;
}
