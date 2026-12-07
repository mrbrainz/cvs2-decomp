/* PSP ending staff-roll port credit (P140 / P207 carried over from port/shims/host_staff.c). */
#ifndef PSP_STAFF_H
#define PSP_STAFF_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

#define PSP_STAFF_TBL_SIZE 0x834

/* Enable or disable the port credit in the ending staff roll (default: enabled,
 * unless PORT_STAFF_CREDIT=0). */
void psp_staff_init(int enabled);
int psp_staff_enabled(void);

/* Encode the DECOMP & PORT / MR BRAINZ / LLM VIBES credit lines into out[0..cap).
 * Returns byte count written, or -1 if cap is insufficient. */
int psp_staff_credit_lines(unsigned char *out, size_t cap);

/* Hook helper: if enabled and *p_staff_ptr == staff_tbl_ptr, prepend the port
 * credit before staff_tbl_ptr[0..end] into an internal static roll buffer and
 * update *p_staff_ptr. Returns 1 if injected, 0 if skipped, -1 if invalid table. */
int psp_staff_hook(void **p_staff_ptr, const unsigned char *staff_tbl_ptr, size_t tbl_cap);

#ifdef __cplusplus
}
#endif

#endif /* PSP_STAFF_H */
