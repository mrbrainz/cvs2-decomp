/* PSP hardware sleep/wake lifecycle (clang o32, P180). */
#ifndef PSP_POWER_H
#define PSP_POWER_H

#ifdef __cplusplus
extern "C" {
#endif

/* Poll PSP sleep/suspend/resume state once per frame in live mode.
 * Quiesces audio and GE 2D state on suspend, and invalidates EDRAM
 * texture/CLUT caches and restores audio on resume. */
void psp_power_tick(void);
void psp_power_edram_lost(void);   /* textures and models upload again */

#ifdef __cplusplus
}
#endif

#endif /* PSP_POWER_H */
