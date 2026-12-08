/* PSP savedata UI & slot-mapping bridge (clang o32, P178). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "psp_saveui.h"
#include "psp_save.h"
#include "psp_tex_ge.h"
#include "psp_gu_2d.h"

int psp_saveui_map_slot(const char *ps2_name, char *out_slot, size_t slot_cap,
                        char *out_psp_id, size_t id_cap)
{
    const char *p = ps2_name;
    const char *slash;
    size_t len;
    char slot[16];

    if (!p || !p[0]) return -1;
    while (*p == '/') p++;

    /* Allow "/BASLUS-20246SYS/..." by taking the first path component. */
    slash = strchr(p, '/');
    len = slash ? (size_t)(slash - p) : strlen(p);

    if (len == 15 && strncmp(p, "BASLUS-20246SYS", 15) == 0) {
        snprintf(slot, sizeof slot, "SYS");
    } else if (len == 15 && strncmp(p, "BASLUS-20246RD", 14) == 0 &&
               p[14] >= '0' && p[14] <= '9') {
        snprintf(slot, sizeof slot, "RD%c", p[14]);
    } else {
        return -1;
    }

    if (out_slot && slot_cap > 0) {
        snprintf(out_slot, slot_cap, "%s", slot);
    }
    if (out_psp_id && id_cap > 0) {
        snprintf(out_psp_id, id_cap, "%s%s", PSP_SAVE_GAME_NAME, slot);
    }
    return 0;
}

int psp_saveui_autoload(const char *ps2_slot, void *buf, unsigned cap, unsigned *out_size)
{
    char slot[16];
    if (psp_saveui_map_slot(ps2_slot, slot, sizeof slot, NULL, 0) != 0) return -1;
    return psp_save_load(slot, buf, cap, out_size);
}

int psp_saveui_autosave(const char *ps2_slot, const void *buf, unsigned size)
{
    char slot[16];
    if (psp_saveui_map_slot(ps2_slot, slot, sizeof slot, NULL, 0) != 0) return -1;
    return psp_save_store(slot, buf, size);
}

int psp_saveui_delete(const char *ps2_slot)
{
    char slot[16];
    if (psp_saveui_map_slot(ps2_slot, slot, sizeof slot, NULL, 0) != 0) return -1;
    return psp_save_delete(slot);
}

/* ---- system data, written in the background ----
 * A step a frame (psp_saveui_tick, from the flip while no GE list is open):
 * a spare copy of the new image (DATA.BAK, on a thread), the utility's
 * AUTOSAVE over DATA.BIN, then the spare goes. Whatever stops this half way,
 * one good copy is on the stick; psp_saveui_load_sys reads a spare first, as
 * its being there means the save after it never finished. */
enum { IDLE, SPARE, SAVE, CLEAN };
#define RETRY_FRAMES 300
#define RETRIES      5

static unsigned char sys_img[PSP_SAVEUI_SYS_BYTES] __attribute__((aligned(64)));   /* newest */
static unsigned char out_img[PSP_SAVEUI_SYS_BYTES] __attribute__((aligned(64)));   /* being written or read */
static int have_sys, sys_dirty, del_replays, step, saving, fails, wait_frames;

static int   ui_open, ui_started, ui_mode, ui_start_err;
static char  ui_slot[16];
static void *ui_buf;
static unsigned ui_size;

int psp_saveui_load_sys(int from, void *buf)
{
    static const char *const file[] = { "DATA.TMP", "DATA.BAK" };
    unsigned n = 0;
    int r, i;
    if (from == PSP_SAVEUI_FROM_UTILITY) {
        psp_gu_2d_close_list();
        for (i = 0, r = -1; i < 3 && r < 0; i++) {
            r = psp_save_load(PSP_SAVE_SYS_SLOT, out_img, sizeof out_img, &n);
            printf("[save] autoload: %08x, %u bytes\n", (unsigned)r, n);
        }
        if (r) return r;
    } else {
        r = psp_save_read_raw(PSP_SAVE_SYS_SLOT, file[from], out_img, sizeof out_img);
        if (r < 0) return 1;
        n = (unsigned)r;
    }
    if (n != sizeof out_img) return -1;
    memcpy(buf, out_img, sizeof out_img);
    return 0;
}

void psp_saveui_set_sys(const void *img)
{
    memcpy(sys_img, img, sizeof sys_img);
    have_sys = 1;
}

