/* PSP system savedata (psp_save.c, EABI32) for the o32 host:
 * ms0:/PSP/SAVEDATA/CVS2PSP00<slot>/DATA.BIN where <slot> is SYS or RD0..RD9.
 * Every public call takes <= 4 int/pointer args (o32 <-> EABI32 bridge). */
#ifndef PSP_SAVE_H
#define PSP_SAVE_H

#ifdef __cplusplus
extern "C" {
#endif

#define PSP_SAVE_GAME_NAME   "CVS2PSP00"
#define PSP_SAVE_SYS_SLOT    "SYS"
#define PSP_SAVE_PARAM_SIZE  1480
#define PSP_SAVE_SYS_BYTES   5024

#define PSP_SAVE_DLG_LOAD    0
#define PSP_SAVE_DLG_SAVE    1
#define PSP_SAVE_DLG_DELETE  2
#define PSP_SAVE_AUTOSAVE    3   /* psp_save_dialog_start: save with no dialog, driven like one */

#define PSP_SAVE_JOB_BACKUP  1
#define PSP_SAVE_JOB_CLEAN   2
#define PSP_SAVE_JOB_REPLAYS 4

/* Blocking (no dialog):
 *   psp_save_load:   0 = done (*size bytes read), 1 = no saved data, < 0 = error.
 *   psp_save_store:  0 = done, < 0 = error.
 *   psp_save_delete: 0 = done, 1 = no saved data, < 0 = error. */
int psp_save_load(const char *save_name, void *buf, unsigned cap, unsigned *size);
int psp_save_store(const char *save_name, const void *buf, unsigned size);
int psp_save_delete(const char *save_name);

/* System Save / Load / Delete list dialog:
 *   Start with mode = PSP_SAVE_DLG_LOAD / SAVE / DELETE, then call
 *   psp_save_dialog_frame() once per display frame after GE list finish and
 *   before swap (it draws over the frame); returns 0 once closed.
 *   psp_save_dialog_result(&size): 0 = ok, 1 = cancelled or no data, < 0 = error. */
int psp_save_dialog_start(int mode, const char *save_name, void *buf, unsigned n);
int psp_save_dialog_frame(void);
int psp_save_dialog_result(unsigned *size);
const char *psp_save_dialog_selected_name(void);

/* Detail text of the replay slots written from now on. */
void psp_save_set_detail(const char *s);

/* Plain files in the savedata folders. DATA.BIN is encrypted (16 bytes longer): only the utility reads it. */
int psp_save_exists(const char *save_name, const char *file);
int psp_save_read_file(const char *path, void *buf, unsigned n);   /* bytes read, < 0 = error */
int psp_save_read_raw(const char *save_name, const char *file, void *buf, unsigned n);
int psp_save_keep_unreadable(void);   /* copies the system slot's DATA.BIN and PARAM.SFO to .BAD, once; 0 = kept */
/* On a thread of its own, one at a time: PSP_SAVE_JOB_* (buf: the system image, untouched until done). */
void psp_save_job(int what, const void *buf, unsigned n);
int psp_save_job_busy(void);

/* Diagnostics / test inspection */
int psp_save_last_param_size(void);
const void *psp_save_get_icon(unsigned *out_size, int *out_from_eboot);
const void *psp_save_get_fallback_icon(unsigned *out_size);

#ifdef __cplusplus
}
#endif

#endif /* PSP_SAVE_H */
