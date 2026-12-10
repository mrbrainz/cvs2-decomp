#ifndef PSP_VOL_H
#define PSP_VOL_H

/* PSP volatile memory, partition 5 (P233). See psp_vol.c. */
void psp_vol_probe_start(void);
void psp_vol_probe_check(const char *when);
void psp_vol_tick(int woke);   /* once a frame from psp_power_tick */
int psp_vol_sleep(void);   /* psp_power_tick: release, then request the sleep (1 = requested) */
void psp_vol_release(const char *why);     /* before a savedata call ("save") */
void psp_vol_reacquire(const char *why);   /* after it ("after save") */

#endif
