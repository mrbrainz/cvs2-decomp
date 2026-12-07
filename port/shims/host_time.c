/* Timing: 60 Hz vsync pacing (sceGsSyncV, ADXM_WaitVsync), RTC (sceCdReadClock, flMISCGetDate). */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "port_host.h"
#include "port_os.h"

#define NS_PER_FRAME 16683333LL /* NTSC 59.94 Hz */

#define now_ns port_now_ns

static int64_t next_vsync;
static unsigned vsync_count;
static int (*vsync_cb)(int);

/* Sleep until the next 60 Hz tick; returns the field (0/1) like sceGsSyncV. Drops frames if late. */
int port_wait_vsync(void) {
    int64_t t = now_ns();
    if (!next_vsync || t - next_vsync > 4 * NS_PER_FRAME) next_vsync = t;
    if (next_vsync > t) {
        port_sleep_ns(next_vsync - t);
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

/* P194, test aid, off by default: PORT_FIXED_CLOCK=1 counts every game-visible clock by vsync, not by the host's wall
   clock, so that two runs of one pad script read the same times. 16667 us a frame is the PS2's own step: VBlankInIrq
   (src/cs_13B5A0.c) adds 0x411B to acr_timer 0x3F259C, which the retail flMISCGetMicroSecond 0x34CAE0 returns. */
int port_fixed_clock(unsigned *usec) {
    static int on = -1;
    if (on < 0) { const char *e = getenv("PORT_FIXED_CLOCK"); on = e && *e == '1'; }
    if (on && usec) *usec = vsync_count * 16667u;
    return on;
}
/* the date: the host's local time, or 2001-09-13 with the time of day counted by vsync under PORT_FIXED_CLOCK */
static void date_now(struct tm *tm) {
    time_t t = time(0);
    port_localtime(&t, tm);
    if (port_fixed_clock(0)) {
        unsigned s = vsync_count / 60;
        tm->tm_year = 101; tm->tm_mon = 8; tm->tm_mday = 13;
        tm->tm_hour = s / 3600 % 24; tm->tm_min = s / 60 % 60; tm->tm_sec = s % 60;
    }
}

static unsigned char bcd(int v) { return (unsigned char)(((v / 10) << 4) | (v % 10)); }

/* sceCdCLOCK: stat, second, minute, hour, pad, day, month, year (BCD, year - 2000). */
int sceCdReadClock(unsigned char *clk) {
    struct tm tm; date_now(&tm);
    clk[0] = 0; clk[1] = bcd(tm.tm_sec); clk[2] = bcd(tm.tm_min); clk[3] = bcd(tm.tm_hour);
    clk[4] = 0; clk[5] = bcd(tm.tm_mday); clk[6] = bcd(tm.tm_mon + 1); clk[7] = bcd(tm.tm_year % 100);
    return 1;
}

/* flMISCGetDate (vib.s): memset(d, 0, 8); u16 year @0, month @2, day @3, hour @4, min @5, sec @6. */
int flMISCGetDate(unsigned char *d) {
    struct tm tm; date_now(&tm);
    uint16_t y = (uint16_t)(2000 + tm.tm_year % 100);
    memset(d, 0, 8); memcpy(d, &y, 2);
    d[2] = tm.tm_mon + 1; d[3] = tm.tm_mday; d[4] = tm.tm_hour; d[5] = tm.tm_min; d[6] = tm.tm_sec;
    return 1;
}

/* flMISCGetSerialID (src/vib.c, 0x34C8D0): "P2" and a NUL; the replay header stores it at +0x1D7 (src/replay.c). */
int flMISCGetSerialID(char *id) { id[0] = 'P'; id[1] = '2'; id[2] = 0; return 0; }