const void *psp_saveui_sys(void) { return have_sys ? sys_img : NULL; }

void psp_saveui_queue_sys(const void *img, int always)
{
    if (!always && have_sys && !memcmp(sys_img, img, sizeof sys_img)) {
        if (sys_dirty) wait_frames = fails = 0;   /* not written yet: try again now */
        return;
    }
    psp_saveui_set_sys(img);
    sys_dirty = 1;
    wait_frames = fails = 0;
}

void psp_saveui_queue_delete_replays(void) { del_replays = 1; }

static void save_failed(int r)
{
    printf("[save] autosave failed: %08x\n", (unsigned)r);
    sys_dirty = 1;
    fails++;
    wait_frames = RETRY_FRAMES;
    step = IDLE;
}

void psp_saveui_tick(void)
{
    unsigned n;
    int r;
    switch (step) {
    case IDLE:
        if (wait_frames) { wait_frames--; return; }
        saving = sys_dirty && fails < RETRIES;
        if (ui_open || !(saving || del_replays)) return;
        if (saving) memcpy(out_img, sys_img, sizeof out_img);
        psp_save_job((saving ? PSP_SAVE_JOB_BACKUP : 0) | (del_replays ? PSP_SAVE_JOB_REPLAYS : 0), out_img, sizeof out_img);
        if (saving) sys_dirty = 0;
        del_replays = 0;
        step = SPARE;
        return;
    case SPARE:
        if (psp_save_job_busy()) return;
        step = IDLE;
        if (!saving) return;
        r = psp_save_dialog_start(PSP_SAVE_AUTOSAVE, PSP_SAVE_SYS_SLOT, out_img, sizeof out_img);
        if (r) save_failed(r);
        else step = SAVE;
        return;
    case SAVE:
        if (psp_save_dialog_frame()) return;
        r = psp_save_dialog_result(&n);
        if (r) { save_failed(r); return; }
        printf("[save] autosave done\n");
        fails = 0;
        psp_save_job(PSP_SAVE_JOB_CLEAN, NULL, 0);
        step = CLEAN;
        return;
    case CLEAN:
        if (!psp_save_job_busy()) step = IDLE;
        return;
    }
}

int psp_saveui_busy(void) { return step != IDLE || del_replays || (sys_dirty && fails < RETRIES); }

void psp_saveui_flush(void (*wait)(void))
{
    int i;
    if (sys_dirty && fails) { fails = RETRIES - 1; wait_frames = 0; }   /* one more try */
    for (i = 0; i < 480 && psp_saveui_busy() && !ui_open; i++) {
        psp_saveui_tick();
        wait();
    }
}

/* ---- replay slot dialogs ---- */

/* The flip calls this in place of its present while a dialog is up (psp_gu_2d_end_frame). */
static int dialog_frame(void)
{
    if (step != IDLE) return 1;                        /* a system save first */
    if (!ui_started) {
        ui_started = 1;
        ui_start_err = psp_save_dialog_start(ui_mode, ui_slot, ui_buf, ui_size);
        printf("[save] dialog %d: %08x\n", ui_mode, (unsigned)ui_start_err);
    }
    if (!ui_start_err && psp_save_dialog_frame()) return 1;
    ui_open = 0;
    psp_gu_2d_overlay = NULL;
    return 0;
}

int psp_saveui_dialog_start(int mode, const char *ps2_slot, void *buf, unsigned size)
{
    if (ui_open || psp_saveui_map_slot(ps2_slot, ui_slot, sizeof ui_slot, NULL, 0) != 0) return -1;
    ui_mode = mode;
    ui_buf = buf;
    ui_size = size;
    ui_started = ui_start_err = 0;
    ui_open = 1;
    psp_gu_2d_overlay = dialog_frame;
    return 0;
}

int psp_saveui_active(void) { return ui_open; }

int psp_saveui_dialog_result(unsigned *out_size, char *out_ps2_slot, size_t slot_cap)
{
    int r = ui_start_err ? ui_start_err : psp_save_dialog_result(out_size);
    if (out_ps2_slot && slot_cap > 0) {
        const char *sel = psp_save_dialog_selected_name();
        if (sel && sel[0]) {
            snprintf(out_ps2_slot, slot_cap, "BASLUS-20246%s", sel);
        } else {
            out_ps2_slot[0] = '\0';
        }
    }
    return r;
}
