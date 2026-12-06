/* PSP platform lifecycle & SDK bridge (EABI32 psp-gcc <-> o32 clang).
 * All cross-ABI entry points take <= 4 int/pointer arguments and return
 * int/unsigned/void; 64-bit values and multi-field outputs use single-pointer
 * structs. Safe to include from both EABI32 and o32 translation units. */
#ifndef PSP_PLATFORM_H
#define PSP_PLATFORM_H

#include <stdint.h>

typedef struct PspPlatCtrl {
    uint32_t buttons;
    uint8_t lx;
    uint8_t ly;
    uint8_t reserved[2];
} PspPlatCtrl;

typedef struct PspPlatLocalTime {
    uint16_t year;
    uint8_t month;
    uint8_t day;
    uint8_t hour;
    uint8_t minute;
    uint8_t second;
    uint8_t pad;
    uint32_t microsecond;
} PspPlatLocalTime;

/* Initialize 333 MHz CPU/bus clock, HOME exit & power callbacks, and sceCtrl.
 * Idempotent; returns 0 on success. */
int psp_plat_init(void);

/* Lifecycle state flags updated by the EABI32 callback thread. */
int psp_plat_exit_requested(void);
int psp_plat_suspended(void);
int psp_plat_sleep_asked(void);
int psp_plat_woke(void);
void psp_plat_mark_main_done(void);
void psp_plat_test_exit(void);

/* Input: sceCtrlReadBufferPositive / sceCtrlPeekBufferPositive bridge. */
int psp_plat_ctrl_read(PspPlatCtrl *out);
int psp_plat_ctrl_peek(PspPlatCtrl *out);

/* Time & RTC bridges. */
int psp_plat_local_time(PspPlatLocalTime *out);
int psp_plat_system_time_us(uint64_t *out_us);

/* Display vblank & vcount bridges. */
int psp_plat_wait_vblank(void);
unsigned int psp_plat_vcount(void);

#endif
