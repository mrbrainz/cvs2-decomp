/* PSP platform lifecycle & SDK bridge (compiled with psp-gcc, EABI32).
 * Handles 333 MHz clock, HOME exit callback, scePowerRegisterCallback
 * suspend/resume, sceCtrl analog sampling, RTC/system time, and vblank. */
#include <pspkernel.h>
#include <pspctrl.h>
#include <pspdisplay.h>
#include <psppower.h>
#include <psprtc.h>
#include <stdio.h>
#include <string.h>
#include "psp_platform.h"

/* Optional logger from psp_entry.c; weak fallback for standalone tests. */
__attribute__((weak)) void psp_log(const char *s) { (void)s; }

/* A save is being written (psp_save.c); weak for standalone tests. */
__attribute__((weak)) volatile int psp_save_busy;

/* HOME, Exit and the game did not end itself (psp_crash.c); weak for standalone tests. */
__attribute__((weak)) void psp_crash_home(void) {}

static volatile int plat_init_done;
static SceUID main_thid;
static volatile int exit_req, suspended, main_done, sleep_asked, woke;
static SceUID exit_cbid = -1;
static SceUID power_cbid = -1;
static int power_slot = -1;

static int exit_cb(int arg1, int arg2, void *common) {
    int i;
    (void)arg1;
    (void)arg2;
    (void)common;
    exit_req = 1;
    for (i = 0; i < (psp_save_busy ? 1000 : 300) && !main_done; i++)
        sceKernelDelayThread(10000);
    if (!main_done) {
        /* A game stuck in a loop would keep the system's exit threads, no more
         * urgent than it, from ever running. Not suspended: it may hold a lock. */
        sceKernelChangeThreadPriority(main_thid, 0x6F);
        psp_crash_home();
    }
    sceKernelExitGame();
    return 0;
}

static int power_cb(int unknown, int flags, void *common) {
    char b[48];
    (void)unknown;
    (void)common;
    sniprintf(b, sizeof b, "[power] flags %08x\n", (unsigned)flags);
    psp_log(b);
    if (flags & (PSP_POWER_CB_SUSPENDING | PSP_POWER_CB_STANDBY))
        suspended = 1;
    else if (flags & PSP_POWER_CB_RESUME_COMPLETE)
        suspended = 0;
    if (flags & PSP_POWER_CB_RESUME_COMPLETE) {
        woke = 1;
        sleep_asked = 0;
    } else if ((flags & (PSP_POWER_CB_POWER_SWITCH | PSP_POWER_CB_SUSPENDING | PSP_POWER_CB_STANDBY)) &&
               !(flags & PSP_POWER_CB_RESUMING)) {
        sleep_asked = 1;
    }
    return 0;
}

static int cb_thread(SceSize args, void *argp) {
    (void)args;
    (void)argp;
    exit_cbid = sceKernelCreateCallback("exit_cb", exit_cb, NULL);
    if (exit_cbid >= 0)
        sceKernelRegisterExitCallback(exit_cbid);
    power_cbid = sceKernelCreateCallback("power_cb", power_cb, NULL);
    if (power_cbid >= 0)
        power_slot = scePowerRegisterCallback(-1, power_cbid);
    sceKernelSleepThreadCB();
    return 0;
}

int psp_plat_init(void) {
    SceUID thid;
    if (plat_init_done)
        return 0;
    plat_init_done = 1;
    main_thid = sceKernelGetThreadId();

    scePowerSetClockFrequency(333, 333, 166);
    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);

    thid = sceKernelCreateThread("psp_plat_cb", cb_thread, 0x11, 0x1000, 0, NULL);
    if (thid >= 0)
        sceKernelStartThread(thid, 0, NULL);
    return 0;
}

int psp_plat_exit_requested(void) { return exit_req; }
int psp_plat_suspended(void) { return suspended; }

int psp_plat_sleep_asked(void) {
    int r = sleep_asked;
    sleep_asked = 0;
    return r;
}

int psp_plat_woke(void) {
    int r = woke;
    woke = 0;
    if (r) scePowerSetClockFrequency(333, 333, 166);
    return r;
}

void psp_plat_mark_main_done(void) { main_done = 1; }

void psp_plat_test_exit(void) {
    if (exit_cbid >= 0)
        sceKernelNotifyCallback(exit_cbid, 0);
    else
        exit_req = 1;
}

int psp_plat_ctrl_read(PspPlatCtrl *out) {
    SceCtrlData pad;
    int r;
    if (!out)
        return -1;
    memset(&pad, 0, sizeof pad);
    r = sceCtrlReadBufferPositive(&pad, 1);
    if (r < 0)
        return r;
    out->buttons = pad.Buttons;
    out->lx = pad.Lx;
    out->ly = pad.Ly;
    out->reserved[0] = 0;
    out->reserved[1] = 0;
    return r;
}

int psp_plat_ctrl_peek(PspPlatCtrl *out) {
    SceCtrlData pad;
    int r;
    if (!out)
        return -1;
    memset(&pad, 0, sizeof pad);
    r = sceCtrlPeekBufferPositive(&pad, 1);
    if (r < 0)
        return r;
    out->buttons = pad.Buttons;
    out->lx = pad.Lx;
    out->ly = pad.Ly;
    out->reserved[0] = 0;
    out->reserved[1] = 0;
    return r;
}

int psp_plat_local_time(PspPlatLocalTime *out) {
    ScePspDateTime t;
    int r;
    if (!out)
        return -1;
    memset(&t, 0, sizeof t);
    r = sceRtcGetCurrentClockLocalTime(&t);
    if (r < 0)
        return r;
    out->year = t.year;
    out->month = (uint8_t)t.month;
    out->day = (uint8_t)t.day;
    out->hour = (uint8_t)t.hour;
    out->minute = (uint8_t)t.minute;
    out->second = (uint8_t)t.second;
    out->pad = 0;
    out->microsecond = t.microsecond;
    return 0;
}

int psp_plat_system_time_us(uint64_t *out_us) {
    SceInt64 t;
    if (!out_us)
        return -1;
    t = sceKernelGetSystemTimeWide();
    *out_us = (uint64_t)t;
    return 0;
}

int psp_plat_wait_vblank(void) { return sceDisplayWaitVblankStart(); }
unsigned int psp_plat_vcount(void) { return sceDisplayGetVcount(); }
