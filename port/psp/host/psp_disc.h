/* PSP disc intake (o32): probe DISC=, EBOOT DATA.PSAR, <game_dir>/cvs2.iso, ms0:/ISO/cvs2.iso.
 * Replaces port/shims/host_iso.c on PSP via EXCLUDE_SHIMS. */
#ifndef PSP_DISC_H
#define PSP_DISC_H

#include <stddef.h>
#include <stdint.h>
#include "port_iso.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Probe disc sources in order:
 *   1. DISC= env (host0: over PSPLink or explicit path)
 *   2. DATA.PSAR inside the running EBOOT.PBP (psp_eboot_path)
 *   3. <game_dir>/cvs2.iso
 *   4. ms0:/ISO/cvs2.iso
 * Validates ISO9660 PVD and SLUS_202.46 ELF header.
 * Returns 0 on success, -1 if no valid disc image was found. */
int psp_disc_open(void);

/* Close the active disc fd and clear active disc state. */
void psp_disc_close(void);

/* Log [disc] KB/s throughput since the last report. */
void psp_disc_report(void);

/* Active disc metadata (NULL / 0 when no disc image is open). */
const char *psp_disc_source_kind(void);
uint64_t psp_disc_base_offset(void);

/* Read `n` bytes at ISO-relative byte offset `off` using sceIo. Returns 0 on success, -1 on error. */
int psp_disc_read_at(uint64_t off, void *dst, size_t n);
int psp_disc_afs_entry(const char *path, int fid, uint64_t *off, uint32_t *size);

#ifdef __cplusplus
}
#endif
#endif
