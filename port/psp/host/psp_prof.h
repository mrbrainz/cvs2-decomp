/* PROFILE=1 (env.txt): per-stage frame timers excluding audio-thread preemption. */
#ifndef PSP_PROF_H
#define PSP_PROF_H

#include <stdint.h>

void psp_prof_init(void);
int psp_prof_on(void);
int psp_prof_fine(void);
uint64_t psp_prof_now(void);
void psp_prof_add(int slot, const char *label, uint64_t us);
void psp_prof_on_flip(void);

#endif
