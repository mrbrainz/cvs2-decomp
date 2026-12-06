/* P15: Allegrex FPU rounding control and EE-compatible conversion helpers (o32). */
#ifndef PSP_FPU_H
#define PSP_FPU_H

#ifdef __cplusplus
extern "C" {
#endif

/* Set FCSR RM=1 (round toward zero) + FS=1 (flush denormals to zero),
 * clear all FPU trap enables and cause bits (0x1F80 | 0x3F000).
 * Per-thread: every thread running game/math code must call this.
 * Returns the resulting FCSR value. */
unsigned psp_fpu_init(void);

/* Non-zero if round-to-nearest override (CVS2_PS2FP_OFF) is active. */
int psp_fpu_nearest(void);

/* MWCC-compatible float->int conversions (NaN -> 0, saturating;
 * psp_fptoui returns 0 for negatives). */
int psp_fptosi(float x);
unsigned psp_fptoui(float x);

#ifdef __cplusplus
}
#endif

#endif /* PSP_FPU_H */
