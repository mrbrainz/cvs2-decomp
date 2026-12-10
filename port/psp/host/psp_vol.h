#ifndef PSP_VOL_H
#define PSP_VOL_H

/* PSP volatile memory, partition 5 (P233). See psp_vol.c. */
void psp_vol_probe_start(void);
void psp_vol_probe_check(const char *when);
void psp_vol_tick(int woke);   /* once a frame from psp_power_tick */
int psp_vol_sleep(void);   /* psp_power_tick: release, then request the sleep (1 = requested) */
void psp_vol_release(const char *why);     /* before a savedata call ("save") */
void psp_vol_reacquire(const char *why);   /* after it ("after save") */

#include <stddef.h>
extern int psp_vol_pool_on;       /* switch VOL_TEX: texture caches in the volatile memory (psp1000) */
void *psp_vol_alloc(size_t n);    /* 16-aligned; the heap when the pool is off, full or given back */
void psp_vol_free(void *p);       /* either kind */
int psp_vol_owns(const void *p);
void psp_vol_stats(unsigned *used_kb, unsigned *peak_kb, unsigned *fallbacks);
void psp_vol_drop_caches(void);   /* psp_gpu_bridge.c: the caches forget all pool memory */
void psp_snd_drop_pool(void);     /* psp_snd_bridge.c: sound packs in the pool stopped and dropped */
int psp_snd_reload_dropped(void); /* psp_snd_bridge.c: and loaded again from the disc */

#endif
