/* PSP savedata UI & slot-mapping bridge (clang o32, P178).
 *
 * Maps CvS2 PS2 memory-card slot names:
 *   BASLUS-20246SYS         -> CVS2PSP00SYS  (5,024 B system data)
 *   BASLUS-20246RD0 .. RD9  -> CVS2PSP00RD0 .. CVS2PSP00RD9 (replay slots)
 *
 * System data is written in the background with a spare copy beside it until
 * the save is done (P226); the replay slots use the LISTLOAD / LISTSAVE /
 * LISTDELETE dialogs, drawn by the flip over a black frame. The game's side
 * is port/shims/host_save.c. */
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

/* System image (5,024 bytes) from one of these, in this order: 0 = read, 1 = not there, < 0 = error. The caller checks
 * the image. Blocks; boot only. */
enum { PSP_SAVEUI_FROM_TMP, PSP_SAVEUI_FROM_BAK, PSP_SAVEUI_FROM_UTILITY, PSP_SAVEUI_FROM_COUNT };
int psp_saveui_load_sys(int from, void *buf);
void psp_saveui_set_sys(const void *img);            /* what the stick holds */
const void *psp_saveui_sys(void);                    /* newest image, NULL = none */
void psp_saveui_queue_sys(const void *img, int always);   /* write it; always = even if equal to the last one */
void psp_saveui_queue_delete_replays(void);
void psp_saveui_tick(void);                          /* once a frame, with no GE list open */
int psp_saveui_busy(void);
void psp_saveui_flush(void (*wait)(void));           /* at exit: until written, 8 s at most */

/* Dialog lifecycle (mode: PSP_SAVE_DLG_LOAD / SAVE / DELETE from psp_save.h; buf stays in use until it closes). */
int psp_saveui_dialog_start(int mode, const char *ps2_slot, void *buf, unsigned size);
int psp_saveui_active(void);

/* Query result after psp_saveui_active() becomes 0:
 * 0 = ok (*out_size bytes, *out_ps2_slot if non-NULL), 1 = cancelled/no data, < 0 = error. */
int psp_saveui_dialog_result(unsigned *out_size, char *out_ps2_slot, size_t slot_cap);

#ifdef __cplusplus
}
#endif

#endif /* PSP_SAVEUI_H */
