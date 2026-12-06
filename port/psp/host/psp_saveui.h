/* PSP savedata UI & slot-mapping bridge (clang o32, P178).
 *
 * Maps CvS2 PS2 memory-card slot names:
 *   BASLUS-20246SYS         -> CVS2PSP00SYS  (5,024 B system data)
 *   BASLUS-20246RD0 .. RD9  -> CVS2PSP00RD0 .. CVS2PSP00RD9 (replay slots)
 *
 * Pauses EDRAM texture caches via psp_tex_ge_frame_end(1) while the
 * sceUtilitySavedata dialog owns VRAM, and drives the sceGu frame pump
 * for LISTLOAD / LISTSAVE / LISTDELETE. */
#ifndef PSP_SAVEUI_H
#define PSP_SAVEUI_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

#define PSP_SAVEUI_SYS_PS2   "BASLUS-20246SYS"
#define PSP_SAVEUI_SYS_BYTES 5024u

/* Map a CvS2 PS2 slot name (e.g. "BASLUS-20246SYS", "/BASLUS-20246RD3")
 * to PSP saveName ("SYS", "RD3") and full PSP savedata ID ("CVS2PSP00SYS").
 * Returns 0 on success, -1 if ps2_name is not a recognized CvS2 slot. */
int psp_saveui_map_slot(const char *ps2_name, char *out_slot, size_t slot_cap,
                        char *out_psp_id, size_t id_cap);

/* Blocking (no dialog) operations for SYS or RD0..RD9:
 *   autoload: 0 = loaded (*out_size bytes), 1 = no data, < 0 = error.
 *   autosave: 0 = saved, < 0 = error.
 *   delete:   0 = deleted, 1 = no data, < 0 = error. */
int psp_saveui_autoload(const char *ps2_slot, void *buf, unsigned cap, unsigned *out_size);
int psp_saveui_autosave(const char *ps2_slot, const void *buf, unsigned size);
int psp_saveui_delete(const char *ps2_slot);

/* Boot convenience for BASLUS-20246SYS (honors CVS2_NO_SAVEDATA=1). */
int psp_saveui_boot_autoload(void *buf, unsigned cap, unsigned *out_size);

/* Dialog lifecycle (mode: PSP_SAVE_DLG_LOAD / SAVE / DELETE from psp_save.h). */
int psp_saveui_dialog_start(int mode, const char *ps2_slot, void *buf, unsigned size);
int psp_saveui_active(void);

/* Call once per frame after GE list finish/sync and before swap_buffers.
 * Drops EDRAM caches (psp_tex_ge_frame_end(1)) and updates the dialog.
 * Returns 1 while the dialog is active, 0 once closed. */
int psp_saveui_frame(void);

/* Full standalone sceGu frame pump for modal dialog loops:
 * begin_frame -> clear -> finish/sync -> psp_saveui_frame -> swap_buffers.
 * Returns 1 while the dialog is active, 0 once closed. */
int psp_saveui_frame_pump(void);

/* Query result after psp_saveui_active() becomes 0:
 * 0 = ok (*out_size bytes, *out_ps2_slot if non-NULL), 1 = cancelled/no data, < 0 = error. */
int psp_saveui_dialog_result(unsigned *out_size, char *out_ps2_slot, size_t slot_cap);

#ifdef __cplusplus
}
#endif

#endif /* PSP_SAVEUI_H */
